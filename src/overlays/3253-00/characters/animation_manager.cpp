#include "overlays/3253-00/characters/stack_guard.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_motion_inlines.h"

void free_channel_keys(LibTrackRoot* channel);

/** @brief Advance the current motion with the outputs and the speed stored for it. */
void BattleMotionPlayer::advance_now()
{
    BattleMotion* motion = motions[index];
    FieldVec4A* movement = this->movement;
    FieldVec4A* turn = this->turn;

    if (motion == 0)
    {
        if (movement != 0)
        {
            clear_vector((LibVector4*)movement);
            movement->w = 1.0f;
        }

        if (turn != 0)
        {
            clear_vector((LibVector4*)turn);
            turn->w = 1.0f;
        }

        return;
    }

    motion->update(movement, turn, speed);
}

/** @brief Advance the current motion with the stack in the scratchpad. */
void BattleMotionPlayer::advance_on_scratchpad()
{
    u32 stack;
    u64* guard = (u64*)SCRATCHPAD_STACK_GUARD_ADDRESS;
    u64 mark = SCRATCHPAD_STACK_GUARD;
    set_scratchpad_guard(guard, mark);
    stack = ee_use_scratchpad_stack();
    advance_now();
    ee_restore_stack(stack);
    check_scratchpad_guard(guard, mark, 269, g_animation_manager_cpp_name, 2);
}

/**
 * @brief Advance the current motion.
 * @param movement Receives the movement, or null.
 * @param turn Receives the rotation, or null.
 * @param speed Speed factor.
 */
void BattleMotionPlayer::advance(FieldVec4A* movement, FieldVec4A* turn, float speed)
{
    this->speed = speed;
    this->movement = movement;
    this->turn = turn;

    if (uses_scratchpad != 0)
    {
        if (g_battle->unk2c_bits.is_scratchpad_in_use == 0)
        {
            g_battle->unk2c_bits.is_scratchpad_in_use = 1;
            advance_on_scratchpad();
            g_battle->unk2c_bits.is_scratchpad_in_use = 0;
            return;
        }
    }

    advance_now();
}

/**
 * @brief End the blend from the last motion, if one is running.
 * @param motion Motion that blends.
 */
// TODO: This is BattleMotion::end_blend once more; the player only matches when the blend is read once.
static inline void end_motion_blend(BattleMotion* motion)
{
    FieldMotionBlend* blend = motion->blend;

    if (blend != 0)
    {
        blend->restore_saved_entries(blend->animation);
        delete blend;
        motion->blend = 0;
    }
}

/**
 * @brief Start the stored motion.
 *
 * With blend frames the pose of the old motion is mixed in. Without them the old motion is released and the new one
 * starts at once.
 */
void BattleMotionPlayer::start_motion_now()
{
    s32 current_index = index;
    float blend_frames = this->blend_frames;
    BattleMotion* motion = next_motion;
    s32 loop = is_looping;
    s32 keeps_time = this->keeps_time;
    BattleMotion* old_motion = motions[current_index];

    if (old_motion == 0)
    {
        LibEntryManager* model = motion->model;
        LibAnimation* animation = &motion->animation;
        index = current_index ^ 1;
        motions[index] = motion;
        motion->animation.started = 0;
        lib_animation_bind_channels(animation, model, slots);
        lib_animation_bind_state(animation, &motion->target, (const char*)g_bip01_text);
        lib_animation_read_channel_pose(animation, &motion->target);
        motion->find_tracks();
        motion->reset_battle_motion(0);
        motion->is_blending = 0;
        motion->is_looping = loop;
        return;
    }

    LibAnimation* old_animation = &old_motion->animation;
    float ticks = g_battle->frame_step;
    index = current_index ^ 1;
    motions[index] = motion;
    motion->animation.started = 0;

    if (!(blend_frames <= 0.0f))
    {
        LibEntryManager* model = motion->model;
        LibAnimation* animation = &motion->animation;
        lib_animation_bind_channels(animation, model, slots);
        lib_animation_bind_state(animation, &motion->target, (const char*)g_bip01_text);
        lib_animation_read_channel_pose(animation, &motion->target);
        motion->blend = new (181, g_animation_manager_cpp_name) FieldMotionBlend(animation, blend_frames, model);
        float start_frame = lib_animation_prepare_transition(animation, model, old_animation, blend_frames);

        end_motion_blend(old_motion);

        lib_animation_release_channels(old_animation);
        old_animation->lib_animation_clear_matching_target(&old_motion->target);
        motion->find_tracks();
        motion->reset_battle_motion(1);
        motion->is_blending = 1;
        motion->is_looping = loop;
        motion->frame = start_frame;
        return;
    }

    LibEntryManager* model = motion->model;
    LibAnimation* animation = &motion->animation;

    end_motion_blend(old_motion);

    lib_animation_release_channels(old_animation);
    old_animation->lib_animation_clear_matching_target(&old_motion->target);
    lib_animation_bind_channels(animation, model, slots);
    lib_animation_bind_state(animation, &motion->target, (const char*)g_bip01_text);
    lib_animation_read_channel_pose(animation, &motion->target);
    motion->find_tracks();
    motion->reset_battle_motion(0);
    motion->is_blending = 0;
    motion->is_looping = loop;

    if (keeps_time != 0)
    {
        motion->frame = ticks * old_motion->wrapped_frame;
    }
}

