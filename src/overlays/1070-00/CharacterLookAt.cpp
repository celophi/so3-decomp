#include "overlays/1067-00/CharacterLookAt.h"
#include "overlays/lib/texture_scroll_channel.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/lib/animation.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/lib/model.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/vector_inlines.h"
#include "vu0.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/heap_probe.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/model_entries.h"

#define NOD_UP_TIME 10.0f
#define NOD_DOWN_TIME 25.0f
#define NOD_BACK_TIME 40.0f
#define NOD_DOWN_SPEED 3.1f
#define NOD_BACK_SPEED 2.733f
#define NOD_TIME_LIMIT 50.0f

#define SHAKE_OUT_TIME 10.0f
#define SHAKE_ACROSS_TIME 30.0f
#define SHAKE_BACK_TIME 50.0f
#define SHAKE_END_TIME 60.0f
#define SHAKE_SPEED 5.0f

#define MIN_LOOK_DISTANCE 20.0f
#define SHOULDER_MARGIN 0.15f
#define LOOK_AHEAD 100.0f
#define LOOK_AWAY_SIDE 80.0f
#define GESTURE_LOOK_AHEAD 50.0f
#define LOOK_TURN_STEP 0.1f
#define HEAD_TURN_SHARE 0.9f
#define SPINE_TURN_SHARE 0.4f

#define RIGHT_EYE_UV 2
#define LEFT_EYE_UV 4
#define EYE_CELLS_PER_ROW 3
#define EYE_CELL_SHUT 2
#define EYELID_STEP 20.0f
#define EYELID_SHUT_WEIGHT 100.0f
#define BLINK_SHUT_TIME -100.0f
#define BLINK_END_TIME -200.0f
#define BLINK_WAIT_BASE 5
#define BLINK_WAIT_STEP 10
#define BLINK_WAIT_LIMIT_BASE 60
#define BLINK_WAIT_LIMIT_STEP 200

/**
 * @brief Measure the vector's xyz length.
 * @param v Vector to measure.
 * @return Length.
 */
static inline float field_length(const FieldVec4B& v)
{
    FieldVec4A out;
    vu0_length_xyz(&out, &v);
    return out.x;
}

/**
 * @brief Measure how far a direction is from pointing straight sideways.
 * @param x Sideways part of the direction, in the actor's space.
 * @param z Forward part.
 * @return Angle in radians, or zero for a direction with no sideways part.
 */
static inline float angle_from_side(float x, float z)
{
    if (x != 0.0f)
    {
        return atanf(z / x);
    }

    return 0.0f;
}

/**
 * @brief Read a transform's position.
 * @param position Receives the position.
 * @param transform Transform to read.
 */
static inline void field_transform_translation(FieldVec4B* position, const LibTransform* transform)
{
    position->x = matrix_row_vector(transform->base_transform, 0).w;
    position->y = matrix_row_vector(transform->base_transform, 1).w;
    position->z = matrix_row_vector(transform->base_transform, 2).w;
    position->w = 1.0f;
}

/**
 * @brief Find the point the actor looks at.
 * @param look Look-at helper.
 * @param kind LookAtKinds value.
 * @param target Receives the point.
 * @param active Cleared when there is nothing to look at.
 */
static inline void find_look_target(const FieldLookAtState* look, u8 kind, FieldVec4B& target, bool& active)
{
    if (kind == LOOK_AT_OFF)
    {
        active = false;
    }
    // TODO: I found nothing that sets target_object or this flag, so I think it is left over.
    else if ((look->flags & LOOK_AT_OBJECT) && look->target_object)
    {
        target.set(look->target_object->position);
        target.y += look->target_height;
    }
    else if (look->flags & LOOK_AT_CAMERA)
    {
        FieldCamera* camera = g_field_context_ref->context->camera;

        if (look->target_id == LOOK_AT_CAMERA_POSITION)
        {
            target.set(camera->motion.current_position);
        }
        else
        {
            target.set(camera->focus.current_position);
        }
    }
    else
    {
        FieldObject* object =
            g_field_context_ref->context->object_manager->find_object_by_id(look->target_id, -1);

        if (!object)
        {
            active = false;
        }
        else if (object->type_flags & FIELD_TYPE_CHARACTER)
        {
            FieldCharacterActor* character = static_cast<FieldCharacterActor*>(object);

            if (!get_look_at_head(character))
            {
                active = false;
            }
            else
            {
                FieldExtraMatrixTransform* other = get_look_at_head(character);

                // TODO: turn_head updates a head whose matrix isn't ready, this one a head whose matrix is; looks like an original bug.
                if (other->matrix_ready)
                {
                    other->update_transform_matrix();
                }

                field_transform_position(other, &target);
            }
        }
        else
        {
            target.set(object->position);
        }
    }
}

