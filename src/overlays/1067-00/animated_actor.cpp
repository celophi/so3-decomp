#include "angle.h"
#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/vector_inlines.h"
#include "vu0.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/lib/quaternion.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/animated_actor.h"

/**
 * @brief Build the animation key of a step's motion.
 * @param actor Actor to animate.
 * @param state MOVE_STATE_ value, which picks the set of eight motions.
 * @param step Motion step.
 * @return Animation key.
 */
static inline u32 step_motion_key(const FieldAnimatedActor* actor, u32 state, const FieldMotionStep* step)
{
    return (state << 19) | (((u32)step->id << 16) | actor->motion_set);
}

/**
 * @brief Get the key of the next step's motion.
 * @return Animation key.
 */
u32 FieldMotionStepCallback::animation_key()
{
    return step_motion_key(actor, move_state, next_step);
}

/**
 * @brief Start the next step's motion and make it the actor's current step.
 * @param arg Frame to start at, or null for the first.
 */
void FieldMotionStepCallback::on_notify(void* arg)
{
    const float* start = static_cast<const float*>(arg);
    float frame = 0.0f;

    if (start)
    {
        frame = *start;
    }

    actor->motion_list->set_parameters(step_motion_key(actor, move_state, next_step), MOTION_REPEAT,
                                       0.0f, frame, blend_time, 1.0f, -1.0f);
    actor->motion_step = next_step;
    actor->set_move_state(move_state);
}

/** "POS", the bone that carries the root motion channel. */
extern const char g_motion_root_name[];

#define MOTIONS_PER_FRAME 4
#define TURN_STEP_ANGLE (PI / 4.0f)
#define MAX_WALK_SPEED 1.25f
#define MIN_RUN_PLAYBACK_SPEED 0.5f
#define STEP_BLEND_TIME 8.0f
#define COAST_TIME 8.0f
#define MIN_STEP_LENGTH 0.001f

/**
 * @brief Go on with the animation from before the unload, once it's loaded again.
 * @param actor Actor to update.
 */
static inline void resume_saved_motion(FieldAnimatedActor* actor)
{
    s32 key = actor->saved_motion.key;

    if (key == -1)
    {
        return;
    }

    void* resource = g_field_context_ref->context->archives->find_entry_data('ANIM', key, 0);
    u16 flags = actor->saved_motion_flags & ~(MOTION_REPEAT | MOTION_KEEP_ROOT_OFFSET);
    flags |= (u16)((actor->saved_motion.flags.repeat ? MOTION_REPEAT : 0) |
                   (actor->saved_motion.flags.keeps_root_offset ? MOTION_KEEP_ROOT_OFFSET : 0));

    if (resource)
    {
        actor->saved_motion.key = -1;
        actor->motion_list->set_parameters(key, flags, actor->saved_motion.start_frame, actor->saved_motion.frame, 0.0f,
                                           actor->saved_motion.speed, actor->saved_motion.end_frame);

        if (!actor->saved_motion.callback)
        {
            FieldMotionList* list = actor->motion_list;
            list->loop_count = actor->saved_motion.loop_count;
            list->callback = 0;
        }
    }
}

/**
 * @brief Load up to four more base motions, and start animating after the last one.
 * @return One once all are loaded, otherwise zero.
 */
s32 FieldAnimatedActor::load_next_animations()
{
    if (!motion_list)
    {
        return 0;
    }

    s32 index = next_load_index;
    s32 count = 0;
    const s16* entry = &g_base_motions[index];

    for (; *entry != BASE_MOTIONS_END && count < MOTIONS_PER_FRAME; entry++, index++)
    {
        if (motion_list->load_animation(motion_set | ((s16)*entry << 16)))
        {
            count++;
        }
    }

    next_load_index = index;

    if (g_base_motions[index] == BASE_MOTIONS_END)
    {
        motions_pending = 0;
        base_motions_loaded = 1;

        if (saved_motion.key == -1)
        {
            if (motion_list->find_by_key(motion_set | (MOTION_ALTERNATE_IDLE << 16)))
            {
                uses_alternate_idle = 1;
                motion_step = g_alternate_idle_step;
            }

            motion_list->set_parameters(idle_motion_key(), MOTION_REPEAT, 0.0f, 0.0f, 0.0f,
                                         1.0f, -1.0f);
        }
        else
        {
            resume_saved_motion(this);
        }

        return 1;
    }

    return 0;
}

