#include "include_asm.h"
#include "overlays/1067-00/text_002180F0.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/1067-00/text_0020E4B0.h"
#include "main/input.h"
#include "main/resident_data.h"
#include "main/utility.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/code_widgets.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/sound_effects.h"
#include "overlays/lib/system_settings.h"

extern "C" ResidentObject1B64F8* D_001B64F8;

/**
 * @brief Find an item type's category record by its one-based item type.
 * @param state Resident item inventory.
 * @param item_type One-based item type.
 * @return Record, or null when the item type is out of range.
 */
static inline ItemCreationCategoryRecord* script_item_type_record(ResidentObject1B64F8* state, u16 item_type)
{
    u8 valid = item_type > 0 && item_type < 751;

    if (valid)
    {
        return &state->item_types[item_type - 1];
    }

    return 0;
}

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
 * @brief Store the catalog price of the item type in the next script word as the script result.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_002180F0(FieldScriptObject151D40* object, u32 count)
{
    ItemCreationCategoryRecord* record = script_item_type_record(D_001B64F8, *object->unk548);

    if (record)
    {
        object->unk424 = func_00414130(record);
    }
    else
    {
        object->unk424 = 0;
    }

    return 1;
}

s32 func_00218190(FieldScriptObject151D40* object, u32 count)
{
    object->unk424 = 0;
    return 1;
}

/**
 * @brief Store the number of party characters with the first limit type as the script result.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_002181A0(FieldScriptObject151D40* object, u32 count)
{
    s32 total = 0;
    LibCharacterRecord* record = (LibCharacterRecord*)resident_find_entry(resident_get_entry_table(resident_get_system()), 2);

    for (s32 i = 0; i < 8; i++, record++)
    {
        if (record->stat_limit_type == 0 && record->character_id != 0)
        {
            total++;
        }
    }

    object->unk424 = total;
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002180F0", func_00218230);

/**
 * @brief Store the result of the two-word resident-flag check as the script result.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_00218D30(FieldScriptObject151D40* object, u32 count)
{
    object->unk424 = func_00217320(object, object->unk548[0], object->unk548[1]);
    return 1;
}

s32 func_00218D70(FieldScriptObject151D40* object, u32 count)
{
    object->unk424 = 1;
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002180F0", func_00218D80);

/**
 * @brief Limit MP by type to 99999 or 99999999.
 * @param record Character record.
 * @param mp MP to limit.
 * @return Limited MP.
 */
extern "C" s32 lib_character_limit_mp(const LibCharacterRecord* record, s32 mp)
{
    return limit_by_type(record, mp, 99999, 99999999);
}

/**
 * @brief Keep only the given flag bits after validating the flags/experience checksum.
 * @param record Character record.
 * @param bits Bits to keep.
 * @return Updated flags, or five for an invalid checksum.
 */
extern "C" u32 lib_character_mask_flags(LibCharacterRecord* record, u32 bits)
{
    if (record->flags_experience_checksum != (((record->encoded_flags + record->checksum_salt) ^ record->encoded_experience) ^ record->checksum_salt))
    {
        return 5;
    }

    u32 value = record->encoded_flags;
    record->encoded_flags = ((value ^ 0x7DE3F7E3) & bits) ^ 0x7DE3F7E3;
    record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ record->encoded_experience) ^ record->checksum_salt;
    return record->encoded_flags ^ 0x7DE3F7E3;
}

/**
 * @brief Limit HP by type to 99999 or 99999999.
 * @param record Character record.
 * @param hp HP to limit.
 * @return Limited HP.
 */
extern "C" s32 lib_character_limit_hp(const LibCharacterRecord* record, s32 hp)
{
    return limit_by_type(record, hp, 99999, 99999999);
}

/**
 * @brief Set flag bits after validating the flags/experience checksum.
 * @param record Character record.
 * @param bits Bits to set.
 * @return Updated flags, or five for an invalid checksum.
 */
extern "C" u32 lib_character_add_flags(LibCharacterRecord* record, u32 bits)
{
    if (record->flags_experience_checksum != (((record->encoded_flags + record->checksum_salt) ^ record->encoded_experience) ^ record->checksum_salt))
    {
        return 5;
    }

    u32 value = record->encoded_flags;
    record->encoded_flags = ((value ^ 0x7DE3F7E3) | bits) ^ 0x7DE3F7E3;
    record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ record->encoded_experience) ^ record->checksum_salt;
    return record->encoded_flags ^ 0x7DE3F7E3;
}

