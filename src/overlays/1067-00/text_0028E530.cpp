#include "include_asm.h"
#include "overlays/1067-00/text_0028E530.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/model.h"
#include "overlays/1067-00/text_00202240.h"
#include "overlays/1067-00/text_00200710.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/vector_inlines.h"
#include "vu0.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/field_class_152E90.h"
#include "overlays/1067-00/text_00212560.h"
#include "overlays/1067-00/text_0020E4B0.h"
#include "overlays/1067-00/text_00257750.h"
#include "overlays/1067-00/text_001E6C50.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/text_002D5260.h"
#include "overlays/1067-00/text_001DED80_callbacks.h"
#include "ee.h"
#include "sdk/main/libm_guess_0013F3E0.h"

/** Partial nested state containing three adjacent words. */
typedef struct FieldState5CC
{
    u8 unk00[0x5CC];
    u32 unk5CC;
    u32 unk5D0;
    u32 unk5D4;
} FieldState5CC;

/** Partial field context with a nested state pointer at offset 0x38. */
typedef struct FieldContext38
{
    u8 unk00[0x38];
    FieldState5CC* state;
} FieldContext38;

/** Partial resident state containing a signed word at offset 0x14. */
typedef struct FieldState6648
{
    u8 unk00[0x14];
    s32 unk14;
} FieldState6648;

extern FieldState6648* D_001B6648;

/** @brief Scroll the coordinates, then pulse the colour over a 200-tick cycle and the glow if there is one. */
void FieldColorPulseEffect::update()
{
    scroll_y += 0.000625f * g_frame_ticks;

    if (scroll_y >= 1.0f)
    {
        scroll_y = 0.0f;
    }

    *reinterpret_cast<float*>(&model->unk7c8[3]) = scroll_y;
    scroll_w += 0.00125f * g_frame_ticks;

    if (scroll_w >= 1.0f)
    {
        scroll_w = 0.0f;
    }

    *reinterpret_cast<float*>(&model->unk7c8[5]) = scroll_w;
    timer += g_frame_ticks;

    if (timer >= 200.0f)
    {
        timer = 0.0f;
    }

    FieldVec4A colour(1.0f, 1.0f, 1.0f, 1.0f);

    if (timer < 35.0f)
    {
        colour.x += 0.4f * (timer / 35.0f);
        colour.y += 0.1f * (timer / 35.0f);
    }
    else
    {
        float fade = (165.0f - (timer - 35.0f)) / 165.0f;
        colour.x += 0.4f * fade;
        colour.y += 0.1f * fade;
    }

    LibModel* pulsed = model;
    reinterpret_cast<FieldVec4A&>(pulsed->color_modulation) = colour;
    pulsed->update_combined_color_factor();

    if (glow)
    {
        float strength;

        if (timer < 65.0f)
        {
            strength = 0.35f * (timer / 65.0f);
        }
        else
        {
            strength = 0.35f * ((135.0f - (timer - 65.0f)) / 135.0f);
        }

        glow->unk5c = strength;
    }
}

/** @brief Scroll both offsets a 64-unit cycle per second and apply them to the targets. */
void FieldScrollPairEffect::update()
{
    u += 1.0666667f * g_frame_ticks;

    if (u >= 64.0f)
    {
        u = 0.0f;
    }

    v -= 1.0666667f * g_frame_ticks;

    if (v <= -64.0f)
    {
        v = 0.0f;
    }

    targets[0]->unk2f0 = u;
    targets[1]->unk2f4 = v;
    targets[2]->unk2f0 = u;
    targets[3]->unk2f4 = v;
}