/** @brief Start the stored motion with the stack in the scratchpad. */
void BattleMotionPlayer::start_motion_on_scratchpad()
{
    u32 stack;
    u64* guard = (u64*)SCRATCHPAD_STACK_GUARD_ADDRESS;
    u64 mark = SCRATCHPAD_STACK_GUARD;
    set_scratchpad_guard(guard, mark);
    stack = ee_use_scratchpad_stack();
    start_motion_now();
    ee_restore_stack(stack);
    check_scratchpad_guard(guard, mark, 131, g_animation_manager_cpp_name, 1);
}

/**
 * @brief Start a motion and blend it with the current one.
 * @param motion Motion to start.
 * @param is_looping True to repeat it.
 * @param keeps_time Nonzero to go on at the frame the old motion had reached.
 * @param blend_frames Frames to blend over.
 */
void BattleMotionPlayer::start_motion(BattleMotion* motion, bool is_looping, s32 keeps_time, float blend_frames)
{
    next_motion = motion;
    this->blend_frames = blend_frames;
    this->is_looping = is_looping;
    this->keeps_time = keeps_time;

    if (uses_scratchpad != 0)
    {
        if (g_battle->unk2c_bits.is_scratchpad_in_use == 0)
        {
            g_battle->unk2c_bits.is_scratchpad_in_use = 1;
            start_motion_on_scratchpad();
            g_battle->unk2c_bits.is_scratchpad_in_use = 0;
            return;
        }
    }

    start_motion_now();
}

/** @brief Release the current motion and clear the slots. */
void BattleMotionPlayer::release()
{
    BattleMotion* motion = motions[index];

    if (motion != 0)
    {
        end_motion_blend(motion);

        LibAnimation* animation = &motion->animation;
        lib_animation_release_channels(animation);
        animation->lib_animation_clear_matching_target(&motion->target);
    }

    motions[0] = 0;
    motions[1] = 0;
    slots = 0;
    index = 0;
}

/**
 * @brief Put the saved entries back into the blend's animation, or release the saved channels when another animation
 * is being released, then delete the saved entry array.
 * @param animation Animation being released.
 */
void FieldMotionBlend::restore_saved_entries(LibAnimation* animation)
{
    FieldSavedChannelEntry* entry = saved_entries;

    if (entry)
    {
        if (animation == this->animation)
        {
            for (s32 i = 0; i < saved_count; i++, entry++)
            {
                LibTrackRoot* channel = lib_animation_channel_at(this->animation, entry->index, 0);

                if (channel)
                {
                    free_channel_keys(channel);
                    channel->release();
                }

                lib_animation_set_entry_channel(this->animation, entry->index, entry->channel, entry->kind, entry->type, entry->flags);
            }
        }
        else
        {
            for (s32 i = 0; i < saved_count; i++, entry++)
            {
                LibTrackRoot* channel = entry->channel;
                free_channel_keys(channel);
                channel->release();
            }
        }

        delete[] saved_entries;
        saved_entries = 0;
    }
}

/** @brief Destroy the object; the owner restores the saved entries first. */
FieldMotionBlend::~FieldMotionBlend()
{
}
