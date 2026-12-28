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
#include "overlays/1067-00/field_delta.h"
#include "overlays/1070-00/debug_build.h"
#include "types.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/model_entries.h"
#include "overlays/1067-00/animated_actor.h"

/**
 * @brief Measure the sideways angle of a direction, or zero when it points straight ahead.
 * @param x Sideways component of the direction in the actor's space.
 * @param z Forward component.
 * @return atan(z / x), or zero when x is zero.
 */
static inline float field_side_angle(float x, float z)
{
    if (x != 0.0f)
    {
        return atanf(z / x);
    }

    return 0.0f;
}

/**
 * @brief Measure the vector's xyz length.
 * @param v Displacement vector.
 * @return Length of the xyz components.
 */
static inline float field_length(const FieldVec4B& v)
{
    FieldVec4A out;
    vu0_length_xyz(&out, &v);
    return out.x;
}

/**
 * @brief Flag a transform as moved, so its matrix is rebuilt.
 * @param transform Transform to flag.
 */
static inline void field_mark_moved(LibTransform* transform)
{
    transform->transform_dirty = 1;
    transform->matrix_ready = 0;
    transform->matrix_changed = 0;
}

/**
 * @brief Read a transform's position through its matrix rows.
 *
 * Same values as field_transform_position, but the rows are addressed from the pointer one at a time.
 * @param position Receives the position, with w set to one.
 * @param transform Transform to read.
 */
static inline void field_transform_translation(FieldVec4B* position, const LibTransform* transform)
{
    position->x = matrix_row_vector(transform->base_transform, 0).w;
    position->y = matrix_row_vector(transform->base_transform, 1).w;
    position->z = matrix_row_vector(transform->base_transform, 2).w;
    position->w = 1.0f;
}

enum LookAtGestures
{
    LOOK_GESTURE_SHAKE = 1,
    LOOK_GESTURE_NOD = 2
};

enum LookAtFlags
{
    LOOK_AT_USE_SPINE = 0x1,
    LOOK_AT_CAMERA = 0x2,
    LOOK_AT_OBJECT = 0x4
};

enum LookAtModes
{
    LOOK_AT_OFF = 0,
    LOOK_AT_KIND_MASK = 0xF
};