/**
 * @brief Run func_00218D80 with the next script word and, when a second word follows, its value as a float.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021B740(FieldScriptObject151D40* object, u32 count)
{
    float value = 0.0f;
    u32 word = *object->unk548++;

    if (count > 1)
    {
        value = (s32)*object->unk548;
    }

    func_00218D80(object, word, value);
    return 1;
}

/**
 * @brief Undo func_0021B910: run func_0021B9F0 for each stored character, re-equip the party characters without one,
 * restore the settings byte unk21 and run func_0021BD60.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021B790(FieldScriptObject151D40* object, u32 count)
{
    if (!object->unk4C8_1)
    {
        return 1;
    }

    for (s32 i = 0; i < 8; i++)
    {
        if (object->unk428[32 + i] && func_0021B9F0(object, i, object->unk428[32 + i]))
        {
            reinterpret_cast<FieldClass151D40*>(object)->refresh_field_character_state();
        }
    }

    ResidentEntryTable* table = resident_get_entry_table(resident_get_system());
    LibCharacterRecord* records = (LibCharacterRecord*)resident_find_entry(table, 2);
    LibCharacterEquipment* equipment = (LibCharacterEquipment*)resident_find_entry(table, 3);

    for (s32 i = 0; i < 8; i++)
    {
        if (records[i].stat_limit_type == 0 && records[i].character_id != 0 && object->unk428[32 + i] == 0)
        {
            func_004076D0(&records[i], &equipment[i], 0);
        }
    }

    LibSystemSettings* settings = (LibSystemSettings*)resident_find_entry(table, LIB_ENTRY_SYSTEM_SETTINGS);
    settings->unk21 = reinterpret_cast<FieldClass151D40*>(object)->unk59c;
    func_0021BD60(object);
    object->unk4C8_1 = 0;
    return 1;
}

/**
 * @brief Once per script, store the party's character IDs in variables 32 to 39 and the settings byte unk21.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021B910(FieldScriptObject151D40* object, u32 count)
{
    if (object->unk4C8_1)
    {
        return 1;
    }

    ResidentEntryTable* table = resident_get_entry_table(resident_get_system());
    LibCharacterRecord* records = (LibCharacterRecord*)resident_find_entry(table, 2);

    for (s32 i = 0; i < 8; i++)
    {
        object->unk428[32 + i] = records[i].character_id;
    }

    reinterpret_cast<FieldClass151D40*>(object)->unk59c = ((LibSystemSettings*)resident_find_entry(table, LIB_ENTRY_SYSTEM_SETTINGS))->unk21;
    object->unk4C8_1 = 1;
    return 1;
}

/** Resident entry 4: the inventor characters' saved records and equipment. */
struct FieldInventorStore
{
    u8 unk00[0xC7E8];
    LibCharacterRecord records[10];
    LibCharacterEquipment equipment[10];
};

// TODO: Only level 4 keeps the slot's record offset across both searches like the game does.
#pragma push
#pragma optimization_level 4
/**
 * @brief Swap the party slot's record and equipment with the character's, searching the party first and then the
 * stored inventors.
 * @param object Script command receiver.
 * @param slot Party slot to fill.
 * @param character_id Character to move into the slot, 1 to 10.
 * @return 1 when the records were swapped, 0 when the ID is out of range, already in the slot or not found.
 */
