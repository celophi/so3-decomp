#include "include_asm.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/grid_emitter.h"
#include "main/resident_data.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/follow_camera.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/menu_resources.h"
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
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_0013C6D0.h"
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
#include "types.h"

extern const char g_sce_movie_cpp_name[];
extern const char g_c_so3_image_text[];
extern const char g_fm_text[];

void func_42C4B0(void* object);

extern "C" void func_0013A2B8(void* destination, const void* source, u32 size);

/**
 * @brief Create the script's movie slot and set it up from the operands: the movie key, the colour it fades in to,
 * the fade time, the frame width and height, the screen position, then the placement translation and rotation.
 * Nothing happens when the slot already exists.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldDisplayScript::start_movie_slot(u32 count)
{
    FieldVec4A translation;
    FieldVec4A rotation;
    s32 key = *current++;
    s32 colour = *current++;
    float fade_duration = *reinterpret_cast<const float*>(current++);
    float width = *reinterpret_cast<const float*>(current++);
    float height = *reinterpret_cast<const float*>(current++);
    float x = *reinterpret_cast<const float*>(current++);
    float y = *reinterpret_cast<const float*>(current++);
    translation.x = *reinterpret_cast<const float*>(current++);
    translation.y = *reinterpret_cast<const float*>(current++);
    translation.z = *reinterpret_cast<const float*>(current++);
    translation.w = 1.0f;
    rotation.x = *reinterpret_cast<const float*>(current++);
    rotation.y = *reinterpret_cast<const float*>(current++);
    rotation.z = *reinterpret_cast<const float*>(current++);
    rotation.w = *reinterpret_cast<const float*>(current++);

    if (!movie_slot)
    {
        movie_slot = new (154, g_sce_movie_cpp_name) FieldMovieSlot;

        if (movie_slot)
        {
            g_update_list->append_node(movie_slot, -1);
            movie_slot->setup_movie(key, colour, fade_duration, x, y, width, height, &translation, &rotation);
        }
    }

    return 1;
}

/**
 * @brief Tell the recorded movie to stop. The older Field build plays movies for recording with this command and the one
 * before it; the base script skips both.
 * @param count Number of command operand words; unused.
 * @return Always 1.
 */
s32 FieldDisplayScript::ignore_opcode_d9(u32 count)
{
    FieldMovieManager* manager = g_field_context_ref->context->movie_manager;

    if (manager)
    {
        LibMovieCapture* target = manager->movie;

        if (target)
        {
            func_42C4B0(target);
        }
    }

    return 1;
}

/**
 * @brief Start a movie for recording while the debug state allows it: its length in frames (zero for 30000), then
 * optionally its path (16 bytes), the letter of its drive and the option bits.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldDisplayScript::ignore_opcode_d8(u32 count)
{
    if (!g_field_context_ref->context->debug_state->movie_recording)
    {
        return 1;
    }

    FieldMovieManager* manager = new (87, g_sce_movie_cpp_name) FieldMovieManager;
    g_field_context_ref->context->movie_manager = manager;
    float length = *current++;

    if (length == 0.0f)
    {
        length = 30000.0f;
    }

    char path[32];
    s32 options = 0;
    strcpy(path, g_c_so3_image_text);

    if (count > 1)
    {
        func_0013A2B8(path, current, 16);

        if (count > 5)
        {
            current += 4;
            path[0] = *reinterpret_cast<const u8*>(current);

            if (count > 6)
            {
                current++;
                options = *current++;
            }
        }
    }
    else
    {
        strcat(path, g_fm_text);
    }

    manager->start(path, length, options);
    switch_music_track(g_field_context_ref->context->sounds, FIELD_MUSIC_NONE, 0, 0);
    return 1;
}

/**
 * @brief Wait on the script's movie: a negative operand stores its frame as the result, zero waits for it to end, and a
 * positive operand waits until it reaches that frame.
 * @param count Number of command operand words.
 * @return Zero to run the command again, otherwise one.
 */
s32 FieldDisplayScript::wait_for_movie(u32 count)
{
    s32 target = 0;

    if (count)
    {
        target = *current;
    }

    LibMoviePlayer* player = 0;

    if (movie_slot)
    {
        player = movie_slot->player;

        if (!player)
        {
            delay = 1.0f;
            return 0;
        }
    }

    if (movie)
    {
        player = movie->player;

        if (!player)
        {
            delay = 1.0f;
            return 0;
        }
    }

    if (target < 0)
    {
        if (player)
        {
            result = player->decoder.state->current_frame;
        }
        else
        {
            result = 0;
        }
    }
    else if (target == 0)
    {
        if (player)
        {
            delay = 1.0f;
            return 0;
        }
    }
    else if (player && player->decoder.state->current_frame < target)
    {
        delay = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Create the script's FieldChangeMovie once, add it to the update list and give it the next two script words.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldDisplayScript::start_movie(u32 count)
{
    if (movie)
    {
        return 1;
    }

    movie = new (22, g_sce_movie_cpp_name) FieldChangeMovie;

    if (!movie)
    {
        delay = 1.0f;
        return 1;
    }

    g_update_list->append_node(movie, -1);
    s32 first = *current++;
    movie->queue_movie(first, *current);
    delay = 2.0f;
    return 1;
}