/**
 * @brief Turn the actor's head (and spine) toward the look-at target, adding any nod or shake gesture.
 */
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

    bool active = 1;
    u8 kind = mode & LOOK_AT_KIND_MASK;
    u8 gesture = mode >> 4 & 0xF;
    FieldVec4B target;

    if (kind == LOOK_AT_OFF)
    {
        active = 0;
    }
    else if ((this->flags & LOOK_AT_OBJECT) && target_object)
    {
        target.set(target_object->position);
        target.y += target_height;
    }
    else if (this->flags & LOOK_AT_CAMERA)
    {
        FieldCamera* camera = g_field_context_ref->context->camera;

        if (index == 0)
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
            g_field_context_ref->context->object_manager->find_object_by_id(index, -1);

        if (!object)
        {
            active = 0;
        }
        else if (object->type_flags & FIELD_TYPE_CHARACTER)
        {
            FieldCharacterActor* character = static_cast<FieldCharacterActor*>(object);

            if (!get_look_at_head(character))
            {
                active = 0;
            }
            else
            {
                FieldExtraMatrixTransform* other = get_look_at_head(character);

                if (other->matrix_ready)
                {
                    other->update_transform_matrix();
                }

                field_transform_position(other, &target);
            }
        }
        else
        {
            target.set(reinterpret_cast<FieldObject*>(object)->position);
        }
    }

    FieldVec4B offset(0.0f, 0.0f, 0.0f, 1.0f);
    float step = gesture_speed * field_ticks();

    switch (gesture)
    {
    case LOOK_GESTURE_SHAKE:
        if (gesture_time < 50.0f)
        {
            gesture_time += step;
        }

        if (gesture_time < 10.0f)
        {
            gesture_angle += step;
        }
        else if (gesture_time < 25.0f)
        {
            gesture_angle -= 3.1f * step;
        }
        else if (gesture_time < 40.0f)
        {
            gesture_angle += 2.733f * step;
        }
        else
        {
            gesture_angle = 0.0f;
            mode &= LOOK_AT_KIND_MASK;
        }

        offset.y += gesture_angle * field_ticks();
        break;

    case LOOK_GESTURE_NOD:
        if (gesture_time < 60.0f)
        {
            gesture_time += step;
        }

        if (gesture_time < 10.0f || (gesture_time >= 30.0f && gesture_time < 50.0f))
        {
            if (!nod_rising)
            {
                nod_rising = 1;
                nod_falling = 0;
            }

            gesture_angle += 5.0f * step;
        }
        else if (gesture_time < 60.0f)
        {
            if (!nod_falling)
            {
                nod_falling = 1;
                nod_rising = 0;
            }

            gesture_angle -= 5.0f * step;
        }
        else
        {
            gesture_angle = 0.0f;
            mode &= LOOK_AT_KIND_MASK;
        }

        offset.x += gesture_angle * field_ticks();
        break;
    }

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

        if (!(distance <= max_distance) || distance < 20.0f)
        {
            goal.z += 100.0f;
        }
        else
        {
            LibMatrix44Value orientation = lib_quaternion_to_matrix(reinterpret_cast<const FieldVec4B&>(actor->rotation));
            vu0_start_microprogram_2d0_vf1_vf4(&orientation);
            vu0_wait_microprogram();
            vu0_store_vf1_vf4(&orientation);
            lib_transform_vector(&orientation, &target, &target);

            float z = target.z;

            if (z <= 0.0f)
            {
                if (this->tracking)
                {
                    // TODO: Taking the abs in place is the only form that keeps abs.s on the angle's own register;
                    // check whether this was a separate helper.
                    float angle = field_side_angle(target.x, z);
                    angle = __s_abs(angle);

                    if (angle > 0.15f)
                    {
                        this->tracking = 0;
                    }
                }
            }
            else if (!this->tracking)
            {
                float angle = field_side_angle(target.x, z);
                angle = __s_abs(angle);

                if (angle > 0.15f)
                {
                    this->tracking = 1;
                }
            }

            if (this->tracking)
            {
                if (kind == 2)
                {
                    if (target.x < 0.0f)
                    {
                        goal.x += 80.0f;
                        goal.z += 100.0f;
                    }
                    else
                    {
                        goal.x -= 80.0f;
                        goal.z += 100.0f;
                    }
                }
                else
                {
                    goal += target;
                }
            }
            else
            {
                goal.z += 100.0f;
            }
        }

        goal *= -1.0f;
        goal.w = 1.0f;
    }
    else
    {
        goal.z += 100.0f;
        this->tracking = 0;
    }

    FieldVec4B angles(goal);
    lib_normalize4(&goal.x);
    work = goal - this->look_angles;
    work *= this->turn_speed * (0.1f / field_length(work));
    goal = this->look_angles + work;
    this->look_direction.set(goal);
    goal.z = 0.0f;
    this->look_angles.set(goal);
    lib_normalize4(&angles.x);
    angles *= 50.0f;
    angles += offset;
    lib_normalize4(&angles.x);
    work = angles - this->head_angles;
    work *= this->turn_speed * (0.1f / field_length(work));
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
        turn.x *= 0.9f;
        this->head->set_look_rotation(&turn.x);
        turn.set(goal);
        turn.y = 0.0f;
        turn.x *= 0.4f;
        this->spine->set_look_rotation(&turn.x);
    }
}

/**
 * @brief Apply a packed mode, flags, and three floats to the look-at helper.
 * @param index Selected index, or -1.
 * @param mode Mode byte; a low nibble of 0xF only replaces the high nibble.
 * @param flags Flag byte; a change in bit 0 clears the vector at offset 0x20.
 * @param x First float.
 * @param y Second float.
 * @param z Third float.
 */
