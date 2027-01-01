#include "include_asm.h"
#include "main/resident_data.h"
#include "main/system.h"
#include "main/utility.h"
#include "main/entry_table.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/system_settings.h"
#include "overlays/1067-00/item_use.h"
#include "overlays/1067-00/HeroCharacter.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/sound_effects.h"
#include "overlays/lib/item_allocation.h"

enum
{
    ITEM_REUSE_ENCOUNTERS = 10
};

/**
 * @brief Decode a character's flags after validating the flags/experience checksum.
 * @param record Character record.
 * @return Flags, or five for an invalid checksum.
 */
static inline u32 character_flags(const LibCharacterRecord* record)
{
    if (record->flags_experience_checksum != (record->checksum_salt ^ (record->encoded_experience ^ (record->encoded_flags + record->checksum_salt))))
    {
        return 5;
    }

    return record->encoded_flags ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Decode HP after validating its checksum.
 * @param record Character record.
 * @return HP, or zero (setting the down flag) for an invalid checksum.
 */
static inline s32 checked_hp(LibCharacterRecord* record)
{
    if (record->hp_checksum != (record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp))))
    {
        lib_character_add_flags(record, CHARACTER_STATUS_DOWN);
        return 0;
    }

    return record->encoded_hp ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Decode maximum HP after validating its checksum.
 * @param record Character record.
 * @return Maximum HP, or zero (setting the down flag) for an invalid checksum.
 */
static inline s32 checked_max_hp(LibCharacterRecord* record)
{
    if (record->hp_checksum != (record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp))))
    {
        lib_character_add_flags(record, CHARACTER_STATUS_DOWN);
        return 0;
    }

    return record->encoded_max_hp ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Decode MP after validating its checksum.
 * @param record Character record.
 * @return MP, or zero (setting the down flag) for an invalid checksum.
 */
static inline s32 checked_mp(LibCharacterRecord* record)
{
    if (record->mp_checksum != (record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp))))
    {
        lib_character_add_flags(record, CHARACTER_STATUS_DOWN);
        return 0;
    }

    return record->encoded_mp ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Decode maximum MP after validating its checksum.
 * @param record Character record.
 * @return Maximum MP, or zero (setting the down flag) for an invalid checksum.
 */
static inline s32 checked_max_mp(LibCharacterRecord* record)
{
    if (record->mp_checksum != (record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp))))
    {
        lib_character_add_flags(record, CHARACTER_STATUS_DOWN);
        return 0;
    }

    return record->encoded_max_mp ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Read the protected encounter count from the system settings.
 * @param settings System settings.
 * @return Decoded encounter count, or zero when the checksum is invalid.
 */
static inline s32 checked_counter(LibSystemSettings* settings)
{
    if (settings->checksum != (u16)lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        return 0;
    }

    return settings->encoded_encounters ^ LIB_RECORD_XOR_WORD;
}

/**
 * @brief Decode a tactical skill state after validating the state checksum.
 * @param equipment Character equipment record.
 * @param index State index.
 * @return State, or zero for an invalid checksum.
 */
static inline s32 equipment_tactical_state(LibCharacterEquipment* equipment, s32 index)
{
    if (equipment->tactical_skill_states_checksum != checksum_bytes(equipment, equipment->encoded_tactical_skill_states, 7))
    {
        return 0;
    }

    return (s8)equipment->encoded_tactical_skill_states[index] ^ 0x77;
}

/**
 * @brief Read which characters an item is for.
 * @param allocation Item.
 * @return One bit per character.
 */
static inline u16 item_character_mask(ItemCreationAllocationRecord* allocation)
{
    return g_item_catalog[catalog_index(allocation)].equipment_mask;
}

/**
 * @brief Check whether an item is for a character.
 * @param id Character id, from one.
 * @param allocation Item.
 * @return Whether it is.
 */
static inline bool item_fits_character(s32 id, ItemCreationAllocationRecord* allocation)
{
    u16 mask = item_character_mask(allocation);
    return (mask & (1 << (id - 1))) != 0;
}

/**
 * @brief Check whether a usable item would do anything.
 * @param allocation Item to use.
 * @param index Party position to use it on, or negative for none.
 * @return Whether any of its effects applies.
 */
