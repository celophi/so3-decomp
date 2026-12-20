#include "include_asm.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/field_script.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/paired_actors.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/lib/panel.h"
#include "main/utility.h"
#include "overlays/lib/movie_player.h"
#include "overlays/lib/field_runtime.h"


enum
{
    RUNTIME_FLAG_COUNT = 3072,
    GAME_COMMAND_FLAG_BASE = 1900
};

/**
 * @brief Switch the event camera with the next script word when its low nibble is 0 or 1, otherwise store whether
 * the event mode is on as the script result.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScript::event_camera_command(u32 count)
{
    s32 word = *current;

    if ((word & 0xF) < 2)
    {
        set_event_camera(word);
    }
    else
    {
        result = event_active;
    }

    return 1;
}

/**
 * @brief The base script's event camera switch: only record the event mode.
 * @param flags Bit 0 turns the event mode on.
 */
void FieldScript::set_event_camera(u32 flags)
{
    event_active = (flags & 1) != 0;
}

/**
 * @brief Create the script's movie slot and set it up from the operands: the movie key, the colour it fades in to,
 * the fade time, the frame width and height, the screen position, then the placement translation and rotation.
 * Nothing happens when the slot already exists.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldDisplayScript::start_movie_slot(u32 count)
{
    FieldDisplayScript* script = reinterpret_cast<FieldDisplayScript*>(this);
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

    if (!script->movie_slot)
    {
        script->movie_slot = new (0) FieldMovieSlot;

        if (script->movie_slot)
        {
            g_update_list->append_node(script->movie_slot, -1);
            script->movie_slot->setup_movie(key, colour, fade_duration, x, y, width, height, &translation, &rotation);
        }
    }

    return 1;
}

/**
 * @brief Script command 0xD9, which does nothing in the field program.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldDisplayScript::ignore_opcode_d9(u32 count)
{
    return 1;
}

/**
 * @brief Script command 0xD8, which does nothing in the field program.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldDisplayScript::ignore_opcode_d8(u32 count)
{
    return 1;
}

/**
 * @brief Read a movie's current frame.
 * @param movie Playing movie.
 * @return Frame number.
 */
static inline s32 movie_frame(const LibMoviePlayer* movie)
{
    return movie->decoder.state->current_frame;
}

/**
 * @brief Read the movie slot's frame, counting a started movie as at least frame one.
 * @param slot Movie slot.
 * @param movie Slot's movie.
 * @return Zero before the slot starts, otherwise the frame, at least one.
 */
static inline s32 slot_frame(const FieldMovieSlot* slot, const LibMoviePlayer* movie)
{
    if (!slot->playing)
    {
        return 0;
    }

    if (!movie)
    {
        return 1;
    }

    s32 frame = movie_frame(movie);

    if (frame == 0)
    {
        return 1;
    }

    return frame;
}

/**
 * @brief Read the movie player's frame once it has started.
 * @param player Movie player object.
 * @param movie Player's movie.
 * @return Zero before the player starts, otherwise the frame.
 */
static inline s32 player_frame(const FieldChangeMovie* player, const LibMoviePlayer* movie)
{
    if (!player->playing)
    {
        return 0;
    }

    return movie_frame(movie);
}

/**
 * @brief Wait on the script's movie: a negative operand stores its frame as the result, zero waits for it to end,
 * and a positive operand waits until it reaches that frame unless skipping is flagged.
 * @param count Number of command operand words.
 * @return Zero to run the command again, otherwise one.
 */