s32 func_0021B9F0(FieldScriptObject151D40* object, s32 slot, s32 character_id)
{
    if (character_id <= 0 || character_id > 10)
    {
        return 0;
    }

    ResidentEntryTable* table = resident_get_entry_table(resident_get_system());
    LibCharacterRecord* records = (LibCharacterRecord*)resident_find_entry(table, 2);
    LibCharacterEquipment* equipment = (LibCharacterEquipment*)resident_find_entry(table, 3);

    if (records[slot].stat_limit_type == 0 && records[slot].character_id == character_id)
    {
        return 0;
    }

    for (s32 i = 0; i < 8; i++)
    {
        if (records[i].stat_limit_type == 0 && records[i].character_id == character_id)
        {
            resident_heap_do_nothing();
            memcpy_guess((void*)(EE_SCRATCHPAD + 0xC4), &records[slot], sizeof(LibCharacterRecord));
            memcpy_guess((void*)(EE_SCRATCHPAD + 0x188), &equipment[slot], sizeof(LibCharacterEquipment));
            memcpy_guess(&records[slot], &records[i], sizeof(LibCharacterRecord));
            memcpy_guess(&equipment[slot], &equipment[i], sizeof(LibCharacterEquipment));
            memcpy_guess(&records[i], (void*)(EE_SCRATCHPAD + 0xC4), sizeof(LibCharacterRecord));
            memcpy_guess(&equipment[i], (void*)(EE_SCRATCHPAD + 0x188), sizeof(LibCharacterEquipment));
            return 1;
        }
    }

    FieldInventorStore* inventors = (FieldInventorStore*)resident_find_entry(table, 4);
    LibCharacterRecord* saved_records = inventors->records;

    for (s32 i = 0; i < 10; i++)
    {
        if (saved_records[i].stat_limit_type == 0 && saved_records[i].character_id == character_id)
        {
            resident_heap_do_nothing();
            memcpy_guess((void*)(EE_SCRATCHPAD + 0xC4), &records[slot], sizeof(LibCharacterRecord));
            memcpy_guess((void*)(EE_SCRATCHPAD + 0x188), &equipment[slot], sizeof(LibCharacterEquipment));
            memcpy_guess(&records[slot], &saved_records[i], sizeof(LibCharacterRecord));
            // TODO: inventors->equipment[i] adds the base before the index; only the byte offset adds it after.
            memcpy_guess(&equipment[slot], &((LibCharacterEquipment*)((u8*)inventors + 0xCF90))[i],
                         sizeof(LibCharacterEquipment));
            memcpy_guess(&saved_records[i], (void*)(EE_SCRATCHPAD + 0xC4), sizeof(LibCharacterRecord));
            memcpy_guess(&((LibCharacterEquipment*)((u8*)inventors + 0xCF90))[i], (void*)(EE_SCRATCHPAD + 0x188),
                         sizeof(LibCharacterEquipment));
            return 1;
        }
    }

    return 0;
}
#pragma pop

/**
 * @brief Run func_0021B9F0 with the next two script words and refresh the character state when it succeeds.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021BD00(FieldScriptObject151D40* object, u32 count)
{
    s32 first = *object->unk548++;

    if (func_0021B9F0(object, first, *object->unk548))
    {
        reinterpret_cast<FieldClass151D40*>(object)->refresh_field_character_state();
    }

    return 1;
}

/**
 * @brief Read a character's flags after validating the flags/experience checksum.
 * @param record Character record.
 * @return Decoded flags, or five for an invalid checksum.
 */
static inline s32 character_flags(LibCharacterRecord* record)
{
    if (record->flags_experience_checksum != (record->checksum_salt ^ (record->encoded_experience ^ (record->encoded_flags + record->checksum_salt))))
    {
        return 5;
    }

    return record->encoded_flags ^ 0x7DE3F7E3;
}

// TODO: Only matches at optimization level 4; I don't know what the rest of the file does differently.
#pragma push
#pragma optimization_level 4
/**
 * @brief Clear the status flags of every regular party character that has one, and give it at least 1 HP and 1 MP.
 * @param object Script command receiver.
 */
void func_0021BD60(FieldScriptObject151D40* object)
{
    LibCharacterRecord* records = (LibCharacterRecord*)resident_find_entry(resident_get_entry_table(resident_get_system()), 2);

    for (s32 i = 0; i < 8; i++)
    {
        LibCharacterRecord* record = &records[i];

        if (record->stat_limit_type != 0 || record->character_id == 0)
        {
            continue;
        }

        if (!(character_flags(record) & 7))
        {
            continue;
        }

        remove_character_flags(&records[i], 7);

        if (character_hp(record) <= 0)
        {
            lower_hp(record, 1);
        }

        if (character_mp(record) <= 0)
        {
            lower_mp(record, 1);
        }
    }
}
#pragma pop

/**
 * @brief Take the character out of the party: reset its stored inventor copies, store it in the first free inventor
 * slot, then, if no active character is left in the first three slots, move character 1 (or the first other active
 * one) into slot 0 and refresh the character state.
 * @param object Script command receiver.
 * @param slot Character ID to remove.
 */