void FieldLookAtState::apply_look_at_settings(s32 index, u8 mode, u8 flags, float x, float y, float z)
{
    if ((this->flags & 1) != (flags & 1))
    {
        look_angles.set(FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f));
    }

    if ((mode & 0xF) != 0xF)
    {
        this->mode = mode;

        if (index >= 0)
        {
            this->index = index;
        }
    }
    else
    {
        this->mode = (this->mode & 0xF) | (mode & 0xF0);
    }

    this->flags = flags;
    max_distance = x;
    gesture_time = 0;
    gesture_angle = 0;
    turn_speed = y;
    gesture_speed = z;
    tracking = 0;
    nod_rising = 0;
    nod_falling = 0;
}

extern const char g_look_neck_bone_name[];

extern const char g_look_spine_bone_name[];

extern const char g_look_head_bone_name[];

/**
 * @brief Bind the look-at helper to an actor and find the actor's head and spine entries.
 * @param actor Actor whose entries to find; falls back to the neck when there is no spine entry.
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
 * @brief Move both eyes' gaze toward new goals over a number of frames, or apply them at once.
 *
 * Applied at once, eye1_scroll takes the right eye's goal and eye2_scroll the left eye's, the other way round from
 * advance_frame, which corrects it the next frame. That never shows: these channels move by whole texels, and the
 * scripts' goals are either smaller than one or the same for both eyes.
 * @param left_x Left eye's x goal.
 * @param left_y Left eye's y goal.
 * @param right_x Right eye's x goal.
 * @param right_y Right eye's y goal.
 * @param frames Frames to take, or zero to apply the goals at once.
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
                float x = gaze[i].x;
                LibModel* model = this->model;

                if (i != EYE_RIGHT)
                {
                    model->uv_offsets[4] = x;
                }
                else
                {
                    model->uv_offsets[2] = x;
                }

                float y = gaze[i].y;
                model = this->model;

                if (i != EYE_RIGHT)
                {
                    model->uv_offsets[5] = y;
                }
                else
                {
                    model->uv_offsets[3] = y;
                }
            }
        }
        else if (uv_offset)
        {
            uv_offset->set_offset(gaze[EYE_RIGHT]);
        }
        else
        {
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
 * @brief Set the state's mode and rates.
 * @param rate Rate, or zero for one.
 * @param target Target value.
 * @param mode New mode byte.
 */
void FieldActorEyes::set_mode(float rate, float target, s32 mode)
{
    blink_rate = rate == 0.0f ? 1.0f : rate;
    eyelid_goal = target;

    if (this->mode == 9)
    {
        blink_timer = -eyelid_weight;
    }

    if (this->mode != 9 || mode != 8)
    {
        if (mode == 0 || mode >= 8)
        {
            blink_timer = 0.0f;
        }
    }

    this->mode = mode;
}

enum
{
    EYE_CELLS_PER_ROW = 3
};

/**
 * @brief Store a sub-target's whole-number offset.
 * @param target Sub-target to update.
 * @param x Horizontal offset.
 * @param y Vertical offset.
 */
static inline void field_set_offset(LibTextureScrollChannel* target, s32 x, s32 y)
{
    target->x_offset = x;
    target->y_offset = y;
}

/**
 * @brief Advance the eyes by a frame: move the gaze and apply it, show gaze_cell, run the blink and pick the eyelid
 * cell.
 */