bool can_use_item(ItemCreationAllocationRecord* allocation, s32 index)
{
    ResidentEntryTable* table = resident_get_entry_table(resident_get_system());
    LibCharacterRecord* records = (LibCharacterRecord*)resident_find_entry(table, RESIDENT_ENTRY_CHARACTER_RECORDS);
    LibCharacterEquipment* equipment = (LibCharacterEquipment*)resident_find_entry(table, RESIDENT_ENTRY_CHARACTER_EQUIPMENT);

    if (index >= 0 && (records[index].stat_limit_type != 0 || records[index].character_id == 0))
    {
        return 0;
    }

    bool usable = false;

    for (s32 slot = 0; slot < 8; slot++)
    {
        u16 effect = lib_allocation_factor(allocation, slot);

        if (effect != 0)
        {
            switch (effect)
            {
            case 0x1:
            case 0x21:
            case 0x2:
            case 0x22:
            case 0x3:
            case 0x23:
            case 0x4:
            case 0x24:
            case 0x5:
            case 0x25:
            case 0x1B0:
            case 0x1B1:
            case 0x1B2:
            case 0x1B3:
            case 0x129:
            case 0x12A:
            case 0x12B:
            case 0x20F:
            case 0x210:
            case 0x211:
            case 0x212:
            case 0x213:
            case 0x214:
            case 0x215:
            case 0x216:
            case 0x217:
            case 0x218:
            case 0x219:
            case 0x296:
            case 0x297:
            case 0x12F:
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)) &&
                    checked_hp(&records[index]) != checked_max_hp(&records[index]))
                {
                    usable = true;
                }

                break;
            case 0x2B1:
            case 0x2B2:
            case 0x2B3:
                for (s32 i = 0; i < 8; i++)
                {
                    if (records[i].stat_limit_type == 0 && records[i].character_id != 0 &&
                        !(character_flags(&records[i]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)) &&
                        checked_hp(&records[i]) != checked_max_hp(&records[i]))
                    {
                        usable = true;
                    }
                }

                break;
            case 0x6:
            case 0x26:
            case 0x7:
            case 0x27:
            case 0x8:
            case 0x28:
            case 0x9:
            case 0x29:
            case 0xA:
            case 0x2A:
            case 0x21A:
            case 0x21B:
            case 0x21C:
            case 0x21D:
            case 0x21E:
            case 0x21F:
            case 0x220:
            case 0x221:
            case 0x222:
            case 0x223:
            case 0x224:
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)) &&
                    checked_mp(&records[index]) != checked_max_mp(&records[index]))
                {
                    usable = true;
                }

                break;
            case 0xB:
            case 0x2B:
            case 0xC:
            case 0x2C:
            case 0xD:
            case 0x2D:
            case 0xE:
            case 0x2E:
            case 0xF:
            case 0x2F:
            case 0x12C:
            case 0x12D:
            case 0x12E:
            case 0x225:
            case 0x226:
            case 0x227:
            case 0x228:
            case 0x229:
            case 0x22A:
            case 0x22B:
            case 0x22C:
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)) &&
                    checked_hp(&records[index]) != checked_max_hp(&records[index]))
                {
                    usable = true;
                }

                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)) &&
                    checked_mp(&records[index]) != checked_max_mp(&records[index]))
                {
                    usable = true;
                }

                break;
            case 0x10:
            case 0x30:
                if (!(character_flags(&records[index]) & CHARACTER_STATUS_DOWN) && (character_flags(&records[index]) & CHARACTER_STATUS_POISON))
                {
                    usable = true;
                }

                break;
            case 0x11:
            case 0x31:
                for (s32 i = 0; i < 8; i++)
                {
                    if (records[i].stat_limit_type == 0 && records[i].character_id != 0 && !(character_flags(&records[index]) & CHARACTER_STATUS_DOWN) &&
                        (character_flags(&records[i]) & CHARACTER_STATUS_POISON))
                    {
                        usable = true;
                    }
                }

                break;
            case 0x12:
            case 0x32:
                if (!(character_flags(&records[index]) & CHARACTER_STATUS_DOWN) && (character_flags(&records[index]) & CHARACTER_STATUS_PARALYSIS))
                {
                    usable = true;
                }

                break;
            case 0x13:
            case 0x33:
                for (s32 i = 0; i < 8; i++)
                {
                    if (records[i].stat_limit_type == 0 && records[i].character_id != 0 && !(character_flags(&records[index]) & CHARACTER_STATUS_DOWN) &&
                        (character_flags(&records[i]) & CHARACTER_STATUS_PARALYSIS))
                    {
                        usable = true;
                    }
                }

                break;
            case 0x14:
            case 0x34:
                if (!(character_flags(&records[index]) & CHARACTER_STATUS_DOWN) && (character_flags(&records[index]) & CHARACTER_STATUS_PETRIFICATION))
                {
                    usable = true;
                }

                break;
            case 0x15:
            case 0x35:
                for (s32 i = 0; i < 8; i++)
                {
                    if (records[i].stat_limit_type == 0 && records[i].character_id != 0 && !(character_flags(&records[index]) & CHARACTER_STATUS_DOWN) &&
                        (character_flags(&records[i]) & CHARACTER_STATUS_PETRIFICATION))
                    {
                        usable = true;
                    }
                }

                break;
            case 0x16:
            case 0x36:
                if (!(character_flags(&records[index]) & CHARACTER_STATUS_DOWN) && (character_flags(&records[index]) & CHARACTER_STATUS_FREEZE))
                {
                    usable = true;
                }

                break;
            case 0x17:
            case 0x37:
                for (s32 i = 0; i < 8; i++)
                {
                    if (records[i].stat_limit_type == 0 && records[i].character_id != 0 && !(character_flags(&records[index]) & CHARACTER_STATUS_DOWN) &&
                        (character_flags(&records[i]) & CHARACTER_STATUS_FREEZE))
                    {
                        usable = true;
                    }
                }

                break;
            case 0x18:
            case 0x38:
                if (!(character_flags(&records[index]) & CHARACTER_STATUS_DOWN) && (character_flags(&records[index]) & CHARACTER_STATUS_SILENCE))
                {
                    usable = true;
                }

                break;
            case 0x19:
            case 0x39:
                for (s32 i = 0; i < 8; i++)
                {
                    if (records[i].stat_limit_type == 0 && records[i].character_id != 0 && !(character_flags(&records[index]) & CHARACTER_STATUS_DOWN) &&
                        (character_flags(&records[i]) & CHARACTER_STATUS_SILENCE))
                    {
                        usable = true;
                    }
                }

                break;
            case 0x1A:
            case 0x3A:
            case 0x1B:
            case 0x3B:
            case 0x1C:
            case 0x3C:
            case 0x1D:
            case 0x3D:
                if (character_flags(&records[index]) & CHARACTER_STATUS_DOWN)
                {
                    usable = true;
                }

                break;
            case 0x1E:
            case 0x3E:
            case 0x1F:
            case 0x3F:
            case 0x20:
            case 0x40:
                for (s32 i = 0; i < 8; i++)
                {
                    if (records[i].stat_limit_type == 0 && records[i].character_id != 0 && (character_flags(&records[index]) & CHARACTER_STATUS_DOWN))
                    {
                        usable = true;
                    }
                }

                break;
            case 0x116:
            case 0x117:
            case 0x118:
                for (s32 i = 0; i < 8; i++)
                {
                    if (records[i].stat_limit_type == 0 && records[i].character_id != 0 &&
                        !(character_flags(&records[i]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)) &&
                        checked_hp(&records[i]) != checked_max_hp(&records[i]))
                    {
                        usable = true;
                    }
                }

                if (usable)
                {
                    LibSystemSettings* settings = (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_SYSTEM_SETTINGS);
                    FieldRuntimeValues* values = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_RUNTIME_VALUES);
                    s32 last = values->variables[effect - 137];
                    s32 current = checked_counter(settings);

                    usable = last != 0 ? current - last >= ITEM_REUSE_ENCOUNTERS : true;
                }

                break;
            case 0x119:
            case 0x11A:
            case 0x11B:
                for (s32 i = 0; i < 8; i++)
                {
                    if (records[i].stat_limit_type == 0 && records[i].character_id != 0 &&
                        !(character_flags(&records[i]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)) &&
                        checked_mp(&records[i]) != checked_max_mp(&records[i]))
                    {
                        usable = true;
                    }
                }

                if (usable)
                {
                    LibSystemSettings* settings = (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_SYSTEM_SETTINGS);
                    FieldRuntimeValues* values = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_RUNTIME_VALUES);
                    s32 last = values->variables[effect - 137];
                    s32 current = checked_counter(settings);

                    usable = last != 0 ? current - last >= ITEM_REUSE_ENCOUNTERS : true;
                }

                break;
            case 0x11C:
            case 0x11D:
            case 0x11E:
                for (s32 i = 0; i < 8; i++)
                {
                    if (records[i].stat_limit_type == 0 && records[i].character_id != 0 && (character_flags(&records[index]) & CHARACTER_STATUS_DOWN))
                    {
                        usable = true;
                    }
                }

                if (usable)
                {
                    LibSystemSettings* settings = (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_SYSTEM_SETTINGS);
                    FieldRuntimeValues* values = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_RUNTIME_VALUES);
                    s32 last = values->variables[effect - 137];
                    s32 current = checked_counter(settings);

                    usable = last != 0 ? current - last >= ITEM_REUSE_ENCOUNTERS : true;
                }

                break;
            case 0x1D6:
                if (equipment_tactical_state(&equipment[index], 3) == 0)
                {
                    usable = true;
                }

                break;
            case 0x1D7:
                if (equipment_tactical_state(&equipment[index], 5) == 0)
                {
                    usable = true;
                }

                break;
            case 0x1D8:
                if (equipment_tactical_state(&equipment[index], 6) == 0)
                {
                    usable = true;
                }

                break;
            case 0x1CC:
            {
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = lib_resolve_detail_entry(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x88)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1CD:
            {
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = lib_resolve_detail_entry(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x89)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1CE:
            {
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = lib_resolve_detail_entry(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x8D)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1CF:
            {
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = lib_resolve_detail_entry(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x8E)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1D0:
            {
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = lib_resolve_detail_entry(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x90)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1D1:
            {
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = lib_resolve_detail_entry(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x91)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1D2:
            {
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = lib_resolve_detail_entry(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x94)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1D3:
            {
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = lib_resolve_detail_entry(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x95)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1D4:
            {
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = lib_resolve_detail_entry(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x98)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1D5:
            {
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = lib_resolve_detail_entry(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x9A)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1D9:
            {
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = lib_resolve_detail_entry(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x25)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1DA:
            {
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = lib_resolve_detail_entry(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x27)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1DB:
            {
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = lib_resolve_detail_entry(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x63)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1DC:
            {
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = lib_resolve_detail_entry(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x69)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1DD:
            {
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = lib_resolve_detail_entry(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x52)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1DE:
            {
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = lib_resolve_detail_entry(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x53)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1E0:
            {
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = lib_resolve_detail_entry(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x3D)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1E1:
            {
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = lib_resolve_detail_entry(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x47)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1E2:
            {
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = lib_resolve_detail_entry(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x48)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1E3:
            {
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = lib_resolve_detail_entry(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x31)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1E4:
            {
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = lib_resolve_detail_entry(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x32)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1E5:
            {
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = lib_resolve_detail_entry(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x5C)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1E6:
            {
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = lib_resolve_detail_entry(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x5E)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x2A1:
            {
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 32; i++)
                        {
                            found = equipment[index].get_skill_mastery(records[index].character_id, i, &skill, 0, 0, 0, 0);

                            if (skill == 0x7)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x2A2:
            {
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 32; i++)
                        {
                            found = equipment[index].get_skill_mastery(records[index].character_id, i, &skill, 0, 0, 0, 0);

                            if (skill == 0xF)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x2A3:
            {
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 32; i++)
                        {
                            found = equipment[index].get_skill_mastery(records[index].character_id, i, &skill, 0, 0, 0, 0);

                            if (skill == 0x10)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x17E:
            {
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 32; i++)
                        {
                            found = equipment[index].get_skill_mastery(records[index].character_id, i, &skill, 0, 0, 0, 0);

                            if (skill == 0x11)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x160:
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_POISON)))
                {
                    usable = true;
                }

                break;
            case 0x161:
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PARALYSIS)))
                {
                    usable = true;
                }

                break;
            case 0x162:
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    usable = true;
                }

                break;
            case 0x164:
                if (!(character_flags(&records[index]) & CHARACTER_STATUS_DOWN))
                {
                    usable = true;
                }

                break;
            case 0x14A:
            case 0x151:
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    usable = true;
                }

                if (checked_max_hp(&records[index]) >= 99999)
                {
                    usable = false;
                }

                break;
            case 0x14B:
            case 0x152:
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    usable = true;
                }

                if (checked_max_mp(&records[index]) >= 99999)
                {
                    usable = false;
                }

                break;
            case 0x14C:
            case 0x153:
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    usable = true;
                }

                if (character_effective_attack(&records[index]) >= 9999)
                {
                    usable = false;
                }

                break;
            case 0x14D:
            case 0x154:
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    usable = true;
                }

                if (character_effective_intelligence(&records[index]) >= 9999)
                {
                    usable = false;
                }

                break;
            case 0x14E:
            case 0x155:
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    usable = true;
                }

                if (character_defense(&records[index]) >= 9999)
                {
                    usable = false;
                }

                break;
            case 0x14F:
            case 0x156:
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    usable = true;
                }

                if (character_effective_hit(&records[index]) >= 9999)
                {
                    usable = false;
                }

                break;
            case 0x150:
            case 0x157:
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    usable = true;
                }

                if (character_effective_agility(&records[index]) >= 9999)
                {
                    usable = false;
                }

                break;
            case 0x166:
            case 0x167:
            case 0x168:
            case 0x169:
            case 0x143:
            case 0x135:
            case 0x10A:
            case 0x10B:
            case 0x10C:
            case 0xE7:
            case 0xE8:
            case 0xE9:
            case 0x107:
            case 0x108:
            case 0x109:
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    usable = true;
                }

                break;
            case 0x1DF:
            {
                if (lib_character_id(&records[index]) == 4 && !(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = lib_resolve_detail_entry(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x3C)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                if (lib_character_id(&records[index]) == 10 && !(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = lib_resolve_detail_entry(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x7D)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1B9:
            {
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = lib_resolve_detail_entry(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x7B)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1BA:
            {
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = lib_resolve_detail_entry(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x6F)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1BB:
            {
                if (!(character_flags(&records[index]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = lib_resolve_detail_entry(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x6B)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            }
        }
    }

    return usable;
}

/**
 * @brief Read the catalog definition index from a valid allocation.
 * @param record Allocation record to read.
 * @return Definition index, or zero when the checksum differs.
 */
u16 catalog_index(ItemCreationAllocationRecord* record)
{
    return record->definition_index();
}

// Rolling checksum; loop scheduling remains unresolved.
/**
 * @brief Checksum a byte array.
 * @param object Unused receiver.
 * @param data Bytes to checksum.
 * @param count Number of bytes.
 * @return Checksum.
 */
u32 checksum_bytes(void* object, const u8* data, s32 count)
{
    u32 checksum = 0x8D3C43F9;
    s32 i;

    for (i = 0; i < count; i++)
    {
        checksum ^= *data++;
        checksum = checksum * 2 + 0x31;
    }

    return checksum;
}

u32 decode_base_mp(LibCharacterRecord* record);

u32 decode_max_mp(LibCharacterRecord* record);

u32 decode_base_hp(LibCharacterRecord* record);

u32 decode_max_hp(LibCharacterRecord* record);

void use_recovery_item(LibCharacterRecord* records, s32 index, s32 item);

s32 lib_character_set_hit(LibCharacterRecord* record, s32 hit);

s32 lib_character_limit_hit(const LibCharacterRecord* record, s32 hit);

s32 lib_character_set_defense(LibCharacterRecord* record, s32 defense);

s32 lib_character_limit_defense(const LibCharacterRecord* record, s32 defense);

s32 lib_character_set_intelligence(LibCharacterRecord* record, s32 intelligence);

s32 lib_character_limit_intelligence(const LibCharacterRecord* record, s32 intelligence);

s32 lib_character_set_attack(LibCharacterRecord* record, s32 attack);

s32 lib_character_limit_attack(const LibCharacterRecord* record, s32 attack);

/**
 * @brief Give back a percentage of the maximum HP.
 * @param record Character record.
 * @param percent Percentage of the maximum.
 */
static inline void restore_hp(LibCharacterRecord* record, s32 percent)
{
    lower_hp(record, lib_character_get_hp(record) + (s32)decode_max_hp(record) * percent / 100);
}

/**
 * @brief Give back a percentage of the maximum MP.
 * @param record Character record.
 * @param percent Percentage of the maximum.
 */
static inline void restore_mp(LibCharacterRecord* record, s32 percent)
{
    lower_mp(record, lib_character_get_mp(record) + (s32)decode_max_mp(record) * percent / 100);
}

/**
 * @brief Store the effective attack through the out-of-line limit, lowering the attack to it.
 * @param record Character record.
 * @param value Effective attack.
 */
static inline void change_effective_attack(LibCharacterRecord* record, s32 value)
{
    if (record->attack_checksum == (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        value = lib_character_limit_attack(record, value);
        record->encoded_effective_attack = value ^ LIB_CHARACTER_XOR_WORD;
        record->attack_checksum = record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack));

        if (value < decode_attack(record))
        {
            lib_character_set_attack(record, value);
        }
    }
}

/**
 * @brief Store the base attack through the out-of-line limit.
 * @param record Character record.
 * @param value Base attack.
 */
static inline void change_base_attack(LibCharacterRecord* record, s32 value)
{
    if (record->attack_checksum == (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        value = lib_character_limit_attack(record, value);
        record->encoded_base_attack = value ^ LIB_CHARACTER_XOR_WORD;
        record->attack_checksum = record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack));
    }
}

/**
 * @brief Store the attack through the out-of-line limit, up to the effective attack.
 * @param record Character record.
 * @param value Attack.
 */
static inline void change_attack(LibCharacterRecord* record, s32 value)
{
    if (record->attack_checksum == (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        value = lib_character_limit_attack(record, value);

        if (value > (record->encoded_effective_attack ^ LIB_CHARACTER_XOR_WORD))
        {
            value = record->encoded_effective_attack ^ LIB_CHARACTER_XOR_WORD;
        }

        record->encoded_attack = value ^ LIB_CHARACTER_XOR_WORD;
        record->attack_checksum = record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack));
    }
}

/**
 * @brief Store the effective intelligence through the out-of-line limit, lowering the intelligence to it.
 * @param record Character record.
 * @param value Effective intelligence.
 */
static inline void change_effective_intelligence(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = lib_character_limit_intelligence(record, value);
        record->encoded_effective_intelligence = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit));

        if (value < decode_intelligence(record))
        {
            lib_character_set_intelligence(record, value);
        }
    }
}

/**
 * @brief Store the base intelligence through the out-of-line limit.
 * @param record Character record.
 * @param value Base intelligence.
 */
static inline void change_base_intelligence(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = lib_character_limit_intelligence(record, value);
        record->encoded_base_intelligence = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit));
    }
}

/**
 * @brief Store the intelligence through the out-of-line limit, up to the effective intelligence.
 * @param record Character record.
 * @param value Intelligence.
 */
static inline void change_intelligence(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = lib_character_limit_intelligence(record, value);

        if (value > (record->encoded_effective_intelligence ^ LIB_CHARACTER_XOR_WORD))
        {
            value = record->encoded_effective_intelligence ^ LIB_CHARACTER_XOR_WORD;
        }

        record->encoded_intelligence = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit));
    }
}

/**
 * @brief Store the effective defense through the out-of-line limit, lowering the defense to it.
 * @param record Character record.
 * @param value Effective defense.
 */
static inline void change_effective_defense(LibCharacterRecord* record, s32 value)
{
    if (record->defense_checksum == (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        value = lib_character_limit_defense(record, value);
        record->encoded_effective_defense = value ^ LIB_CHARACTER_XOR_WORD;
        record->defense_checksum = record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense));

        if (value < decode_defense(record))
        {
            lib_character_set_defense(record, value);
        }
    }
}

/**
 * @brief Store the base defense through the out-of-line limit.
 * @param record Character record.
 * @param value Base defense.
 */
static inline void change_base_defense(LibCharacterRecord* record, s32 value)
{
    if (record->defense_checksum == (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        value = lib_character_limit_defense(record, value);
        record->encoded_base_defense = value ^ LIB_CHARACTER_XOR_WORD;
        record->defense_checksum = record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense));
    }
}

/**
 * @brief Store the defense through the out-of-line limit, up to the effective defense.
 * @param record Character record.
 * @param value Defense.
 */
static inline void change_defense(LibCharacterRecord* record, s32 value)
{
    if (record->defense_checksum == (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        value = lib_character_limit_defense(record, value);

        if (value > (record->encoded_effective_defense ^ LIB_CHARACTER_XOR_WORD))
        {
            value = record->encoded_effective_defense ^ LIB_CHARACTER_XOR_WORD;
        }

        record->encoded_defense = value ^ LIB_CHARACTER_XOR_WORD;
        record->defense_checksum = record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense));
    }
}

/**
 * @brief Store the effective HIT through the out-of-line limit, lowering the HIT to it.
 * @param record Character record.
 * @param value Effective HIT.
 */
static inline void change_effective_hit(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = lib_character_limit_hit(record, value);
        record->encoded_effective_hit = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit));

        if (value < decode_hit(record))
        {
            lib_character_set_hit(record, value);
        }
    }
}

/**
 * @brief Store the base HIT through the out-of-line limit.
 * @param record Character record.
 * @param value Base HIT.
 */
static inline void change_base_hit(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = lib_character_limit_hit(record, value);
        record->encoded_base_hit = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit));
    }
}

