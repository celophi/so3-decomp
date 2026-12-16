#include "include_asm.h"
#include "overlays/1067-00/script_party_commands.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/status_damage.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "main/resident_data.h"
#include "main/utility.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/code_widgets.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/item_allocation.h"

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

/**
 * @brief Work out a character's statistics again from the level, skills and equipment.
 * @param record Character record to update.
 * @param equipment Character equipment record.
 * @param candidate Item to try on in place of an equipped one, or null.
 * @param slot Slot the candidate goes in, or -1.
 * @return One, or zero when either record is null.
 */
extern "C" s32 lib_character_recalculate_stats(LibCharacterRecord* record, LibCharacterEquipment* equipment, ItemCreationAllocationRecord* candidate, s32 slot);

/**
 * @brief Find an item allocation by its one-based ID.
 * @param state Resident item inventory.
 * @param identifier Allocation ID.
 * @return Allocation, or null when the ID is out of range.
 */
static inline ItemCreationAllocationRecord* script_allocation(ResidentObject1B64F8* state, s16 identifier)
{
    u8 valid = identifier > 0 && identifier < 3001;

    if (valid)
    {
        return &reinterpret_cast<ItemCreationAllocationRecord*>(state)[identifier - 1];
    }

    return 0;
}

/**
 * @brief Read an equipped item after validating the equipment checksum.
 * @param equipment Character equipment record.
 * @param slot Slot index, from zero through the slot limit.
 * @return Item ID, or zero for an invalid checksum or slot.
 */
static inline s16 script_equipment_item_id(const LibCharacterEquipment* equipment, s32 slot)
{
    if (equipment->equipment_checksum != (equipment->checksum_salt ^ ((equipment->encoded_equipment_ids[1] + equipment->encoded_equipment_ids[2]) ^
                                                                      (equipment->encoded_equipment_ids[3] + equipment->encoded_equipment_ids[0]))))
    {
        return 0;
    }

    if (slot < 0)
    {
        return 0;
    }

    if (slot > (equipment->encoded_slot_limit ^ 0x7E93))
    {
        return 0;
    }

    return equipment->encoded_equipment_ids[slot] ^ 0x7E93;
}

/**
 * @brief Store an equipped item after validating the equipment checksum.
 * @param equipment Character equipment record.
 * @param slot Slot index, from zero through the slot limit.
 * @param item_id Item ID.
 * @return item_id, or zero for an invalid checksum or slot.
 */
static inline s32 script_set_equipment_item_id(LibCharacterEquipment* equipment, s32 slot, s16 item_id)
{
    if (equipment->equipment_checksum != (equipment->checksum_salt ^ ((equipment->encoded_equipment_ids[1] + equipment->encoded_equipment_ids[2]) ^
                                                                      (equipment->encoded_equipment_ids[3] + equipment->encoded_equipment_ids[0]))))
    {
        return 0;
    }

    if (slot < 0)
    {
        return 0;
    }

    if (slot > (equipment->encoded_slot_limit ^ 0x7E93))
    {
        return 0;
    }

    equipment->encoded_equipment_ids[slot] = item_id ^ 0x7E93;
    equipment->equipment_checksum = equipment->checksum_salt ^ ((equipment->encoded_equipment_ids[1] + equipment->encoded_equipment_ids[2]) ^
                                                                (equipment->encoded_equipment_ids[3] + equipment->encoded_equipment_ids[0]));
    return item_id;
}

/**
 * @brief Decode how many item slots a character's equipment record has.
 * @param equipment Equipment record.
 * @return The slot count.
 */
static inline s32 script_slot_limit(const LibCharacterEquipment* equipment)
{
    return equipment->encoded_slot_limit ^ 0x7E93;
}