void FieldActorEyes::advance_frame()
{
    for (s32 i = 0; i < EYE_COUNT; i++)
    {
        if (gaze[i].w > 0.0f)
        {
            gaze[i].w -= g_frame_ticks;

            if (gaze[i].w <= 0.0f)
            {
                gaze[i].w = 0.0f;
                gaze[i].x = gaze_rates[i].z;
                gaze[i].y = gaze_rates[i].w;
            }
            else
            {
                gaze[i].x += gaze_rates[i].x * g_frame_ticks;
                gaze[i].y += gaze_rates[i].y * g_frame_ticks;
            }
        }

        if (gaze[i].x == 0.0f && gaze[i].y == 0.0f)
        {
            continue;
        }

        if (this->model)
        {
            float x = gaze[i].x;
            LibModel* model = this->model;

            if (i != EYE_RIGHT)
            {
                model->uv_offsets[4] = x;
            }
            else
            {
                model->uv_offsets[2] = x;
            }

            float y = gaze[i].y;
            model = this->model;

            if (i != EYE_RIGHT)
            {
                model->uv_offsets[5] = y;
            }
            else
            {
                model->uv_offsets[3] = y;
            }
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

    if (morph && mode != 10)
    {
        if (blink_timer < 0.0f)
        {
            float weight;
            blink_timer -= blink_rate * (20.0f * g_frame_ticks);

            if (blink_timer <= -200.0f)
            {
                lib_morph_target_set_weight(morph, 0.0f);
                blink_timer = resident_random_range((8 - mode) * 10 + 5, (mode - 8) * 200 + 60);
            }
            else
            {
                if (mode == EYE_MODE_MANUAL)
                {
                    blink_timer = -100.0f;
                    weight = eyelid_weight;

                    if (weight < eyelid_goal)
                    {
                        weight += blink_rate * (20.0f * g_frame_ticks);

                        if (weight > eyelid_goal)
                        {
                            weight = eyelid_goal;
                        }
                    }
                    else if (weight > eyelid_goal)
                    {
                        weight -= blink_rate * (20.0f * g_frame_ticks);

                        if (weight < eyelid_goal)
                        {
                            weight = eyelid_goal;
                        }
                    }
                }
                else if (blink_timer > -100.0f)
                {
                    if (mode == EYE_MODE_OPEN)
                    {
                        weight = 100.0f - -1.0f * blink_timer;
                    }
                    else
                    {
                        weight = -1.0f * blink_timer;
                    }
                }
                else
                {
                    if (mode == EYE_MODE_CLOSED || mode == EYE_MODE_OPEN)
                    {
                        blink_timer = -100.0f;
                    }

                    if (mode == EYE_MODE_OPEN)
                    {
                        weight = 0.0f;
                    }
                    else
                    {
                        weight = 200.0f + blink_timer;
                    }
                }

                lib_morph_target_set_weight(morph, weight);
                eyelid_weight = weight;
            }
        }
        else
        {
            blink_timer -= g_frame_ticks;
        }
    }

    if (cells)
    {
        const LibImageSequenceHeader* sequence = cells->sequence;
        u8 cell;

        switch (mode)
        {
        case EYE_MODE_OPEN:
            cell = eye_row * EYE_CELLS_PER_ROW;
            break;

        case EYE_MODE_CLOSED:
            cell = eye_row * EYE_CELLS_PER_ROW + 2;
            break;

        case EYE_MODE_MANUAL:
            cell = eyelid_goal;

            if (cell >= 3)
            {
                cell = 2;
            }

            break;

        default:
            if (blink_timer > 0.0f)
            {
                blink_timer -= g_frame_ticks;

                if (blink_timer <= 0.0f)
                {
                    blink_timer = 0.0f;
                }

                blink_frame = 0;
            }
            else if (blink_timer > -100.0f)
            {
                blink_frame++;

                if (blink_frame >= 3)
                {
                    blink_frame--;
                    blink_timer = -100.0f;
                }
            }
            else
            {
                blink_frame--;

                if (blink_frame == 0)
                {
                    blink_timer = resident_random_range((8 - mode) * 10 + 5, (8 - mode) * 200 + 60);
                }
            }

            cell = eye_row * EYE_CELLS_PER_ROW + blink_frame;

            if (cell >= sequence->entry_count)
            {
                cell = 0;
            }

            break;
        }

        cells->frame = cell;
    }
}

/**
 * @brief Start with the eyes blinking and the gaze centred.
 * @param actor Owning actor.
 * @return The constructed state.
 */
FieldActorEyes* FieldActorEyes::init_for_actor(FieldAnimatedActor* actor)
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
    blink_timer = -200.0f;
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

    return this;
}