/** @brief Advance the offset, wrapping it at 128, and apply it to the target. */
void FieldScrollEffect::update()
{
    offset += speed * g_frame_ticks;

    if (offset >= 128.0f)
    {
        offset = 0.0f;
    }

    target->unk2f0 = offset;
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
 * @brief Read a transform's position from its combined matrix.
 * @param transform Transform to read.
 * @param position Receives the position, with w set to one.
 */
static inline void field_transform_position(const LibTransform* transform, FieldVec4B* position)
{
    position->x = transform->base_transform.m[0][3];
    position->y = transform->base_transform.m[1][3];
    position->z = transform->base_transform.m[2][3];
    position->w = 1.0f;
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
 * @brief Read the frame's tick count.
 * @return Ticks elapsed this frame.
 */
static inline float field_ticks()
{
    return g_frame_ticks;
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

/**
 * @brief Store the cell the face state's mode, row, expression and blink stage select into its target.
 * @param face Face state to update; does nothing without a target.
 */
void func_002900A0(FieldState5A0* face)
{
    if (face->target == 0)
    {
        return;
    }

    u8 cell;

    if (face->mode == 5)
    {
        if (face->unk0a > 0)
        {
            cell = (g_field_context_ref->context->update_count & 0x1F) / 16;
        }
        else
        {
            cell = 0;
        }
    }
    else
    {
        s8 columns;
        u8 column;

        switch (face->mode)
        {
        case 3:
            column = face->unk0a;

            if (column >= 4)
            {
                column = 3;
            }

            columns = 4;
            break;

        case 7:
            column = face->unk0a;
            columns = 5;
            break;

        case 6:
            if ((face->unk0a == 0 && face->stage == 0) || face->unk0c != face->unk0a)
            {
                face->unk0d_0 = 0;
                face->timer = 0.0f;
            }

            if (face->timer > 0.0f)
            {
                face->timer -= g_frame_ticks;
                column = face->stage;
            }
            else
            {
                face->timer = 0.0f;

                if (face->unk0a == 0)
                {
                    face->unk0d_0 = 0;

                    if (face->stage > 0)
                    {
                        face->stage--;
                    }

                    face->timer = 4.0f;
                    face->unk0c = 0;
                }
                else if (face->unk0d_0 && face->unk0c == face->unk0a)
                {
                    face->stage--;
                    s8 last = 1;

                    if (face->unk0d_1)
                    {
                        last = 0;
                    }

                    if (face->stage <= last)
                    {
                        face->unk0d_0 = 0;
                        face->unk0d_1 = (field_random() & 1) != 0;
                    }

                    face->timer = 4.0f;
                }
                else
                {
                    face->unk0c = face->unk0a;
                    face->stage++;
                    s8 limit = 3;

                    if (face->unk0a == 1 || face->unk0a == 2)
                    {
                        limit = 2;
                    }

                    if (face->stage >= limit)
                    {
                        face->stage = limit;
                        face->timer = 6.0f;
                        face->unk0d_0 = 1;
                    }
                }

                column = face->stage;
            }

            columns = 4;
            break;
        }

        cell = column + columns * face->unk09;
    }

    face->target->cell = cell;
}

/**
 * @brief Start fading toward a weight; does nothing while the game is paused.
 * @param goal_weight Weight to reach.
 * @param frames Frames to take, or zero to set the weight at once.
 */
void FieldMorphFade::start(float goal_weight, float frames)
{
    begin_fade(goal_weight, frames);
}

/** @brief Step the fade by a frame and apply the weight while it is positive. */
void FieldMorphFade::update()
{
    step_fade();
}

/** @brief Step the fade, then release the latch once the target's weight is zero or less. */
void FieldLatchedMorphFade::update()
{
    step_fade();

    if (latched && target->weight <= 0.0f)
    {
        latched = 0;
    }
}

/**
 * @brief Start fading toward a weight unless a fade is latched and the target's weight is still positive.
 * @param goal_weight Weight to reach.
 * @param frames Frames to take, or zero to set the weight at once.
 */
void FieldLatchedMorphFade::start(float goal_weight, float frames)
{
    if (latched || g_frame_ticks == 0.0f || target->weight <= 0.0f)
    {
        latched = 1;
        begin_fade(goal_weight, frames);
    }
}

extern "C" u8 D_001B6288;

extern "C" u8 D_001B628C;

/**
 * @brief Test a flag in the actor's surface record.
 * @param actor Actor to test.
 * @param mask Flag bits.
 * @return Whether the actor has a surface record with any of the bits set.
 */
static inline bool field_surface_flag(const FieldClass152F00* actor, u16 mask)
{
    const u16* surface = static_cast<const u16*>(actor->unk388);
    return surface ? (surface[1] & mask) != 0 : 0;
}

/**
 * @brief Track the foot against the ground and, while planted, hold the foot and toe where the step marker's channel
 * says.
 * @param planted Nonzero to probe the ground under the foot; zero to follow the step marker.
 * @return One when the foot was pulled up onto a slope, otherwise zero.
 */
s32 FieldFootPlacement::update(s32 planted)
{
    if (actor->unk7c == 0 || foot == 0)
    {
        return 0;
    }

    float sink = 0.0f;
    FieldClass152E90* tremor = static_cast<FieldClass152E90*>(
        func_00217A90(reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38), 5));

    if (tremor)
    {
        sink = tremor->unk60;
    }

    if (!foot->matrix_ready)
    {
        foot->update_transform_matrix();
    }

    field_transform_position(foot, &foot_position);
    foot_position.y += step_distance - sink;

    if (!(actor->unk20.y - 10.0f + unka4 <= foot_position.y))
    {
        if (unkac_0 && unkac_1)
        {
            unkac_0 = 0;
        }

        if (unkac_3)
        {
            if (unk9c <= 0.0f)
            {
                unkac_2 = unkac_3 = 0;
                unka0 = 0.0f;

                if (!unkac_0 && !unkac_1)
                {
                    unkac_0 = unkac_1 = 1;
                    unk9c = 4.0f;
                }
            }
            else
            {
                unk9c -= 1.0f;
            }
        }
    }
    else
    {
        if (unkac_2 && unkac_3)
        {
            unkac_2 = 0;
        }

        if (unkac_1)
        {
            if (unka0 <= 0.0f)
            {
                unkac_0 = unkac_1 = 0;
                unk9c = 0.0f;

                if (!unkac_2 && !unkac_3)
                {
                    unkac_2 = unkac_3 = 1;
                    unka0 = 4.0f;
                }
            }
            else
            {
                unka0 -= 1.0f;
            }
        }
    }

    if (reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38)->unk4c8_0)
    {
        return 0;
    }

    if (planted)
    {
        unkac_4 = 0;
        FieldVec4B probe = FieldVec4A(foot_position.x, ground_height, foot_position.z, 1.0f);
        FieldClass153CD0* scene = reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08);
        D_001B6288 = actor->unk2e0 == 0 ? 2 : 1;
        D_001B628C = 0xFF;
        ground_height = func_00259040(scene, reinterpret_cast<const FieldVec4A*>(&probe));

        if (field_surface_flag(actor, 4) && actor->unk564 < -0.3f && ground_height < foot_position.y - 8.0f)
        {
            probe.y -= step_distance - 2.0f;
            lib_solve_ik_chain(foot, reinterpret_cast<const LibVector4*>(&probe), 2, 5, 0, 0.4f);
            return 1;
        }

        probe.set(foot_position);
        probe.y -= step_distance;
        unk30_0 = 1;
        unk00 = probe;
        unk20 = FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f);
    }
    else
    {
        unkac_0 = unkac_2 = 0;
        unkac_1 = unkac_3 = 1;
        ground_height = 0.0f;
        bool release = 1;
        FieldClass1502E0* motion = actor->unk3a0;
        FieldClass150280* node;
        LibAnimation* animation;

        if (motion && step && (node = motion->unk7c) && (animation = node->unk14))
        {
            if (channel_key != node->unk54 || !unkac_4)
            {
                channel_key = node->unk54;
                channel = lib_animation_find_channel(animation, step, 10, 0);
            }

            if (channel)
            {
                float length = node->unk14->unk64;
                float time = node->unk2c;
                float weight;
                float cycles = (s32)(time / length);
                channel->evaluate(time - cycles * length, &weight);

                if (weight != 0.0f)
                {
                    if (!unkac_4)
                    {
                        unkac_4 = 1;
                        field_transform_position(foot, &foot_target);
                        field_transform_position(toe, &toe_target);
                    }

                    lib_solve_ik_chain(foot, reinterpret_cast<const LibVector4*>(&foot_target), 2, 2, 0, 0.5f);
                    lib_solve_ik_chain(toe, reinterpret_cast<const LibVector4*>(&toe_target), 2, 2, 0, 0.5f);
                    release = 0;
                }
            }
        }

        if (release)
        {
            unkac_4 = 0;
        }
    }

    return 0;
}