/**
 * @brief Script command: equip or take off a character's item, or check which item is equipped.
 *
 * The operands are the character number (zero for everyone when checking), the equipment slot (negative for any slot
 * when checking), the item type (negative to take the slot's item off) and optionally flags; flag bit 0 only checks.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
extern "C" s32 func_00218230(FieldScriptObject151D40* object, u32 count)
{
    u32 flags = 0;
    s32 character = *object->unk548++;
    s32 slot = *object->unk548++;
    s32 item = *object->unk548++;

    if (count > 3)
    {
        flags = *object->unk548;
    }

    object->unk424 = 0;
    void* table = resident_get_entry_table(resident_get_system());
    LibCharacterRecord* records = (LibCharacterRecord*)resident_find_entry(table, 2);
    s32 index = 0;

    if (character)
    {
        for (; index < 8; index++)
        {
            if (records[index].stat_limit_type == 0 && character == records[index].character_id)
            {
                break;
            }
        }

        if (index == 8)
        {
            return 1;
        }
    }

    LibCharacterEquipment* equipment = (LibCharacterEquipment*)resident_find_entry(table, 3);

    if (flags & 1)
    {
        object->unk424 = 0;

        if (slot < 0)
        {
            if (character == 0)
            {
                for (index = 0; index < 8; index++)
                {
                    if (records[index].stat_limit_type == 0 && records[index].character_id)
                    {
                        s32 slots = script_slot_limit(&equipment[index]);

                        for (s32 j = 0; j < slots; j++)
                        {
                            ItemCreationAllocationRecord* allocation = script_allocation(D_001B64F8, script_equipment_item_id(&equipment[index], j));

                            if (allocation && item == (u16)(allocation->definition_index() + 1))
                            {
                                object->unk424 = 1;
                                break;
                            }
                        }

                        if (object->unk424)
                        {
                            break;
                        }
                    }
                }
            }
            else
            {
                s32 slots = script_slot_limit(&equipment[index]);

                for (s32 j = 0; j < slots; j++)
                {
                    ItemCreationAllocationRecord* allocation = script_allocation(D_001B64F8, script_equipment_item_id(&equipment[index], j));

                    if (allocation && item == (u16)(allocation->definition_index() + 1))
                    {
                        object->unk424 = 1;
                        break;
                    }
                }
            }
        }
        else
        {
            if (character == 0)
            {
                for (index = 0; index < 8; index++)
                {
                    if (records[index].stat_limit_type == 0 && records[index].character_id)
                    {
                        ItemCreationAllocationRecord* allocation = script_allocation(D_001B64F8, script_equipment_item_id(&equipment[index], slot));

                        if (allocation && item == (u16)(allocation->definition_index() + 1))
                        {
                            object->unk424 = 1;
                            break;
                        }
                    }
                }
            }
            else
            {
                ItemCreationAllocationRecord* allocation = script_allocation(D_001B64F8, script_equipment_item_id(&equipment[index], slot));

                if (item == (u16)(allocation->definition_index() + 1))
                {
                    object->unk424 = 1;
                }
            }
        }
    }
    else if (item >= 0)
    {
        if (script_item_type_record(D_001B64F8, item)->inventory_count > 0)
        {
            ItemCreationAllocationRecord* allocations[100];
            lib_collect_unequipped_allocations(D_001B64F8, allocations, item);
            s16 identifier = lib_allocation_get_identifier(allocations[0]);

            if (identifier > 0)
            {
                s16 previous = script_equipment_item_id(&equipment[index], slot);

                if (previous > 0)
                {
                    lib_allocation_set_equipped_owner(D_001B64F8, previous, 0);
                }

                script_set_equipment_item_id(&equipment[index], slot, identifier);
                lib_allocation_set_equipped_owner(D_001B64F8, identifier, character);
                lib_character_recalculate_stats(&records[index], &equipment[index], 0, -1);
            }
        }
    }
    else
    {
        s16 previous = script_equipment_item_id(&equipment[index], slot);

        if (previous > 0)
        {
            lib_allocation_set_equipped_owner(D_001B64F8, previous, 0);
            script_set_equipment_item_id(&equipment[index], slot, 0);
            lib_character_recalculate_stats(&records[index], &equipment[index], 0, -1);
        }
    }

    return 1;
}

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

/**
 * @brief Check or restore the regular party characters' HP, MP, fury and status.
 *
 * With bit 31 set, the script result says whether anyone needs the recovery the other bits pick. Otherwise it happens.
 * @param object Script command receiver.
 * @param word Recovery bits.
 * @param value Amount or percentage for HP and MP; zero means all of it.
 */
