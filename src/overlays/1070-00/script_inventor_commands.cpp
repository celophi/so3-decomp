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
    records = (LibCharacterRecord*)resident_find_entry(table, 2);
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

    equipment = (LibCharacterEquipment*)resident_find_entry(table, 3);
    previous = party;
    party[0] = records[0].character_id;
    party[1] = records[1].character_id;
    party[2] = records[2].character_id;
    reserve = (FieldRuntimeValues*)resident_find_entry(table, 4);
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

    LibSystemSettings* settings = (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), LIB_ENTRY_SYSTEM_SETTINGS);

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
    LibCharacterRecord* record = (LibCharacterRecord*)resident_find_entry(resident_get_entry_table(resident_get_system()), 2);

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
    LibSystemSettings* settings = (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), LIB_ENTRY_SYSTEM_SETTINGS);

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