/**
 * @brief Store the HIT through the out-of-line limit, up to the effective HIT.
 * @param record Character record.
 * @param value HIT.
 */
static inline void change_hit(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = lib_character_limit_hit(record, value);

        if (value > (record->encoded_effective_hit ^ LIB_CHARACTER_XOR_WORD))
        {
            value = record->encoded_effective_hit ^ LIB_CHARACTER_XOR_WORD;
        }

        record->encoded_hit = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit));
    }
}

/**
 * @brief Store the effective agility through the out-of-line limit, lowering the agility to it.
 * @param record Character record.
 * @param value Effective agility.
 */
static inline void change_effective_agility(LibCharacterRecord* record, s32 value)
{
    if (record->agility_checksum == (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        value = lib_character_limit_agility(record, value);
        record->encoded_effective_agility = value ^ LIB_CHARACTER_XOR_WORD;
        record->agility_checksum = record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility));

        if (value < lib_character_get_effective_agility(record))
        {
            lib_character_set_effective_agility(record, value);
        }
    }
}

/**
 * @brief Store the base agility through the out-of-line limit.
 * @param record Character record.
 * @param value Base agility.
 */
static inline void change_base_agility(LibCharacterRecord* record, s32 value)
{
    if (record->agility_checksum == (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        value = lib_character_limit_agility(record, value);
        record->encoded_base_agility = value ^ LIB_CHARACTER_XOR_WORD;
        record->agility_checksum = record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility));
    }
}

