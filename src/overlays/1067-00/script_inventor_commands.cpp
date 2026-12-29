#include "include_asm.h"
#include "overlays/1067-00/script_inventor_commands.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/script_party_commands.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "main/resident_data.h"
#include "main/utility.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/sound_effects.h"
#include "overlays/lib/system_settings.h"
#include "overlays/1067-00/field_runtime.h"


/**
 * @brief Read whether the settings' sealed record has its first byte set, when the record passes its checksum.
 * @param settings System settings.
 * @return Whether the decoded byte is set; zero when the checksum fails.
 */
static inline u8 script_settings_sealed_flag(LibSystemSettings* settings)
{
    if (settings->sealed_record.checksum != lib_compute_checksum(settings->sealed_record.key * LIB_RECORD_CHECKSUM_KEY_FACTOR, &settings->sealed_record, (u8*)&settings->sealed_record.checksum - (u8*)&settings->sealed_record))
    {
        return 0;
    }

    return (settings->sealed_record.game_cleared ^ LIB_RECORD_XOR_BYTE) != 0;
}

/**
 * @brief Read the stored Fol after validating the settings checksum.
 * @param settings System settings.
 * @return Decoded Fol, or zero when the checksum is invalid.
 */
static inline u32 script_settings_fol(LibSystemSettings* settings)
{
    u16 checksum = settings->checksum;
    u32 value;

    if (checksum != lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        value = 0;
    }
    else
    {
        value = settings->encoded_fol ^ LIB_RECORD_XOR_WORD;
    }

    return value;
}

/**
 * @brief Store a new Fol amount, limited to 0 through 99999999, when the settings checksum is valid, and reseal the
 *        checksum.
 * @param settings System settings.
 * @param value Fol to store.
 */
static inline void script_set_settings_fol(LibSystemSettings* settings, s32 value)
{
    u16 checksum = settings->checksum;

    if (checksum == lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        value = clamp_biased(value, 99999999);
        settings->encoded_fol = value ^ LIB_RECORD_XOR_WORD;
        settings->key = resident_next_random_word();
        settings->checksum = lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start);
    }
}

/**
 * @brief Put a key at the front of the recent key list unless it's already listed, dropping the oldest.
 * @param section Resident entry 4.
 * @param key Key to add.
 */
static inline void script_add_recent_key(FieldRuntimeValues* section, s16 key)
{
    for (s32 i = 0; i < 20; i++)
    {
        if (section->new_terms[i] == key)
        {
            return;
        }
    }

    for (s32 i = 19; i > 0; i--)
    {
        section->new_terms[i] = section->new_terms[i - 1];
    }

    section->new_terms[0] = key;
}

/**
 * @brief Add the character to the first free party slot, restoring its stored reserve record when there is one or
 * setting it up fresh otherwise, then refresh the character state if the first three slots changed.
 * @param character_id Character to add.
 */
void FieldScript::add_to_party(s32 character_id)
{
    LibCharacterRecord* records;
    s32 free_index;
    FieldRuntimeValues* reserve;
    s32 i;
    s32* previous;
    ResidentEntryTable* table;
    LibCharacterEquipment* equipment;
    s32 party[3];
    LibCharacterRecord* saved_records;
    bool changed;

    table = resident_get_entry_table(resident_get_system());
    records = (LibCharacterRecord*)resident_find_entry(table, RESIDENT_ENTRY_CHARACTER_RECORDS);
    free_index = -1;

    for (s32 index = 0; index < LIB_CHARACTER_RECORD_COUNT; index++)
    {
        if (records[index].stat_limit_type == 0 && records[index].character_id == character_id)
        {
            return;
        }

        if (free_index == -1 && records[index].character_id == 0)
        {
            free_index = index;
        }
    }

    if (free_index == -1)
    {
        return;
    }

    equipment = (LibCharacterEquipment*)resident_find_entry(table, RESIDENT_ENTRY_CHARACTER_EQUIPMENT);
    previous = party;
    party[0] = records[0].character_id;
    party[1] = records[1].character_id;
    party[2] = records[2].character_id;
    reserve = (FieldRuntimeValues*)resident_find_entry(table, RESIDENT_ENTRY_RUNTIME_VALUES);
    saved_records = reserve->reserve_records;

    for (i = 0; i < 10; i++)
    {
        if (saved_records[i].character_id == character_id && saved_records[i].stat_limit_type == 0)
        {
            LibCharacterRecord* record = &saved_records[i];
            memcpy(&records[free_index], record, sizeof(LibCharacterRecord));
            LibCharacterEquipment* saved_equipment = &((LibCharacterEquipment*)((u8*)reserve + FIELD_RESERVE_EQUIPMENT_OFFSET))[i];
            memcpy(&equipment[free_index], saved_equipment, sizeof(LibCharacterEquipment));
            lib_init_character(record, saved_equipment, 0);
            break;
        }
    }

    if (records[free_index].character_id != character_id)
    {
        lib_init_character(&records[free_index], &equipment[free_index], character_id);
    }

    changed = false;

    for (i = 0; i < 3; i++)
    {
        if (*previous != records[i].character_id && records[i].character_id != 0)
        {
            changed = true;
        }

        previous++;
    }

    if (changed)
    {
        refresh_field_character_state();
    }
}

