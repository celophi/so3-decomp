#include "include_asm.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/lib/vector.h"
#include "overlays/1067-00/paired_actors.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/glow_effects.h"
#include "main/resident_data.h"
#include "vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/heap_probe.h"
#include "main/utility.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "ee.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/curve_tracks.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/tracks.h"
#include "clamp.h"
#include "overlays/1067-00/fountain_effect.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/hit_effects.h"
#include "overlays/1067-00/target_shapes.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "sdk/main/libc_0013C6D0.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/script_message_window.h"
#include "overlays/1067-00/script_party_commands.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/1067-00/list_window.h"
#include "overlays/1067-00/vector_curve.h"
#include "overlays/1070-00/debug_build.h"
#include "types.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/object_lists.h"

extern const char g_base_block_character_cpp_name[];

/**
 * @brief Bind a named actor to a transform: keep the transform's matrix relative to the current object, copy its
 * position, rotation and scale, detach it from its parent, then run the actor's bind handler and apply the mask.
 * @param object Actor to bind.
 * @param current Current field object, whose transform the relative matrix is taken against.
 * @param transform Transform to bind.
 * @param name Actor name, up to 16 characters.
 * @param first Passed to the bind handler.
 * @param duration Unused.
 * @param mask Setting mask.
 * @return One when bound, or zero without a transform or a record matching the name.
 */
s32 bind_piece_fragment(FieldPieceFragment* object, FieldActor* current, LibTransform* transform, const char* name,
                             float first, float duration, u32 mask)
{
    strncpy(object->name, name, 0x10);
    object->name[16] = 0;
    object->owner_object = current;
    object->bound_transform = transform;
    FieldShapeAttributes** group = reinterpret_cast<FieldShapeAttributes**>(current->shape_channel);
    FieldShapeDescriptor* record = object->find_named_record(group);

    if (transform == 0 || record == 0)
    {
        debug_warn_named(g_field_context_ref->context->debug_state, FIELD_WARNING_NAMED_PIECE_NOT_FOUND, name);
        return 0;
    }

    LibMatrix44Value inverse;
    vu0_start_microprogram_2d0_vf1_vf4(static_cast<LibTransform*>(current->transform)->get_transform_matrix());
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&inverse);
    vu0_multiply_matrix_output_first(&object->relative_matrix, lib_get_parent_matrix(transform), &inverse);
    object->position.x = matrix_row_vector(transform->base_transform, 0).w;
    object->position.y = matrix_row_vector(transform->base_transform, 1).w;
    object->position.z = matrix_row_vector(transform->base_transform, 2).w;
    // TODO: The game stores w twice; my guess is a translation helper that sets it, followed by an explicit w.
    object->position.w = 1.0f;
    object->position.w = 1.0f;
    lib_matrix_to_quaternion(reinterpret_cast<FieldVec4B*>(&object->rotation), transform->get_transform_matrix());
    lib_normalize_quaternion(reinterpret_cast<FieldVec4B*>(&object->rotation));
    object->scale = *reinterpret_cast<const FieldVec4A*>(&transform->scale);
    transform->parent_transform = 0;
    transform->update_transform_matrix();
    object->bind_source(transform, record, *group, first);
    object->apply_settings(mask);
    return 1;
}

/**
 * @brief Create and register the field's singleton effect objects that don't exist yet.
 * @return Always one.
 */
s32 create_singleton_effects(void)
{
    if (g_debris_effect == 0)
    {
        FieldDebrisEffect* object = new FieldDebrisEffect;

        if (object != 0)
        {
            g_debris_effect = object;
            g_field_context_ref->context->effects->append_node(object, -1);
        }
    }

    if (g_smoke_effect == 0)
    {
        FieldSmokeEffect* object = new FieldSmokeEffect;

        if (object != 0)
        {
            g_smoke_effect = object;
            g_field_context_ref->context->effects->append_node(object, -1);
        }
    }

    if (g_spark_effect == 0)
    {
        FieldSparkEffect* object = new FieldSparkEffect;

        if (object != 0)
        {
            g_spark_effect = object;
            g_field_context_ref->context->effects->append_node(object, -1);
        }
    }

    if (g_falling_dust_effect == 0)
    {
        FieldFallingDustEffect* object = new FieldFallingDustEffect;

        if (object != 0)
        {
            g_falling_dust_effect = object;
            g_field_context_ref->context->effects->append_node(object, -1);
        }
    }

    if (g_shared_camera_image == 0)
    {
        FieldSharedCameraImage* object = new FieldSharedCameraImage;

        if (object != 0)
        {
            g_shared_camera_image = object;
            g_field_context_ref->context->controllers->append_node(object, -1);
        }
    }

    return 1;
}

/**
 * @brief Store the named actor settings and set the body state bits they ask for.
 * @param mask Settings, NAMED_ACTOR_ bits.
 */
void FieldNamedActorBase::apply_settings(u32 mask)
{
    this->settings = mask;

    if (mask & NAMED_ACTOR_NO_NEIGHBOUR_WAKE)
    {
        wakes_neighbours = 0;
    }

    if (mask & NAMED_ACTOR_START_AWAKE)
    {
        asleep = 0;
    }

    if (mask & NAMED_ACTOR_SETTING_4)
    {
        grouped = 1;
    }

    if (mask & NAMED_ACTOR_START_HELD)
    {
        held = 1;
    }

    if (mask & NAMED_ACTOR_IGNORE_MAP_SHAPES)
    {
        ignore_map_shapes = 1;
    }
}

/** @brief Mark the sound as an impact sound and clear the owner's actor ID. */
inline FieldImpactSound::FieldImpactSound()
{
    kind_flags |= SOUND_KIND_IMPACT;
    owner_id = -1;
}