/**
 * @brief Decode the agility after validating the agility checksum.
 * @param record Character record.
 * @return Agility, or zero for an invalid checksum.
 */
static inline s32 character_agility(const LibCharacterRecord* record)
{
    if (record->agility_checksum != (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        return 0;
    }

    return record->encoded_agility ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Store the agility through the out-of-line limit, up to the effective agility.
 * @param record Character record.
 * @param value Agility.
 */
static inline void change_agility(LibCharacterRecord* record, s32 value)
{
    if (record->agility_checksum == (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        value = lib_character_limit_agility(record, value);

        if (value > (record->encoded_effective_agility ^ LIB_CHARACTER_XOR_WORD))
        {
            value = record->encoded_effective_agility ^ LIB_CHARACTER_XOR_WORD;
        }

        record->encoded_agility = value ^ LIB_CHARACTER_XOR_WORD;
        record->agility_checksum = record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility));
    }
}

/**
 * @brief Find the system settings.
 * @return System settings.
 */
static inline LibSystemSettings* find_settings()
{
    return (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_SYSTEM_SETTINGS);
}

/**
 * @brief Find the event flags and variables.
 * @return Flags and variables.
 */
static inline FieldRuntimeValues* find_values()
{
    return (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_RUNTIME_VALUES);
}

/**
 * @brief Store an event flag.
 * @param index Flag number.
 * @param value Flag value.
 */
static inline void set_event_flag(s32 index, bool value)
{
    FieldRuntimeValues* values = find_values();
    values->flags[index / 8] = (values->flags[index / 8] & ~(1 << (index % 8))) | ((value != 0) << (index % 8));
}

/**
 * @brief Store a tactical skill state after validating the state checksum.
 * @param equipment Character equipment record.
 * @param index State index.
 * @param state State to store.
 */
static inline void store_tactical_state(LibCharacterEquipment* equipment, s32 index, s32 state)
{
    if (equipment->tactical_skill_states_checksum == checksum_bytes(equipment, equipment->encoded_tactical_skill_states, 7))
    {
        *(s8*)&equipment->encoded_tactical_skill_states[index] = state ^ 0x77;
        equipment->tactical_skill_states_checksum = checksum_bytes(equipment, equipment->encoded_tactical_skill_states, 7);
    }
}

/**
 * @brief Apply a usable item to a party member.
 * @param record Item to use.
 * @param character Party position.
 * @return -1 or 0 when it can't be used, 1 when it was used up, 2 when it was used and kept.
 */
s32 use_item_on_member(ItemCreationAllocationRecord* record, s32 character)
{
    if (record == 0)
    {
        return -1;
    }

    if (can_use_item(record, character) == 0)
    {
        return 0;
    }

    ResidentEntryTable* table = resident_get_entry_table(resident_get_system());
    LibCharacterRecord* records = (LibCharacterRecord*)resident_find_entry(table, RESIDENT_ENTRY_CHARACTER_RECORDS);
    LibCharacterEquipment* equipment = (LibCharacterEquipment*)resident_find_entry(table, RESIDENT_ENTRY_CHARACTER_EQUIPMENT);

    if (character >= 0 && (records[character].stat_limit_type != 0 || records[character].character_id == 0))
    {
        return -1;
    }

    u32 chance = 0;

    for (s32 slot = 0; slot < 8; slot++)
    {
        s32 effect = lib_allocation_factor(record, slot);

        if (effect != 0)
        {
            use_recovery_item(records, character, effect);

            switch (effect)
            {
            case 0x129:
                restore_hp(&records[character], 90);

                if (resident_next_random_word() % 10 == 0)
                {
                    raise_base_hp(&records[character], decode_base_hp(&records[character]) - 1);
                }

                break;
            case 0x12A:
                restore_hp(&records[character], 80);

                if (resident_next_random_word() % 20 == 0)
                {
                    raise_base_hp(&records[character], decode_base_hp(&records[character]) - 1);
                }

                break;
            case 0x12B:
                restore_hp(&records[character], 70);

                if (resident_next_random_word() % 50 == 0)
                {
                    raise_base_hp(&records[character], decode_base_hp(&records[character]) - 1);
                }

                break;
            case 0x12C:
                restore_hp(&records[character], 70);
                restore_mp(&records[character], 70);

                if (resident_next_random_word() % 10 == 0)
                {
                    raise_base_hp(&records[character], decode_base_hp(&records[character]) - 5);
                }

                break;
            case 0x12D:
                restore_hp(&records[character], 60);
                restore_mp(&records[character], 60);

                if (resident_next_random_word() % 20 == 0)
                {
                    raise_base_hp(&records[character], decode_base_hp(&records[character]) - 5);
                }

                break;
            case 0x12E:
                restore_hp(&records[character], 50);
                restore_mp(&records[character], 50);

                if (resident_next_random_word() % 50 == 0)
                {
                    raise_base_hp(&records[character], decode_base_hp(&records[character]) - 5);
                }

                break;
            case 0x12F:
                if (resident_next_random_word() & 1)
                {
                    restore_hp(&records[character], 100);
                }
                else
                {
                    add_character_flags(&records[character], CHARACTER_STATUS_DOWN);
                    lower_hp(&records[character], 0);
                }

                break;
            case 0x143:
                lower_mp(&records[character], lib_character_get_mp(&records[character]) - (s32)decode_max_mp(&records[character]) * 90 / 100);
                break;
            case 0x14A:
                raise_max_hp(&records[character], decode_max_hp(&records[character]) + (s32)decode_base_hp(&records[character]) * 10 / 100);
                raise_base_hp(&records[character], (s32)decode_base_hp(&records[character]) * 110 / 100);
                break;
            case 0x14B:
                raise_max_mp(&records[character], decode_max_mp(&records[character]) + (s32)decode_base_mp(&records[character]) * 10 / 100);
                raise_base_mp(&records[character], (s32)decode_base_mp(&records[character]) * 110 / 100);
                break;
            case 0x14C:
                change_effective_attack(&records[character], character_effective_attack(&records[character]) + 2);
                change_base_attack(&records[character], character_base_attack(&records[character]) + 2);
                change_attack(&records[character], character_attack(&records[character]) + 2);
                break;
            case 0x14D:
                change_effective_intelligence(&records[character], character_effective_intelligence(&records[character]) + 2);
                change_base_intelligence(&records[character], character_base_intelligence(&records[character]) + 2);
                change_intelligence(&records[character], character_intelligence(&records[character]) + 2);
                break;
            case 0x14E:
                change_effective_defense(&records[character], character_effective_defense(&records[character]) + 2);
                change_base_defense(&records[character], character_base_defense(&records[character]) + 2);
                change_defense(&records[character], character_defense(&records[character]) + 2);
                break;
            case 0x14F:
                change_effective_hit(&records[character], character_effective_hit(&records[character]) + 2);
                change_base_hit(&records[character], character_base_hit(&records[character]) + 2);
                change_hit(&records[character], character_hit(&records[character]) + 2);
                break;
            case 0x150:
                change_effective_agility(&records[character], character_effective_agility(&records[character]) + 2);
                change_base_agility(&records[character], character_base_agility(&records[character]) + 2);
                change_agility(&records[character], character_agility(&records[character]) + 2);
                break;
            case 0x151:
                raise_max_hp(&records[character], decode_max_hp(&records[character]) + (s32)decode_base_hp(&records[character]) * 15 / 100);
                raise_base_hp(&records[character], decode_base_hp(&records[character]) + (s32)decode_base_hp(&records[character]) * 15 / 100);
                break;
            case 0x152:
                raise_max_mp(&records[character], decode_max_mp(&records[character]) + (s32)decode_base_mp(&records[character]) * 15 / 100);
                raise_base_mp(&records[character], decode_base_mp(&records[character]) + (s32)decode_base_mp(&records[character]) * 15 / 100);
                break;
            case 0x153:
                change_effective_attack(&records[character], character_effective_attack(&records[character]) + 4);
                change_base_attack(&records[character], character_base_attack(&records[character]) + 4);
                change_attack(&records[character], character_attack(&records[character]) + 4);
                break;
            case 0x154:
                change_effective_intelligence(&records[character], character_effective_intelligence(&records[character]) + 4);
                change_base_intelligence(&records[character], character_base_intelligence(&records[character]) + 4);
                change_intelligence(&records[character], character_intelligence(&records[character]) + 4);
                break;
            case 0x155:
                change_effective_defense(&records[character], character_effective_defense(&records[character]) + 4);
                change_base_defense(&records[character], character_base_defense(&records[character]) + 4);
                change_defense(&records[character], character_defense(&records[character]) + 4);
                break;
            case 0x156:
                change_effective_hit(&records[character], character_effective_hit(&records[character]) + 4);
                change_base_hit(&records[character], character_base_hit(&records[character]) + 4);
                change_hit(&records[character], character_hit(&records[character]) + 4);
                break;
            case 0x157:
                change_effective_agility(&records[character], character_effective_agility(&records[character]) + 4);
                change_base_agility(&records[character], character_base_agility(&records[character]) + 4);
                change_agility(&records[character], character_agility(&records[character]) + 4);
                break;
            case 0x160:
                add_character_flags(&records[character], CHARACTER_STATUS_POISON);
                break;
            case 0x161:
                add_character_flags(&records[character], CHARACTER_STATUS_PARALYSIS);
                break;
            case 0x162:
                add_character_flags(&records[character], CHARACTER_STATUS_PETRIFICATION);
                break;
            case 0x164:
                add_character_flags(&records[character], CHARACTER_STATUS_DOWN);
                lower_hp(&records[character], 0);
                break;
            case 0x166:
                lower_hp(&records[character], lib_character_get_hp(&records[character]) - 100);
                break;
            case 0x167:
                lower_hp(&records[character], lib_character_get_hp(&records[character]) - 500);
                break;
            case 0x168:
                lower_mp(&records[character], lib_character_get_mp(&records[character]) - 10);
                break;
            case 0x169:
                lower_mp(&records[character], lib_character_get_mp(&records[character]) - 50);
                break;
            case 0x1B0:
            case 0x296:
                lower_hp(&records[character], lib_character_get_hp(&records[character]) + 20);
                break;
            case 0x1B1:
            case 0x297:
                lower_hp(&records[character], lib_character_get_hp(&records[character]) + 50);
                break;
            case 0x1B2:
                lower_hp(&records[character], lib_character_get_hp(&records[character]) + 100);
                break;
            case 0x1B3:
                lower_hp(&records[character], lib_character_get_hp(&records[character]) + 500);
                break;
            case 0xE7:
                find_values()->variables[11] = 1800;
                break;
            case 0xE8:
                find_values()->variables[12] = 1800;
                break;
            case 0xE9:
                find_values()->variables[13] = 1800;
                break;
            case 0x107:
                find_values()->variables[14] = 180;
                g_field_context_ref->context->player->repel_time = 1800.0f;
                break;
            case 0x108:
                find_values()->variables[14] = 360;
                g_field_context_ref->context->player->repel_time = 3600.0f;
                break;
            case 0x109:
                find_values()->variables[14] = 720;
                g_field_context_ref->context->player->repel_time = 7200.0f;
                break;
            case 0x16C:
                chance += 1;
                break;
            case 0x29E:
                chance += 5;
                break;
            case 0x16D:
                chance += 10;
                break;
            case 0x29F:
                chance += 20;
                break;
            case 0x2A0:
                chance += 30;
                break;
            case 0x16E:
                chance += 50;
                break;
            case 0x116:
            {
                s32 current = checked_counter(find_settings());
                find_values()->variables[141] = current;

                for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, records++)
                {
                    if (records->stat_limit_type == 0 && records->character_id != 0 &&
                        !(character_flags(records) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                    {
                        restore_hp(records, 30);
                    }
                }

                return 2;
            }
            case 0x117:
            {
                s32 current = checked_counter(find_settings());
                find_values()->variables[142] = current;

                for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, records++)
                {
                    if (records->stat_limit_type == 0 && records->character_id != 0 &&
                        !(character_flags(records) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                    {
                        restore_hp(records, 50);
                    }
                }

                return 2;
            }
            case 0x118:
            {
                s32 current = checked_counter(find_settings());
                find_values()->variables[143] = current;

                for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, records++)
                {
                    if (records->stat_limit_type == 0 && records->character_id != 0 &&
                        !(character_flags(records) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                    {
                        restore_hp(records, 70);
                    }
                }

                return 2;
            }
            case 0x119:
            {
                s32 current = checked_counter(find_settings());
                find_values()->variables[144] = current;

                for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, records++)
                {
                    if (records->stat_limit_type == 0 && records->character_id != 0 &&
                        !(character_flags(records) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                    {
                        restore_mp(records, 30);
                    }
                }

                return 2;
            }
            case 0x11A:
            {
                s32 current = checked_counter(find_settings());
                find_values()->variables[145] = current;

                for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, records++)
                {
                    if (records->stat_limit_type == 0 && records->character_id != 0 &&
                        !(character_flags(records) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                    {
                        restore_mp(records, 50);
                    }
                }

                return 2;
            }
            case 0x11B:
            {
                s32 current = checked_counter(find_settings());
                find_values()->variables[146] = current;

                for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, records++)
                {
                    if (records->stat_limit_type == 0 && records->character_id != 0 &&
                        !(character_flags(records) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
                    {
                        restore_mp(records, 70);
                    }
                }

                return 2;
            }
            case 0x11C:
            {
                s32 current = checked_counter(find_settings());
                find_values()->variables[147] = current;

                for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, records++)
                {
                    if (records->stat_limit_type == 0 && records->character_id != 0 && (character_flags(records) & CHARACTER_STATUS_DOWN))
                    {
                        remove_character_flags(records, CHARACTER_STATUS_DOWN);
                        restore_hp(records, 10);
                        restore_mp(records, 10);
                    }
                }

                return 2;
            }
            case 0x11D:
            {
                s32 current = checked_counter(find_settings());
                find_values()->variables[148] = current;

                for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, records++)
                {
                    if (records->stat_limit_type == 0 && records->character_id != 0 && (character_flags(records) & CHARACTER_STATUS_DOWN))
                    {
                        remove_character_flags(records, CHARACTER_STATUS_DOWN);
                        restore_hp(records, 30);
                        restore_mp(records, 30);
                    }
                }

                return 2;
            }
            case 0x11E:
            {
                s32 current = checked_counter(find_settings());
                find_values()->variables[149] = current;

                for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, records++)
                {
                    if (records->stat_limit_type == 0 && records->character_id != 0 && (character_flags(records) & CHARACTER_STATUS_DOWN))
                    {
                        remove_character_flags(records, CHARACTER_STATUS_DOWN);
                        restore_hp(records, 60);
                        restore_mp(records, 60);
                    }
                }

                return 2;
            }
            case 0x10A:
                set_event_flag(1001, true);
                break;
            case 0x10B:
                set_event_flag(1002, true);
                break;
            case 0x10C:
                set_event_flag(1003, true);
                break;
            case 0x1D6:
                store_tactical_state(&equipment[character], 3, -1);
                break;
            case 0x1D7:
                store_tactical_state(&equipment[character], 5, -1);
                break;
            case 0x1D8:
                store_tactical_state(&equipment[character], 6, -1);
                break;
            case 0x1CC:
                lib_learn_symbology(&equipment[character], records[character].character_id, 0x88, 1);
                break;
            case 0x1CD:
                lib_learn_symbology(&equipment[character], records[character].character_id, 0x89, 1);
                break;
            case 0x1CE:
                lib_learn_symbology(&equipment[character], records[character].character_id, 0x8D, 1);
                break;
            case 0x1CF:
                lib_learn_symbology(&equipment[character], records[character].character_id, 0x8E, 1);
                break;
            case 0x1D0:
                lib_learn_symbology(&equipment[character], records[character].character_id, 0x90, 1);
                break;
            case 0x1D1:
                lib_learn_symbology(&equipment[character], records[character].character_id, 0x91, 1);
                break;
            case 0x1D2:
                lib_learn_symbology(&equipment[character], records[character].character_id, 0x94, 1);
                break;
            case 0x1D3:
                lib_learn_symbology(&equipment[character], records[character].character_id, 0x95, 1);
                break;
            case 0x1D4:
                lib_learn_symbology(&equipment[character], records[character].character_id, 0x98, 1);
                break;
            case 0x1D5:
                lib_learn_symbology(&equipment[character], records[character].character_id, 0x9A, 1);
                break;
            case 0x1D9:
                lib_learn_symbology(&equipment[character], records[character].character_id, 0x25, 1);
                break;
            case 0x1DA:
                lib_learn_symbology(&equipment[character], records[character].character_id, 0x27, 1);
                break;
            case 0x1DB:
                lib_learn_symbology(&equipment[character], records[character].character_id, 0x63, 1);
                break;
            case 0x1DC:
                lib_learn_symbology(&equipment[character], records[character].character_id, 0x69, 1);
                break;
            case 0x1DD:
                lib_learn_symbology(&equipment[character], records[character].character_id, 0x52, 1);
                break;
            case 0x1DE:
                lib_learn_symbology(&equipment[character], records[character].character_id, 0x53, 1);
                break;
            case 0x1E0:
                lib_learn_symbology(&equipment[character], records[character].character_id, 0x3D, 1);
                break;
            case 0x1E1:
                lib_learn_symbology(&equipment[character], records[character].character_id, 0x47, 1);
                break;
            case 0x1E2:
                lib_learn_symbology(&equipment[character], records[character].character_id, 0x48, 1);
                break;
            case 0x1E3:
                lib_learn_symbology(&equipment[character], records[character].character_id, 0x31, 1);
                break;
            case 0x1E4:
                lib_learn_symbology(&equipment[character], records[character].character_id, 0x32, 1);
                break;
            case 0x1E5:
                lib_learn_symbology(&equipment[character], records[character].character_id, 0x5C, 1);
                break;
            case 0x1E6:
                lib_learn_symbology(&equipment[character], records[character].character_id, 0x5E, 1);
                break;
            case 0x2A1:
                lib_learn_new_symbology(&equipment[character], records[character].character_id, 0x7, 1);
                break;
            case 0x2A2:
                lib_learn_new_symbology(&equipment[character], records[character].character_id, 0xF, 1);
                break;
            case 0x2A3:
                lib_learn_new_symbology(&equipment[character], records[character].character_id, 0x10, 1);
                break;
            case 0x17E:
                lib_learn_new_symbology(&equipment[character], records[character].character_id, 0x11, 1);
                break;
            case 0x135:
            {
                LibSystemSettings* settings = (LibSystemSettings*)resident_find_entry(table, RESIDENT_ENTRY_SYSTEM_SETTINGS);
                s32 id = records[character].character_id;

                for (s32 i = 0; i < 10; i++)
                {
                    if (i + 1 != id)
                    {
                        lib_set_relationship(settings, id, i + 1, lib_get_relationship(settings, id, i + 1) - 1);
                    }
                }

                break;
            }
            case 0x1DF:
                if (records[character].character_id == 4)
                {
                    lib_learn_symbology(&equipment[character], records[character].character_id, 0x3C, 1);
                }

                if (records[character].character_id == 10)
                {
                    lib_learn_symbology(&equipment[character], records[character].character_id, 0x7D, 1);
                }

                break;
            case 0x1B9:
                lib_learn_symbology(&equipment[character], records[character].character_id, 0x7B, 1);
                break;
            case 0x1BA:
                lib_learn_symbology(&equipment[character], records[character].character_id, 0x6F, 1);
                break;
            case 0x1BB:
                lib_learn_symbology(&equipment[character], records[character].character_id, 0x6B, 1);
                break;
            }
        }
    }

    if (chance != 0 && chance < resident_next_random_word() % 100)
    {
        return 2;
    }

    return 1;
}

/**
 * @brief Store the effective agility, limited by type to 9999.
 *
 * It then compares the new value with the effective agility it just stored, so
 * the recursive step never runs.
 * @param record Character record.
 * @param agility Effective agility.
 * @return Stored effective agility, or zero for an invalid checksum.
 */
s32 lib_character_set_effective_agility(LibCharacterRecord* record, s32 agility)
{
    if (record->agility_checksum != (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        return 0;
    }

    agility = limit_by_type(record, agility, 9999, 9999);
    record->encoded_effective_agility = agility ^ LIB_CHARACTER_XOR_WORD;
    record->agility_checksum = agility_checksum(record);

    if (agility < character_effective_agility(record))
    {
        set_effective_agility_again(record, agility);
    }

    return agility;
}

/**
 * @brief Decode effective agility after validating the agility checksum.
 * @param record Character record.
 * @return Effective agility, or zero for an invalid checksum.
 */
s32 lib_character_get_effective_agility(const LibCharacterRecord* record)
{
    u32 check = record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility));

    if (record->agility_checksum != check)
    {
        return 0;
    }

    return record->encoded_effective_agility ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Limit agility by type to 9999.
 * @param record Character record.
 * @param agility Agility to limit.
 * @return Limited agility.
 */
s32 lib_character_limit_agility(const LibCharacterRecord* record, s32 agility)
{
    return limit_by_type(record, agility, 9999, 9999);
}

/**
 * @brief Store HIT, limited by type to 9999 and to the effective HIT.
 * @param record Character record.
 * @param hit HIT to store.
 * @return Stored HIT, or zero for an invalid checksum.
 */
s32 lib_character_set_hit(LibCharacterRecord* record, s32 hit)
{
    if (record->hit_checksum != (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        return 0;
    }

    hit = limit_by_type(record, hit, 9999, 9999);

    if (hit > (record->encoded_effective_hit ^ LIB_CHARACTER_XOR_WORD))
    {
        hit = record->encoded_effective_hit ^ LIB_CHARACTER_XOR_WORD;
    }

    record->encoded_hit = hit ^ LIB_CHARACTER_XOR_WORD;
    record->hit_checksum = hit_checksum(record);
    return hit;
}

/**
 * @brief Decode HIT after validating the HIT checksum.
 * @param record Character record.
 * @return HIT, or zero for an invalid checksum.
 */
s32 decode_hit(const LibCharacterRecord* record)
{
    u32 check = record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit));

    if (record->hit_checksum != check)
    {
        return 0;
    }

    return record->encoded_hit ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Limit HIT by type to 9999.
 * @param record Character record.
 * @param hit HIT to limit.
 * @return Limited HIT.
 */
s32 lib_character_limit_hit(const LibCharacterRecord* record, s32 hit)
{
    return limit_by_type(record, hit, 9999, 9999);
}

/**
 * @brief Store defense, limited by type to 9999 or 99999 and to the effective defense.
 * @param record Character record.
 * @param defense Defense to store.
 * @return Stored defense, or zero for an invalid checksum.
 */
s32 lib_character_set_defense(LibCharacterRecord* record, s32 defense)
{
    if (record->defense_checksum != (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        return 0;
    }

    defense = limit_by_type_above(record, defense, 9999, 9999, 99999, 99999);

    if (defense > (record->encoded_effective_defense ^ LIB_CHARACTER_XOR_WORD))
    {
        defense = record->encoded_effective_defense ^ LIB_CHARACTER_XOR_WORD;
    }

    record->encoded_defense = defense ^ LIB_CHARACTER_XOR_WORD;
    record->defense_checksum = defense_checksum(record);
    return defense;
}

/**
 * @brief Decode defense after validating the defense checksum.
 * @param record Character record.
 * @return Defense, or zero for an invalid checksum.
 */
s32 decode_defense(const LibCharacterRecord* record)
{
    u32 check = record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense));

    if (record->defense_checksum != check)
    {
        return 0;
    }

    return record->encoded_defense ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Limit defense by type to 9999 or 99999.
 * @param record Character record.
 * @param defense Defense to limit.
 * @return Limited defense.
 */
s32 lib_character_limit_defense(const LibCharacterRecord* record, s32 defense)
{
    return limit_by_type_above(record, defense, 9999, 9999, 99999, 99999);
}

/**
 * @brief Store intelligence, limited by type to 9999 and to the effective intelligence.
 * @param record Character record.
 * @param intelligence Intelligence to store.
 * @return Stored intelligence, or zero for an invalid checksum.
 */
s32 lib_character_set_intelligence(LibCharacterRecord* record, s32 intelligence)
{
    if (record->hit_checksum != (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        return 0;
    }

    intelligence = limit_by_type(record, intelligence, 9999, 9999);

    if (intelligence > (record->encoded_effective_intelligence ^ LIB_CHARACTER_XOR_WORD))
    {
        intelligence = record->encoded_effective_intelligence ^ LIB_CHARACTER_XOR_WORD;
    }

    record->encoded_intelligence = intelligence ^ LIB_CHARACTER_XOR_WORD;
    record->hit_checksum = hit_checksum(record);
    return intelligence;
}

/**
 * @brief Decode intelligence after validating the HIT checksum.
 * @param record Character record.
 * @return Intelligence, or zero for an invalid checksum.
 */
s32 decode_intelligence(const LibCharacterRecord* record)
{
    u32 check = record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit));

    if (record->hit_checksum != check)
    {
        return 0;
    }

    return record->encoded_intelligence ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Limit intelligence by type to 9999.
 * @param record Character record.
 * @param intelligence Intelligence to limit.
 * @return Limited intelligence.
 */
s32 lib_character_limit_intelligence(const LibCharacterRecord* record, s32 intelligence)
{
    return limit_by_type(record, intelligence, 9999, 9999);
}

/**
 * @brief Store attack, limited by type to 9999 or 99999 and to the effective attack.
 * @param record Character record.
 * @param attack Attack to store.
 * @return Stored attack, or zero for an invalid checksum.
 */
s32 lib_character_set_attack(LibCharacterRecord* record, s32 attack)
{
    if (record->attack_checksum != (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        return 0;
    }

    attack = limit_by_type(record, attack, 9999, 99999);

    if (attack > (record->encoded_effective_attack ^ LIB_CHARACTER_XOR_WORD))
    {
        attack = record->encoded_effective_attack ^ LIB_CHARACTER_XOR_WORD;
    }

    record->encoded_attack = attack ^ LIB_CHARACTER_XOR_WORD;
    record->attack_checksum = attack_checksum(record);
    return attack;
}

/**
 * @brief Decode attack after validating the attack checksum.
 * @param record Character record.
 * @return Attack, or zero for an invalid checksum.
 */
s32 decode_attack(const LibCharacterRecord* record)
{
    u32 check = record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack));

    if (record->attack_checksum != check)
    {
        return 0;
    }

    return record->encoded_attack ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Limit attack by type to 9999 or 99999.
 * @param record Character record.
 * @param attack Attack to limit.
 * @return Limited attack.
 */
s32 lib_character_limit_attack(const LibCharacterRecord* record, s32 attack)
{
    return limit_by_type(record, attack, 9999, 99999);
}

/**
 * @brief Store MP, limited by type and to the maximum MP, and update the down flag.
 *
 * Flag bit 0 is set when MP or HP is zero and cleared once both are above it.
 * @param record Character record.
 * @param mp MP to store.
 * @return Stored MP, or zero for an invalid checksum.
 */
s32 lib_character_set_mp(LibCharacterRecord* record, s32 mp)
{
    if (record->mp_checksum != (record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp))))
    {
        add_character_flags(record, CHARACTER_STATUS_DOWN);
        return 0;
    }

    mp = limit_by_type(record, mp, 99999, 99999999);

    if (mp > decoded_max_mp(record))
    {
        mp = decoded_max_mp(record);
    }

    if (mp == 0)
    {
        add_character_flags(record, CHARACTER_STATUS_DOWN);
    }

    if (mp != 0 && (record->encoded_hp ^ LIB_CHARACTER_XOR_WORD) != 0)
    {
        remove_character_flags(record, CHARACTER_STATUS_DOWN);
    }

    record->encoded_mp = mp ^ LIB_CHARACTER_XOR_WORD;
    record->mp_checksum = record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp));
    return mp;
}