/**
 * @brief Add the character in the next script word (1 to 10) to the party and make them a party member inventor.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScript::add_character_to_party(u32 count)
{
    s32 character_id = *current;

    if (character_id <= 0 || character_id > 10)
    {
        return 1;
    }

    add_to_party(character_id);
    script_set_inventor_contract(party_inventor_id(character_id), LIB_INVENTOR_PARTY_MEMBER);
    return 1;
}

/**
 * @brief Add the next script word (or variable 0 when bit 0 of a second word is set) to the stored Fol and store the
 * sum as the script result.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScript::add_fol(u32 count)
{
    s32 amount = *current++;

    if (count > 1 && (*current & 1))
    {
        amount = variables[0];
    }

    LibSystemSettings* settings = (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_SYSTEM_SETTINGS);

    amount += script_settings_fol(settings);
    script_set_settings_fol(settings, amount);
    result = amount;
    return 1;
}

/**
 * @brief Store whether the character in the next script word is in the party as the script result.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScript::is_character_in_party(u32 count)
{
    s32 character_id = *current;
    LibCharacterRecord* record = (LibCharacterRecord*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_CHARACTER_RECORDS);

    result = 0;

    for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, record++)
    {
        if (record->stat_limit_type == 0 && character_id == record->character_id)
        {
            result = 1;
            break;
        }
    }

    return 1;
}

/**
 * @brief Add a signed amount to a settings grid cell and store the new value as the script result.
 *
 * The next word holds the column in its low byte and the row in the byte above; the word after it holds the amount as
 * a float.
 * @param count Number of command operand words.
 * @return One, or zero when the settings are missing.
 */
s32 FieldScript::add_relationship_value(u32 count)
{
    LibSystemSettings* settings = (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_SYSTEM_SETTINGS);

    if (!settings)
    {
        delay = 1.0f;
        return 0;
    }

    u8 column = *current;
    u32 word = *current++;
    u8 row = word >> 8;
    s32 amount = (s8)*(float*)current;

    lib_set_relationship(settings, row, column, lib_get_relationship(settings, row, column) + amount);
    result = lib_get_relationship(settings, row, column);
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::change_sound(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::stop_sound(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::create_sound_object(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::create_positioned_sound_object(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_music_track(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::select_music_track(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::start_default_track(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::switch_music(u32 count)
{
    return 1;
}

/**
 * @brief Sign a contract with the inventor in the next script word.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScript::sign_inventor(u32 count)
{
    script_set_inventor_contract(*current, LIB_INVENTOR_SIGNED);
    return 1;
}

/**
 * @brief Store the settings' sealed flag, plus two when widescreen is on, masked by the next word if any, as the script
 * result.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScript::store_sealed_flag(u32 count)
{
    LibSystemSettings* settings = (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_SYSTEM_SETTINGS);

    result = script_settings_sealed_flag(settings);
    result |= settings->widescreen ? 2 : 0;

    if (count)
    {
        result &= *current;
    }

    return 1;
}

/**
 * @brief Add each script key that isn't set yet to the recent key list.
 * @param count Number of command operand words, one key each.
 * @return Always 1.
 */
s32 FieldScript::add_recent_keys(u32 count)
{
    for (u32 i = 0; i < count; i++, current++)
    {
        if (!test_script_flag(this, *current))
        {
            FieldRuntimeValues* section = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_RUNTIME_VALUES);
            script_add_recent_key(section, *current);
        }
    }

    return 1;
}