/**
 * @brief Advance a nod or shake by a frame.
 * @param look Look-at helper.
 * @param gesture LookAtGestures value, or zero.
 * @param offset Moved by the gesture.
 */
static inline void step_gesture(FieldLookAtState* look, u8 gesture, FieldVec4B& offset)
{
    float step = look->gesture_speed * field_ticks();

    switch (gesture)
    {
    case LOOK_GESTURE_NOD:
        if (look->gesture_time < NOD_TIME_LIMIT)
        {
            look->gesture_time += step;
        }

        if (look->gesture_time < NOD_UP_TIME)
        {
            look->gesture_offset += step;
        }
        else if (look->gesture_time < NOD_DOWN_TIME)
        {
            look->gesture_offset -= NOD_DOWN_SPEED * step;
        }
        else if (look->gesture_time < NOD_BACK_TIME)
        {
            look->gesture_offset += NOD_BACK_SPEED * step;
        }
        else
        {
            look->gesture_offset = 0.0f;
            look->mode &= LOOK_AT_KIND_MASK;
        }

        offset.y += look->gesture_offset * field_ticks();
        break;

    case LOOK_GESTURE_SHAKE:
        if (look->gesture_time < SHAKE_END_TIME)
        {
            look->gesture_time += step;
        }

        if (look->gesture_time < SHAKE_OUT_TIME || (look->gesture_time >= SHAKE_ACROSS_TIME && look->gesture_time < SHAKE_BACK_TIME))
        {
            if (!look->shake_rising)
            {
                look->shake_rising = 1;
                look->shake_falling = 0;
            }

            look->gesture_offset += SHAKE_SPEED * step;
        }
        else if (look->gesture_time < SHAKE_END_TIME)
        {
            if (!look->shake_falling)
            {
                look->shake_falling = 1;
                look->shake_rising = 0;
            }

            look->gesture_offset -= SHAKE_SPEED * step;
        }
        else
        {
            look->gesture_offset = 0.0f;
            look->mode &= LOOK_AT_KIND_MASK;
        }

        offset.x += look->gesture_offset * field_ticks();
        break;
    }
}

/**
 * @brief Measure how far a direction is from pointing straight sideways, in front or behind.
 * @param x Sideways part of the direction, in the actor's space.
 * @param z Forward part.
 * @return Angle in radians.
 */
static inline float shoulder_angle(float x, float z)
{
    float angle = angle_from_side(x, z);
    angle = __s_abs(angle);
    return angle;
}

/**
 * @brief Start or stop following a target as it crosses the shoulder line.
 * @param look Look-at helper.
 * @param target Target in the actor's space.
 */
static inline void update_tracking(FieldLookAtState* look, const FieldVec4B& target)
{
    float z = target.z;

    if (z <= 0.0f)
    {
        if (look->tracking && shoulder_angle(target.x, z) > SHOULDER_MARGIN)
        {
            look->tracking = 0;
        }
    }
    else if (!look->tracking && shoulder_angle(target.x, z) > SHOULDER_MARGIN)
    {
        look->tracking = 1;
    }
}

