#include "include_asm.h"
#include "overlays/1070-00/text_00234310.h"
#include "overlays/1070-00/text_00284BF0.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/grid_emitter.h"
#include "main/resident_data.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/follow_camera.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "vu0.h"
#include "overlays/1067-00/script_windows.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/camera_context.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/moving_widget_inlines.h"
#include "overlays/lib/widget_aggregate_inlines.h"
#include "overlays/lib/message_window_inlines.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/marker_widget_inlines.h"
#include "overlays/lib/selection_box_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "overlays/lib/string_label_inlines.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/message_window.h"
#include "overlays/1067-00/event_shapes.h"
#include "overlays/lib/save_data.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "angle.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/screen_transitions.h"
#include "ee.h"
#include "overlays/lib/image_capture.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transitions.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/color_fade.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/script_party_commands.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/status_damage.h"
#include "main/utility.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/code_widgets.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/character.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/model.h"
#include "main/sound.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "overlays/lib/depth_of_field.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/script_inventor_commands.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/lib/sound_effects.h"
#include "overlays/lib/system_settings.h"
#include "overlays/1067-00/field_script.h"
#include "overlays/1067-00/paired_actors.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/movie_player.h"
#include "overlays/1070-00/debug_build.h"

u32 func_00248B10(void* object, u32 first, u32 second);

/** Partial receiver with a pointer to the two words passed by func_0023F900. */
struct FieldSourcePair540
{
    u8 unk00[0x424];
    u32 unk424;
    u8 unk428[0x118];
    u32* unk540;
};

/** Minimal observed prefix containing the word written here. */
struct FieldWordWrite424
{
    u8 unk00[0x424];
    u32 unk424;
};

/**
 * @brief Test the flag selected by a shape evaluation kind.
 * @param object Rectangular shape supplying the flags.
 * @param kind Actor kind (0 player, 1 character, 2 enemy); other kinds are always accepted.
 * @return Whether the selected flag allows the evaluation.
 */
static inline bool field_shape_accepts_kind(FieldScriptRectShape* object, u8 kind)
{
    switch (kind)
    {
    case 0:
        if (!(object->triggers & EVENT_TRIGGER_PLAYER))
        {
            return false;
        }

        break;
    case 1:
        if (!(object->triggers & EVENT_TRIGGER_CHARACTER))
        {
            return false;
        }

        break;
    case 2:
        if (!(object->triggers & EVENT_TRIGGER_ENEMY))
        {
            return false;
        }

        break;
    }

    return true;
}

FieldMovieManager::~FieldMovieManager()
{
    delete movie;
    release_nodes();
}

/**
 * @brief Find an item type's category record by its one-based item type.
 * @param state Game state.
 * @param item_type One-based item type.
 * @return Record, or null when the item type is out of range.
 */
static inline ItemCreationCategoryRecord* script_item_type_record(LibGameState* state, u16 item_type)
{
    u8 valid = item_type > 0 && item_type < 751;

    if (valid)
    {
        return &state->item_types[item_type - 1];
    }

    return 0;
}

/**
 * @brief Store the catalog price of the item type in the next script word as the script result.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScript::store_item_price(u32 count)
{
    ItemCreationCategoryRecord* record = script_item_type_record(g_game_state, *current);

    if (record)
    {
        result = lib_item_catalog_price(record);
    }
    else
    {
        result = 0;
    }

    return 1;
}

s32 func_0023ED60(void* object)
{
    FieldWordWrite424* state = (FieldWordWrite424*)object;

    state->unk424 = 0;
    return 1;
}

/**
 * @brief Store the number of characters in the party as the script result.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScript::store_party_size(u32 count)
{
    s32 total = 0;
    LibCharacterRecord* record = (LibCharacterRecord*)resident_find_entry(resident_get_entry_table(resident_get_system()), 2);

    for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, record++)
    {
        if (record->stat_limit_type == 0 && record->character_id != 0)
        {
            total++;
        }
    }

    result = total;
    return 1;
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
 * @brief Find an item allocation by its one-based ID.
 * @param state Game state.
 * @param identifier Allocation ID.
 * @return Allocation, or null when the ID is out of range.
 */
