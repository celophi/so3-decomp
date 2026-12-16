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
 * @param look Look-at helper to update.
 */
void func_0028E890(FieldLookAt588* look)
{
    if (!look->head)
    {
        return;
    }

    if (!look->actor->func_00204420())
    {
        return;
    }

    if (g_frame_ticks == 0.0f)
    {
        return;
    }

    bool active = 1;
    u8 kind = look->mode & 0xF;
    u8 gesture = look->mode >> 4 & 0xF;
    FieldVec4B target;

    if (kind == 0)
    {
        active = 0;
    }
    else if ((look->flags & 4) && look->unk40)
    {
        target.set(look->unk40->unk20);
        target.y += look->unk68;
    }
    else if (look->flags & 2)
    {
        FieldCameraVectors* camera = static_cast<FieldCameraVectors*>(g_field_context_ref->context->unk14);

        if (look->index == 0)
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
        FieldFlaggedListObject* object =
            func_001DEE30(static_cast<FieldFlaggedListObject*>(g_field_context_ref->context->unk04), look->index, -1);

        if (!object)
        {
            active = 0;
        }
        else if (object->unk78 & 8)
        {
            FieldClass15B270* other = reinterpret_cast<FieldClass15B270*>(object);

            if (!func_00232710(reinterpret_cast<FieldObject32710*>(other)))
            {
                active = 0;
            }
            else
            {
                other = reinterpret_cast<FieldClass15B270*>(func_00232710(reinterpret_cast<FieldObject32710*>(other)));

                if (other->matrix_ready)
                {
                    other->update_transform_matrix();
                }

                field_transform_position(other, &target);
            }
        }
        else
        {
            target.set(reinterpret_cast<FieldClass150F90*>(object)->unk20);
        }
    }

    FieldVec4B offset(0.0f, 0.0f, 0.0f, 1.0f);
    float step = look->unk64 * field_ticks();

    switch (gesture)
    {
    case 1:
        if (look->unk58 < 50.0f)
        {
            look->unk58 += step;
        }

        if (look->unk58 < 10.0f)
        {
            look->unk5c += step;
        }
        else if (look->unk58 < 25.0f)
        {
            look->unk5c -= 3.1f * step;
        }
        else if (look->unk58 < 40.0f)
        {
            look->unk5c += 2.733f * step;
        }
        else
        {
            look->unk5c = 0.0f;
            look->mode &= 0xF;
        }

        offset.y += look->unk5c * field_ticks();
        break;

    case 2:
        if (look->unk58 < 60.0f)
        {
            look->unk58 += step;
        }

        if (look->unk58 < 10.0f || (look->unk58 >= 30.0f && look->unk58 < 50.0f))
        {
            if (!look->unk6e_1)
            {
                look->unk6e_1 = 1;
                look->unk6e_2 = 0;
            }

            look->unk5c += 5.0f * step;
        }
        else if (look->unk58 < 60.0f)
        {
            if (!look->unk6e_2)
            {
                look->unk6e_2 = 1;
                look->unk6e_1 = 0;
            }

            look->unk5c -= 5.0f * step;
        }
        else
        {
            look->unk5c = 0.0f;
            look->mode &= 0xF;
        }

        offset.x += look->unk5c * field_ticks();
        break;
    }

    LibMatrix44Value rotation;
    FieldVec4B quaternion;
    lib_quaternion_from_euler(&quaternion, &FieldVec4B(look->unk30.x, 0.0f, look->unk30.z, 1.0f).x);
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
        if (!look->head->matrix_ready)
        {
            look->head->update_transform_matrix();
        }

        field_transform_translation(&work, look->head);
        field_mark_moved(look->head);
        target -= work;
        float distance = field_length(target);

        if (!(distance <= look->unk50) || distance < 20.0f)
        {
            goal.z += 100.0f;
        }
        else
        {
            LibMatrix44Value orientation = func_004CE930(reinterpret_cast<const FieldVec4B&>(look->actor->unk30));
            vu0_start_microprogram_2d0_vf1_vf4(&orientation);
            vu0_wait_microprogram();
            vu0_store_vf1_vf4(&orientation);
            func_00433730(&orientation, &target, &target);

            if (target.z <= 0.0f)
            {
                if (look->unk6e_0)
                {
                    // TODO: Taking the abs in place is the only form that keeps abs.s on the angle's own register;
                    // check whether this was a separate helper.
                    float angle = field_side_angle(target);
                    angle = __s_abs(angle);

                    if (angle > 0.15f)
                    {
                        look->unk6e_0 = 0;
                    }
                }
            }
            else if (!look->unk6e_0)
            {
                float angle = field_side_angle(target);
                angle = __s_abs(angle);

                if (angle > 0.15f)
                {
                    look->unk6e_0 = 1;
                }
            }

            if (look->unk6e_0)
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
        look->unk6e_0 = 0;
    }

    FieldVec4B angles(goal);
    func_004CF640(&goal.x);
    work = goal - look->unk20;
    work *= look->unk60 * (0.1f / field_length(work));
    goal = look->unk20 + work;
    look->unk30.set(goal);
    goal.z = 0.0f;
    look->unk20.set(goal);
    func_004CF640(&angles.x);
    angles *= 50.0f;
    angles += offset;
    func_004CF640(&angles.x);
    work = angles - look->unk10;
    work *= look->unk60 * (0.1f / field_length(work));
    angles = look->unk10 + work;
    angles.z = 0.0f;
    look->unk10.set(angles);

    if (!(look->flags & 1) || !look->spine)
    {
        func_002D68F0(look->head, &angles.x);

        if (look->spine)
        {
            func_002D68F0(look->spine, &FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f).x);
        }
    }
    else
    {
        FieldVec4B turn(angles);
        turn.x *= 0.9f;
        func_002D68F0(look->head, &turn.x);
        turn.set(goal);
        turn.y = 0.0f;
        turn.x *= 0.4f;
        func_002D68F0(look->spine, &turn.x);
    }
}