/** @brief Turn the head and spine by a frame. */
void FieldLookAtState::turn_head()
{
    if (!this->head)
    {
        return;
    }

    if (!actor->is_active())
    {
        return;
    }

    if (g_frame_ticks == 0.0f)
    {
        return;
    }

    bool active = true;
    u8 kind = mode & LOOK_AT_KIND_MASK;
    u8 gesture = mode >> LOOK_GESTURE_SHIFT & 0xF;
    FieldVec4B target;

    find_look_target(this, kind, target, active);
    FieldVec4B offset(0.0f, 0.0f, 0.0f, 1.0f);
    step_gesture(this, gesture, offset);

    LibMatrix44Value rotation;
    FieldVec4B quaternion;
    lib_quaternion_from_euler(&quaternion, &FieldVec4B(this->look_direction.x, 0.0f, this->look_direction.z, 1.0f).x);
    vu0_start_microprogram_720_vf5(&quaternion);
    matrix_row_vector(rotation, 3).x = 0.0f;
    matrix_row_vector(rotation, 3).y = 0.0f;
    matrix_row_vector(rotation, 3).z = 0.0f;
    matrix_row_vector(rotation, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(&rotation);
    lib_transform_vector(&rotation, &offset, &offset);
    FieldVec4B goal(0.0f, 0.0f, 0.0f, 1.0f);
    FieldVec4B work;

    if (active)
    {
        if (!this->head->matrix_ready)
        {
            this->head->update_transform_matrix();
        }

        field_transform_translation(&work, this->head);
        field_mark_moved(this->head);
        target -= work;
        float distance = field_length(target);

        if (distance > max_distance || distance < MIN_LOOK_DISTANCE)
        {
            goal.z += LOOK_AHEAD;
        }
        else
        {
            LibMatrix44Value orientation = lib_quaternion_to_matrix(reinterpret_cast<const FieldVec4B&>(actor->rotation));
            vu0_start_microprogram_2d0_vf1_vf4(&orientation);
            vu0_wait_microprogram();
            vu0_store_vf1_vf4(&orientation);
            lib_transform_vector(&orientation, &target, &target);
            update_tracking(this, target);

            if (this->tracking)
            {
                if (kind == LOOK_AT_AWAY)
                {
                    if (target.x < 0.0f)
                    {
                        goal.x += LOOK_AWAY_SIDE;
                        goal.z += LOOK_AHEAD;
                    }
                    else
                    {
                        goal.x -= LOOK_AWAY_SIDE;
                        goal.z += LOOK_AHEAD;
                    }
                }
                else
                {
                    goal += target;
                }
            }
            else
            {
                goal.z += LOOK_AHEAD;
            }
        }

        goal *= -1.0f;
        goal.w = 1.0f;
    }
    else
    {
        goal.z += LOOK_AHEAD;
        this->tracking = 0;
    }

    FieldVec4B angles(goal);
    lib_normalize4(&goal.x);
    // TODO: this step is too big when the target is straight to the side, so the head shakes; looks like an original bug.
    work = goal - this->spine_angles;
    work *= this->turn_speed * (LOOK_TURN_STEP / field_length(work));
    goal = this->spine_angles + work;
    this->look_direction.set(goal);
    goal.z = 0.0f;
    this->spine_angles.set(goal);
    lib_normalize4(&angles.x);
    angles *= GESTURE_LOOK_AHEAD;
    angles += offset;
    lib_normalize4(&angles.x);
    work = angles - this->head_angles;
    work *= this->turn_speed * (LOOK_TURN_STEP / field_length(work));
    angles = this->head_angles + work;
    angles.z = 0.0f;
    this->head_angles.set(angles);

    if (!(this->flags & LOOK_AT_USE_SPINE) || !this->spine)
    {
        this->head->set_look_rotation(&angles.x);

        if (this->spine)
        {
            this->spine->set_look_rotation(&FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f).x);
        }
    }
    else
    {
        FieldVec4B turn(angles);
        turn.x *= HEAD_TURN_SHARE;
        this->head->set_look_rotation(&turn.x);
        turn.set(goal);
        turn.y = 0.0f;
        turn.x *= SPINE_TURN_SHARE;
        this->spine->set_look_rotation(&turn.x);
    }
}

/**
 * @brief Set what the actor looks at and how.
 * @param target_id Object ID, or a LookAtCameraPoints value with LOOK_AT_CAMERA; -1 keeps the current one.
 * @param mode LookAtKinds value in the low nibble, LookAtGestures value in the high one.
 * @param flags LookAtFlags bits.
 * @param reach Farthest distance to a target the actor looks at.
 * @param turn_rate Speed the head turns at.
 * @param gesture_rate Speed of the nod or shake.
 */
void FieldLookAtState::apply_look_at_settings(s32 target_id, u8 mode, u8 flags, float reach, float turn_rate,
                                            float gesture_rate)
{
    if ((this->flags & LOOK_AT_USE_SPINE) != (flags & LOOK_AT_USE_SPINE))
    {
        spine_angles.set(FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f));
    }

    if ((mode & LOOK_AT_KIND_MASK) != LOOK_AT_KEEP_KIND)
    {
        this->mode = mode;

        if (target_id >= 0)
        {
            this->target_id = target_id;
        }
    }
    else
    {
        this->mode = (this->mode & LOOK_AT_KIND_MASK) | (mode & LOOK_GESTURE_MASK);
    }

    this->flags = flags;
    max_distance = reach;
    gesture_time = 0;
    gesture_offset = 0;
    turn_speed = turn_rate;
    gesture_speed = gesture_rate;
    tracking = 0;
    shake_rising = 0;
    shake_falling = 0;
}