/**
 * @brief Find the actor's foot, toe and step-marker transforms and measure the foot's distance to the marker.
 * @param owner Actor whose transforms to find.
 * @param foot_name Foot transform's name.
 * @param toe_name Toe transform's name.
 * @param step_name Step marker's name.
 */
FieldFootPlacement::FieldFootPlacement(FieldClass152F00* owner, const char* foot_name, const char* toe_name,
                                       const char* step_name)
{
    reset_targets();
    actor = owner;
    LibEntryManager* entries = static_cast<LibEntryManager*>(actor->unk7c);
    foot = static_cast<LibTransform*>(lib_find_named_entry(entries, foot_name));
    toe = static_cast<LibTransform*>(lib_find_named_entry(entries, toe_name));
    step = static_cast<LibTransform*>(lib_find_named_entry(entries, step_name));

    if (!step || !foot || !toe)
    {
        step_distance = 0.0f;
    }
    else
    {
        lib_invalidate_transform_chain(foot);

        if (!foot->matrix_ready)
        {
            foot->update_transform_matrix();
        }

        FieldVec4B from;
        field_transform_position(foot, &from);
        lib_invalidate_transform_chain(step);

        if (!step->matrix_ready)
        {
            step->update_transform_matrix();
        }

        FieldVec4B offset;
        field_transform_position(step, &offset);
        offset -= from;
        step_distance = field_length(offset);
    }

    unk90 = ground_height = actor->unk554;
    unka8 = 0;
    unkac_0 = 0;
    unkac_1 = 1;
    unkac_2 = 0;
    unkac_3 = 1;
    unkac_4 = 0;
    channel_key = -1;
    channel = 0;
    unk9c = 0.0f;
    unka0 = 0.0f;
    unka4 = 0.0f;
}