/**
 * @brief Apply a packed mode, flags, and three floats to the look-at helper.
 * @param look Look-at helper to update.
 * @param index Selected index, or -1.
 * @param mode Mode byte; a low nibble of 0xF only replaces the high nibble.
 * @param flags Flag byte; a change in bit 0 clears the vector at offset 0x20.
 * @param x First float.
 * @param y Second float.
 * @param z Third float.
 */
void func_0028F5B0(FieldLookAt588* look, s32 index, u8 mode, u8 flags, float x, float y, float z)
{
    if ((look->flags & 1) != (flags & 1))
    {
        look->unk20.set(FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f));
    }

    if ((mode & 0xF) != 0xF)
    {
        look->mode = mode;

        if (index >= 0)
        {
            look->index = index;
        }
    }
    else
    {
        look->mode = (look->mode & 0xF) | (mode & 0xF0);
    }

    look->flags = flags;
    look->unk50 = x;
    look->unk58 = 0;
    look->unk5c = 0;
    look->unk60 = y;
    look->unk64 = z;
    look->unk6e_0 = 0;
    look->unk6e_1 = 0;
    look->unk6e_2 = 0;
}

extern "C" const char D_31ADE8[];
extern "C" const char D_31ADF8[];
extern "C" const char D_31AE08[];

/**
 * @brief Bind the look-at helper to an actor and find the actor's head and spine entries.
 * @param look Look-at helper.
 * @param actor Actor whose entries to find; falls back to the neck when there is no spine entry.
 */
void func_0028F690(FieldLookAt588* look, FieldClass150EB0* actor)
{
    look->unk40 = 0;
    look->actor = actor;
    LibEntryManager* entries = static_cast<LibEntryManager*>(look->actor->unk7c);
    look->head = static_cast<FieldClass15B270*>(lib_find_named_entry(entries, D_31ADE8));
    look->spine = static_cast<FieldClass15B270*>(lib_find_named_entry(entries, D_31ADF8));

    if (!look->spine)
    {
        look->spine = static_cast<FieldClass15B270*>(lib_find_named_entry(entries, D_31AE08));
    }
}

/**
 * @brief Move both coordinate pairs toward new goals over a number of frames, or apply them at once.
 * @param blend Blend state to update.
 * @param second_x Second pair's x goal.
 * @param second_y Second pair's y goal.
 * @param first_x First pair's x goal.
 * @param first_y First pair's y goal.
 * @param frames Frames to take, or zero to apply the goals at once.
 */