/**
 * @brief Make sure the actor has a motion list, moved by its root motion bone.
 * @param actor Actor to set up.
 */
static inline void attach_motion_list(FieldAnimatedActor* actor)
{
    if (!actor->motion_list)
    {
        actor->motion_list = new (0) FieldMotionList;
    }

    actor->motion_list->actor = actor;
    actor->root_motion_bone = lib_find_named_entry(actor->scene, g_motion_root_name);
    bind_motion_target(actor->motion_list, actor->root_motion_bone);
    actor->motion_list->flags = actor->saved_motion_flags;
}

/**
 * @brief Make sure the actor has an idle command list.
 * @param actor Actor to set up.
 */
static inline void attach_idle_commands(FieldAnimatedActor* actor)
{
    if (!actor->idle_commands)
    {
        actor->idle_commands = new (0) FieldIdleCommandList;
        actor->idle_commands->actor = actor;
    }
}

/** @brief Stand still, playing the idle motion. */
void FieldAnimatedActor::play_idle_motion()
{
    speed = 0.0f;

    if (motion_list)
    {
        motion_list->set_parameters(idle_motion_key(), MOTION_REPEAT, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
        FieldMotionList* list = motion_list;
        list->loop_count = MOTION_LOOPS_FOREVER;
        list->callback = 0;
        motion_list->flags |= MOTION_ROOT_MOTION;
    }
}

/**
 * @brief Copy another object and set up the animation.
 * @param other Object to copy.
 * @return One on success, otherwise zero.
 */
s32 FieldAnimatedActor::copy_from(void* other)
{
    if (!FieldShapedObject::copy_from(other))
    {
        return 0;
    }

    attach_motion_list(this);
    attach_idle_commands(this);
    return 1;
}

/**
 * @brief Unload the actor, remembering its current animation for the reload.
 * @param value Release mode; the release ring passes zero.
 */
void FieldAnimatedActor::unload(s32 value)
{
    FieldActor::unload(value);

    if (motion_list)
    {
        saved_motion_flags = motion_list->flags;
        FieldMotionNode* node = motion_list->current;

        if (node)
        {
            saved_motion = *node;
            saved_motion.clear_animation();
        }
        else
        {
            saved_motion.key = -1;
        }
    }

    delete idle_commands;
    idle_commands = 0;
    delete motion_list;
    motion_list = 0;
    root_motion_bone = 0;
}

/**
 * @brief Load the actor's model and set up its animation.
 * @param key Resource key, or -1.
 * @return One on success, otherwise zero.
 */
s32 FieldAnimatedActor::load_resource(s32 key)
{
    if (!FieldActor::load_resource(key))
    {
        return 0;
    }

    attach_motion_list(this);
    attach_idle_commands(this);
    return 1;
}

/** @brief Stop moving. */
void FieldAnimatedActor::stop_motion()
{
    FieldActor::stop_motion();
    facing = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    velocity = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    coast_speed = 0;
    speed = 0;
}

/**
 * @brief Find the step a request leads to from the current one.
 * @param request STEP_REQUEST_ value.
 * @param flags Receives the STEP_ flags of the way there.
 * @param unused Unused.
 * @param use_default Nonzero to take the step that normally follows when the request isn't listed.
 * @return The step, or null when there is none or it's the current one.
 */
const FieldMotionStep* FieldAnimatedActor::find_next_step(s32 request, u16* flags, s32 unused, s32 use_default)
{
    const FieldMotionStep* entries = motion_step;
    s32 i;

    for (i = 1; entries[i].id != MOTION_STEP_END; i++)
    {
        if (request == entries[i].id)
        {
            break;
        }
    }

    if (entries[i].id == MOTION_STEP_END)
    {
        if (use_default)
        {
            i = 0;
        }
        else
        {
            return 0;
        }
    }

    const FieldMotionStep* next = entries[i].next;
    *flags = entries[i].flags;

    if (motion_step == next)
    {
        return 0;
    }

    return next;
}

/**
 * @brief Get the running field script.
 * @return Field script.
 */
static inline FieldDisplayScript* field_script()
{
    return g_field_context_ref->context->script;
}

/**
 * @brief Length of a vector's x, y and z.
 * @param v Vector to measure.
 * @return The length.
 */
static inline float vector_length(const FieldVec4B& v)
{
    FieldVec4A out;
    vu0_length_xyz(&out, &v);
    return out.x;
}

/**
 * @brief Pick one of two things at random.
 * @return Zero or one.
 */
static inline s32 coin_toss()
{
    return resident_random_range(0, 0xFFF6) & 1;
}

/**
 * @brief Start the callback's step once the current motion has looped.
 * @param actor Actor to animate.
 * @param loops Loops to play first.
 */
static inline void queue_next_step(FieldAnimatedActor* actor, s32 loops)
{
    FieldMotionNode* node = actor->motion_list->current;

    if (node)
    {
        node->loop_count = loops;
        node->callback = &actor->step_callback;
    }
}

/**
 * @brief Get how fast to play the current motion; running motions are drawn for a speed of 2.
 * @param actor Actor to animate.
 * @param speed Walking speed, or zero when standing.
 * @return Frames per tick.
 */
static inline float playback_speed(const FieldAnimatedActor* actor, float speed)
{
    if (speed == 0.0f)
    {
        return 1.0f;
    }

    s32 motion_key = actor->motion_list->current ? actor->motion_list->current->key : -1;
    u8 motion = (u32)motion_key >> 16;

    if (motion != 0xFF && (motion & MOTION_RUN_BIT))
    {
        speed -= 1.0f;

        if (speed < MIN_RUN_PLAYBACK_SPEED)
        {
            speed = MIN_RUN_PLAYBACK_SPEED;
        }
    }

    return speed;
}

/**
 * @brief Play the walking animation for a velocity and get how far it moves the actor.
 * @param velocity Direction to walk in, with length 1 for walking and 2 for running.
 * @param mode Unused; the player's input passes one.
 * @return Distance the animation covers this frame.
 */
FieldVec4B FieldAnimatedActor::move_by_velocity(const FieldVec4B& velocity, s32 mode)
{
    u16 way_flags;
    s32 state;
    float blend_time;

    if (!motion_list)
    {
        return FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f);
    }

    if (velocity.x || velocity.y || velocity.z)
    {
        rotation_facing_direction(&velocity, &root_rotation, 0.0f);
    }

    if (move_state == MOVE_STATE_SCRIPTED)
    {
        FieldVec4B step = motion_list->advance_selected(0, 1.0f);
        FieldVec4B moved(0.0f, 0.0f, 0.0f, 0.0f);

        if (idle_start_flags & IDLE_START_ROOT_MOTION)
        {
            LibMatrix44Value rotation_matrix = lib_quaternion_to_matrix(reinterpret_cast<FieldVec4B&>(rotation));
            lib_transform_vector(&rotation_matrix, &step, &moved);
        }

        return moved;
    }

    float target_speed = vector_length(velocity);
    u16 request = 0;
    state = move_state;
    const FieldMotionStep* following = motion_step->next;
    bool turns = false;
    const FieldMotionStep* idle = idle_step();

    if (move_state != MOVE_STATE_TALKING)
    {
        if (target_speed == 0.0f)
        {
            if (!actor_flags_set(this, ACTOR_FLAG_NO_TURN_ANIMATION) && turn_duration != 0.0f && !g_field_context_ref->context->transition_active)
            {
                LibMatrix44Value rotation_matrix = lib_quaternion_to_matrix(reinterpret_cast<FieldVec4B&>(rotation));
                LibMatrix44Value target_rotation = lib_quaternion_to_matrix(turn_target);
                FieldVec4B forward(0.0f, 0.0f, 1.0f, 1.0f);
                FieldVec4B target_forward(0.0f, 0.0f, 1.0f, 1.0f);
                lib_transform_vector(&rotation_matrix, &forward, &forward);
                lib_transform_vector(&target_rotation, &target_forward, &target_forward);
                float heading = atan2f(forward.z, forward.x);
                float difference = heading - atan2f(target_forward.z, target_forward.x);
                difference = __s_abs(difference);

                if (difference < TURN_STEP_ANGLE)
                {
                    request |= STEP_REQUEST_STOP;
                }
                else
                {
                    state = MOVE_STATE_WALK;

                    if (following == idle)
                    {
                        request |= STEP_REQUEST_START;
                    }

                    turns = true;
                }
            }
            else
            {
                request |= STEP_REQUEST_STOP;
            }
        }
        else
        {
            if (target_speed > MAX_WALK_SPEED)
            {
                state = MOVE_STATE_RUN;
            }
            else
            {
                state = MOVE_STATE_WALK;
            }

            if (target_speed && following == idle)
            {
                request |= STEP_REQUEST_START;
            }

            update_movement_state(&state);
        }
    }
    else
    {
        state = MOVE_STATE_TALKING;

        if (coin_toss())
        {
            request |= STEP_REQUEST_TALK_A;
        }
        else
        {
            request |= STEP_REQUEST_TALK_B;
        }
    }

    if (!request)
    {
        request |= STEP_REQUEST_CONTINUE;
    }

    FieldKeyedCallback* pending = motion_list->current ? static_cast<FieldKeyedCallback*>(motion_list->current->callback) : 0;
    u32 current_key = 0xFFFF;
    u16 pending_request;

    if (pending)
    {
        current_key = pending->animation_key();
        pending_request = pending->step_request;
    }

    if (transform && (!following || !pending || (pending_request & (STEP_REQUEST_STOP | STEP_REQUEST_CONTINUE))))
    {
        const FieldMotionStep* next = find_next_step(request, &way_flags, state, 1);

        if (next)
        {
            u32 key = (state << 19) | (motion_set | (next->id << 16));

            if (key != current_key)
            {
                if (motion_list->current)
                {
                    motion_list->current->flags.repeat = 0;
                }

                blend_time = 0.0f;

                if ((way_flags & STEP_BLENDS) || turns ||
                    (following->id && move_state != state &&
                     (actor_kind != ACTOR_KIND_PLAYER || (actor_kind == ACTOR_KIND_PLAYER && !field_script()->event_active)) &&
                     !(actor_flags & ACTOR_FLAG_INSTANT_STATE_CHANGE)) ||
                    ((motion_step->flags & STEP_MOVES) && !(next->flags & STEP_MOVES)))
                {
                    blend_time = STEP_BLEND_TIME;
                }

                if (next->id == idle->id)
                {
                    state = MOVE_STATE_WALK;
                }

                step_callback.set(this, next, request, blend_time, state);

                if (way_flags & STEP_STARTS_NOW)
                {
                    // TODO: I guessed this pointer; passing the address directly swaps two instructions.
                    float* start_frame = &blend_time;
                    blend_time = -blend_time;
                    step_callback.on_notify(start_frame);
                    motion_list->restart_current(0);
                }
                else
                {
                    s32 loops = 1;

                    if (way_flags & STEP_LINGERS)
                    {
                        loops = resident_random_range(4, 10);
                    }

                    queue_next_step(this, loops);
                }
            }
        }
    }
    else if (request & STEP_REQUEST_START)
    {
        target_speed = 0.0f;
    }

    speed = target_speed;
    FieldVec4B moved = vector_ref(FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f));
    target_speed = playback_speed(this, target_speed);
    FieldVec4B step = motion_list->advance_selected(0, target_speed);

    if (!(__s_abs(step.z) < MIN_STEP_LENGTH))
    {
        if (speed == 0.0f)
        {
            // Nothing in the game sets coast_speed, so an actor stops at once instead of gliding.
            float ticks = g_frame_ticks;
            step.z = coast_speed = coast_speed - coast_speed / COAST_TIME * ticks;

            if (coast_speed < MIN_STEP_LENGTH)
            {
                coast_speed = 0.0f;
            }
        }

        LibMatrix44Value rotation_matrix = lib_quaternion_to_matrix(root_rotation);
        step.w = 1.0f;
        step.y = 0.0f;
        step.x = 0.0f;
        lib_transform_vector(&rotation_matrix, &step, &moved);
        moved.y = step.z * (velocity.y / speed);

        if (!(speed <= 0.0f))
        {
            facing = reinterpret_cast<const FieldVec4A&>(velocity);
        }
        else if (!(step.z < MIN_STEP_LENGTH))
        {
            facing = reinterpret_cast<FieldVec4A&>(moved);
        }
    }
    else if (!(speed <= 0.0f))
    {
        facing = reinterpret_cast<const FieldVec4A&>(velocity);
    }

    return moved;
}

