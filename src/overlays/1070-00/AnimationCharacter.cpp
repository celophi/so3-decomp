#include "angle.h"
#include "main/resident_data.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/AnimationCharacter.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1070-00/debug_build.h"
#include "sdk/main/libm_guess_0013F3E0.h"

extern const char g_animation_character_cpp_name[];
/** "POS", the bone that carries the root motion channel. */
extern const char g_motion_root_name[];

#define MOTIONS_PER_FRAME 4
#define TURN_STEP_ANGLE (PI / 4.0f)
#define MAX_WALK_SPEED 1.25f
#define MIN_RUN_PLAYBACK_SPEED 0.5f
#define STEP_BLEND_TIME 8.0f
#define COAST_TIME 8.0f
#define MIN_STEP_LENGTH 0.001f
#define MOTION_STATE_SHIFT 19
#define NO_MOTION 0xFF
#define NO_PENDING_KEY 0xFFFF
#define COIN_TOSS_RANGE 0xFFF6
#define MIN_LINGER_LOOPS 4
#define END_LINGER_LOOPS 10
#define MOVED_TOO_FAR_LENGTH 100.0f

/**
 * @brief Build the animation key of a step's motion.
 * @param actor Actor to animate.
 * @param state MOVE_STATE_ value, which picks the set of eight motions.
 * @param step Motion step.
 * @return Animation key.
 */