static inline ItemCreationAllocationRecord* script_allocation(LibGameState* state, s16 identifier)
{
    u8 valid = identifier > 0 && identifier < LIB_ALLOCATION_COUNT + 1;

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
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScript::equip_item(u32 count)
{
    u32 flags = 0;
    s32 character = *current++;
    s32 slot = *current++;
    s32 item = *current++;

    if (count > 3)
    {
        flags = *current;
    }

    result = 0;
    void* table = resident_get_entry_table(resident_get_system());
    LibCharacterRecord* records = (LibCharacterRecord*)resident_find_entry(table, 2);
    s32 index = 0;

    if (character)
    {
        for (; index < LIB_CHARACTER_RECORD_COUNT; index++)
        {
            if (records[index].stat_limit_type == 0 && character == records[index].character_id)
            {
                break;
            }
        }

        if (index == LIB_CHARACTER_RECORD_COUNT)
        {
            return 1;
        }
    }

    LibCharacterEquipment* equipment = (LibCharacterEquipment*)resident_find_entry(table, 3);

    if (flags & 1)
    {
        result = 0;

        if (slot < 0)
        {
            if (character == 0)
            {
                for (index = 0; index < LIB_CHARACTER_RECORD_COUNT; index++)
                {
                    if (records[index].stat_limit_type == 0 && records[index].character_id)
                    {
                        s32 slots = script_slot_limit(&equipment[index]);

                        for (s32 j = 0; j < slots; j++)
                        {
                            ItemCreationAllocationRecord* allocation = script_allocation(g_game_state, script_equipment_item_id(&equipment[index], j));

                            if (allocation && item == (u16)(allocation->definition_index() + 1))
                            {
                                result = 1;
                                break;
                            }
                        }

                        if (result)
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
                    ItemCreationAllocationRecord* allocation = script_allocation(g_game_state, script_equipment_item_id(&equipment[index], j));

                    if (allocation && item == (u16)(allocation->definition_index() + 1))
                    {
                        result = 1;
                        break;
                    }
                }
            }
        }
        else
        {
            if (character == 0)
            {
                for (index = 0; index < LIB_CHARACTER_RECORD_COUNT; index++)
                {
                    if (records[index].stat_limit_type == 0 && records[index].character_id)
                    {
                        ItemCreationAllocationRecord* allocation = script_allocation(g_game_state, script_equipment_item_id(&equipment[index], slot));

                        if (allocation && item == (u16)(allocation->definition_index() + 1))
                        {
                            result = 1;
                            break;
                        }
                    }
                }
            }
            else
            {
                ItemCreationAllocationRecord* allocation = script_allocation(g_game_state, script_equipment_item_id(&equipment[index], slot));

                if (item == (u16)(allocation->definition_index() + 1))
                {
                    result = 1;
                }
            }
        }
    }
    else if (item >= 0)
    {
        if (script_item_type_record(g_game_state, item)->inventory_count > 0)
        {
            ItemCreationAllocationRecord* allocations[100];
            lib_collect_unequipped_allocations(g_game_state, allocations, item);
            s16 identifier = lib_allocation_get_identifier(allocations[0]);

            if (identifier > 0)
            {
                s16 previous = script_equipment_item_id(&equipment[index], slot);

                if (previous > 0)
                {
                    lib_allocation_set_equipped_owner(g_game_state, previous, 0);
                }

                script_set_equipment_item_id(&equipment[index], slot, identifier);
                lib_allocation_set_equipped_owner(g_game_state, identifier, character);
                lib_character_recalculate_stats(&records[index], &equipment[index], 0, -1);
            }
        }
    }
    else
    {
        s16 previous = script_equipment_item_id(&equipment[index], slot);

        if (previous > 0)
        {
            lib_allocation_set_equipped_owner(g_game_state, previous, 0);
            script_set_equipment_item_id(&equipment[index], slot, 0);
            lib_character_recalculate_stats(&records[index], &equipment[index], 0, -1);
        }
    }

    return 1;
}

/** Build and store the receiver's word from its source pair. */
s32 func_0023F900(void* receiver)
{
    FieldSourcePair540* object = (FieldSourcePair540*)receiver;
    u32 first = object->unk540[0];
    u32 second = object->unk540[1];
    object->unk424 = func_00248B10(receiver, first, second);
    return 1;
}

s32 func_0023F940(void* object)
{
    FieldWordWrite424* state = (FieldWordWrite424*)object;

    state->unk424 = 1;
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

    return record->encoded_flags ^ LIB_CHARACTER_XOR_WORD;
}

/** Recovery bits of the party recovery command; the bits from 0x8 to 0x80 clear status flags. */
enum
{
    PARTY_RECOVER_HP = 0x1,
    PARTY_RECOVER_MP = 0x2,
    PARTY_RECOVER_FURY = 0x4,
    PARTY_RECOVER_HP_PERCENT = 0x100,
    PARTY_RECOVER_MP_PERCENT = 0x200,
    PARTY_RECOVER_CHECK = 0x80000000
};

/**
 * @brief Check or restore the regular party characters' HP, MP, fury and status.
 *
 * With bit 31 set, the script result says whether anyone needs the recovery the other bits pick. Otherwise it happens.
 * @param object Script command receiver.
 * @param word Recovery bits.
 * @param value Amount or percentage for HP and MP; zero means all of it.
 */
void recover_party(FieldScript* object, u32 word, float value)
{
    LibCharacterRecord* records = (LibCharacterRecord*)resident_find_entry(resident_get_entry_table(resident_get_system()), 2);
    bool missing = false;

    for (s32 i = 0; i < 6; i++)
    {
        if (records[i].stat_limit_type == 0 && records[i].character_id != 0)
        {
            if (word & PARTY_RECOVER_HP)
            {
                if (word & PARTY_RECOVER_CHECK)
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

            if (word & PARTY_RECOVER_MP)
            {
                if (word & PARTY_RECOVER_CHECK)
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

            if (word & PARTY_RECOVER_FURY)
            {
                if (word & PARTY_RECOVER_CHECK)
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
                if (word & PARTY_RECOVER_CHECK)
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
                if (word & PARTY_RECOVER_CHECK)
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
                if (word & PARTY_RECOVER_CHECK)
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
                if (word & PARTY_RECOVER_CHECK)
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
                if (word & PARTY_RECOVER_CHECK)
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

            if (word & PARTY_RECOVER_CHECK)
            {
                continue;
            }

            if ((word & PARTY_RECOVER_HP_PERCENT) && !(character_flags(&records[i]) & 0x61))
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

            if (word & PARTY_RECOVER_MP_PERCENT)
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

            if (word & PARTY_RECOVER_HP)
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

            if (word & PARTY_RECOVER_MP)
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

    object->result = missing;
}

/**
 * @brief Recover or check the party with the next script word's bits and, when a second word follows, its amount.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScript::recover_party_command(u32 count)
{
    float value = 0.0f;
    u32 word = *current++;

    if (count > 1)
    {
        value = (s32)*current;
    }

    recover_party(this, word, value);
    return 1;
}

/**
 * @brief Undo save_party: move each saved character back into its party slot, re-equip the party characters without
 * one, restore the settings byte unk21 and revive the party.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScript::restore_party(u32 count)
{
    if (!party_saved)
    {
        return 1;
    }

    for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++)
    {
        if (this->variables[32 + i] && swap_party_slot(i, this->variables[32 + i]))
        {
            refresh_field_character_state();
        }
    }

    ResidentEntryTable* table = resident_get_entry_table(resident_get_system());
    LibCharacterRecord* records = (LibCharacterRecord*)resident_find_entry(table, 2);
    LibCharacterEquipment* equipment = (LibCharacterEquipment*)resident_find_entry(table, 3);

    for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++)
    {
        if (records[i].stat_limit_type == 0 && records[i].character_id != 0 && variables[32 + i] == 0)
        {
            lib_init_character(&records[i], &equipment[i], 0);
        }
    }

    LibSystemSettings* settings = (LibSystemSettings*)resident_find_entry(table, LIB_ENTRY_SYSTEM_SETTINGS);
    settings->unk21 = unk59c;
    revive_party();
    party_saved = 0;
    return 1;
}

/**
 * @brief Once per script, store the party's character IDs in variables 32 to 39 and the settings byte unk21.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScript::save_party(u32 count)
{
    if (party_saved)
    {
        return 1;
    }

    ResidentEntryTable* table = resident_get_entry_table(resident_get_system());
    LibCharacterRecord* records = (LibCharacterRecord*)resident_find_entry(table, 2);

    for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++)
    {
        variables[32 + i] = records[i].character_id;
    }

    unk59c = ((LibSystemSettings*)resident_find_entry(table, LIB_ENTRY_SYSTEM_SETTINGS))->unk21;
    party_saved = 1;
    return 1;
}

/**
 * @brief Swap the party slot's record and equipment with the character's, searching the party first and then the
 * stored reserve.
 * @param slot Party slot to fill.
 * @param character_id Character to move into the slot, 1 to 10.
 * @return 1 when the records were swapped, 0 when the ID is out of range, already in the slot or not found.
 */
s32 FieldScript::swap_party_slot(s32 slot, s32 character_id)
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

    for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++)
    {
        if (records[i].stat_limit_type == 0 && records[i].character_id == character_id)
        {
            resident_heap_do_nothing();
            memcpy((void*)(EE_SCRATCHPAD + 0xC4), &records[slot], sizeof(LibCharacterRecord));
            memcpy((void*)(EE_SCRATCHPAD + 0x188), &equipment[slot], sizeof(LibCharacterEquipment));
            memcpy(&records[slot], &records[i], sizeof(LibCharacterRecord));
            memcpy(&equipment[slot], &equipment[i], sizeof(LibCharacterEquipment));
            memcpy(&records[i], (void*)(EE_SCRATCHPAD + 0xC4), sizeof(LibCharacterRecord));
            memcpy(&equipment[i], (void*)(EE_SCRATCHPAD + 0x188), sizeof(LibCharacterEquipment));
            return 1;
        }
    }

    FieldRuntimeValues* reserve = (FieldRuntimeValues*)resident_find_entry(table, 4);
    LibCharacterRecord* saved_records = reserve->reserve_records;

    for (s32 i = 0; i < 10; i++)
    {
        if (saved_records[i].stat_limit_type == 0 && saved_records[i].character_id == character_id)
        {
            resident_heap_do_nothing();
            memcpy((void*)(EE_SCRATCHPAD + 0xC4), &records[slot], sizeof(LibCharacterRecord));
            memcpy((void*)(EE_SCRATCHPAD + 0x188), &equipment[slot], sizeof(LibCharacterEquipment));
            memcpy(&records[slot], &saved_records[i], sizeof(LibCharacterRecord));
            // TODO: reserve->reserve_equipment[i] adds the base before the index; only the byte offset adds it after.
            memcpy(&equipment[slot], &((LibCharacterEquipment*)((u8*)reserve + FIELD_RESERVE_EQUIPMENT_OFFSET))[i],
                         sizeof(LibCharacterEquipment));
            memcpy(&saved_records[i], (void*)(EE_SCRATCHPAD + 0xC4), sizeof(LibCharacterRecord));
            memcpy(&((LibCharacterEquipment*)((u8*)reserve + FIELD_RESERVE_EQUIPMENT_OFFSET))[i], (void*)(EE_SCRATCHPAD + 0x188),
                         sizeof(LibCharacterEquipment));
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Move the character in the second script word into the party slot in the first, refreshing the character
 *        state when they swapped.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScript::swap_party_character(u32 count)
{
    s32 first = *current++;

    if (swap_party_slot(first, *current))
    {
        refresh_field_character_state();
    }

    return 1;
}

/**
 * @brief Clear the status flags of every regular party character that has one, and give it at least 1 HP and 1 MP.
 */
void FieldScript::revive_party()
{
    LibCharacterRecord* records = (LibCharacterRecord*)resident_find_entry(resident_get_entry_table(resident_get_system()), 2);

    for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++)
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
 * @param character_id Character to remove.
 */
void FieldScript::remove_from_party(s32 character_id)
{
    if (!character_id)
    {
        return;
    }

    ResidentEntryTable* table = resident_get_entry_table(resident_get_system());
    LibCharacterRecord* records = (LibCharacterRecord*)resident_find_entry(table, 2);
    LibCharacterEquipment* equipment = (LibCharacterEquipment*)resident_find_entry(table, 3);

    for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++)
    {
        if (records[i].stat_limit_type == 0 && records[i].character_id == character_id)
        {
            revive_party();
            FieldRuntimeValues* reserve = (FieldRuntimeValues*)resident_find_entry(table, 4);
            s32 free_index = -1;
            LibCharacterRecord* saved_records = reserve->reserve_records;
            LibCharacterEquipment* saved_equipment = (LibCharacterEquipment*)((u8*)reserve + FIELD_RESERVE_EQUIPMENT_OFFSET);

            for (s32 j = 0; j < 10; j++)
            {
                if (saved_records[j].character_id == character_id && saved_records[j].stat_limit_type == 0)
                {
                    lib_init_character(&saved_records[j], &saved_equipment[j], 0);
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

            memcpy(&saved_records[free_index], &records[i], sizeof(LibCharacterRecord));
            memcpy(&saved_equipment[free_index], &equipment[i], sizeof(LibCharacterEquipment));
            lib_init_character(&records[i], &equipment[i], 0);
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

    for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++)
    {
        if (records[i].stat_limit_type == 0 && records[i].character_id != 0)
        {
            if (records[i].character_id == 1)
            {
                memcpy(records, &records[i], sizeof(LibCharacterRecord));
                memcpy(equipment, &equipment[i], sizeof(LibCharacterEquipment));
                lib_init_character(&records[i], &equipment[i], 0);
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
        memcpy(records, &records[replacement], sizeof(LibCharacterRecord));
        memcpy(equipment, &equipment[replacement], sizeof(LibCharacterEquipment));
        lib_init_character(&records[replacement], &equipment[replacement], 0);
    }

    refresh_field_character_state();
}

/**
 * @brief Take the character in the next script word (1 to 10) out of the party and of the inventor list.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScript::remove_character_from_party(u32 count)
{
    s32 character_id = *current;

    if (character_id <= 0 || character_id > 10)
    {
        return 1;
    }

    remove_from_party(character_id);
    script_set_inventor_contract(party_inventor_id(character_id), LIB_INVENTOR_NOT_MET);
    return 1;
}