/**
 * @brief Adjust the movement state for the ground; only the player does.
 * @param state MOVE_STATE_ value to change.
 */
void FieldAnimatedActor::update_movement_state(s32* state)
{
}

/** @brief Update the actor, its idle commands and its animation. */
void FieldAnimatedActor::update()
{
    FieldActor::update();

    if (idle_commands)
    {
        idle_commands->update_nodes();
    }

    if (motion_list)
    {
        motion_list->select_animation();
    }

    resume_saved_motion(this);
}

FieldAnimatedActor::~FieldAnimatedActor()
{
    delete idle_commands;
    idle_commands = 0;
    delete motion_list;
    motion_list = 0;
}

/** @brief Start with no motion list and set FIELD_TYPE_ANIMATED. */
FieldAnimatedActor::FieldAnimatedActor()
{
    motion_list = 0;
    idle_commands = 0;
    speed = 0.0f;
    coast_speed = 0;
    root_rotation = FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f);
    motion_step = g_idle_step;
    move_state = MOVE_STATE_WALK;
    root_motion_bone = 0;
    uses_alternate_idle = 0;
    motions_pending = 1;
    base_motions_loaded = 0;
    idle_start_flags = 0;
    next_load_index = 0;
    saved_motion_flags = MOTION_ROOT_MOTION;

    attach_idle_commands(this);

    set_type_bits(FIELD_TYPE_ANIMATED);
}