// Checked-value getter; failure-path register allocation remains unresolved.
/**
 * @brief Decode base MP, flagging the record when its checksum fails.
 * @param record Character record.
 * @return Base MP, or zero for an invalid checksum.
 */
u32 decode_base_mp(LibCharacterRecord* record)
{
    u32 first = record->encoded_base_mp;
    u32 salt = record->encoded_max_mp;
    u32 key = character_checksum_salt(record);
    u32 encoded = record->encoded_mp;
    u32 checksum = record->mp_checksum;

    if (checksum != ((first + salt) ^ encoded ^ key))
    {
        u32 flags = record->encoded_flags;
        s32 flag_salt = record->encoded_experience;

        if (record->flags_experience_checksum == ((flags + key) ^ flag_salt ^ key))
        {
            record->encoded_flags = ((flags ^ LIB_CHARACTER_XOR_WORD) | 1) ^ LIB_CHARACTER_XOR_WORD;
            s32 current_salt = record->encoded_experience;
            record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ current_salt) ^ record->checksum_salt;
        }

        return 0;
    }

    return first ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Store HP, limited by type and to the maximum HP, and update the down flag.
 *
 * Flag bit 0 is set when HP or MP is zero and cleared once both are above it.
 * @param record Character record.
 * @param hp HP to store.
 * @return Stored HP, or zero for an invalid checksum.
 */