s32 FieldDisplayScript::wait_for_movie(u32 count)
{
    FieldDisplayScript* script = reinterpret_cast<FieldDisplayScript*>(this);
    s32 target = 0;
    s32 frame;
    LibMoviePlayer* movie;

    if (count)
    {
        target = *current;
    }

    FieldMovieSlot* slot = script->movie_slot;
    movie = 0;

    if (slot)
    {
        movie = slot->player;

        if (!movie)
        {
            delay = 1.0f;
            return 0;
        }

        frame = slot_frame(slot, movie);
    }

    FieldChangeMovie* other = script->movie;

    if (other)
    {
        movie = other->player;

        if (!movie)
        {
            delay = 1.0f;
            return 0;
        }

        frame = player_frame(other, movie);
    }

    if (target < 0)
    {
        if (movie)
        {
            result = frame;
        }
        else
        {
            result = 0;
        }
    }
    else if (target == 0)
    {
        if (movie)
        {
            delay = 1.0f;
            return 0;
        }

        g_field_context_ref->context->movie_skipped = false;
    }
    else if (movie && !g_field_context_ref->context->movie_skipped && movie_frame(movie) < target)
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
    FieldDisplayScript* script = reinterpret_cast<FieldDisplayScript*>(this);

    if (script->movie)
    {
        return 1;
    }

    script->movie = new (0) FieldChangeMovie;

    if (!script->movie)
    {
        delay = 1.0f;
        return 1;
    }

    g_update_list->append_node(script->movie, -1);
    s32 first = *current++;
    script->movie->queue_movie(first, *current);
    delay = 2.0f;
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::run_subcommand(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::open_event_skip_window(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::start_transition(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::wait_for_transition(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::vibrate_pad(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::add_save_point(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::add_treasure_chest(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::show_save_points(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::lock_menu(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::set_time_scale(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::set_blend_alpha(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::open_menu(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::func_001FE230(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::run_timed_transition(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::set_transition_packet(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::set_player_move_scales(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::set_menu_open_packet(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::set_menu_close_packet(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::enable_action_prompt(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::create_cylinder_script_shape(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::create_conditional_cylinder_shape(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::remove_owner_shapes(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::create_rect_script_shape(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::create_conditional_rect_shape(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_delay(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_remove_actor(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_alpha_fade(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_wait_alpha_fade(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_start_track(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_append_track_keys(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_set_track_repeat_mode(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_wait_movement(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_movement_mode(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_select_event(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_set_position(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_set_move_speed(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_turn(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_face_object(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_scale(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_enemy_behavior(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_set_actor_features(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_jump(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_wait_landing(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_set_talk_script(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_set_touch_script(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_look_at(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_select_motion_set(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_break_named_actor(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_hold_body(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_fade_light_intensity(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_follow_object(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::set_tint_flags(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_set_face_morph(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_set_eye_blend_mode(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_play_sound(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_stop_sound(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_change_sound(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_wait_then_react(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_idle_animation_command(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_set_left_foot(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_set_right_foot(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_attach_actor(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_move_face_coordinates(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_set_face_cell(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_restore_transform(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_set_break_flag(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_packed_bytes(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::load_alternative_models(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::snap_to_object(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_select_model_node(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_set_draw_layers(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_set_physics_delay(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_set_light_mask(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_enable_scene_entry(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_link_fast_forward(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_start_animation(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_start_idle_commands(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_wait_idle_commands(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_idle_delay(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_restart_idle_commands(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::create_actor_after_previous(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::create_enemy_actor(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::create_actor_when_timer_allows(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::create_actor_when_focused(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::create_named_actor_when_timer_allows(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::create_actor_at(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::set_step_sound_kind(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::set_step_sound(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::create_light_actor(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::remove_selected_object(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::wait_for_actor(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::reset_actor_command_queue(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::restart_idle_motion(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::wait_for_actor_commands(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::create_resource_loader(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::wait_for_resource_loader(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::remove_resource_entries(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::set_actor_dangling_slots(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::set_linked_actors(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::set_turn_duration_scale(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::set_foot_height_offset(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_drive_nearest_door(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_wait_door(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_close_nearby_door(u32 count)
{
    return 1;
}

/**
 * @brief Set the screen step: the pixels the camera adds to the screen width when it builds its stepped projection.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::set_screen_step(u32 count)
{
    g_screen_step = *current;
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::schedule_player_shadow_switch(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::set_enemies_visible(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::set_enemy_models_visible(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::store_selected_position(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::switch_named_camera(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_camera_position(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_camera_track(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_camera_distance(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_camera_offset_length(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_camera_zoom(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_camera_height(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_camera_roll(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_camera_turn(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_start_camera_track(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::set_camera_follow_target(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_wait_camera_motion(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_camera_delay(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::clear_camera_commands(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::save_camera_view(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::restore_camera_view(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::wait_camera_commands(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::func_001F0B40(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_color_fade(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_wait_color_fade(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::set_aperture(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_display_effect(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::set_camera_range(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::set_camera_lean(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::set_camera_sway(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_near_fog(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_zoom_curve(u32 count)
{
    return 1;
}

s32 FieldScript::ignore_opcode_d0(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::set_camera_depth_range(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::change_map(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::tint_map(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_event_map_load(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::shake_camera(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::stop_camera_shake(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::add_map_shape(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::remove_map_shape(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::set_map_shape_flag(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::play_map_animation(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::wait_for_map_animation(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::set_map_caption(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::fade_light_scale(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::set_step_sounds(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::add_map_flags(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::set_scene_entry_visibility(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::open_named_door(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::close_named_door(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::set_screen_pass_command(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::add_force_field(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::add_occluder(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::remove_occluders(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::add_capsule_shape(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::add_box_shape(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::move_shapes_by_owner(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::remove_shapes_by_owner(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::set_physics_substeps(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::start_encounter(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::set_battle_area(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::request_resource(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::set_battle_music(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::set_scripted_battle_music(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::set_battle_options(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::read_camera_setup(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::combine_temporary_flag_truth(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::set_temporary_flag(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::clear_temporary_flags(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::show_script_label(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::open_shop_menu(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::open_item_creation_menu(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::create_sound_object_with_vectors(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::create_named_sound_object(u32 count)
{
    return 1;
}

s32 FieldScript::ignore_opcode_c2(u32 count)
{
    return 1;
}

s32 FieldScript::ignore_opcode_c3(u32 count)
{
    return 1;
}

s32 FieldScript::ignore_opcode_c4(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::move_music_level(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::create_scene_loader(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::wait_for_loader(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::release_scene_loader(u32 count)
{
    return 1;
}

s32 FieldScript::ignore_opcode_d7(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::load_music_command(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::wait_for_music_load(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::stop_music_command(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::set_reverb(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::wait_for_music_position(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::request_music_command(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::start_movie(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::wait_for_movie(u32 count)
{
    return 1;
}

s32 FieldScript::ignore_opcode_d8(u32 count)
{
    return 1;
}

s32 FieldScript::ignore_opcode_d9(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::start_movie_slot(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::wait_for_rising_message(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::open_tactics_menu(u32 count)
{
    return 1;
}

/** Script command handler, called with the number of operand words; returns zero to wait. */
typedef s32 (FieldScript::*FieldScriptHandler)(u32 count);

// TODO: The game assigns member-function constants here; ours are read back from the data they compiled to.
struct FieldScriptHandlerConstant
{
    FieldScriptHandler handler;
} __attribute__((aligned(16)));

extern FieldScriptHandler g_script_handlers[253];
extern const FieldScriptHandlerConstant g_script_handler_constants[248];

/**
 * @brief Fill the script command handler table.
 */
void FieldScript::fill_command_tables()
{
    g_script_handlers[0] = g_script_handler_constants[0].handler;
    g_script_handlers[1] = g_script_handler_constants[1].handler;
    g_script_handlers[2] = g_script_handler_constants[2].handler;
    g_script_handlers[3] = g_script_handler_constants[3].handler;
    g_script_handlers[4] = g_script_handler_constants[4].handler;
    g_script_handlers[5] = g_script_handler_constants[5].handler;
    g_script_handlers[6] = g_script_handler_constants[6].handler;
    g_script_handlers[7] = g_script_handler_constants[7].handler;
    g_script_handlers[9] = g_script_handler_constants[8].handler;
    g_script_handlers[10] = g_script_handler_constants[9].handler;
    g_script_handlers[11] = g_script_handler_constants[10].handler;
    g_script_handlers[12] = g_script_handler_constants[11].handler;
    g_script_handlers[13] = g_script_handler_constants[12].handler;
    g_script_handlers[14] = g_script_handler_constants[13].handler;
    g_script_handlers[16] = g_script_handler_constants[14].handler;
    g_script_handlers[17] = g_script_handler_constants[15].handler;
    g_script_handlers[18] = g_script_handler_constants[16].handler;
    g_script_handlers[19] = g_script_handler_constants[17].handler;
    g_script_handlers[20] = g_script_handler_constants[18].handler;
    g_script_handlers[21] = g_script_handler_constants[19].handler;
    g_script_handlers[22] = g_script_handler_constants[20].handler;
    g_script_handlers[23] = g_script_handler_constants[21].handler;
    g_script_handlers[24] = g_script_handler_constants[22].handler;
    g_script_handlers[25] = g_script_handler_constants[23].handler;
    g_script_handlers[26] = g_script_handler_constants[24].handler;
    g_script_handlers[27] = g_script_handler_constants[25].handler;
    g_script_handlers[28] = g_script_handler_constants[26].handler;
    g_script_handlers[29] = g_script_handler_constants[27].handler;
    g_script_handlers[30] = g_script_handler_constants[28].handler;
    g_script_handlers[31] = g_script_handler_constants[29].handler;
    g_script_handlers[32] = g_script_handler_constants[30].handler;
    g_script_handlers[33] = g_script_handler_constants[31].handler;
    g_script_handlers[34] = g_script_handler_constants[32].handler;
    g_script_handlers[35] = g_script_handler_constants[33].handler;
    g_script_handlers[36] = g_script_handler_constants[34].handler;
    g_script_handlers[37] = g_script_handler_constants[35].handler;
    g_script_handlers[38] = g_script_handler_constants[36].handler;
    g_script_handlers[39] = g_script_handler_constants[37].handler;
    g_script_handlers[40] = g_script_handler_constants[38].handler;
    g_script_handlers[41] = g_script_handler_constants[39].handler;
    g_script_handlers[42] = g_script_handler_constants[40].handler;
    g_script_handlers[43] = g_script_handler_constants[41].handler;
    g_script_handlers[44] = g_script_handler_constants[42].handler;
    g_script_handlers[45] = g_script_handler_constants[43].handler;
    g_script_handlers[46] = g_script_handler_constants[44].handler;
    g_script_handlers[47] = g_script_handler_constants[45].handler;
    g_script_handlers[48] = g_script_handler_constants[46].handler;
    g_script_handlers[49] = g_script_handler_constants[47].handler;
    g_script_handlers[50] = g_script_handler_constants[48].handler;
    g_script_handlers[51] = g_script_handler_constants[49].handler;
    g_script_handlers[52] = g_script_handler_constants[50].handler;
    g_script_handlers[53] = g_script_handler_constants[51].handler;
    g_script_handlers[54] = g_script_handler_constants[52].handler;
    g_script_handlers[55] = g_script_handler_constants[53].handler;
    g_script_handlers[56] = g_script_handler_constants[54].handler;
    g_script_handlers[57] = g_script_handler_constants[55].handler;
    g_script_handlers[58] = g_script_handler_constants[56].handler;
    g_script_handlers[59] = g_script_handler_constants[57].handler;
    g_script_handlers[60] = g_script_handler_constants[58].handler;
    g_script_handlers[61] = g_script_handler_constants[59].handler;
    g_script_handlers[62] = g_script_handler_constants[60].handler;
    g_script_handlers[63] = g_script_handler_constants[61].handler;
    g_script_handlers[64] = g_script_handler_constants[62].handler;
    g_script_handlers[65] = g_script_handler_constants[63].handler;
    g_script_handlers[66] = g_script_handler_constants[64].handler;
    g_script_handlers[67] = g_script_handler_constants[65].handler;
    g_script_handlers[68] = g_script_handler_constants[66].handler;
    g_script_handlers[69] = g_script_handler_constants[67].handler;
    g_script_handlers[70] = g_script_handler_constants[68].handler;
    g_script_handlers[71] = g_script_handler_constants[69].handler;
    g_script_handlers[72] = g_script_handler_constants[70].handler;
    g_script_handlers[73] = g_script_handler_constants[71].handler;
    g_script_handlers[74] = g_script_handler_constants[72].handler;
    g_script_handlers[75] = g_script_handler_constants[73].handler;
    g_script_handlers[76] = g_script_handler_constants[74].handler;
    g_script_handlers[77] = g_script_handler_constants[75].handler;
    g_script_handlers[78] = g_script_handler_constants[76].handler;
    g_script_handlers[79] = g_script_handler_constants[77].handler;
    g_script_handlers[80] = g_script_handler_constants[78].handler;
    g_script_handlers[81] = g_script_handler_constants[79].handler;
    g_script_handlers[82] = g_script_handler_constants[80].handler;
    g_script_handlers[83] = g_script_handler_constants[81].handler;
    g_script_handlers[84] = g_script_handler_constants[82].handler;
    g_script_handlers[85] = g_script_handler_constants[83].handler;
    g_script_handlers[86] = g_script_handler_constants[84].handler;
    g_script_handlers[87] = g_script_handler_constants[85].handler;
    g_script_handlers[88] = g_script_handler_constants[86].handler;
    g_script_handlers[89] = g_script_handler_constants[87].handler;
    g_script_handlers[90] = g_script_handler_constants[88].handler;
    g_script_handlers[91] = g_script_handler_constants[89].handler;
    g_script_handlers[92] = g_script_handler_constants[90].handler;
    g_script_handlers[94] = g_script_handler_constants[91].handler;
    g_script_handlers[95] = g_script_handler_constants[92].handler;
    g_script_handlers[96] = g_script_handler_constants[93].handler;
    g_script_handlers[97] = g_script_handler_constants[94].handler;
    g_script_handlers[98] = g_script_handler_constants[95].handler;
    g_script_handlers[99] = g_script_handler_constants[96].handler;
    g_script_handlers[100] = g_script_handler_constants[97].handler;
    g_script_handlers[101] = g_script_handler_constants[98].handler;
    g_script_handlers[102] = g_script_handler_constants[99].handler;
    g_script_handlers[103] = g_script_handler_constants[100].handler;
    g_script_handlers[104] = g_script_handler_constants[101].handler;
    g_script_handlers[105] = g_script_handler_constants[102].handler;
    g_script_handlers[106] = g_script_handler_constants[103].handler;
    g_script_handlers[107] = g_script_handler_constants[104].handler;
    g_script_handlers[108] = g_script_handler_constants[105].handler;
    g_script_handlers[109] = g_script_handler_constants[106].handler;
    g_script_handlers[110] = g_script_handler_constants[107].handler;
    g_script_handlers[111] = g_script_handler_constants[108].handler;
    g_script_handlers[112] = g_script_handler_constants[109].handler;
    g_script_handlers[113] = g_script_handler_constants[110].handler;
    g_script_handlers[114] = g_script_handler_constants[111].handler;
    g_script_handlers[115] = g_script_handler_constants[112].handler;
    g_script_handlers[116] = g_script_handler_constants[113].handler;
    g_script_handlers[117] = g_script_handler_constants[114].handler;
    g_script_handlers[118] = g_script_handler_constants[115].handler;
    g_script_handlers[119] = g_script_handler_constants[116].handler;
    g_script_handlers[120] = g_script_handler_constants[117].handler;
    g_script_handlers[121] = g_script_handler_constants[118].handler;
    g_script_handlers[122] = g_script_handler_constants[119].handler;
    g_script_handlers[123] = g_script_handler_constants[120].handler;
    g_script_handlers[124] = g_script_handler_constants[121].handler;
    g_script_handlers[125] = g_script_handler_constants[122].handler;
    g_script_handlers[126] = g_script_handler_constants[123].handler;
    g_script_handlers[127] = g_script_handler_constants[124].handler;
    g_script_handlers[128] = g_script_handler_constants[125].handler;
    g_script_handlers[129] = g_script_handler_constants[126].handler;
    g_script_handlers[131] = g_script_handler_constants[127].handler;
    g_script_handlers[132] = g_script_handler_constants[128].handler;
    g_script_handlers[133] = g_script_handler_constants[129].handler;
    g_script_handlers[134] = g_script_handler_constants[130].handler;
    g_script_handlers[135] = g_script_handler_constants[131].handler;
    g_script_handlers[136] = g_script_handler_constants[132].handler;
    g_script_handlers[137] = g_script_handler_constants[133].handler;
    g_script_handlers[138] = g_script_handler_constants[134].handler;
    g_script_handlers[139] = g_script_handler_constants[135].handler;
    g_script_handlers[140] = g_script_handler_constants[136].handler;
    g_script_handlers[141] = g_script_handler_constants[137].handler;
    g_script_handlers[142] = g_script_handler_constants[138].handler;
    g_script_handlers[143] = g_script_handler_constants[139].handler;
    g_script_handlers[144] = g_script_handler_constants[140].handler;
    g_script_handlers[145] = g_script_handler_constants[141].handler;
    g_script_handlers[146] = g_script_handler_constants[142].handler;
    g_script_handlers[147] = g_script_handler_constants[143].handler;
    g_script_handlers[148] = g_script_handler_constants[144].handler;
    g_script_handlers[149] = g_script_handler_constants[145].handler;
    g_script_handlers[150] = g_script_handler_constants[146].handler;
    g_script_handlers[151] = g_script_handler_constants[147].handler;
    g_script_handlers[152] = g_script_handler_constants[148].handler;
    g_script_handlers[153] = g_script_handler_constants[149].handler;
    g_script_handlers[154] = g_script_handler_constants[150].handler;
    g_script_handlers[155] = g_script_handler_constants[151].handler;
    g_script_handlers[156] = g_script_handler_constants[152].handler;
    g_script_handlers[157] = g_script_handler_constants[153].handler;
    g_script_handlers[158] = g_script_handler_constants[154].handler;
    g_script_handlers[159] = g_script_handler_constants[155].handler;
    g_script_handlers[160] = g_script_handler_constants[156].handler;
    g_script_handlers[161] = g_script_handler_constants[157].handler;
    g_script_handlers[162] = g_script_handler_constants[158].handler;
    g_script_handlers[163] = g_script_handler_constants[159].handler;
    g_script_handlers[164] = g_script_handler_constants[160].handler;
    g_script_handlers[165] = g_script_handler_constants[161].handler;
    g_script_handlers[166] = g_script_handler_constants[162].handler;
    g_script_handlers[167] = g_script_handler_constants[163].handler;
    g_script_handlers[168] = g_script_handler_constants[164].handler;
    g_script_handlers[169] = g_script_handler_constants[165].handler;
    g_script_handlers[170] = g_script_handler_constants[166].handler;
    g_script_handlers[171] = g_script_handler_constants[167].handler;
    g_script_handlers[172] = g_script_handler_constants[168].handler;
    g_script_handlers[173] = g_script_handler_constants[169].handler;
    g_script_handlers[174] = g_script_handler_constants[170].handler;
    g_script_handlers[175] = g_script_handler_constants[171].handler;
    g_script_handlers[177] = g_script_handler_constants[172].handler;
    g_script_handlers[178] = g_script_handler_constants[173].handler;
    g_script_handlers[179] = g_script_handler_constants[174].handler;
    g_script_handlers[180] = g_script_handler_constants[175].handler;
    g_script_handlers[181] = g_script_handler_constants[176].handler;
    g_script_handlers[182] = g_script_handler_constants[177].handler;
    g_script_handlers[183] = g_script_handler_constants[178].handler;
    g_script_handlers[184] = g_script_handler_constants[179].handler;
    g_script_handlers[185] = g_script_handler_constants[180].handler;
    g_script_handlers[186] = g_script_handler_constants[181].handler;
    g_script_handlers[187] = g_script_handler_constants[182].handler;
    g_script_handlers[188] = g_script_handler_constants[183].handler;
    g_script_handlers[189] = g_script_handler_constants[184].handler;
    g_script_handlers[190] = g_script_handler_constants[185].handler;
    g_script_handlers[191] = g_script_handler_constants[186].handler;
    g_script_handlers[192] = g_script_handler_constants[187].handler;
    g_script_handlers[193] = g_script_handler_constants[188].handler;
    g_script_handlers[194] = g_script_handler_constants[189].handler;
    g_script_handlers[195] = g_script_handler_constants[190].handler;
    g_script_handlers[196] = g_script_handler_constants[191].handler;
    g_script_handlers[197] = g_script_handler_constants[192].handler;
    g_script_handlers[198] = g_script_handler_constants[193].handler;
    g_script_handlers[199] = g_script_handler_constants[194].handler;
    g_script_handlers[200] = g_script_handler_constants[195].handler;
    g_script_handlers[201] = g_script_handler_constants[196].handler;
    g_script_handlers[202] = g_script_handler_constants[197].handler;
    g_script_handlers[203] = g_script_handler_constants[198].handler;
    g_script_handlers[204] = g_script_handler_constants[199].handler;
    g_script_handlers[205] = g_script_handler_constants[200].handler;
    g_script_handlers[206] = g_script_handler_constants[201].handler;
    g_script_handlers[207] = g_script_handler_constants[202].handler;
    g_script_handlers[208] = g_script_handler_constants[203].handler;
    g_script_handlers[209] = g_script_handler_constants[204].handler;
    g_script_handlers[210] = g_script_handler_constants[205].handler;
    g_script_handlers[211] = g_script_handler_constants[206].handler;
    g_script_handlers[212] = g_script_handler_constants[207].handler;
    g_script_handlers[213] = g_script_handler_constants[208].handler;
    g_script_handlers[214] = g_script_handler_constants[209].handler;
    g_script_handlers[215] = g_script_handler_constants[210].handler;
    g_script_handlers[216] = g_script_handler_constants[211].handler;
    g_script_handlers[217] = g_script_handler_constants[212].handler;
    g_script_handlers[218] = g_script_handler_constants[213].handler;
    g_script_handlers[219] = g_script_handler_constants[214].handler;
    g_script_handlers[220] = g_script_handler_constants[215].handler;
    g_script_handlers[221] = g_script_handler_constants[216].handler;
    g_script_handlers[222] = g_script_handler_constants[217].handler;
    g_script_handlers[223] = g_script_handler_constants[218].handler;
    g_script_handlers[224] = g_script_handler_constants[219].handler;
    g_script_handlers[225] = g_script_handler_constants[220].handler;
    g_script_handlers[226] = g_script_handler_constants[221].handler;
    g_script_handlers[227] = g_script_handler_constants[222].handler;
    g_script_handlers[228] = g_script_handler_constants[223].handler;
    g_script_handlers[229] = g_script_handler_constants[224].handler;
    g_script_handlers[230] = g_script_handler_constants[225].handler;
    g_script_handlers[231] = g_script_handler_constants[226].handler;
    g_script_handlers[232] = g_script_handler_constants[227].handler;
    g_script_handlers[233] = g_script_handler_constants[228].handler;
    g_script_handlers[234] = g_script_handler_constants[229].handler;
    g_script_handlers[235] = g_script_handler_constants[230].handler;
    g_script_handlers[236] = g_script_handler_constants[231].handler;
    g_script_handlers[237] = g_script_handler_constants[232].handler;
    g_script_handlers[238] = g_script_handler_constants[233].handler;
    g_script_handlers[239] = g_script_handler_constants[234].handler;
    g_script_handlers[240] = g_script_handler_constants[235].handler;
    g_script_handlers[241] = g_script_handler_constants[236].handler;
    g_script_handlers[242] = g_script_handler_constants[237].handler;
    g_script_handlers[243] = g_script_handler_constants[238].handler;
    g_script_handlers[244] = g_script_handler_constants[239].handler;
    g_script_handlers[245] = g_script_handler_constants[240].handler;
    g_script_handlers[246] = g_script_handler_constants[241].handler;
    g_script_handlers[247] = g_script_handler_constants[242].handler;
    g_script_handlers[248] = g_script_handler_constants[243].handler;
    g_script_handlers[249] = g_script_handler_constants[244].handler;
    g_script_handlers[250] = g_script_handler_constants[245].handler;
    g_script_handlers[251] = g_script_handler_constants[246].handler;
    g_script_handlers[252] = g_script_handler_constants[247].handler;
}

extern ResidentObject1B64F8* g_game_state;

/**
 * @brief Find an item type's record.
 * @param state Game state holding the item types.
 * @param item_type Item type, 1 to 750.
 * @return The record, or null for an out-of-range type.
 */
static inline ItemCreationCategoryRecord* item_type_record(ResidentObject1B64F8* state, u16 item_type)
{
    u8 valid = item_type > 0 && item_type <= ITEM_TYPE_COUNT;

    if (valid)
    {
        return &state->item_types[item_type - 1];
    }

    return 0;
}

/**
 * @brief Set or clear one packed runtime flag.
 * @param values Runtime values holding the flags.
 * @param bit Flag index; RUNTIME_FLAG_COUNT and above are ignored.
 * @param value New flag state.
 */
static inline void write_flag(FieldRuntimeValues* values, s32 bit, bool value)
{
    if (bit < RUNTIME_FLAG_COUNT)
    {
        values->flags[bit / 8] = (values->flags[bit / 8] & ~(1 << (bit % 8))) | ((value != 0) << (bit % 8));
    }
}

/**
 * @brief Read one packed runtime flag.
 * @param values Runtime values holding the flags.
 * @param bit Flag index; RUNTIME_FLAG_COUNT and above read as clear.
 * @return One when the flag is set, otherwise zero.
 */
static inline u8 read_flag(FieldRuntimeValues* values, s32 bit)
{
    if (bit >= RUNTIME_FLAG_COUNT)
    {
        return 0;
    }

    return (values->flags[bit / 8] & (1 << (bit % 8))) != 0;
}

/**
 * @brief Set, clear and read a game flag, or add or remove items of a type.
 *
 * With bit 31 of first set, the rest of first numbers a flag after the first 1900: a positive second sets it, a
 * negative one clears it. Otherwise second items of type first are added (positive) or removed (negative).
 * @param first Flag number with bit 31 set, or item type.
 * @param second Signed change.
 * @return The flag's state, or the type's inventory count (-1 when an item can't be added).
 */
s32 FieldScript::game_flag_command(u32 first, u32 second)
{
    FieldRuntimeValues* values = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

    if (first & 0x80000000)
    {
        s32 count = second;
        u32 index = first & 0x7FFFFFFF;

        if (count > 0)
        {
            write_flag(values, index + GAME_COMMAND_FLAG_BASE, true);
        }
        else if (count < 0)
        {
            write_flag(values, index + GAME_COMMAND_FLAG_BASE, false);
        }

        return read_flag(values, index + GAME_COMMAND_FLAG_BASE);
    }

    s32 count = second;

    if (count > 0)
    {
        s16 result;

        for (s32 i = 0; i < count; i++)
        {
            if (!(result = reinterpret_cast<LibGameState*>(g_game_state)->create_item(first, 0, 0, 0, true)))
            {
                break;
            }
        }

        if (result == 0)
        {
            return -1;
        }
    }
    else if (count < 0)
    {
        for (s32 i = 0; i > count; i--)
        {
            reinterpret_cast<LibGameState*>(g_game_state)->remove_unequipped_item(first);
        }
    }

    return item_type_record(g_game_state, first)->inventory_count;
}

/**
 * @brief Find a record in the script resource's sentinel-terminated table.
 * @param key Record key to find, or -1 to return the first record.
 * @return Matching record, or null when the table is absent or the key is missing.
 */
FieldScriptRecord* FieldScript::find_resource_record(s32 key)
{
    FieldScriptRecord* record;
    u32 offset;
    FieldScriptData* data;

    data = static_cast<FieldScriptData*>(script_data);
    offset = data->unk08;

    if (offset == 0)
    {
        return 0;
    }

    record = (FieldScriptRecord*)((u8*)data + offset);

    if (key == -1)
    {
        return record;
    }

    if (record->unk00 != -1)
    {
        do
        {
            if (record->unk00 == key)
            {
                return record;
            }

            record++;
        } while (record->unk00 != -1);
    }

    return 0;
}

/**
 * @brief Read a script variable word or a packed runtime flag.
 * @param object Script holding the local variables.
 * @param key Storage kind in the top nibble and index in the low 12 bits, or 0xFFFF for the result.
 * @return Stored word or normalized flag value; zero for an unknown selector.
 */
static inline u32 read_script_value(FieldScript* object, s32 key)
{
    FieldRuntimeValues* values;
    s32 index;

    if (key == SCRIPT_KEY_RESULT)
    {
        return object->result;
    }

    values = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

    switch (key & SCRIPT_KEY_KIND_MASK)
    {
    case SCRIPT_KEY_LOCAL:
        return object->variables[key & SCRIPT_KEY_INDEX_MASK];
    case SCRIPT_KEY_GLOBAL:
        return values->variables[key & SCRIPT_KEY_INDEX_MASK];
    case SCRIPT_KEY_FLAG:
    case SCRIPT_KEY_FLAG_PAGE_2:
    case SCRIPT_KEY_FLAG_PAGE_3:
        index = (key & 0xFFFF) - SCRIPT_KEY_FLAG;
        return (values->flags[index / 8] & (1 << (index % 8))) != 0;
    case SCRIPT_KEY_TEMPORARY_FLAGS:
        index = key & SCRIPT_KEY_INDEX_MASK;
        return (values->temporary_flags[index / 8] & (1 << (index % 8))) != 0;
    default:
        return 0;
    }
}

/**
 * @brief Test one of the script's packed runtime flags.
 * @param script Field script.
 * @param key Flag number; only its low halfword is used.
 * @return Nonzero when the flag is set.
 */
s32 test_script_flag(FieldScript* script, s32 key)
{
    return read_script_value(script, (u16)key + SCRIPT_KEY_FLAG) != 0;
}

/**
 * @brief Write a script variable word or packed runtime flag.
 * @param key Storage kind in the top nibble and index in the low 12 bits, or 0xFFFF for the result.
 * @param value Value to write; packed flags use its truth value.
 */
void FieldScript::write_script_variable(s32 key, u32 value)
{
    FieldRuntimeValues* values;
    s32 index;
    s32 flag;

    if (key == SCRIPT_KEY_RESULT)
    {
        result = value;
        return;
    }

    values = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

    switch (key & SCRIPT_KEY_KIND_MASK)
    {
    case SCRIPT_KEY_LOCAL:
        variables[key & SCRIPT_KEY_INDEX_MASK] = value;
        break;
    case SCRIPT_KEY_GLOBAL:
        values->variables[key & SCRIPT_KEY_INDEX_MASK] = value;
        break;
    case SCRIPT_KEY_FLAG:
    case SCRIPT_KEY_FLAG_PAGE_2:
    case SCRIPT_KEY_FLAG_PAGE_3:
        index = (key & 0xFFFF) - SCRIPT_KEY_FLAG;
        values->flags[index / 8] = (values->flags[index / 8] & ~(1 << (index % 8))) | ((value != 0) << (index % 8));
        break;
    case SCRIPT_KEY_TEMPORARY_FLAGS:
        flag = key & SCRIPT_KEY_INDEX_MASK;
        values->temporary_flags[flag / 8] = (values->temporary_flags[flag / 8] & ~(1 << (flag % 8))) | ((value != 0) << (flag % 8));
        break;
    }
}

/**
 * @brief Read a script variable word or a packed runtime flag.
 * @param object Script holding the local variables.
 * @param key Storage kind in the top nibble and index in the low 12 bits, or 0xFFFF for the result.
 * @return Stored word or normalized flag value; zero for an unknown selector.
 */
u32 read_script_variable(FieldScript* object, s32 key)
{
    return read_script_value(object, key);
}

/**
 * @brief Find the script's attached object with a key.
 * @param script Script context whose object list is searched.
 * @param key Key stored in the object.
 * @return The object, or null when none has the key.
 */
FieldScriptAttachment* find_attached_object(FieldScript* script, s32 key)
{
    LibListSentinel* node = &script->FieldUpdateList::sentinel;
    LibListSentinel* head = node;

    for (;;)
    {
        node = node->next;

        if (head != node)
        {
            if (key == reinterpret_cast<FieldScriptAttachment*>(node)->key)
            {
                break;
            }

            continue;
        }

        node = 0;
        break;
    }

    return reinterpret_cast<FieldScriptAttachment*>(node);
}

/**
 * @brief Destroy the script's attachments and its special attachment.
 * @param script Script context.
 */
static inline void release_attachments(FieldScript* script)
{
    for (s32 i = 0; i < 16; i++)
    {
        if (script->windows[i])
        {
            static_cast<LibContainer*>(script->windows[i])->destroy();
            script->windows[i] = 0;
        }
    }

    if (script->choice_window)
    {
        static_cast<LibContainer*>(script->choice_window)->destroy();
        script->choice_window = 0;
    }
}

/**
 * @brief Reset the script to new data: release its resource slot and windows, take the data and load its
 *        resource slot, and unless kept, clear the script state.
 * @param data Script data; its second word is the offset of its resource data, zero for none.
 * @param fallback_resources Resource data loaded when the script data has none.
 * @param keep_state Nonzero keeps the instruction index, the delay and the stack.
 */
void FieldScript::load_script(void* data, void* fallback_resources, s32 keep_state)
{
    if (static_cast<s32>(resource_slot) > 0)
    {
        lib_release_resource_slot(g_field_runtime, resource_slot);
        resource_slot = 0;
    }

    release_attachments(this);
    release_nodes();
    script_data = 0;
    this->fallback_resources = 0;
    halted = false;
    locked_messages = false;
    invention_info_open = false;

    if (fallback_resources)
    {
        this->fallback_resources = fallback_resources;
        use_fallback_resources = 1;
    }
    else
    {
        use_fallback_resources = false;
    }

    if (data)
    {
        script_data = data;

        if (script_data && static_cast<s32>(resource_slot) <= 0)
        {
            u32 offset = static_cast<u32*>(script_data)[1];

            if (offset)
            {
                resource_slot = lib_load_resource_slot(g_field_runtime, static_cast<u8*>(script_data) + offset);
            }
            else if (use_fallback_resources && this->fallback_resources)
            {
                resource_slot = lib_load_resource_slot(g_field_runtime, this->fallback_resources);
            }
        }
    }

    if (!keep_state)
    {
        delay = 0;
        stack_depth = 0;
        instruction_index = 0;
        event_active = false;
        active_packet = 0;
    }
}

/**
 * @brief Turn drawing of every message window and of the choice window on or off.
 * @param value Nonzero to draw them.
 */
void FieldScript::set_windows_drawn(u8 value)
{
    s32 i;

    for (i = 0; i < 16; i++)
    {
        FieldScriptMessageWindow* window = windows[i];

        if (window != 0)
        {
            window->draws_enabled = value;
        }
    }

    if (choice_window != 0)
    {
        choice_window->draws_enabled = value;
    }
}

/**
 * @brief Destroy the script's attachments and its special attachment.
 */
void FieldScript::destroy_attachments()
{
    release_attachments(this);
}

/** @brief Destroy the attachments and the listed objects. */
FieldScript::~FieldScript()
{
    release_attachments(this);
    release_nodes();
}

/**
 * @brief Set one of the numbers the screen text can print.
 * @param index Number to set.
 * @param value New value.
 */
static inline void set_message_argument(u32 index, u32 value)
{
    g_field_runtime->message_arguments[index] = value;
}

/**
 * @brief Run the script's commands until one waits or a delay is running, then copy its variables to the message
 * arguments and update the node list.
 */
void FieldScript::update()
{
    if (script_data && can_run_scripts())
    {
        for (;;)
        {
            if (delay > 0.0f)
            {
                delay -= current_scale();
                break;
            }

            halted = false;
            current = reinterpret_cast<const u32*>(static_cast<u8*>(script_data) + instruction_index * 4 + 0x20);
            u32 word = *current++;

            if ((this->*g_script_handlers[word >> 8])(word & 0xFF))
            {
                instruction_index++;
                instruction_index += (u8)word;
            }
        }

        for (s32 i = 0; i < 32; i++)
        {
            set_message_argument(i, variables[i]);
        }
    }

    update_nodes();
}