// TODO: The sound constructors only inline all the way down with a deeper limit.
#pragma push
#pragma inline_depth(8)
/**
 * @brief Queue a placed hit sound for an impact of at least 50000, while fewer than four are playing; the sound and
 *        volume rise with the strength, and NAMED_ACTOR_TAKES_BOMB adds a second sound.
 * @param position Impact point.
 * @param strength Impact strength.
 */
void FieldNamedActorBase::play_hit_sound(const FieldVec4A* position, float strength)
{
    if (strength < 50000.0f)
    {
        return;
    }

    if (hit_sound_count >= 4)
    {
        return;
    }

    FieldImpactSound* sound = new (97, g_base_block_character_cpp_name) FieldImpactSound;

    if (sound == 0)
    {
        return;
    }

    strength = strength >= 450000.0f ? 449999.0f : strength;

    u32 step = (u32)((strength - 50000.0f) / 100000.0f);
    u32 id;

    if (settings & NAMED_ACTOR_ALT_HIT_SOUNDS)
    {
        if (step > 1)
        {
            id = step + 0x21A;
        }
        else
        {
            id = step + 0x21E;
        }
    }
    else
    {
        id = step + 0x21A;
    }

    s32 volume = (s32)(1e-5f * (64.0f * (strength - 50000.0f - 100000.0f * step))) + 0x3F;

    if (volume > 0x7F)
    {
        volume = 0x7F;
    }

    sound->place_sound(-1, position, id, volume, 0, 0);
    sound->owner_id = object_id;
    g_field_context_ref->context->sounds->append_node(sound, -1);
    hit_sound_count++;

    if (settings & NAMED_ACTOR_TAKES_BOMB)
    {
        FieldPlacedSound* echo = new (119, g_base_block_character_cpp_name) FieldPlacedSound;

        if (echo != 0)
        {
            echo->place_sound(-1, position, step + 0x1A6, volume, 0, 0);
            g_field_context_ref->context->sounds->append_node(echo, -1);
        }
    }
}
#pragma pop

/**
 * @brief Read a vector's length through the VU0 helper.
 * @param vector Vector to measure.
 * @return Length of its x, y and z.
 */
static inline float vector_length(const FieldVec4A* vector)
{
    FieldVec4A length;

    vu0_length_xyz(&length, vector);
    return length.x;
}

/**
 * @brief Play the hit sound, then start the spark and dust effects for a strong enough hit.
 * @param position Hit position.
 * @param vector Hit vector.
 */
void FieldNamedActorBase::on_impact(const FieldVec4A* position, const FieldVec4A* vector)
{
    float strength = vector_length(vector);
    play_hit_sound(position, strength);

    if (g_debris_effect)
    {
        s32 count = (s32)(1e-5f * strength);

        if (count > 0)
        {
            if (count > 12)
            {
                count = 12;
            }

            FieldVec4B direction = *reinterpret_cast<const FieldVec4B*>(vector);
            direction.w = 1.0f;
            lib_normalize4(&direction.x);

            const FieldVec4A& centre = reinterpret_cast<const FieldVec4A&>(world_centre);
            FieldVec4B offset;
            offset.x = position->x - centre.x;
            offset.y = position->y - centre.y;
            offset.z = position->z - centre.z;
            offset.w = 1.0f;
            lib_normalize4(&offset.x);

            vu0_add_scaled_xyz_output_last(&direction, &offset, &direction, 0.25f);

            if (count > 8)
            {
                count = 8;
            }

            static_cast<FieldParticleEffect*>(g_debris_effect)
                ->scatter_cells(position, &reinterpret_cast<const FieldVec4A&>(direction), count, (settings & NAMED_ACTOR_TAKES_BOMB) ? true : false);
        }
    }

    if (g_smoke_effect)
    {
        s32 count = (s32)(5e-6f * strength);

        if (count == 0 && !(strength <= 75000.0f))
        {
            count = 1;
        }

        if (count > 0)
        {
            FieldVec4B direction = *reinterpret_cast<const FieldVec4B*>(vector);
            direction.w = 1.0f;
            lib_normalize4(&direction.x);

            const FieldVec4A& centre = reinterpret_cast<const FieldVec4A&>(world_centre);
            FieldVec4B offset;
            offset.x = position->x - centre.x;
            offset.y = position->y - centre.y;
            offset.z = position->z - centre.z;
            offset.w = 1.0f;
            lib_normalize4(&offset.x);

            direction.x += offset.x;
            direction.y = 0.0f;
            direction.z += offset.z;
            // TODO: Writing w back keeps the game's reload and store of it; probably an element-wise copy originally.
            direction.w = direction.w;

            offset.set(*reinterpret_cast<const FieldVec4B*>(position));
            offset.y -= 12.0f;

            if (count > 6)
            {
                count = 6;
            }

            static_cast<FieldParticleEffect*>(g_smoke_effect)->launch_cells(&offset, &direction, count);
        }
    }
}

/**
 * @brief Find the shape whose name matches the fragment's name; FieldNamedActorBase::find_name_record out of line.
 * @param group_ptr Pointer to the shape tree.
 * @return Matching shape, or null when none matches.
 */
FieldShapeDescriptor* FieldPieceFragment::find_named_record(FieldShapeAttributes** group_ptr)
{
    FieldShapeDescriptor* entry;
    FieldShapeAttributes* group = *group_ptr;
    entry = reinterpret_cast<FieldShapeDescriptor*>(group + 1);
    char buffer[17];

    for (s32 index = 0; index < group->prefix.shape_count; index++, entry++)
    {
        const char* source = group->prefix.entries[entry->entry_index].name.text;
        strncpy(buffer, source, 16);
        buffer[16] = 0;

        if (strcmp(buffer, name) == 0)
        {
            return entry;
        }
    }

    return 0;
}
