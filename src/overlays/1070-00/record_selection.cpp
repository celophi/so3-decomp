#include "include_asm.h"
#include "overlays/1067-00/movie_player.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/1067-00/script_list_window.h"
#include "overlays/1067-00/retained_resource_loader.h"
#include "overlays/1067-00/camera_shake.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/vector_inlines.h"
#include "vu0.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/height_map_object.h"
#include "main/resident_data.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/animation_channels.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "main/main.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/actor_commands.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/track_actor.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/lib/light_random.h"
#include "overlays/lib/model.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/script_actor_commands.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/release_rings.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/quaternion.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/lib/texture_scroll_channel.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/lib/transform_vu0.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/marker_widget_inlines.h"
#include "overlays/lib/selection_box_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_map.h"
#include "overlays/lib/lod_controller.h"
#include "overlays/1067-00/record_selection.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "main/system.h"
#include "main/utility.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/map_effects.h"
#include "overlays/lib/palette_blend_channel.h"
#include "overlays/1067-00/script_inventor_commands.h"
#include "overlays/1067-00/script_party_commands.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/sound_effects.h"
#include "overlays/lib/system_settings.h"
#include "overlays/1067-00/script_flow_commands.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/field_script.h"
#include "main/input.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/input_state.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "ee.h"
#include "overlays/lib/renderer.h"
#include "main/sound_stream.h"
#include "overlays/lib/save_data.h"
#include "main/entry_table.h"
#include "overlays/lib/movie_player.h"
#include "overlays/1067-00/field_settings.h"
#include "types.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/lib/vector.h"
#include "overlays/1067-00/animated_actor.h"

/**
 * @brief Find the character record with a character id.
 * @param selection Selection with the character records to search.
 * @param value Character id to find.
 * @return Record index, or -1 if no record matches.
 */
s32 find_record_by_byte(FieldRecordSelection* selection, s8 value)
{
    s32 index;
    s32 result = -1;

    for (index = 0; index < LIB_CHARACTER_RECORD_COUNT; index++)
    {
        if (selection->records[(s16)index].character_id == value)
        {
            result = (s8)index;
            break;
        }
    }

    return result;
}

/**
 * @brief Move the current slot to the next filled one forward or backward, wrapping round, unless a move is already
 * active, then mark a move active.
 * @param selection Record selection.
 * @param forward Nonzero to move forward.
 */
void advance_selection(FieldRecordSelection* selection, s32 forward)
{
    s32 index;
    u8 found = 0;

    if (selection->active)
    {
        return;
    }

    if (forward)
    {
        for (index = selection->current + 1; index < LIB_CHARACTER_RECORD_COUNT; index++)
        {
            if (selection->slots[index] > 0)
            {
                selection->current = index;
                found = 1;
                break;
            }
        }

        if (found == 0)
        {
            for (index = 0; index < LIB_CHARACTER_RECORD_COUNT; index++)
            {
                if (selection->slots[index] > 0)
                {
                    selection->current = index;
                    break;
                }
            }
        }
    }
    else
    {
        for (index = selection->current - 1; index >= 0; index--)
        {
            if (selection->slots[index] > 0)
            {
                selection->current = index;
                found = 1;
                break;
            }
        }

        if (found == 0)
        {
            for (index = LIB_CHARACTER_RECORD_COUNT - 1; index >= 0; index--)
            {
                if (selection->slots[index] > 0)
                {
                    selection->current = index;
                    break;
                }
            }
        }
    }

    selection->active = 1;
}

extern FieldMenuRuntime* g_menu_runtime;

/**
 * @brief Take the menu's character and equipment records, fill a slot with each party character's id, and start on
 * the menu's selected slot.
 * @param selection Selection to fill.
 * @return Zero when either record table is missing; otherwise one.
 */
s32 select_nonzero_entries(FieldRecordSelection* selection)
{
    s32 index;
    selection->records = g_menu_runtime->characters;
    selection->equipment = g_menu_runtime->equipment;

    if (selection->records == 0 || selection->equipment == 0)
    {
        return 0;
    }

    for (index = 0; index < LIB_CHARACTER_RECORD_COUNT; index++)
    {
        LibCharacterRecord* record = &selection->records[index];
        s32 character_id = record->character_id;
        s16 limit_type = record->stat_limit_type;

        if (limit_type == 0 && character_id != 0)
        {
            selection->count++;
            selection->slots[index] = character_id;
        }
    }

    selection->current = g_menu_runtime->manager->selected_character;
    return 1;
}

/** @brief Destroy the record selection through its native virtual destructor. */
FieldRecordSelection::~FieldRecordSelection()
{
}

/** @brief Clear record links and slot bytes, then select no current slot. */
FieldRecordSelection::FieldRecordSelection()
{
    records = 0;
    equipment = 0;
    memset(slots, 0, sizeof(slots));
    count = 0;
    current = -1;
    active = 0;
}