extern const char g_look_head_bone_name[];
extern const char g_look_spine_bone_name[];
extern const char g_look_neck_bone_name[];

/**
 * @brief Bind to an actor and find its head and spine; the neck stands in for a missing spine.
 * @param actor Actor to bind to.
 */
void FieldLookAtState::bind_to_actor(FieldAnimatedActor* actor)
{
    target_object = 0;
    this->actor = actor;
    LibEntryManager* entries = static_cast<LibEntryManager*>(this->actor->scene);
    head = static_cast<FieldExtraMatrixTransform*>(lib_find_named_entry(entries, g_look_head_bone_name));
    spine = static_cast<FieldExtraMatrixTransform*>(lib_find_named_entry(entries, g_look_spine_bone_name));

    if (!spine)
    {
        spine = static_cast<FieldExtraMatrixTransform*>(lib_find_named_entry(entries, g_look_neck_bone_name));
    }
}

/**
 * @brief Set one part of an eye's texture offset on a face model.
 * @param model Face model.
 * @param eye FieldEyeSides value.
 * @param axis Zero for x, one for y.
 * @param value New offset.
 */
static inline void set_eye_offset(LibModel* model, s32 eye, s32 axis, float value)
{
    if (eye != EYE_RIGHT)
    {
        model->uv_offsets[LEFT_EYE_UV + axis] = value;
    }
    else
    {
        model->uv_offsets[RIGHT_EYE_UV + axis] = value;
    }
}

/**
 * @brief Move both eyes' gaze over a number of frames.
 * @param left_x Left eye's x goal.
 * @param left_y Left eye's y goal.
 * @param right_x Right eye's x goal.
 * @param right_y Right eye's y goal.
 * @param frames Frames to take, or zero to move at once.
 */
void FieldActorEyes::move_gaze(float left_x, float left_y, float right_x, float right_y, float frames)
{
    if (!this->model && !uv_offset && !eye1_scroll && !eye2_scroll)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_EYES_TO_MOVE, 0, 0);
        return;
    }

    gaze[EYE_LEFT].w = frames;
    gaze[EYE_RIGHT].w = frames;
    gaze_rates[EYE_RIGHT].z = right_x;
    gaze_rates[EYE_RIGHT].w = right_y;
    gaze_rates[EYE_LEFT].z = left_x;
    gaze_rates[EYE_LEFT].w = left_y;

    if (frames == 0.0f)
    {
        gaze[EYE_RIGHT].x = right_x;
        gaze[EYE_RIGHT].y = right_y;
        gaze[EYE_LEFT].x = left_x;
        gaze[EYE_LEFT].y = left_y;

        if (this->model)
        {
            for (s32 i = 0; i < EYE_COUNT; i++)
            {
                set_eye_offset(this->model, i, 0, gaze[i].x);
                set_eye_offset(this->model, i, 1, gaze[i].y);
            }
        }
        else if (uv_offset)
        {
            uv_offset->set_offset(gaze[EYE_RIGHT]);
        }
        else
        {
            // TODO: the eyes are the wrong way round here, looks like an original bug. advance_frame corrects them, except an eye that looks straight ahead.
            LibTextureScrollChannel* eye1 = eye1_scroll;

            if (eye1)
            {
                eye1->x_offset = right_x;
                eye1->y_offset = right_y;
            }

            LibTextureScrollChannel* eye2 = eye2_scroll;

            if (eye2)
            {
                eye2->x_offset = left_x;
                eye2->y_offset = left_y;
            }
        }
    }
    else
    {
        gaze_rates[EYE_RIGHT].x = (right_x - gaze[EYE_RIGHT].x) / frames;
        gaze_rates[EYE_RIGHT].y = (right_y - gaze[EYE_RIGHT].y) / frames;
        gaze_rates[EYE_LEFT].x = (left_x - gaze[EYE_LEFT].x) / frames;
        gaze_rates[EYE_LEFT].y = (left_y - gaze[EYE_LEFT].y) / frames;
    }
}