static inline u32 step_motion_key(const FieldAnimatedActor* actor, u32 state, const FieldMotionStep* step)
{
    return (state << MOTION_STATE_SHIFT) | (((u32)step->id << 16) | actor->motion_set);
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
        if (motion_list->load_animation(motion_key(*entry)))
        {
            count++;
        }
    }

    next_load_index = index;

    if (g_base_motions[index] == BASE_MOTIONS_END)
    {
        if (motion_list->find_by_key(motion_key(MOTION_ALTERNATE_IDLE)))
        {
            uses_alternate_idle = 1;
            motion_step = g_alternate_idle_step;
        }

        motions_pending = 0;
        base_motions_loaded = 1;

        if (saved_motion.key == -1)
        {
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
 * @brief Make sure the actor has a motion list, moved by its root motion bone.
 * @param actor Actor to set up.
 * @return False when the list can't be allocated.
 */
static inline bool attach_motion_list(FieldAnimatedActor* actor)
{
    if (!actor->motion_list)
    {
        actor->motion_list = new (308, g_animation_character_cpp_name) FieldMotionList;
    }

    if (!actor->motion_list)
    {
        debug_report_error(311, g_animation_character_cpp_name, 0xA077, 0, 0, 0, 0);
        return false;
    }

    actor->motion_list->actor = actor;
    actor->root_motion_bone = lib_find_named_entry(actor->scene, g_motion_root_name);
    bind_motion_target(actor->motion_list, actor->root_motion_bone);
    actor->motion_list->flags = actor->saved_motion_flags;
    return true;
}

/**
 * @brief Make sure the actor has an idle command list.
 * @param actor Actor to set up.
 * @return False when the list can't be allocated.
 */
static inline bool attach_idle_commands(FieldAnimatedActor* actor)
{
    if (!actor->idle_commands)
    {
        actor->idle_commands = new (329, g_animation_character_cpp_name) FieldIdleCommandList;

        if (!actor->idle_commands)
        {
            debug_report_error(332, g_animation_character_cpp_name, 0xA086, 0, 0, 0, 0);
            return false;
        }

        actor->idle_commands->actor = actor;
    }

    return true;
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

    if (!attach_motion_list(this))
    {
        return 0;
    }

    if (!attach_idle_commands(this))
    {
        return 0;
    }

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

    if (!attach_motion_list(this))
    {
        return 0;
    }

    if (!attach_idle_commands(this))
    {
        return 0;
    }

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
 * @brief Add a debug warning with two float values, cut to whole numbers.
 * @param warning FIELD_WARNING_ value.
 * @param first First value.
 * @param second Second value.
 */
static inline void warn_values(u32 warning, const float& first, const float& second)
{
    FieldDebugState* debug = g_field_context_ref->context->debug_state;

    debug_warn(debug, warning, (u32)first, (u32)second);
}

/**
 * @brief Pick one of two things at random.
 * @return Zero or one.
 */
static inline s32 coin_toss()
{
    return resident_random_range(0, COIN_TOSS_RANGE) & 1;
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

    if (motion != NO_MOTION && (motion & MOTION_RUN_BIT))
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
 * @brief Start the callback's step now, or once the current motion has looped.
 * @param actor Actor to animate.
 * @param way_flags STEP_ flags of the way to the step.
 * @param blend_time Time to blend from the current motion; starting now makes it negative.
 */
static inline void start_or_queue_step(FieldAnimatedActor* actor, u16 way_flags, float& blend_time)
{
    if (way_flags & STEP_STARTS_NOW)
    {
        // TODO: I guessed this pointer; passing the address directly swaps two instructions.
        float* start_frame = &blend_time;
        blend_time = -blend_time;
        actor->step_callback.on_notify(start_frame);
        actor->motion_list->finish_current(0);
    }
    else
    {
        s32 loops = 1;

        if (way_flags & STEP_LINGERS)
        {
            loops = resident_random_range(MIN_LINGER_LOOPS, END_LINGER_LOOPS);
        }

        queue_next_step(actor, loops);
    }
}

/**
 * @brief Get the callback waiting for the current motion to end.
 * @param actor Actor to test.
 * @return The callback, or null when there is none.
 */
static inline FieldKeyedCallback* pending_callback(const FieldAnimatedActor* actor)
{
    FieldMotionNode* node = actor->motion_list->current;
    return node ? static_cast<FieldKeyedCallback*>(node->callback) : 0;
}

/**
 * @brief Slow down a gliding actor; nothing sets coast_speed, so actors really stop at once.
 * @param actor Actor to slow down.
 * @param distance Receives the distance the actor glides this frame.
 */
static inline void coast(FieldAnimatedActor* actor, float& distance)
{
    actor->coast_speed -= actor->coast_speed / COAST_TIME * field_frame_ticks();
    distance = actor->coast_speed;

    if (actor->coast_speed < MIN_STEP_LENGTH)
    {
        actor->coast_speed = 0.0f;
    }
}

/**
 * @brief Play the walking animation for a velocity and get how far it moves the actor.
 * @param velocity Direction to walk in, with length 1 for walking and 2 for running.
 * @param mode Unused; the player's input passes one.
 * @return Distance the animation covers this frame.
 */
FieldVec4B FieldAnimatedActor::move_by_velocity(const FieldVec4B& velocity, s32 mode)
{
    s32 state;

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

    float target_speed = field_vector_length(velocity);
    u16 request = 0;
    state = move_state;
    const FieldMotionStep* following = motion_step->next;
    bool turns = false;
    const FieldMotionStep* idle = idle_step();

    // What the actor wants to do next
    if (move_state != MOVE_STATE_TALKING)
    {
        if (target_speed == 0.0f)
        {
            // Turning on the spot only needs steps when it's far enough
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

    // Go on to the next step, unless one that starts or talks is still waiting
    FieldKeyedCallback* pending = pending_callback(this);
    u32 current_key = NO_PENDING_KEY;
    u16 pending_request;

    if (pending)
    {
        current_key = pending->animation_key();
        pending_request = pending->step_request;
    }

    if (transform && (!following || !pending || (pending_request & (STEP_REQUEST_STOP | STEP_REQUEST_CONTINUE))))
    {
        u16 way_flags;
        const FieldMotionStep* next = find_next_step(request, &way_flags, state, 1);

        if (next)
        {
            u32 key = (state << MOTION_STATE_SHIFT) | motion_key(next->id);

            if (key != current_key)
            {
                if (motion_list->current)
                {
                    motion_list->current->flags.repeat = 0;
                }

                float blend_time = 0.0f;

                if ((way_flags & STEP_BLENDS) || turns ||
                    (following->id && move_state != state &&
                     !(type_flags & FIELD_TYPE_PLAYER) && !(actor_flags & ACTOR_FLAG_INSTANT_STATE_CHANGE)) ||
                    ((motion_step->flags & STEP_MOVES) && !(next->flags & STEP_MOVES)))
                {
                    blend_time = STEP_BLEND_TIME;
                }

                if (next->id == idle->id)
                {
                    state = MOVE_STATE_WALK;
                }

                step_callback.set(this, next, request, blend_time, state);
                start_or_queue_step(this, way_flags, blend_time);
            }
        }
    }
    else if (request & STEP_REQUEST_START)
    {
        target_speed = 0.0f;
    }

    // How far the motion moves the actor this frame
    speed = target_speed;
    FieldVec4B moved = vector_ref(FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f));
    FieldVec4B step = motion_list->advance_selected(0, playback_speed(this, target_speed));

    if (__s_abs(step.z) >= MIN_STEP_LENGTH)
    {
        if (speed == 0.0f)
        {
            coast(this, step.z);
        }

        LibMatrix44Value rotation_matrix = lib_quaternion_to_matrix(root_rotation);
        step.w = 1.0f;
        step.y = 0.0f;
        step.x = 0.0f;
        lib_transform_vector(&rotation_matrix, &step, &moved);
        moved.y = step.z * (velocity.y / speed);

        if (field_vector_length(moved) > MOVED_TOO_FAR_LENGTH)
        {
            warn_values(FIELD_WARNING_MOVED_TOO_FAR_Z_AND_STEP, moved.z, step.z);
            warn_values(FIELD_WARNING_MOVED_TOO_FAR_X_AND_Y, moved.x, moved.y);
        }

        if (speed > 0.0f)
        {
            facing = velocity;
        }
        else if (step.z >= MIN_STEP_LENGTH)
        {
            facing = moved;
        }
    }
    else if (speed > 0.0f)
    {
        facing = velocity;
    }

    return moved;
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