void func_0021C140(FieldScriptObject151D40* object, s32 slot)
{
    if (!slot)
    {
        return;
    }

    ResidentEntryTable* table = resident_get_entry_table(resident_get_system());
    LibCharacterRecord* records = (LibCharacterRecord*)resident_find_entry(table, 2);
    LibCharacterEquipment* equipment = (LibCharacterEquipment*)resident_find_entry(table, 3);

    for (s32 i = 0; i < 8; i++)
    {
        if (records[i].stat_limit_type == 0 && records[i].character_id == slot)
        {
            func_0021BD60(object);
            FieldInventorStore* inventors = (FieldInventorStore*)resident_find_entry(table, 4);
            s32 free_index = -1;
            LibCharacterRecord* saved_records = inventors->records;
            LibCharacterEquipment* saved_equipment = (LibCharacterEquipment*)((u8*)inventors + 0xCF90);

            for (s32 j = 0; j < 10; j++)
            {
                if (saved_records[j].character_id == slot && saved_records[j].stat_limit_type == 0)
                {
                    func_004076D0(&saved_records[j], &saved_equipment[j], 0);
                }

                if (free_index == -1 && saved_records[j].character_id == 0)
                {
                    free_index = j;
                }
            }

            if (free_index == -1)
            {
                return;
            }

            memcpy_guess(&saved_records[free_index], &records[i], sizeof(LibCharacterRecord));
            memcpy_guess(&saved_equipment[free_index], &equipment[i], sizeof(LibCharacterEquipment));
            func_004076D0(&records[i], &equipment[i], 0);
            break;
        }
    }

    for (s32 i = 0; i < 3; i++)
    {
        if (records[i].stat_limit_type == 0 && records[i].character_id != 0)
        {
            return;
        }
    }

    s32 replacement = 0;
    bool found = false;

    for (s32 i = 0; i < 8; i++)
    {
        if (records[i].stat_limit_type == 0 && records[i].character_id != 0)
        {
            if (records[i].character_id == 1)
            {
                memcpy_guess(records, &records[i], sizeof(LibCharacterRecord));
                memcpy_guess(equipment, &equipment[i], sizeof(LibCharacterEquipment));
                func_004076D0(&records[i], &equipment[i], 0);
                found = true;
                break;
            }

            if (!replacement)
            {
                replacement = i;
            }
        }
    }

    if (!found)
    {
        memcpy_guess(records, &records[replacement], sizeof(LibCharacterRecord));
        memcpy_guess(equipment, &equipment[replacement], sizeof(LibCharacterEquipment));
        func_004076D0(&records[replacement], &equipment[replacement], 0);
    }

    reinterpret_cast<FieldClass151D40*>(object)->refresh_field_character_state();
}

/**
 * @brief Run func_0021C140 for the inventor slot in the next script word and clear its inventor state.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021C4C0(FieldScriptObject151D40* object, u32 count)
{
    s32 slot = *object->unk548;

    if (slot <= 0 || slot > 10)
    {
        return 1;
    }

    func_0021C140(object, slot);
    script_set_inventor_state(slot + 28, 0);
    return 1;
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

/**
 * @brief Store the input system's elapsed seconds as the script result.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021CEC0(FieldScriptObject151D40* object, u32 count)
{
    object->unk424 = resident_input_get_seconds(g_input_system);
    return 1;
}

/**
 * @brief Store a random value between the next two script words as the script result.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021CEF0(FieldScriptObject151D40* object, u32 count)
{
    s32 low = *object->unk548++;
    object->unk424 = resident_random_range(low, *object->unk548);
    return 1;
}

/**
 * @brief Combine a script variable's truth value into the script result.
 *
 * The low halfword of the next script word selects variable 0x2000 plus it; bit 0x40000 negates the value and bits
 * 0x30000 select store, and or or.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021CF40(FieldScriptObject151D40* object, u32 count)
{
    u32 word = *object->unk548;
    u32 value = func_00217920(object, (u16)word + 0x2000);

    if (word & 0x40000)
    {
        value = (u8)!value;
    }

    switch (word & 0x30000)
    {
        case 0:
            object->unk424 = value;
            break;

        case 0x10000:
            object->unk424 &= value;
            break;

        case 0x20000:
            object->unk424 |= value;
            break;
    }

    return 1;
}

/**
 * @brief Set script variable 0x2000 plus the next word to the following word.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021D000(FieldScriptObject151D40* object, u32 count)
{
    s32 key = *object->unk548++;
    func_00217780(object, key + 0x2000, *object->unk548);
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002180F0", func_0021D040);