/**
 * @brief Set the eye mode.
 * @param rate Eyelid speed, or zero for the normal one.
 * @param target Eyelid weight, or picture, that the manual mode holds.
 * @param mode New FieldEyeModes value.
 */
void FieldActorEyes::set_mode(float rate, float target, s32 mode)
{
    blink_rate = rate == 0.0f ? 1.0f : rate;
    eyelid_goal = target;

    if (this->mode == EYE_MODE_MANUAL)
    {
        blink_timer = -eyelid_weight;
    }

    if (this->mode != EYE_MODE_MANUAL || mode != EYE_MODE_CLOSED)
    {
        if (mode == EYE_MODE_OPEN || mode >= EYE_MODE_CLOSED)
        {
            blink_timer = 0.0f;
        }
    }

    this->mode = mode;
}

/**
 * @brief Store a texture's offset in whole texels.
 * @param target Channel to update.
 * @param x Horizontal offset.
 * @param y Vertical offset.
 */
static inline void field_set_offset(LibTextureScrollChannel* target, s32 x, s32 y)
{
    target->x_offset = x;
    target->y_offset = y;
}

/**
 * @brief Move an eye's gaze by a frame.
 * @param gaze Gaze to move.
 * @param rate Its change per frame and its goal.
 */
static inline void step_gaze(FieldVec4A& gaze, const FieldVec4A& rate)
{
    if (gaze.w > 0.0f)
    {
        gaze.w -= g_frame_ticks;

        if (gaze.w <= 0.0f)
        {
            gaze.w = 0.0f;
            gaze.x = rate.z;
            gaze.y = rate.w;
        }
        else
        {
            gaze.x += rate.x * g_frame_ticks;
            gaze.y += rate.y * g_frame_ticks;
        }
    }
}

/**
 * @brief Move the eyelid morph by a frame.
 * @param eyes Eyes to update.
 */
static inline void step_eyelid(FieldActorEyes* eyes)
{
    if (eyes->blink_timer < 0.0f)
    {
        float weight;
        eyes->blink_timer -= eyes->blink_rate * (EYELID_STEP * g_frame_ticks);

        if (eyes->blink_timer <= BLINK_END_TIME)
        {
            lib_morph_target_set_weight(eyes->morph, 0.0f);

            // TODO: the second sign is the other way round for the picture eyelids below, so the waits differ a little; looks like an original bug.
            eyes->blink_timer = resident_random_range((EYE_MODE_CLOSED - eyes->mode) * BLINK_WAIT_STEP + BLINK_WAIT_BASE,
                                                      (eyes->mode - EYE_MODE_CLOSED) * BLINK_WAIT_LIMIT_STEP + BLINK_WAIT_LIMIT_BASE);
        }
        else
        {
            if (eyes->mode == EYE_MODE_MANUAL)
            {
                eyes->blink_timer = BLINK_SHUT_TIME;
                weight = eyes->eyelid_weight;

                if (weight < eyes->eyelid_goal)
                {
                    weight += eyes->blink_rate * (EYELID_STEP * g_frame_ticks);

                    if (weight > eyes->eyelid_goal)
                    {
                        weight = eyes->eyelid_goal;
                    }
                }
                else if (weight > eyes->eyelid_goal)
                {
                    weight -= eyes->blink_rate * (EYELID_STEP * g_frame_ticks);

                    if (weight < eyes->eyelid_goal)
                    {
                        weight = eyes->eyelid_goal;
                    }
                }
            }
            else if (eyes->blink_timer > BLINK_SHUT_TIME)
            {
                if (eyes->mode == EYE_MODE_OPEN)
                {
                    weight = EYELID_SHUT_WEIGHT - -1.0f * eyes->blink_timer;
                }
                else
                {
                    weight = -1.0f * eyes->blink_timer;
                }
            }
            else
            {
                if (eyes->mode == EYE_MODE_CLOSED || eyes->mode == EYE_MODE_OPEN)
                {
                    eyes->blink_timer = BLINK_SHUT_TIME;
                }

                if (eyes->mode == EYE_MODE_OPEN)
                {
                    weight = 0.0f;
                }
                else
                {
                    weight = -BLINK_END_TIME + eyes->blink_timer;
                }
            }

            lib_morph_target_set_weight(eyes->morph, weight);
            eyes->eyelid_weight = weight;
        }
    }
    else
    {
        eyes->blink_timer -= g_frame_ticks;
    }
}

