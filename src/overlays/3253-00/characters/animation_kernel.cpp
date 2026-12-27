#include "overlays/3253-00/characters/debug_reports.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_motion_inlines.h"
#include "overlays/lib/animation_target_inlines.h"

/** @brief Read the start and end times of the motion's sections from its section track. */
void BattleMotion::load_motion_sections()
{
    LibTrackRoot* track = channels[BATTLE_MOTION_TRACK_SECTIONS];

    if (track != 0)
    {
        float time;
        float value;
        s32 key_count = track->get_key_count();
        BattleMotionSection* section;
        s32 key_index;
        s32 section_count = key_count / 2;
        sections = new (553, g_animation_kernel_cpp_name) BattleMotionSection[section_count];
        section = sections;

        if (key_count & 1)
        {
            debug_report_error(559, g_animation_kernel_cpp_name, 0x186CE, 0, 0, 0, 0);
            debug_show_errors(g_display);
        }

        for (key_index = 0; key_index < key_count; key_index++)
        {
            if (track->read_key(key_index, &time, &value, 0, 0) != 0)
            {
                if (key_index & 1)
                {
                    section->end = time;
                    section++;
                }
                else
                {
                    section->start = time;
                }

                if (key_index / 2 != (s32)value)
                {
                    debug_report_error(576, g_animation_kernel_cpp_name, 0x186CE, 0, 0, 0, 0);
                    debug_show_errors(g_display);
                }
            }
        }

        this->section_count = section_count;
    }

    has_sections = 1;
}

/**
 * @brief Put the motion back to its start.
 * @param is_blending Nonzero to leave the pose to the blend.
 */
void BattleMotion::reset_battle_motion(s32 is_blending)
{
    frame = 0.0f;
    wrapped_frame = 0.0f;
    marker = 0.0f;
    clear_vector((LibVector4*)&movement);
    is_looping = 1;
    is_finished = 0;
    holds_at_section_end = 0;
    unk201 = 1;
    sets_height = 0;
    repeats_section = 0;
    holds_at_section_end = 0;
    skips_movement = 0;
    is_at_section_end = 0;
    is_at_section_end = 0;
    is_held = 0;
    play_mode = 2;

    if (has_sections == 0)
    {
        load_motion_sections();
    }

    if (is_blending == 0)
    {
        lib_animation_apply(&animation, 0.0f, 0);
    }
}

/**
 * @brief Take a time back into the span of the animation's longest channel.
 * @param channel Longest channel, or null.
 * @param time Time.
 * @return Time within the span, or the time itself without a channel.
 */
static inline float wrap_time(const LibTrackRoot* channel, float time)
{
    if (channel == 0)
    {
        return time;
    }

    return channel->wrap_key(time);
}

/**
 * @brief Advance the motion by one frame and read how it moves the actor.
 *
 * Sections can stop or repeat. A looping motion wraps to its start, any other one is marked as finished at its end.
 *
 * @param movement_out Receives the movement, or null.
 * @param turn_out Receives the rotation, or null.
 * @param speed Speed factor.
 */