s32 lib_character_set_hp(LibCharacterRecord* record, s32 hp)
{
    if (record->hp_checksum != (record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp))))
    {
        add_character_flags(record, CHARACTER_STATUS_DOWN);
        return 0;
    }

    hp = limit_by_type(record, hp, 99999, 99999999);

    if (hp > decoded_max_hp(record))
    {
        hp = decoded_max_hp(record);
    }

    if (hp == 0)
    {
        add_character_flags(record, CHARACTER_STATUS_DOWN);
    }

    if (hp != 0 && (record->encoded_mp ^ LIB_CHARACTER_XOR_WORD) != 0)
    {
        remove_character_flags(record, CHARACTER_STATUS_DOWN);
    }

    record->encoded_hp = hp ^ LIB_CHARACTER_XOR_WORD;
    record->hp_checksum = record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp));
    return hp;
}

/**
 * @brief Decode maximum MP, flagging the record when its checksum fails.
 * @param record Character record.
 * @return Maximum MP, or zero for an invalid checksum.
 */
u32 decode_max_mp(LibCharacterRecord* record)
{
    u32 first = record->encoded_base_mp;
    u32 salt = record->encoded_max_mp;
    u32 key = character_checksum_salt(record);
    u32 encoded = record->encoded_mp;
    u32 checksum = record->mp_checksum;

    if (checksum != ((first + salt) ^ encoded ^ key))
    {
        u32 flags = record->encoded_flags;
        s32 flag_salt = record->encoded_experience;

        if (record->flags_experience_checksum == ((flags + key) ^ flag_salt ^ key))
        {
            record->encoded_flags = ((flags ^ LIB_CHARACTER_XOR_WORD) | 1) ^ LIB_CHARACTER_XOR_WORD;
            s32 current_salt = record->encoded_experience;
            record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ current_salt) ^ record->checksum_salt;
        }

        return 0;
    }

    return salt ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Decode current MP, flagging the record when its checksum fails.
 * @param record Character record.
 * @return Current MP, or zero for an invalid checksum.
 */
