#include "include_asm.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/1067-00/camera_shake.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/vector_inlines.h"
#include "vu0.h"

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
 * @brief Test a flag in the actor's surface record.
 * @param actor Actor to test.
 * @param mask Flag bits.
 * @return Whether the actor has a surface record with any of the bits set.
 */
static inline bool field_surface_flag(const FieldCharacterActor* actor, u16 mask)
{
    const u16* surface = static_cast<const u16*>(actor->key_table);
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
    if (actor->scene == 0 || foot == 0)
    {
        return 0;
    }

    float sink = 0.0f;
    FieldCameraShake* tremor = static_cast<FieldCameraShake*>(
        find_attached_object(reinterpret_cast<FieldScript*>(g_field_context_ref->context->script), 5));

    if (tremor)
    {
        sink = tremor->light_offset_y;
    }

    if (!foot->matrix_ready)
    {
        foot->update_transform_matrix();
    }

    field_transform_position(foot, &foot_position);
    foot_position.y += step_distance - sink;

    if (!(actor->position.y - 10.0f + unka4 <= foot_position.y))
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

    if (reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script)->unk4c8_0)
    {
        return 0;
    }

    if (planted)
    {
        unkac_4 = 0;
        FieldVec4B probe = FieldVec4A(foot_position.x, ground_height, foot_position.z, 1.0f);
        FieldLoader* scene = reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader);
        D_001B6288 = actor->actor_kind == 0 ? 2 : 1;
        D_001B628C = 0xFF;
        ground_height = scene->nearest_ground_height(reinterpret_cast<const FieldVec4A*>(&probe));

        if (field_surface_flag(actor, 4) && actor->slope < -0.3f && ground_height < foot_position.y - 8.0f)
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
        FieldMotionList* motion = actor->motion_list;
        FieldMotionNode* node;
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
FieldFootPlacement::FieldFootPlacement(FieldCharacterActor* owner, const char* foot_name, const char* toe_name,
                                       const char* step_name)
{
    reset_targets();
    actor = owner;
    LibEntryManager* entries = static_cast<LibEntryManager*>(actor->scene);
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

    unk90 = ground_height = actor->ground_height;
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
