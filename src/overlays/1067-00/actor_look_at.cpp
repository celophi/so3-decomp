#include "include_asm.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/model.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/vector_inlines.h"
#include "vu0.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/heap_probe.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/lib/animation_channels.h"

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

/** Partial camera object at context offset 0x14 with two positions a look-at can follow. */
struct FieldCameraVectors
{
    u8 unk00[0x40];
    FieldVec4A unk40;
    u8 unk50[0x210];
    FieldVec4A unk260;
};

/**
 * @brief Measure the sideways angle of a direction, or zero when it points almost straight ahead.
 * @param direction Direction in the actor's space.
 * @return atan(z / x), or zero when x is within 0.01 of zero.
 */
static inline float field_side_angle(const FieldVec4B& direction)
{
    if (direction.x > 0.01f || direction.x < -0.01f)
    {
        return atanf(direction.z / direction.x);
    }

    return 0.0f;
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

/**
 * @brief Flag a transform as moved, so its matrix is rebuilt.
 * @param transform Transform to flag.
 */
static inline void field_mark_moved(LibTransform* transform)
{
    transform->transform_dirty = 1;
    transform->matrix_ready = 0;
    transform->unk51 = 0;
}

/**
 * @brief Turn the actor's head (and spine) toward the look-at target, adding any nod or shake gesture.
 */
void FieldLookAt588::turn_head()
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
    u8 kind = mode & 0xF;
    u8 gesture = mode >> 4 & 0xF;
    FieldVec4B target;

    if (kind == 0)
    {
        active = 0;
    }
    else if ((this->flags & 4) && unk40)
    {
        target.set(unk40->position);
        target.y += unk68;
    }
    else if (this->flags & 2)
    {
        FieldCameraVectors* camera = static_cast<FieldCameraVectors*>(g_field_context_ref->context->camera);

        if (index == 0)
        {
            target.set(camera->unk40);
        }
        else
        {
            target.set(camera->unk260);
        }
    }
    else
    {
        FieldObject* object =
            static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager)->find_object_by_id(index, -1);

        if (!object)
        {
            active = 0;
        }
        else if (object->type_flags & 8)
        {
            FieldClass15B270* other = reinterpret_cast<FieldClass15B270*>(object);

            if (!get_attached_target(reinterpret_cast<FieldObject32710*>(other)))
            {
                active = 0;
            }
            else
            {
                other = reinterpret_cast<FieldClass15B270*>(get_attached_target(reinterpret_cast<FieldObject32710*>(other)));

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
    float step = unk64 * field_ticks();

    switch (gesture)
    {
    case 1:
        if (unk58 < 50.0f)
        {
            unk58 += step;
        }

        if (unk58 < 10.0f)
        {
            unk5c += step;
        }
        else if (unk58 < 25.0f)
        {
            unk5c -= 3.1f * step;
        }
        else if (unk58 < 40.0f)
        {
            unk5c += 2.733f * step;
        }
        else
        {
            unk5c = 0.0f;
            mode &= 0xF;
        }

        offset.y += unk5c * field_ticks();
        break;

    case 2:
        if (unk58 < 60.0f)
        {
            unk58 += step;
        }

        if (unk58 < 10.0f || (unk58 >= 30.0f && unk58 < 50.0f))
        {
            if (!unk6e_1)
            {
                unk6e_1 = 1;
                unk6e_2 = 0;
            }

            unk5c += 5.0f * step;
        }
        else if (unk58 < 60.0f)
        {
            if (!unk6e_2)
            {
                unk6e_2 = 1;
                unk6e_1 = 0;
            }

            unk5c -= 5.0f * step;
        }
        else
        {
            unk5c = 0.0f;
            mode &= 0xF;
        }

        offset.x += unk5c * field_ticks();
        break;
    }

    LibMatrix44Value rotation;
    FieldVec4B quaternion;
    lib_quaternion_from_euler(&quaternion, &FieldVec4B(this->unk30.x, 0.0f, this->unk30.z, 1.0f).x);
    vu0_start_microprogram_720_vf5(&quaternion);
    matrix_row_vector(rotation, 3).x = 0.0f;
    matrix_row_vector(rotation, 3).y = 0.0f;
    matrix_row_vector(rotation, 3).z = 0.0f;
    matrix_row_vector(rotation, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(&rotation);
    func_00433730(&rotation, &offset, &offset);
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

        if (!(distance <= unk50) || distance < 20.0f)
        {
            goal.z += 100.0f;
        }
        else
        {
            LibMatrix44Value orientation = func_004CE930(reinterpret_cast<const FieldVec4B&>(actor->rotation));
            vu0_start_microprogram_2d0_vf1_vf4(&orientation);
            vu0_wait_microprogram();
            vu0_store_vf1_vf4(&orientation);
            func_00433730(&orientation, &target, &target);

            if (target.z <= 0.0f)
            {
                if (this->unk6e_0)
                {
                    // TODO: Taking the abs in place is the only form that keeps abs.s on the angle's own register;
                    // check whether this was a separate helper.
                    float angle = field_side_angle(target);
                    angle = __s_abs(angle);

                    if (angle > 0.15f)
                    {
                        this->unk6e_0 = 0;
                    }
                }
            }
            else if (!this->unk6e_0)
            {
                float angle = field_side_angle(target);
                angle = __s_abs(angle);

                if (angle > 0.15f)
                {
                    this->unk6e_0 = 1;
                }
            }

            if (this->unk6e_0)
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
        this->unk6e_0 = 0;
    }

    FieldVec4B angles(goal);
    func_004CF640(&goal.x);
    work = goal - this->unk20;
    work *= this->unk60 * (0.1f / field_length(work));
    goal = this->unk20 + work;
    this->unk30.set(goal);
    goal.z = 0.0f;
    this->unk20.set(goal);
    func_004CF640(&angles.x);
    angles *= 50.0f;
    angles += offset;
    func_004CF640(&angles.x);
    work = angles - this->unk10;
    work *= this->unk60 * (0.1f / field_length(work));
    angles = this->unk10 + work;
    angles.z = 0.0f;
    this->unk10.set(angles);

    if (!(this->flags & 1) || !this->spine)
    {
        this->head->func_002D68F0(&angles.x);

        if (this->spine)
        {
            this->spine->func_002D68F0(&FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f).x);
        }
    }
    else
    {
        FieldVec4B turn(angles);
        turn.x *= 0.9f;
        this->head->func_002D68F0(&turn.x);
        turn.set(goal);
        turn.y = 0.0f;
        turn.x *= 0.4f;
        this->spine->func_002D68F0(&turn.x);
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
void FieldLookAt588::apply_look_at_settings(s32 index, u8 mode, u8 flags, float x, float y, float z)
{
    if ((this->flags & 1) != (flags & 1))
    {
        unk20.set(FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f));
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
    unk50 = x;
    unk58 = 0;
    unk5c = 0;
    unk60 = y;
    unk64 = z;
    unk6e_0 = 0;
    unk6e_1 = 0;
    unk6e_2 = 0;
}

extern const char D_31ADE8[];
extern const char D_31ADF8[];
extern const char D_31AE08[];

/**
 * @brief Bind the look-at helper to an actor and find the actor's head and spine entries.
 * @param actor Actor whose entries to find; falls back to the neck when there is no spine entry.
 */
void FieldLookAt588::bind_to_actor(FieldAnimatedActor* actor)
{
    unk40 = 0;
    this->actor = actor;
    LibEntryManager* entries = static_cast<LibEntryManager*>(this->actor->scene);
    head = static_cast<FieldClass15B270*>(lib_find_named_entry(entries, D_31ADE8));
    spine = static_cast<FieldClass15B270*>(lib_find_named_entry(entries, D_31ADF8));

    if (!spine)
    {
        spine = static_cast<FieldClass15B270*>(lib_find_named_entry(entries, D_31AE08));
    }
}

/**
 * @brief Move both coordinate pairs toward new goals over a number of frames, or apply them at once.
 * @param second_x Second pair's x goal.
 * @param second_y Second pair's y goal.
 * @param first_x First pair's x goal.
 * @param first_y First pair's y goal.
 * @param frames Frames to take, or zero to apply the goals at once.
 */
void FieldFaceBlendState::move_coordinates(float second_x, float second_y, float first_x, float first_y, float frames)
{
    unk40[1].w = frames;
    unk40[0].w = frames;
    unk60[0].z = first_x;
    unk60[0].w = first_y;
    unk60[1].z = second_x;
    unk60[1].w = second_y;

    if (frames == 0.0f)
    {
        unk40[0].x = first_x;
        unk40[0].y = first_y;
        unk40[1].x = second_x;
        unk40[1].y = second_y;

        if (this->model)
        {
            for (s32 i = 0; i < 2; i++)
            {
                float x = unk40[i].x;
                LibModel* model = this->model;

                if (i)
                {
                    *reinterpret_cast<float*>(&model->unk7c8[4]) = x;
                }
                else
                {
                    *reinterpret_cast<float*>(&model->unk7c8[2]) = x;
                }

                float y = unk40[i].y;
                model = this->model;

                if (i)
                {
                    *reinterpret_cast<float*>(&model->unk7c8[5]) = y;
                }
                else
                {
                    *reinterpret_cast<float*>(&model->unk7c8[3]) = y;
                }
            }
        }
        else if (unk10)
        {
            FieldBlendTarget28F710* target = unk10;
            target->unk40 = unk40[0];

            if (target->unk40.x != 0.0f || target->unk40.y != 0.0f)
            {
                if (target->unk50 == 0)
                {
                    if (target->unk18 != 1 && target->unk10)
                    {
                        target->unk10->keep_unloaded = 1;
                    }

                    target->unk18 = 1;
                    target->unk50 = 0;
                }
            }
            else if (target->unk18)
            {
                target->unk50 = 2;
            }
        }
        else
        {
            LibBlendSubTarget* first = unk18;

            if (first)
            {
                first->unk2f0 = first_x;
                first->unk2f4 = first_y;
            }

            LibBlendSubTarget* second = unk14;

            if (second)
            {
                second->unk2f0 = second_x;
                second->unk2f4 = second_y;
            }
        }
    }
    else
    {
        unk60[0].x = (first_x - unk40[0].x) / frames;
        unk60[0].y = (first_y - unk40[0].y) / frames;
        unk60[1].x = (second_x - unk40[1].x) / frames;
        unk60[1].y = (second_y - unk40[1].y) / frames;
    }
}

/**
 * @brief Set the state's mode and rates.
 * @param rate Rate, or zero for one.
 * @param target Target value.
 * @param mode New mode byte.
 */
void FieldFaceBlendState::set_mode_and_rates(float rate, float target, s32 mode)
{
    unk28 = rate == 0.0f ? 1.0f : rate;
    unk2c = target;

    if (this->mode == 9)
    {
        unk24 = -unk30;
    }

    if (this->mode != 9 || mode != 8)
    {
        if (mode == 0 || mode >= 8)
        {
            unk24 = 0.0f;
        }
    }

    this->mode = mode;
}

/**
 * @brief Store a sub-target's whole-number offset.
 * @param target Sub-target to update.
 * @param x Horizontal offset.
 * @param y Vertical offset.
 */
static inline void field_set_offset(LibBlendSubTarget* target, s32 x, s32 y)
{
    target->unk2f0 = x;
    target->unk2f4 = y;
}

/**
 * @brief Advance the blend state by a frame: move both coordinate pairs and apply them, pass the stored value to the
 * child, run the blink weight and pick the eye cell.
 */
void FieldFaceBlendState::advance_frame()
{
    for (s32 i = 0; i < 2; i++)
    {
        if (unk40[i].w > 0.0f)
        {
            unk40[i].w -= g_frame_ticks;

            if (unk40[i].w <= 0.0f)
            {
                unk40[i].w = 0.0f;
                unk40[i].x = unk60[i].z;
                unk40[i].y = unk60[i].w;
            }
            else
            {
                unk40[i].x += unk60[i].x * g_frame_ticks;
                unk40[i].y += unk60[i].y * g_frame_ticks;
            }
        }

        if (unk40[i].x == 0.0f && unk40[i].y == 0.0f)
        {
            continue;
        }

        if (this->model)
        {
            float x = unk40[i].x;
            LibModel* model = this->model;

            if (i)
            {
                *reinterpret_cast<float*>(&model->unk7c8[4]) = x;
            }
            else
            {
                *reinterpret_cast<float*>(&model->unk7c8[2]) = x;
            }

            float y = unk40[i].y;
            model = this->model;

            if (i)
            {
                *reinterpret_cast<float*>(&model->unk7c8[5]) = y;
            }
            else
            {
                *reinterpret_cast<float*>(&model->unk7c8[3]) = y;
            }
        }
        else if (unk10)
        {
            if (i == 0)
            {
                FieldBlendTarget28F710* target = unk10;
                target->unk40 = unk40[i];

                if (target->unk40.x != 0.0f || target->unk40.y != 0.0f)
                {
                    if (target->unk50 == 0)
                    {
                        if (target->unk18 != 1 && target->unk10)
                        {
                            target->unk10->keep_unloaded = 1;
                        }

                        target->unk18 = 1;
                        target->unk50 = 0;
                    }
                }
                else if (target->unk18)
                {
                    target->unk50 = 2;
                }
            }
        }
        else
        {
            if (unk14 && i == 0)
            {
                field_set_offset(unk14, unk40[i].x, unk40[i].y);
            }

            if (unk18 && i == 1)
            {
                field_set_offset(unk18, unk40[i].x, unk40[i].y);
            }
        }
    }

    FieldCellTarget* child = this->child;

    if (child && value && value < *child->limit)
    {
        child->cell = value;
    }

    if (morph && mode != 10)
    {
        if (unk24 < 0.0f)
        {
            float weight;
            unk24 -= unk28 * (20.0f * g_frame_ticks);

            if (unk24 <= -200.0f)
            {
                lib_morph_target_set_weight(morph, 0.0f);
                unk24 = resident_random_range((8 - mode) * 10 + 5, (mode - 8) * 200 + 60);
            }
            else
            {
                if (mode == 9)
                {
                    unk24 = -100.0f;
                    weight = unk30;

                    if (weight < unk2c)
                    {
                        weight += unk28 * (20.0f * g_frame_ticks);

                        if (weight > unk2c)
                        {
                            weight = unk2c;
                        }
                    }
                    else if (weight > unk2c)
                    {
                        weight -= unk28 * (20.0f * g_frame_ticks);

                        if (weight < unk2c)
                        {
                            weight = unk2c;
                        }
                    }
                }
                else if (unk24 > -100.0f)
                {
                    if (mode == 0)
                    {
                        weight = 100.0f - -1.0f * unk24;
                    }
                    else
                    {
                        weight = -1.0f * unk24;
                    }
                }
                else
                {
                    if (mode == 8 || mode == 0)
                    {
                        unk24 = -100.0f;
                    }

                    if (mode == 0)
                    {
                        weight = 0.0f;
                    }
                    else
                    {
                        weight = 200.0f + unk24;
                    }
                }

                lib_morph_target_set_weight(morph, weight);
                unk30 = weight;
            }
        }
        else
        {
            unk24 -= g_frame_ticks;
        }
    }

    if (cells)
    {
        const u16* limit = cells->limit;
        u8 cell;

        switch (mode)
        {
        case 0:
            cell = unk37 * 3;
            break;

        case 8:
            cell = unk37 * 3 + 2;
            break;

        case 9:
            cell = unk2c;

            if (cell >= 3)
            {
                cell = 2;
            }

            break;

        default:
            if (unk24 > 0.0f)
            {
                unk24 -= g_frame_ticks;

                if (unk24 <= 0.0f)
                {
                    unk24 = 0.0f;
                }

                unk35[0] = 0;
            }
            else if (unk24 > -100.0f)
            {
                unk35[0]++;

                if (unk35[0] >= 3)
                {
                    unk35[0]--;
                    unk24 = -100.0f;
                }
            }
            else
            {
                unk35[0]--;

                if (unk35[0] == 0)
                {
                    unk24 = resident_random_range((8 - mode) * 10 + 5, (8 - mode) * 200 + 60);
                }
            }

            cell = unk37 * 3 + unk35[0];

            if (cell >= *limit)
            {
                cell = 0;
            }

            break;
        }

        cells->cell = cell;
    }
}

/**
 * @brief Construct the blend state for an actor.
 * @param actor Owning actor.
 * @return The constructed state.
 */
FieldFaceBlendState* FieldFaceBlendState::init_for_actor(FieldAnimatedActor* actor)
{
    this->actor = actor;
    morph = 0;
    cells = 0;
    unk10 = 0;
    model = 0;
    unk14 = 0;
    unk18 = 0;
    child = 0;
    unk28 = 1.0f;
    unk24 = -200.0f;
    unk2c = 0.0f;
    mode = 4;
    unk35[0] = 0;
    unk35[1] = 0;
    unk37 = 0;

    for (s32 i = 0; i < 2; i++)
    {
        unk40[i] = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
        unk60[i] = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    return this;
}