u32 lib_character_get_mp(LibCharacterRecord* record)
{
    u32 first = record->encoded_base_mp;
    u32 salt = record->encoded_max_mp;
    u32 key = character_checksum_salt(record);
    u32 encoded = record->encoded_mp;
    u32 checksum = record->mp_checksum;

    if (checksum != ((first + salt) ^ encoded ^ key))
    {
        u32 flags = record->encoded_flags;
        s32 flag_salt = record->encoded_experience;

        if (record->flags_experience_checksum == ((flags + key) ^ flag_salt ^ key))
        {
            record->encoded_flags = ((flags ^ LIB_CHARACTER_XOR_WORD) | 1) ^ LIB_CHARACTER_XOR_WORD;
            s32 current_salt = record->encoded_experience;
            record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ current_salt) ^ record->checksum_salt;
        }

        return 0;
    }

    return encoded ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Decode base HP, flagging the record when its checksum fails.
 * @param record Character record.
 * @return Base HP, or zero for an invalid checksum.
 */
u32 decode_base_hp(LibCharacterRecord* record)
{
    u32 first = record->encoded_base_hp;
    u32 salt = record->encoded_max_hp;
    u32 key = character_checksum_salt(record);
    u32 encoded = record->encoded_hp;
    u32 checksum = record->hp_checksum;

    if (checksum != ((first + salt) ^ encoded ^ key))
    {
        u32 flags = record->encoded_flags;
        s32 flag_salt = record->encoded_experience;

        if (record->flags_experience_checksum == ((flags + key) ^ flag_salt ^ key))
        {
            record->encoded_flags = ((flags ^ LIB_CHARACTER_XOR_WORD) | 1) ^ LIB_CHARACTER_XOR_WORD;
            s32 current_salt = record->encoded_experience;
            record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ current_salt) ^ record->checksum_salt;
        }

        return 0;
    }

    return first ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Decode maximum HP, flagging the record when its checksum fails.
 * @param record Character record.
 * @return Maximum HP, or zero for an invalid checksum.
 */