s32 func_00291080(const ResidentContextRef* object)
{
    FieldState5CC* state = ((FieldContext38*)object->context)->state;

    if (state != 0)
    {
        if (state->unk5CC != 0)
        {
            return 1;
        }

        if (state->unk5D0 != 0)
        {
            return 1;
        }
    }

    return 0;
}

s32 func_002910D0(const ResidentContextRef* object)
{
    s32 result = (0xF2 - D_001B6648->unk14 % 0x106) * 1024;

    if (result < 0x400)
    {
        result = 0x400;
    }

    return result;
}

s32 func_00291110(void* object)
{
    return ((FieldContext38*)g_field_context_ref->context)->state->unk5D4 != 0;
}

/** Partial state object with a flag halfword. */
struct FieldFlags291130
{
    u8 unk00[0x14];
    u16 flags;
};

/** Partial field target with its state object at offset 0x11C. */
struct FieldTarget291130
{
    u8 unk00[0x11C];
    FieldFlags291130* state;
};

/** Partial holder of a field target at offset 0xE0. */
struct FieldHolder291130
{
    u8 unk00[0xE0];
    FieldTarget291130* target;
};

/** Partial owner of a target holder at offset 8. */
struct FieldOwner291130
{
    u8 unk00[8];
    FieldHolder291130* holder;
};

/**
 * @brief Test the first flag of the owner's held target.
 * @param object Receiver whose first word is the owner.
 * @return One when the target exists and its state's first flag is set.
 */
extern "C" s32 func_00291130(FieldOwner291130** object)
{
    FieldTarget291130* target = (*object)->holder->target;

    if (target == 0)
    {
        return 0;
    }

    if (target->state->flags & 1)
    {
        return 1;
    }

    return 0;
}

FieldClass1570D0::~FieldClass1570D0()
{
}

/**
 * @brief Start moving along the scalar track.
 * @param setting Unused.
 * @param value Unused.
 */
void FieldClass1570D0::func_002039B0(u8 setting, float value)
{
    unk2f0 = 1;
}

/**
 * @brief Create the scalar track if it is missing and clear the two low flags at offset 0x8C, without loading.
 * @return Always one.
 */
s32 FieldClass1570D0::func_00205140()
{
    if (!unk144)
    {
        unk144 = new FieldClass15B890;
    }

    unk8c_0 = 0;
    unk8c_1 = 0;
    return 1;
}

/** @brief Save the position and, while moving, take the scalar track's next step as the velocity. */
void FieldClass1570D0::func_001DE3D0()
{
    begin_motion_frame();

    if (unk2f0)
    {
        FieldVec4B step(unk20);

        bool finished = unk144->func_002DD5F0(&step, test_unk204(2));

        if (finished)
        {
            step.set(FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f));
            unk2f0 = 0;
            unk144->func_002DDA70();
        }

        step *= 138.8889f * g_frame_seconds;
        reinterpret_cast<FieldVec4B&>(unk190) = step - reinterpret_cast<FieldVec4B&>(unk180);
    }
}