void BattleMotion::update(FieldVec4A* movement_out, FieldVec4A* turn_out, float speed)
{
    if (movement_out != 0)
    {
        clear_vector((LibVector4*)movement_out);
        movement_out->w = 1.0f;
    }

    if (turn_out != 0)
    {
        clear_vector((LibVector4*)turn_out);
        turn_out->w = 1.0f;
    }

    if (g_battle->status->pause_flags & 0x2B || (is_finished != 0 && is_looping == 0) || is_held != 0)
    {
        return;
    }

    float old_frame = this->frame;
    float frame = old_frame + speed * g_battle->frame_step;
    LibTrackRoot* rate_track = channels[BATTLE_MOTION_TRACK_RATE];

    // The rate is read and limited, but nothing uses it.
    if (rate_track != 0)
    {
        float rate = 1.0f;
        rate_track->evaluate(frame, &rate);

        if (rate < 0.1f)
        {
            rate = 0.1f;
        }
    }

    if (!(frame <= 2073600.0f))
    {
        frame = 0.0f;
    }

    if (blend != 0 && !(frame < 0.0f))
    {
        end_blend();
    }

    if (ignores_sections == 0)
    {
        is_at_section_end = 0;
        LibTrackRoot* section_track = channels[BATTLE_MOTION_TRACK_SECTIONS];

        if (section_track != 0)
        {
            if (!(frame < end_frame))
            {
                frame = end_frame;
            }

            s32 section_index = 0;

            for (s32 i = 0; i < section_count; i++)
            {
                if (!(sections[i].end <= old_frame))
                {
                    break;
                }

                section_index++;
            }

            float section_end = sections[section_index].end;
            float marker_value;
            section_track->evaluate(frame, &marker_value);

            if (!(marker_value < 0.1f))
            {
                marker_value += 0.1f;
            }

            marker = marker_value;

            if (!(frame < section_end))
            {
                is_at_section_end = 1;

                if (repeats_section != 0)
                {
                    frame = sections[section_index].start;
                }
                else if (holds_at_section_end != 0)
                {
                    is_held = 1;
                    frame = section_end;
                }
            }
        }
    }

    if (ignores_sections != 0)
    {
        lib_animation_apply_frame(&animation, frame, 0);
    }
    else
    {
        s32 is_applied;

        if (is_blending != 0)
        {
            is_applied = lib_animation_apply_frame(&animation, frame, play_mode);
        }
        else
        {
            is_applied = lib_animation_apply(&animation, frame, play_mode);
        }

        if (is_applied > 0 && frame < end_frame)
        {
            play_mode = 0;
        }

        if (!(frame < end_frame))
        {
            is_finished = 1;
            float wrapped = wrap_time(animation.longest_channel, frame);
            wrapped_frame = wrapped;

            if (is_looping != 0)
            {
                frame = wrapped;
                lib_animation_apply(&animation, wrapped, 2);
                lib_target_add_channel_pose(&target);
                marker = 0.0f;
            }
        }
    }

    if (model == 0)
    {
        this->frame = frame;
        return;
    }

    LibTransform* node = root_node;

    if (node != 0)
    {
        node->set_scale_vector(&target.scale);

        if (!(frame <= 0.0f))
        {
            movement = target.translation_delta;
        }

        float moves_ground = 0.0f;
        float moves_height = 0.0f;
        LibTrackRoot* ground_track = channels[BATTLE_MOTION_TRACK_MOVES_GROUND];

        if (ground_track != 0)
        {
            ground_track->evaluate(frame, &moves_ground);
        }
        else
        {
            moves_ground = 0.0f;
        }

        LibTrackRoot* height_track = channels[BATTLE_MOTION_TRACK_MOVES_HEIGHT];

        if (height_track != 0)
        {
            height_track->evaluate(frame, &moves_height);
        }
        else
        {
            moves_height = 0.0f;
        }

        if (!(moves_ground <= 0.0f))
        {
            FieldVec4A translation = *(const FieldVec4A*)&target.translation;

            if (moves_height <= 0.0f)
            {
                translation.z = 0.0f;
                translation.x = 0.0f;
                node->set_translation_vector((LibVector4*)&translation);
                sets_height = 0;
            }
            else
            {
                if (skips_movement != 0)
                {
                    movement.y = 0.0f;
                }

                sets_height = 1;
            }

            if (skips_movement != 0)
            {
                movement.x = 0.0f;
                movement.z = 0.0f;
                skips_movement = 0;
            }

            LibVector4* direction = &target.orientation;
            node->set_orientation(direction);

            if (movement_out != 0)
            {
                *movement_out = movement;
            }

            if (turn_out != 0)
            {
                *turn_out = *(const FieldVec4A*)direction;
            }
        }
        else
        {
            node->set_translation_vector(&target.translation);
            node->set_orientation(&target.orientation);
        }
    }

    this->frame = frame;
}

/**
 * @brief Let the motion animate a model.
 * @param model Model to animate; a blend that is still running ends.
 * @return Nonzero if the motion was bound.
 */
u8 BattleMotion::bind_model(LibEntryManager* model)
{
    if (model == 0)
    {
        return 0;
    }

    if (this == 0)
    {
        return 0;
    }

    if (is_loaded != 0)
    {
        end_blend();

        animation.lib_animation_clear_targets();
    }

    u8 is_bound = lib_animation_bind_targets(&animation, model);
    this->model = model;
    root_node = (LibTransform*)lib_find_named_entry(model, (const char*)g_bip01_text);
    is_loaded = 1;
    return is_bound;
}

/** @brief Free the sections, end the blend and give the channels back. */
BattleMotion::~BattleMotion()
{
    operator delete(sections);
    sections = 0;

    if (is_loaded != 0)
    {
        end_blend();

        lib_animation_release_channels(&animation);
    }
}

/** @brief Start without a motion. */
BattleMotion::BattleMotion()
{
    void** node = channel_nodes;
    LibTrackRoot** channel = channels;
    frame = 0.0f;
    wrapped_frame = 0.0f;
    marker = 0.0f;
    end_frame = 0.0f;
    section_count = 0;
    clear_vector((LibVector4*)&movement);

    for (s32 i = 0; i < BATTLE_MOTION_TRACK_COUNT; i++)
    {
        *channel++ = 0;
        *node++ = 0;
    }

    root_node = 0;
    blend = 0;
    sections = 0;
    is_looping = 1;
    is_finished = 0;
    is_held = 0;
    unk201 = 1;
    is_blending = 0;
    sets_height = 0;
    is_at_section_end = 0;
    repeats_section = 0;
    holds_at_section_end = 0;
    ignores_sections = 0;
    skips_movement = 0;
    has_sections = 0;
    is_loaded = 0;
    is_at_section_end = 0;
}