u32 decode_max_hp(LibCharacterRecord* record)
{
    u32 first = record->encoded_base_hp;
    u32 salt = record->encoded_max_hp;
    u32 key = character_checksum_salt(record);
    u32 encoded = record->encoded_hp;
    u32 checksum = record->hp_checksum;

    if (checksum != ((first + salt) ^ encoded ^ key))
    {
        u32 flags = record->encoded_flags;
        s32 flag_salt = record->encoded_experience;

        if (record->flags_experience_checksum == ((flags + key) ^ flag_salt ^ key))
        {
            record->encoded_flags = ((flags ^ LIB_CHARACTER_XOR_WORD) | 1) ^ LIB_CHARACTER_XOR_WORD;
            s32 current_salt = record->encoded_experience;
            record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ current_salt) ^ record->checksum_salt;
        }

        return 0;
    }

    return salt ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Decode current HP, flagging the record when its checksum fails.
 * @param record Character record.
 * @return Current HP, or zero for an invalid checksum.
 */
u32 lib_character_get_hp(LibCharacterRecord* record)
{
    u32 first = record->encoded_base_hp;
    u32 salt = record->encoded_max_hp;
    u32 key = character_checksum_salt(record);
    u32 encoded = record->encoded_hp;
    u32 checksum = record->hp_checksum;

    if (checksum != ((first + salt) ^ encoded ^ key))
    {
        u32 flags = record->encoded_flags;
        s32 flag_salt = record->encoded_experience;

        if (record->flags_experience_checksum == ((flags + key) ^ flag_salt ^ key))
        {
            record->encoded_flags = ((flags ^ LIB_CHARACTER_XOR_WORD) | 1) ^ LIB_CHARACTER_XOR_WORD;
            s32 current_salt = record->encoded_experience;
            record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ current_salt) ^ record->checksum_salt;
        }

        return 0;
    }

    return encoded ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Use a recovery item, which restores HP or MP or clears flags, on one character or the whole party.
 * @param records Party character records.
 * @param index Character the single-target items apply to.
 * @param item Item type.
 */
void use_recovery_item(LibCharacterRecord* records, s32 index, s32 item)
{
    switch (item)
    {
    case 527:
    case 528:
    case 529:
        restore_hp(&records[index], 10);
        break;
    case 1:
    case 33:
    case 530:
    case 531:
        restore_hp(&records[index], 30);
        break;
    case 2:
    case 34:
    case 532:
    case 533:
        restore_hp(&records[index], 50);
        break;
    case 3:
    case 35:
    case 534:
    case 535:
        restore_hp(&records[index], 70);
        break;
    case 4:
    case 36:
    case 536:
    case 537:
        restore_hp(&records[index], 90);
        break;
    case 5:
    case 37:
        restore_hp(&records[index], 100);
        break;
    case 689:
        for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, records++)
        {
            if (records->stat_limit_type == 0 && records->character_id != 0 &&
                !(character_flags(records) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
            {
                restore_hp(records, 30);
            }
        }

        break;
    case 690:
        for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, records++)
        {
            if (records->stat_limit_type == 0 && records->character_id != 0 &&
                !(character_flags(records) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
            {
                restore_hp(records, 60);
            }
        }

        break;
    case 691:
        for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, records++)
        {
            if (records->stat_limit_type == 0 && records->character_id != 0 &&
                !(character_flags(records) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION)))
            {
                restore_hp(records, 90);
            }
        }

        break;
    case 538:
    case 539:
    case 540:
        restore_mp(&records[index], 10);
        break;
    case 6:
    case 38:
    case 541:
    case 542:
        restore_mp(&records[index], 30);
        break;
    case 7:
    case 39:
    case 543:
    case 544:
        restore_mp(&records[index], 50);
        break;
    case 8:
    case 40:
    case 545:
    case 546:
        restore_mp(&records[index], 70);
        break;
    case 9:
    case 41:
    case 547:
    case 548:
        restore_mp(&records[index], 90);
        break;
    case 10:
    case 42:
        restore_mp(&records[index], 100);
        break;
    case 11:
    case 43:
    case 549:
    case 550:
        restore_hp(&records[index], 30);
        restore_mp(&records[index], 30);
        break;
    case 12:
    case 44:
    case 551:
    case 552:
        restore_hp(&records[index], 50);
        restore_mp(&records[index], 50);
        break;
    case 13:
    case 45:
    case 553:
    case 554:
        restore_hp(&records[index], 70);
        restore_mp(&records[index], 70);
        break;
    case 14:
    case 46:
    case 555:
    case 556:
        restore_hp(&records[index], 90);
        restore_mp(&records[index], 90);
        break;
    case 15:
    case 47:
        restore_hp(&records[index], 100);
        restore_mp(&records[index], 100);
        break;
    case 16:
    case 48:
        remove_character_flags(&records[index], CHARACTER_STATUS_POISON);
        break;
    case 17:
    case 49:
        for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, records++)
        {
            if (records->stat_limit_type == 0 && records->character_id != 0 && (character_flags(records) & CHARACTER_STATUS_POISON))
            {
                remove_character_flags(records, CHARACTER_STATUS_POISON);
            }
        }

        break;
    case 18:
    case 50:
        remove_character_flags(&records[index], CHARACTER_STATUS_PARALYSIS);
        break;
    case 19:
    case 51:
        for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, records++)
        {
            if (records->stat_limit_type == 0 && records->character_id != 0 && (character_flags(records) & CHARACTER_STATUS_PARALYSIS))
            {
                remove_character_flags(records, CHARACTER_STATUS_PARALYSIS);
            }
        }

        break;
    case 20:
    case 52:
        remove_character_flags(&records[index], CHARACTER_STATUS_PETRIFICATION);
        break;
    case 21:
    case 53:
        for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, records++)
        {
            if (records->stat_limit_type == 0 && records->character_id != 0 && (character_flags(records) & CHARACTER_STATUS_PETRIFICATION))
            {
                remove_character_flags(records, CHARACTER_STATUS_PETRIFICATION);
            }
        }

        break;
    case 22:
    case 54:
        remove_character_flags(&records[index], CHARACTER_STATUS_FREEZE);
        break;
    case 23:
    case 55:
        for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, records++)
        {
            if (records->stat_limit_type == 0 && records->character_id != 0 && (character_flags(records) & CHARACTER_STATUS_FREEZE))
            {
                remove_character_flags(records, CHARACTER_STATUS_FREEZE);
            }
        }

        break;
    case 24:
    case 56:
        remove_character_flags(&records[index], CHARACTER_STATUS_SILENCE);
        break;
    case 25:
    case 57:
        for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, records++)
        {
            if (records->stat_limit_type == 0 && records->character_id != 0 && (character_flags(records) & CHARACTER_STATUS_SILENCE))
            {
                remove_character_flags(records, CHARACTER_STATUS_SILENCE);
            }
        }

        break;
    case 26:
    case 58:
        remove_character_flags(&records[index], CHARACTER_STATUS_DOWN);
        restore_hp(&records[index], 30);
        restore_mp(&records[index], 30);
        break;
    case 27:
    case 59:
        remove_character_flags(&records[index], CHARACTER_STATUS_DOWN);
        restore_hp(&records[index], 60);
        restore_mp(&records[index], 60);
        break;
    case 28:
    case 60:
        remove_character_flags(&records[index], CHARACTER_STATUS_DOWN);
        restore_hp(&records[index], 90);
        restore_mp(&records[index], 90);
        break;
    case 29:
    case 61:
        remove_character_flags(&records[index], CHARACTER_STATUS_DOWN);
        restore_hp(&records[index], 100);
        restore_mp(&records[index], 100);
        break;
    case 30:
    case 62:
        for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, records++)
        {
            if (records->stat_limit_type == 0 && records->character_id != 0 && (character_flags(records) & CHARACTER_STATUS_DOWN))
            {
                remove_character_flags(records, CHARACTER_STATUS_DOWN);
                restore_hp(records, 30);
                restore_mp(records, 30);
            }
        }

        break;
    case 31:
    case 63:
        for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, records++)
        {
            if (records->stat_limit_type == 0 && records->character_id != 0 && (character_flags(records) & CHARACTER_STATUS_DOWN))
            {
                remove_character_flags(records, CHARACTER_STATUS_DOWN);
                restore_hp(records, 50);
                restore_mp(records, 50);
            }
        }

        break;
    case 32:
    case 64:
        for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, records++)
        {
            if (records->stat_limit_type == 0 && records->character_id != 0 && (character_flags(records) & CHARACTER_STATUS_DOWN))
            {
                remove_character_flags(records, CHARACTER_STATUS_DOWN);
                restore_hp(records, 70);
                restore_mp(records, 70);
            }
        }

        break;
    }
}