/**
 * @brief Show the eyelid picture for this frame.
 * @param eyes Eyes to update.
 */
static inline void step_eye_cell(FieldActorEyes* eyes)
{
    const LibImageSequenceHeader* sequence = eyes->cells->sequence;
    u8 cell;

    switch (eyes->mode)
    {
    case EYE_MODE_OPEN:
        cell = eyes->eye_row * EYE_CELLS_PER_ROW;
        break;

    case EYE_MODE_CLOSED:
        cell = eyes->eye_row * EYE_CELLS_PER_ROW + EYE_CELL_SHUT;
        break;

    case EYE_MODE_MANUAL:
        cell = eyes->eyelid_goal;

        if (cell >= EYE_CELLS_PER_ROW)
        {
            cell = EYE_CELL_SHUT;
        }

        break;

    default:
        if (eyes->blink_timer > 0.0f)
        {
            eyes->blink_timer -= g_frame_ticks;

            if (eyes->blink_timer <= 0.0f)
            {
                eyes->blink_timer = 0.0f;
            }

            eyes->blink_frame = 0;
        }
        else if (eyes->blink_timer > BLINK_SHUT_TIME)
        {
            eyes->blink_frame++;

            if (eyes->blink_frame >= EYE_CELLS_PER_ROW)
            {
                eyes->blink_frame--;
                eyes->blink_timer = BLINK_SHUT_TIME;
            }
        }
        else
        {
            eyes->blink_frame--;

            if (eyes->blink_frame == 0)
            {
                eyes->blink_timer = resident_random_range((EYE_MODE_CLOSED - eyes->mode) * BLINK_WAIT_STEP + BLINK_WAIT_BASE,
                                                          (EYE_MODE_CLOSED - eyes->mode) * BLINK_WAIT_LIMIT_STEP + BLINK_WAIT_LIMIT_BASE);
            }
        }

        cell = eyes->eye_row * EYE_CELLS_PER_ROW + eyes->blink_frame;

        if (cell >= sequence->entry_count)
        {
            cell = 0;
        }

        break;
    }

    eyes->cells->frame = cell;
}

/** @brief Advance the gaze and the eyelids by a frame. */
void FieldActorEyes::advance_frame()
{
    for (s32 i = 0; i < EYE_COUNT; i++)
    {
        step_gaze(gaze[i], gaze_rates[i]);

        // TODO: this also skips the last step back to the middle, so the eyes stop just short of it; looks like an original bug.
        if (gaze[i].x == 0.0f && gaze[i].y == 0.0f)
        {
            continue;
        }

        if (this->model)
        {
            set_eye_offset(this->model, i, 0, gaze[i].x);
            set_eye_offset(this->model, i, 1, gaze[i].y);
        }
        else if (uv_offset)
        {
            if (i == EYE_RIGHT)
            {
                uv_offset->set_offset(gaze[i]);
            }
        }
        else
        {
            if (eye2_scroll && i == EYE_RIGHT)
            {
                field_set_offset(eye2_scroll, gaze[i].x, gaze[i].y);
            }

            if (eye1_scroll && i == EYE_LEFT)
            {
                field_set_offset(eye1_scroll, gaze[i].x, gaze[i].y);
            }
        }
    }

    LibImageSequenceChannel* channel = gaze_cells;

    if (channel && gaze_cell && gaze_cell < channel->sequence->entry_count)
    {
        channel->frame = gaze_cell;
    }

    if (morph && mode != EYE_MODE_FROZEN)
    {
        step_eyelid(this);
    }

    if (cells)
    {
        step_eye_cell(this);
    }
}

/**
 * @brief Start with the eyes blinking and looking ahead.
 * @param actor Owning actor.
 */
FieldActorEyes::FieldActorEyes(FieldAnimatedActor* actor)
{
    this->actor = actor;
    morph = 0;
    cells = 0;
    uv_offset = 0;
    model = 0;
    eye2_scroll = 0;
    eye1_scroll = 0;
    gaze_cells = 0;
    blink_rate = 1.0f;
    blink_timer = BLINK_END_TIME;
    eyelid_goal = 0.0f;
    mode = EYE_MODE_BLINK_NORMAL;
    blink_frame = 0;
    eye_channel_kind = 0;
    eye_row = 0;

    for (s32 i = 0; i < EYE_COUNT; i++)
    {
        gaze[i] = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
        gaze_rates[i] = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }
}
