#include "include_asm.h"
#include "clamp.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/character.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/1067-00/shadow_object.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/model.h"
#include "vu0.h"
#include "main/resident_data.h"
#include "overlays/1067-00/height_map_object.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/matrix.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/1067-00/animation_entries.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/rigid_body.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/transform_list.h"
#include "main/decode.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/text_widget.h"
#include "overlays/1067-00/field_frame.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "main/sound.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/lib/grid_emitter.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/follow_camera.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/timed_command_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/shape_channel.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/context_resource_loader.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/path_motion.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/lib/battle_setup.h"
#include "main/sound_set.h"
#include "overlays/1067-00/resource_requests.h"
#include "overlays/1067-00/buffer_slots.h"
#include "main/utility.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/resource_channel.h"
#include "types.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/script_actor_commands.h"

/**
 * @brief Remove every command with a code from a command list and release it.
 * @param code Command code to remove.
 */
void FieldListLinks::remove_commands_with_code(u32 code)
{
    FieldListLinks* current;
    FieldListLinks* node = next;

    for (;;)
    {
        current = node;

        if (null_node(node) || this == node)
        {
            break;
        }

        node = node->next;

        if (code == static_cast<FieldCommandNode*>(current)->code)
        {
            lib_object_detach_owner(current);
            static_cast<FieldCommandNode*>(current)->release();
        }
    }
}

/** @brief Wait out the delay, then run the queued commands in order, removing each one that finishes. */
void FieldCommandList::update_nodes()
{
    FieldListLinks* list = list_head();
    FieldListLinks* current;
    FieldListLinks* node = list->next;

    for (;;)
    {
        if (delay > 0.0f)
        {
            delay -= g_frame_ticks;
            break;
        }

        current = node;

        if (!node || list == node)
        {
            break;
        }

        node = node->next;

        if (static_cast<FieldCommandNode*>(current)->execute())
        {
            lib_object_detach_owner(current);
            static_cast<FieldCommandNode*>(current)->release();
        }
    }
}

/**
 * @brief Test the timer and remaining node count.
 * @return One when the timer is active or nodes remain.
 */
s32 FieldCommandList::is_finished()
{
    if (delay > 0.0f)
    {
        return 1;
    }

    return node_count != 0;
}

/** @brief Destroy the command list. */
FieldCommandList::~FieldCommandList()
{
    release_nodes();
}
