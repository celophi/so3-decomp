#include "include_asm.h"
#include "overlays/1067-00/script_inventor_commands.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/script_party_commands.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "main/resident_data.h"
#include "main/utility.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/sound_effects.h"
#include "overlays/lib/system_settings.h"

extern "C" ResidentObject1B64F8* D_001B64F8;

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

    return (settings->sealed_record.unk00 ^ LIB_RECORD_XOR_BYTE) != 0;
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
 * @brief Store a new Fol amount, limited to 0 through 99999999, when the settings checksum is valid, and reseal the checksum.
 * @param settings System settings.
 * @param value Fol to store.
 */
static inline void script_set_settings_fol(LibSystemSettings* settings, s32 value)
{
    u16 checksum = settings->checksum;

    if (checksum == lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        value += 40597;
        value = clamp(value, 40597, 100040596);
        value -= 40597;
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
static inline void script_add_recent_key(FieldNameSection* section, s16 key)
{
    for (s32 i = 0; i < 20; i++)
    {
        if (section->recent_keys[i] == key)
        {
            return;
        }
    }

    for (s32 i = 19; i > 0; i--)
    {
        section->recent_keys[i] = section->recent_keys[i - 1];
    }

    section->recent_keys[0] = key;
}

/**
 * @brief Set an inventor's state byte and re-rank the inventors.
 * @param inventor_id One-based inventor ID.
 * @param value New state byte.
 */
static inline void script_set_inventor_state(u8 inventor_id, u8 value)
{
    LibGameState* state = reinterpret_cast<LibGameState*>(D_001B64F8);
    u8 valid = inventor_id > 0 && inventor_id < 39;

    if (valid)
    {
        LibGameStateRecord0C* record = &state->unk10d88[inventor_id - 1];
        record->unk08 = value;
        func_0040C690(state);
    }
}

/**
 * @brief Add the character to the first free party slot, restoring its stored inventor record when there is one or
 * setting it up fresh otherwise, then refresh the character state if the first three slots changed.
 * @param object Script command receiver.
 * @param slot Character ID to add.
 */
void func_0021C570(FieldScriptObject151D40* object, s32 slot)
{
    LibCharacterRecord* records;
    s32 free_index;
    FieldInventorStore* inventors;
    s32 i;
    s32* previous;
    ResidentEntryTable* table;
    LibCharacterEquipment* equipment;
    s32 party[3];
    LibCharacterRecord* saved_records;
    bool changed;

    table = resident_get_entry_table(resident_get_system());
    records = (LibCharacterRecord*)resident_find_entry(table, 2);
    free_index = -1;

    for (s32 index = 0; index < 8; index++)
    {
        if (records[index].stat_limit_type == 0 && records[index].character_id == slot)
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

    equipment = (LibCharacterEquipment*)resident_find_entry(table, 3);
    previous = party;
    party[0] = records[0].character_id;
    party[1] = records[1].character_id;
    party[2] = records[2].character_id;
    inventors = (FieldInventorStore*)resident_find_entry(table, 4);
    saved_records = inventors->records;

    for (i = 0; i < 10; i++)
    {
        if (saved_records[i].character_id == slot && saved_records[i].stat_limit_type == 0)
        {
            LibCharacterRecord* record = &saved_records[i];
            memcpy_guess(&records[free_index], record, sizeof(LibCharacterRecord));
            LibCharacterEquipment* saved_equipment = &((LibCharacterEquipment*)((u8*)inventors + 0xCF90))[i];
            memcpy_guess(&equipment[free_index], saved_equipment, sizeof(LibCharacterEquipment));
            func_004076D0(record, saved_equipment, 0);
            break;
        }
    }

    if (records[free_index].character_id != slot)
    {
        func_004076D0(&records[free_index], &equipment[free_index], slot);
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
        reinterpret_cast<FieldClass151D40*>(object)->refresh_field_character_state();
    }
}

/**
 * @brief Run func_0021C570 for the inventor slot in the next script word and set its inventor state to three.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021C800(FieldScriptObject151D40* object, u32 count)
{
    s32 slot = *object->unk548;

    if (slot <= 0 || slot > 10)
    {
        return 1;
    }

    func_0021C570(object, slot);
    script_set_inventor_state(slot + 28, 3);
    return 1;
}

/**
 * @brief Add the next script word (or variable 0 when bit 0 of a second word is set) to the stored Fol and store the
 * sum as the script result.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021C8B0(FieldScriptObject151D40* object, u32 count)
{
    s32 amount = *object->unk548++;

    if (count > 1 && (*object->unk548 & 1))
    {
        amount = object->unk428[0];
    }

    LibSystemSettings* settings = (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), LIB_ENTRY_SYSTEM_SETTINGS);

    amount += script_settings_fol(settings);
    script_set_settings_fol(settings, amount);
    object->unk424 = amount;
    return 1;
}

/**
 * @brief Store whether the character in the next script word is in the party as the script result.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021CA20(FieldScriptObject151D40* object, u32 count)
{
    s32 character_id = *object->unk548;
    LibCharacterRecord* record = (LibCharacterRecord*)resident_find_entry(resident_get_entry_table(resident_get_system()), 2);

    object->unk424 = 0;

    for (s32 i = 0; i < 8; i++, record++)
    {
        if (record->stat_limit_type == 0 && character_id == record->character_id)
        {
            object->unk424 = 1;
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
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return One, or zero when the settings are missing.
 */
s32 func_0021CAB0(FieldScriptObject151D40* object, u32 count)
{
    LibSystemSettings* settings = (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), LIB_ENTRY_SYSTEM_SETTINGS);

    if (!settings)
    {
        object->unk14 = 1.0f;
        return 0;
    }

    u8 column = *object->unk548;
    u32 word = *object->unk548++;
    u8 row = word >> 8;
    s32 amount = (s8)*(float*)object->unk548;

    func_004577A0(settings, row, column, func_00457980(settings, row, column) + amount);
    object->unk424 = func_00457980(settings, row, column);
    return 1;
}

s32 func_0021CBA0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_0021CBB0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_0021CBC0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_0021CBD0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_0021CBE0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_0021CBF0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_0021CC00(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_0021CC10(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

/**
 * @brief Set the state of the inventor in the next script word to two.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021CC20(FieldScriptObject151D40* object, u32 count)
{
    script_set_inventor_state(*object->unk548, 2);
    return 1;
}

/**
 * @brief Store the settings' sealed flag, plus two when widescreen is on, masked by the next word if any, as the script
 * result.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021CC90(FieldScriptObject151D40* object, u32 count)
{
    LibSystemSettings* settings = (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), LIB_ENTRY_SYSTEM_SETTINGS);

    object->unk424 = script_settings_sealed_flag(settings);
    object->unk424 |= settings->widescreen ? 2 : 0;

    if (count)
    {
        object->unk424 &= *object->unk548;
    }

    return 1;
}

/**
 * @brief Add each script key that isn't set yet to the recent key list.
 * @param object Script command receiver.
 * @param count Number of command operand words, one key each.
 * @return Always 1.
 */
s32 func_0021CD70(FieldScriptObject151D40* object, u32 count)
{
    for (u32 i = 0; i < count; i++, object->unk548++)
    {
        if (!func_00217600((ResidentContextObject38*)object, *object->unk548))
        {
            FieldNameSection* section = (FieldNameSection*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
            script_add_recent_key(section, *object->unk548);
        }
    }

    return 1;
}