/**
 * @brief Run the event a button press starts where the actor stands. Only the player has any.
 * @return Always zero.
 */
s32 FieldActor::run_button_event()
{
    return 0;
}

/**
 * @brief Default move query: report no free move and no actor touched.
 * @param channel Unused.
 * @param other Unused.
 * @param position Unused.
 * @param offset Unused.
 * @param out Unused.
 * @param target Receives null.
 * @return Always zero.
 */
s32 FieldActor::query_move(FieldShapeChannel* channel, FieldShapeResource* other, const FieldVec4A* position,
                                    const FieldVec4A* offset, FieldVec4A* out, FieldActor** target)
{
    *target = 0;
    return 0;
}

/**
 * @brief Start following the motion track. This class can't, so it does nothing.
 * @param flags TRACK_UPDATE_ bits.
 * @param lean_scale How far a character leans into turns.
 */
void FieldActor::start_track_mode(u8 flags, float lean_scale)
{
}

/**
 * @brief Test whether the actor is moving.
 * @return True when the displacement is nonzero.
 */
bool FieldActor::is_moving() const
{
    return displacement.x != 0.0f || displacement.y != 0.0f || displacement.z != 0.0f;
}

/** @brief Release the queued commands and clear the delay before the next one. */
void FieldActor::clear_commands()
{
    commands.release_nodes();
    commands.delay = 0;
}
