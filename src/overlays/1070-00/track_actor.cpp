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
#include "overlays/1070-00/debug_build.h"
#include "overlays/1067-00/path_motion.h"
#include "types.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/lib/vector.h"
#include "overlays/1067-00/animated_actor.h"

extern const char g_dummy_character_h_name_2[];

/**
 * @brief Test whether the field script is playing a movie.
 * @param ref Field context reference.
 * @return True when the script has a movie player or a movie slot.
 */
s32 field_movie_active(const ResidentContextRef* ref)
{
    FieldDisplayScript* script = ref->context->script;

    if (script->movie)
    {
        return true;
    }

    if (script->movie_slot)
    {
        return true;
    }

    return false;
}

/**
 * @brief Return how many bytes a resource stream may decode this frame.
 * @param object Unused.
 * @return 1 KiB for each of the 242 visible lines the frame drawer has not reached yet, at least 1 KiB.
 */
s32 stream_decode_budget(const ResidentContextRef* object)
{
    s32 result = (0xF2 - g_frame_drawer->frame_start_line % 0x106) * 1024;

    if (result < 0x400)
    {
        result = 0x400;
    }

    return result;
}

/**
 * @brief Test whether the event-skip prompt is open.
 * @param object Unused.
 * @return One while the field script shows the prompt, otherwise zero.
 */
s32 field_event_skip_prompt_open(void* object)
{
    return g_field_context_ref->context->script->event_skip_prompt != 0;
}

FieldTrackActor::~FieldTrackActor()
{
}

/**
 * @brief Start moving along the motion track.
 * @param flags Unused.
 * @param lean_scale Unused.
 */
void FieldTrackActor::start_track_mode(u8 flags, float lean_scale)
{
    moving_on_track = 1;
}

/**
 * @brief Create the motion track if it is missing and mark the actor loaded, without loading anything.
 * @return Always true.
 */
bool FieldTrackActor::reload()
{
    if (!motion_track)
    {
        motion_track = ::new (26, g_dummy_character_h_name_2) FieldActorMotionTrack;
    }

    is_unloaded = 0;
    unload_pending = 0;
    return true;
}

bool FieldTrackActor::is_moving() const
{
    return moving_on_track;
}

/** @brief Save the position and, while moving, take the motion track's next step as the correction. */
void FieldTrackActor::step_motion()
{
    begin_motion_frame();

    if (moving_on_track)
    {
        FieldVec4B step(position);

        bool finished = motion_track->advance(&step, has_actor_flags(ACTOR_FLAG_FLYING));

        if (finished)
        {
            step.set(FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f));
            moving_on_track = 0;
        }

        step *= 138.8889f * g_frame_seconds;
        reinterpret_cast<FieldVec4B&>(correction) = step - reinterpret_cast<FieldVec4B&>(displacement);
    }
}
