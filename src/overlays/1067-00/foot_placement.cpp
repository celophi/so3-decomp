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
 * @brief Track whether the foot has lifted off or landed, then either probe the ground under it and keep the planted
 * point, or hold the foot and toe where they were while the step marker's channel says the foot is down.
 * @param probe_ground Nonzero to probe the ground under the foot; zero to follow the step marker.
 * @return One when the foot was pulled up onto a slope, otherwise zero.
 */
s32 FieldFootPlacement::update(s32 probe_ground)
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

    if (!(actor->position.y - 10.0f + height_offset <= foot_position.y))
    {
        if (just_lifted && lifted)
        {
            just_lifted = 0;
        }

        if (landed)
        {
            if (lift_hold <= 0.0f)
            {
                just_landed = landed = 0;
                land_hold = 0.0f;

                if (!just_lifted && !lifted)
                {
                    just_lifted = lifted = 1;
                    lift_hold = 4.0f;
                }
            }
            else
            {
                lift_hold -= 1.0f;
            }
        }
    }
    else
    {
        if (just_landed && landed)
        {
            just_landed = 0;
        }

        if (lifted)
        {
            if (land_hold <= 0.0f)
            {
                just_lifted = lifted = 0;
                lift_hold = 0.0f;

                if (!just_landed && !landed)
                {
                    just_landed = landed = 1;
                    land_hold = 4.0f;
                }
            }
            else
            {
                land_hold -= 1.0f;
            }
        }
    }

    if (reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script)->event_mode)
    {
        return 0;
    }

    if (probe_ground)
    {
        holding_step = 0;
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
        planted_point_valid = 1;
        planted_point = probe;
        unk20 = FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f);
    }
    else
    {
        just_lifted = just_landed = 0;
        lifted = landed = 1;
        ground_height = 0.0f;
        bool release = 1;
        FieldMotionList* motion = actor->motion_list;
        FieldMotionNode* node;
        LibAnimation* animation;

        if (motion && step && (node = motion->current) && (animation = node->animation))
        {
            if (channel_key != node->key || !holding_step)
            {
                channel_key = node->key;
                channel = lib_animation_find_channel(animation, step, 10, 0);
            }

            if (channel)
            {
                float length = node->animation->unk64;
                float time = node->frame;
                float weight;
                float cycles = (s32)(time / length);
                channel->evaluate(time - cycles * length, &weight);

                if (weight != 0.0f)
                {
                    if (!holding_step)
                    {
                        holding_step = 1;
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
            holding_step = 0;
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
    just_lifted = 0;
    lifted = 1;
    just_landed = 0;
    landed = 1;
    holding_step = 0;
    channel_key = -1;
    channel = 0;
    lift_hold = 0.0f;
    land_hold = 0.0f;
    height_offset = 0.0f;
}