void func_00218D80(FieldScriptObject151D40* object, u32 word, float value)
{
    LibCharacterRecord* records = (LibCharacterRecord*)resident_find_entry(resident_get_entry_table(resident_get_system()), 2);
    bool missing = false;

    for (s32 i = 0; i < 8; i++)
    {
        if (records[i].stat_limit_type == 0 && records[i].character_id != 0)
        {
            if (word & 1)
            {
                if (word & 0x80000000)
                {
                    if (character_hp(&records[i]) < character_max_hp(&records[i]))
                    {
                        missing = true;
                    }
                }
                else
                {
                    lower_hp(&records[i], character_max_hp(&records[i]));
                }
            }

            if (word & 2)
            {
                if (word & 0x80000000)
                {
                    if (character_mp(&records[i]) < character_max_mp(&records[i]))
                    {
                        missing = true;
                    }
                }
                else
                {
                    lower_mp(&records[i], character_max_mp(&records[i]));
                }
            }

            if (word & 4)
            {
                if (word & 0x80000000)
                {
                    if (character_fury(&records[i]) < character_max_fury(&records[i]))
                    {
                        missing = true;
                    }
                }
                else
                {
                    set_character_fury(&records[i], character_max_fury(&records[i]));
                }
            }

            if (word & 0x18)
            {
                if (word & 0x80000000)
                {
                    if (character_flags(&records[i]) & 1)
                    {
                        missing = true;
                    }
                }
                else
                {
                    remove_character_flags(&records[i], 1);

                    if (character_hp(&records[i]) == 0)
                    {
                        lower_hp(&records[i], 1);
                    }

                    if (character_mp(&records[i]) == 0)
                    {
                        lower_mp(&records[i], 1);
                    }
                }
            }

            if (word & 0x10)
            {
                if (word & 0x80000000)
                {
                    if (character_flags(&records[i]))
                    {
                        missing = true;
                    }
                }
                else
                {
                    store_character_flags(&records[i], 0);

                    if (character_hp(&records[i]) == 0)
                    {
                        lower_hp(&records[i], 1);
                    }

                    if (character_mp(&records[i]) == 0)
                    {
                        lower_mp(&records[i], 1);
                    }
                }
            }

            if (word & 0x20)
            {
                if (word & 0x80000000)
                {
                    if (character_flags(&records[i]) & 2)
                    {
                        missing = true;
                    }
                }
                else
                {
                    remove_character_flags(&records[i], 2);

                    if (character_hp(&records[i]) == 0)
                    {
                        lower_hp(&records[i], 1);
                    }
                }
            }

            if (word & 0x40)
            {
                if (word & 0x80000000)
                {
                    if (character_flags(&records[i]) & 4)
                    {
                        missing = true;
                    }
                }
                else
                {
                    remove_character_flags(&records[i], 4);

                    if (character_hp(&records[i]) == 0)
                    {
                        lower_hp(&records[i], 1);
                    }

                    if (character_mp(&records[i]) == 0)
                    {
                        lower_mp(&records[i], 1);
                    }
                }
            }

            if (word & 0x80)
            {
                if (word & 0x80000000)
                {
                    if (character_flags(&records[i]) & 8)
                    {
                        missing = true;
                    }
                }
                else
                {
                    remove_character_flags(&records[i], 8);
                }
            }

            if (word & 0x80000000)
            {
                continue;
            }

            if ((word & 0x100) && !(character_flags(&records[i]) & 0x61))
            {
                if (value == 0.0f)
                {
                    value = 100.0f;
                }

                s32 amount = (s32)(value * character_max_hp(&records[i]) / 100.0f);

                if (value > 0.0f && amount == 0)
                {
                    amount = 1;
                }

                if (value < 0.0f && amount == 0)
                {
                    amount = -1;
                }

                s32 total = amount + character_hp(&records[i]);

                if (total <= 0)
                {
                    total = 1;
                }

                lower_hp(&records[i], total);
            }

            if (word & 0x200)
            {
                if (value == 0.0f)
                {
                    value = 100.0f;
                }

                s32 amount = (s32)(value * character_max_mp(&records[i]) / 100.0f);

                if (value > 0.0f && amount == 0)
                {
                    amount = 1;
                }

                if (value < 0.0f && amount == 0)
                {
                    amount = -1;
                }

                s32 total = amount + character_mp(&records[i]);

                if (total <= 0)
                {
                    total = 1;
                }

                lower_mp(&records[i], total);
            }

            if (word & 1)
            {
                s32 amount;

                if (value == 0.0f)
                {
                    amount = character_max_hp(&records[i]);
                }
                else
                {
                    amount = (s32)value;
                }

                if (amount <= 0)
                {
                    amount = 1;
                }

                lower_hp(&records[i], amount + character_hp(&records[i]));
            }

            if (word & 2)
            {
                s32 amount;

                if (value == 0.0f)
                {
                    amount = character_max_mp(&records[i]);
                }
                else
                {
                    amount = (s32)value;
                }

                if (amount <= 0)
                {
                    amount = 1;
                }

                lower_mp(&records[i], amount + character_mp(&records[i]));
            }
        }
    }

    object->unk424 = missing;
}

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