void func_0028F710(FieldState28F8F0* blend, float second_x, float second_y, float first_x, float first_y, float frames)
{
    blend->unk40[1].w = frames;
    blend->unk40[0].w = frames;
    blend->unk60[0].z = first_x;
    blend->unk60[0].w = first_y;
    blend->unk60[1].z = second_x;
    blend->unk60[1].w = second_y;

    if (frames == 0.0f)
    {
        blend->unk40[0].x = first_x;
        blend->unk40[0].y = first_y;
        blend->unk40[1].x = second_x;
        blend->unk40[1].y = second_y;

        if (blend->model)
        {
            for (s32 i = 0; i < 2; i++)
            {
                float x = blend->unk40[i].x;
                LibModel* model = blend->model;

                if (i)
                {
                    *reinterpret_cast<float*>(&model->unk7c8[4]) = x;
                }
                else
                {
                    *reinterpret_cast<float*>(&model->unk7c8[2]) = x;
                }

                float y = blend->unk40[i].y;
                model = blend->model;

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
        else if (blend->unk10)
        {
            FieldBlendTarget28F710* target = blend->unk10;
            target->unk40 = blend->unk40[0];

            if (target->unk40.x != 0.0f || target->unk40.y != 0.0f)
            {
                if (target->unk50 == 0)
                {
                    if (target->unk18 != 1 && target->unk10)
                    {
                        target->unk10->unk8d_1 = 1;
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
            LibBlendSubTarget* first = blend->unk18;

            if (first)
            {
                first->unk2f0 = first_x;
                first->unk2f4 = first_y;
            }

            LibBlendSubTarget* second = blend->unk14;

            if (second)
            {
                second->unk2f0 = second_x;
                second->unk2f4 = second_y;
            }
        }
    }
    else
    {
        blend->unk60[0].x = (first_x - blend->unk40[0].x) / frames;
        blend->unk60[0].y = (first_y - blend->unk40[0].y) / frames;
        blend->unk60[1].x = (second_x - blend->unk40[1].x) / frames;
        blend->unk60[1].y = (second_y - blend->unk40[1].y) / frames;
    }
}

/**
 * @brief Set the state's mode and rates.
 * @param blend State to update.
 * @param rate Rate, or zero for one.
 * @param target Target value.
 * @param mode New mode byte.
 */
void func_0028F8F0(FieldState28F8F0* blend, float rate, float target, s32 mode)
{
    blend->unk28 = rate == 0.0f ? 1.0f : rate;
    blend->unk2c = target;

    if (blend->mode == 9)
    {
        blend->unk24 = -blend->unk30;
    }

    if (blend->mode != 9 || mode != 8)
    {
        if (mode == 0 || mode >= 8)
        {
            blend->unk24 = 0.0f;
        }
    }

    blend->mode = mode;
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
 * @param blend Blend state to update.
 */
void func_0028F970(FieldState28F8F0* blend)
{
    for (s32 i = 0; i < 2; i++)
    {
        if (blend->unk40[i].w > 0.0f)
        {
            blend->unk40[i].w -= g_frame_ticks;

            if (blend->unk40[i].w <= 0.0f)
            {
                blend->unk40[i].w = 0.0f;
                blend->unk40[i].x = blend->unk60[i].z;
                blend->unk40[i].y = blend->unk60[i].w;
            }
            else
            {
                blend->unk40[i].x += blend->unk60[i].x * g_frame_ticks;
                blend->unk40[i].y += blend->unk60[i].y * g_frame_ticks;
            }
        }

        if (blend->unk40[i].x == 0.0f && blend->unk40[i].y == 0.0f)
        {
            continue;
        }

        if (blend->model)
        {
            float x = blend->unk40[i].x;
            LibModel* model = blend->model;

            if (i)
            {
                *reinterpret_cast<float*>(&model->unk7c8[4]) = x;
            }
            else
            {
                *reinterpret_cast<float*>(&model->unk7c8[2]) = x;
            }

            float y = blend->unk40[i].y;
            model = blend->model;

            if (i)
            {
                *reinterpret_cast<float*>(&model->unk7c8[5]) = y;
            }
            else
            {
                *reinterpret_cast<float*>(&model->unk7c8[3]) = y;
            }
        }
        else if (blend->unk10)
        {
            if (i == 0)
            {
                FieldBlendTarget28F710* target = blend->unk10;
                target->unk40 = blend->unk40[i];

                if (target->unk40.x != 0.0f || target->unk40.y != 0.0f)
                {
                    if (target->unk50 == 0)
                    {
                        if (target->unk18 != 1 && target->unk10)
                        {
                            target->unk10->unk8d_1 = 1;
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
            if (blend->unk14 && i == 0)
            {
                field_set_offset(blend->unk14, blend->unk40[i].x, blend->unk40[i].y);
            }

            if (blend->unk18 && i == 1)
            {
                field_set_offset(blend->unk18, blend->unk40[i].x, blend->unk40[i].y);
            }
        }
    }

    FieldCellTarget* child = blend->child;

    if (child && blend->value && blend->value < *child->limit)
    {
        child->cell = blend->value;
    }

    if (blend->morph && blend->mode != 10)
    {
        if (blend->unk24 < 0.0f)
        {
            float weight;
            blend->unk24 -= blend->unk28 * (20.0f * g_frame_ticks);

            if (blend->unk24 <= -200.0f)
            {
                lib_morph_target_set_weight(blend->morph, 0.0f);
                blend->unk24 = resident_random_range((8 - blend->mode) * 10 + 5, (blend->mode - 8) * 200 + 60);
            }
            else
            {
                if (blend->mode == 9)
                {
                    blend->unk24 = -100.0f;
                    weight = blend->unk30;

                    if (weight < blend->unk2c)
                    {
                        weight += blend->unk28 * (20.0f * g_frame_ticks);

                        if (weight > blend->unk2c)
                        {
                            weight = blend->unk2c;
                        }
                    }
                    else if (weight > blend->unk2c)
                    {
                        weight -= blend->unk28 * (20.0f * g_frame_ticks);

                        if (weight < blend->unk2c)
                        {
                            weight = blend->unk2c;
                        }
                    }
                }
                else if (blend->unk24 > -100.0f)
                {
                    if (blend->mode == 0)
                    {
                        weight = 100.0f - -1.0f * blend->unk24;
                    }
                    else
                    {
                        weight = -1.0f * blend->unk24;
                    }
                }
                else
                {
                    if (blend->mode == 8 || blend->mode == 0)
                    {
                        blend->unk24 = -100.0f;
                    }

                    if (blend->mode == 0)
                    {
                        weight = 0.0f;
                    }
                    else
                    {
                        weight = 200.0f + blend->unk24;
                    }
                }

                lib_morph_target_set_weight(blend->morph, weight);
                blend->unk30 = weight;
            }
        }
        else
        {
            blend->unk24 -= g_frame_ticks;
        }
    }

    if (blend->cells)
    {
        const u16* limit = blend->cells->limit;
        u8 cell;

        switch (blend->mode)
        {
        case 0:
            cell = blend->unk37 * 3;
            break;

        case 8:
            cell = blend->unk37 * 3 + 2;
            break;

        case 9:
            cell = blend->unk2c;

            if (cell >= 3)
            {
                cell = 2;
            }

            break;

        default:
            if (blend->unk24 > 0.0f)
            {
                blend->unk24 -= g_frame_ticks;

                if (blend->unk24 <= 0.0f)
                {
                    blend->unk24 = 0.0f;
                }

                blend->unk35[0] = 0;
            }
            else if (blend->unk24 > -100.0f)
            {
                blend->unk35[0]++;

                if (blend->unk35[0] >= 3)
                {
                    blend->unk35[0]--;
                    blend->unk24 = -100.0f;
                }
            }
            else
            {
                blend->unk35[0]--;

                if (blend->unk35[0] == 0)
                {
                    blend->unk24 = resident_random_range((8 - blend->mode) * 10 + 5, (8 - blend->mode) * 200 + 60);
                }
            }

            cell = blend->unk37 * 3 + blend->unk35[0];

            if (cell >= *limit)
            {
                cell = 0;
            }

            break;
        }

        blend->cells->cell = cell;
    }
}

/**
 * @brief Construct the blend state for an actor.
 * @param blend Storage for the 0x80-byte state.
 * @param actor Owning actor.
 * @return The constructed state.
 */
FieldState28F8F0* func_0028FFD0(FieldState28F8F0* blend, FieldClass150EB0* actor)
{
    blend->actor = actor;
    blend->morph = 0;
    blend->cells = 0;
    blend->unk10 = 0;
    blend->model = 0;
    blend->unk14 = 0;
    blend->unk18 = 0;
    blend->child = 0;
    blend->unk28 = 1.0f;
    blend->unk24 = -200.0f;
    blend->unk2c = 0.0f;
    blend->mode = 4;
    blend->unk35[0] = 0;
    blend->unk35[1] = 0;
    blend->unk37 = 0;

    for (s32 i = 0; i < 2; i++)
    {
        blend->unk40[i] = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
        blend->unk60[i] = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    return blend;
}