/**
 * @brief Report this object's default list kind.
 * @return Always 3.
 */
s32 FieldClass157160::get_default_list_kind()
{
    return 3;
}

/** @brief Detach the object and queue it on the resident release queue. */
void FieldClass157160::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/marker_widget_inlines.h"
#include "overlays/lib/scalar_indicator_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"

/** @brief Initialize the panel. */
inline LibClass1722E0::LibClass1722E0()
{
    unk38 = 2;
}

// TODO: The game calls LibClass174F70's constructor out of line here but inlines its members' constructors in
// the copy; only depth 1 around this function gives both. I don't know what the original did.
#pragma push
#pragma inline_depth(1)
/**
 * @brief Load the window's resource slot, then create and open the two-line list window, widening it to its text.
 * @param object Owner of the window.
 * @return One once the window exists, or zero when the resource or the window can't be created.
 */
extern "C" s32 func_00291450(FieldClass157160* object)
{
    if (!object->resource_slot)
    {
        void* data = func_00201EA0(g_field_context_ref->context->unk2c, 0x535953, 0, 0);

        if (!data)
        {
            return 0;
        }

        object->resource_slot = lib_load_resource_slot(g_field_runtime, (void*)(((u32)data + 127) & ~127));

        if (!object->resource_slot)
        {
            return 0;
        }
    }

    if (!object->window)
    {
        object->window = new (0) FieldClass157180;

        if (!object->window)
        {
            return 0;
        }

        object->window->init(120.0f, 190.0f, 400.0f, 84.0f, 2, 0, 0);
        object->window->unk13fc = 0;
        object->window->add_item(object->resource_slot, 5);
        object->window->add_item(object->resource_slot, 4);
        FieldClass157180* window = object->window;
        float widest = 0.0f;

        for (s32 i = 0; i < window->item_count; i++)
        {
            LibTextExtent* bounds = lib_text_measure_bounds(&window->items[i]);

            if (widest < bounds->width)
            {
                widest = bounds->width;
            }
        }

        if (widest != 0.0f)
        {
            widest += 64.0f;
            window->set_position(0.5f * (640.0f - widest), window->translation.y);
            window->unk16c.set_width(widest);
        }

        object->window->unkab = 1;
        lib_queue_display_object(g_field_runtime, object->window);
    }

    return 1;
}
#pragma pop

/** @brief Run the list window and release this object once it has closed. */
void FieldClass157160::update()
{
    FieldClass157180* list = window;

    if (!list)
    {
        return;
    }

    switch (static_cast<s8>(unk1c))
    {
    case 0:
    {
        ResidentContextObject38* state = g_field_context_ref->context->unk38;

        switch (list->unk13f4)
        {
        case -1:
            state->unk14 = 10.0f;
            return;
        case 0:
        case 2:
            state->unk424 = 0;
            break;
        default:
            state->unk424 = 1;
            break;
        }

        state->unk14 = 0.0f;
        unk1c = 2;
        break;
    }
    case 2:
    {
        u8 closed = list->unk13f8 == 0;

        if (closed)
        {
            if (list)
            {
                list->destroy();
                window = 0;
            }

            func_001DD7B0();
        }

        break;
    }
    }
}

/** @brief Release the window's resource slot and clear the context's reference. */
FieldClass157160::~FieldClass157160()
{
    if (resource_slot)
    {
        lib_release_resource_slot(g_field_runtime, resource_slot);
        resource_slot = 0;
    }

    g_field_context_ref->context->unk38->unk5d4 = 0;
}

/** @brief Start with no window or resource slot, then open the window. */
FieldClass157160::FieldClass157160()
{
    window = 0;
    resource_slot = 0;
    unk1c = 0;
    func_00291450(this);
}

// TODO: Lib keeps this destructor out of line, but the field inlines it here, so it is only inline in this unit.
/** @brief Destroy the list window. */
inline LibClass174F70::~LibClass174F70()
{
}

/** @brief Destroy the list window. */
FieldClass157180::~FieldClass157180()
{
}

/**
 * @brief Ignore the chosen item.
 * @param result Chosen item number; unused.
 */
void FieldClass157180::func_004662A0(s32 result)
{
}
