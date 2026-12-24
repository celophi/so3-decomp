#include "include_asm.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "overlays/1067-00/shape_channel.h"
#include "types.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/bounds_sphere_vu0.h"
#include "vu0.h"
#include "overlays/1067-00/field_duration.h"
#include "main/resident_data.h"
#include "overlays/1067-00/menu_windows.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/field_save.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/string_label.h"
#include "overlays/1067-00/grid_marker.h"
#include "main/system.h"
#include "main/object.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/text_widget.h"
#include "overlays/1067-00/text_marker.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/draw_widget.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/lib/list_indicator_inlines.h"
#include "overlays/lib/message_window_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "main/sound.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/experience_table.h"
#include "overlays/1067-00/hp_mp_gauge.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/1067-00/selection_widgets.h"
#include "overlays/lib/character.h"
#include "overlays/lib/marker.h"
#include "overlays/1067-00/camera_shake.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/lib/transform.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/animation_entries.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/menu_controller.h"
#include "overlays/1067-00/window_base.h"
#include "overlays/1067-00/map_object.h"
#include "overlays/1067-00/release_rings.h"
#include "main/release_queue.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/texture_scroll_channel.h"
#include "overlays/lib/palette_blend_channel.h"
#include "angle.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/map_effects.h"
#include "overlays/1067-00/shadow_object.h"
#include "ee.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/heap_probe.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "sdk/main/libc_0013CA60.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/1067-00/script_actor_commands.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/track_actor.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/1067-00/field_light.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/lib/moving_widget_inlines.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "clamp.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/rigid_body.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/transform_list.h"
#include "main/decode.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene_objects.h"
#include "sdk/main/libc_0013C6D0.h"
#include "overlays/lib/matrix.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/input_state.h"
#include "overlays/1067-00/resource_buffer_loader.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/lib/glow.h"
#include "overlays/lib/color_fade.h"
#include "main/entry_table.h"
#include "main/utility.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/depth_of_field.h"
#include "overlays/1067-00/resource_widgets.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/tooltip_frame.h"
#include "gs.h"
#include "main/decode_stream.h"
#include "overlays/1067-00/field_archive.h"
#include "main/heap.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/door_state.h"

/** type_id values of the reflection's model copies. */
enum
{
    REFLECTION_MODEL_TYPE = 0x4007,
    REFLECTION_SHADOW_MODEL_TYPE = 0x4008
};

/** Reflection's copy of a model, drawn only while the reflection is shown, with vtables D_1510F0 and D_1511A4 in main data. */
class FieldReflectionModel : public LibModel
{
public:
    /** @brief Mark the model as a reflection copy with no reflection yet. */
    FieldReflectionModel()
    {
        reflection = 0;
        type_id = REFLECTION_MODEL_TYPE;
    }

    /** @brief Destroy the model. */
    virtual ~FieldReflectionModel();

    /**
     * @brief Build the model's packet when the reflection is shown.
     * @param matrix Camera the model is drawn with.
     * @param context Draw context.
     */
    virtual void build_packet(const void* matrix, void* context);

    void* reflection;
    u8 unk824[0xC];
};

void func_4E8EE0(void* object, ...);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/shadow_object", __dt__26FieldReflectionShadowModelFv);

s32 func_001E77E0(void* object)
{
    return 0;
}

s32 func_001E77F0(void* object)
{
    return 11;
}

s32 func_001E7800(void* object)
{
    return 1;
}

s32 func_001E7810(void* object)
{
    return 0;
}

s32 func_001E7820(void* object)
{
    return 0;
}

s32 func_001E7830(const FieldWordState704* object)
{
    return object->unk704 != 0;
}

void* func_001E7840(void* object)
{
    return (u8*)object + 0x79C;
}

u8 func_001E7850(const FieldByteState794* object)
{
    return object->unk794;
}

s32 func_001E7860(void* object)
{
    return 0;
}

void func_001E7870(FieldByteFlagState210* object, u32 value)
{
    object->unk210 = value;
    object->unk59d_3 = 1;
}

/**
 * @brief Apply the source blend mode and copy its inherited transform state.
 * @param source Blend transform to copy.
 */
void LibBlendTransform::copy_blend_state(const LibBlendTransform* source)
{
    set_blend_mode(source->blend_mode);
    LibTransform::copy_offset_transform_state(source);
}

void* func_001E78E0(void* object)
{
    return (u8*)object + 0x90;
}

void* func_001E78F0(void* object)
{
    return (u8*)object + 0x1D0;
}

void* func_001E7900(void* object)
{
    return (u8*)object + 0x1E0;
}

void* func_001E7910(void* object)
{
    return (u8*)object + 0x1F0;
}

void func_001E7920(FieldCopy7920* object, const unsigned __int128* source)
{
    object->unk50 = 1;
    object->unk20 = *source;
}

void func_001E7940(FieldFloatUpdate7940* object, float first, float second, float third)
{
    object->unk50 = 1;
    object->unk20 = first;
    object->unk24 = second;
    object->unk28 = third;
    object->unk2c = 1.0f;
}

void func_001E7960(FieldFloatUpdate7960* object, float first, float second, float third, float fourth)
{
    object->unk50 = 1;
    object->unk30 = first;
    object->unk34 = second;
    object->unk38 = third;
    object->unk3c = fourth;
}

void func_001E7980(FieldCopy7980* object, const unsigned __int128* source)
{
    object->unk50 = 1;
    object->unk30 = *source;
}

void func_001E79A0(FieldCopy79A0* object, const unsigned __int128* source)
{
    object->unk50 = 1;
    object->unk30 = *source;
}

void func_001E79C0(FieldCopy79A0* object)
{
    object->unk50 = 1;
    func_4E8EE0(&object->unk30);
}

void func_001E79F0(FieldCopy79A0* object)
{
    object->unk50 = 1;
    func_4E8EE0(&object->unk30);
}

/** Receiver fields initialized by func_001E7A20. */
struct FieldVectorInit7A20
{
    u8 unk00[0x30];
    u8 value[0x10];
    u8 unk40[0x10];
    u8 state;
};

struct FieldVectorValue7A20
{
    float x;
    float y;
    float z;
    float w;
};

/**
 * @brief Set the vector state and initialize its value.
 * @param object Receiver containing the vector and state fields.
 * @param x First vector component.
 * @param y Second vector component.
 * @param z Third vector component.
 */
void func_001E7A20(FieldVectorInit7A20* object, float x, float y,
                               float z)
{
    object->state = 1;
    FieldVectorValue7A20 value;
    value.x = x;
    value.w = 1.0f;
    value.y = y;
    value.z = z;
    func_4E8EE0(&object->value, &value);
}

void func_001E7A60(FieldCopy7A60* object, const unsigned __int128* source)
{
    object->unk50 = 1;
    object->unk40 = *source;
}

void func_001E7A80(FieldCopy7A80* object, const unsigned __int128* source)
{
    object->unk50 = 1;
    object->unk40 = *source;
}

void func_001E7AA0(FieldFloatUpdate7AA0* object, float first, float second, float third)
{
    object->unk50 = 1;
    object->unk40 = first;
    object->unk44 = second;
    object->unk48 = third;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/shadow_object", func_001E7AC0);

/** What a reflection part copies and how. */
struct FieldReflectionPartState {
    s8 copy_kind : 2;
    u8 is_model : 1;
    u8 is_physique : 1;
    u8 unk4_7 : 4;

    /**
     * @brief Read the signed two-bit mode.
     * @return The mode.
     */
    s32 mode() const
    {
        return copy_kind;
    }
};

/** One part of a reflection: the source scene entry and its copy. */
struct FieldReflectionPart {
    LibTransform* target;
    void* handle;
    s32 index;
    FieldReflectionPartState state;
    u8 pad0d[3];
};

/**
 * Reflection's copy of a shadow model, drawn only while the reflection is shown, with vtables D_150FE0 and D_151094 in
 * main data.
 */
class FieldReflectionShadowModel : public LibShadowModelCopy
{
public:
    /** @brief Mark the model as a reflection copy with no reflection yet. */
    FieldReflectionShadowModel()
    {
        reflection = 0;
        mirror_matrix.set_identity();
        type_id = REFLECTION_SHADOW_MODEL_TYPE;
    }

    /** @brief Destroy the model. */
    virtual ~FieldReflectionShadowModel();

    /**
     * @brief Build the model's packet when the shared model has a resource and the reflection is shown.
     * @param matrix Camera the model is drawn with.
     * @param context Draw context.
     */
    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Set this shadow model up for one of the caster's lights: the shadow plane, the light's shadow matrix, the
     *        shadow's fade, then the packet.
     * @param index Light number in the caster's shadow light list.
     * @param matrix Camera.
     * @param context Packet building context.
     * @param scale Light weight scale.
     */
    virtual void build_light_shadow(s32 index, void* matrix, void* context, float scale);

    void* reflection;
    u8 unk874[0xC];
    LibMatrix44Value mirror_matrix;
};

/**
 * @brief Build the model's packet when the shared model has a resource and the reflection is shown.
 * @param matrix Camera the model is drawn with.
 * @param context Draw context.
 */
void FieldReflectionShadowModel::build_packet(const void* matrix, void* context)
{
    if (caster->resource && static_cast<FieldReflectionObject*>(reflection)->update_reflection())
    {
        LibShadowModelCopy::build_packet(matrix, context);
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/shadow_object", func_001E82C0);

/**
 * @brief Show or hide the model parts that copy shadow models.
 * @param enable Nonzero to show.
 */
void FieldReflectionObject::set_models_visible(u8 enable)
{
    for (int i = 0; i < count; i++)
    {
        if (items[i].state.is_model && items[i].state.mode())
        {
            LibTransform* target = items[i].target;

            if (enable)
            {
                target->draw_flags &= ~LIB_DRAW_HIDDEN;
            }
            else
            {
                target->draw_flags |= LIB_DRAW_HIDDEN;
            }
        }
    }
}

/**
 * @brief Show or hide every model part of a reflection.
 * @param object Reflection.
 * @param value Nonzero to show.
 */
void set_reflection_visible(FieldReflectionObject* object, u8 value)
{
    for (int i = 0; i < object->count; i++)
    {
        FieldReflectionPart* item = &object->items[i];

        if (item->state.is_model)
        {
            if (value)
            {
                item->target->draw_flags &= ~LIB_DRAW_HIDDEN;
            }
            else
            {
                item->target->draw_flags |= LIB_DRAW_HIDDEN;
            }
        }
    }
}

/**
 * @brief Test whether a shape query found nothing.
 * @param query Query whose w the shape test sets.
 * @return Whether w is still zero.
 */
static inline bool query_missed(const FieldVec4B* query)
{
    return !query->w;
}

/**
 * @brief Once per frame, find the mirror shape the source stands on or in and follow it: on a floor stand on the
 *        floor upside down, in a wall copy the wall's mirror matrix and mirror the position in its plane; then copy
 *        the source's transforms to the parts. Without a mirror, hide the model parts again.
 * @return Whether the reflection is shown.
 */
s32 FieldReflectionObject::update_reflection()
{
    if (updated)
    {
        return show_state != 0;
    }

    updated = 1;
    FieldMapObject* focus = static_cast<FieldMapObject*>(g_field_context_ref->context->loader->current_object);

    if (focus && focus->shape_channel)
    {
        FieldUpdateList* list = &static_cast<FieldMapShapeChannel*>(focus->shape_channel)->mirror_nodes;
        FieldPlaneShapeNode* node = reinterpret_cast<FieldPlaneShapeNode*>(list);
        LibTransform* source = source_object->transform;

        if (!source)
        {
            return 0;
        }

        FieldPlaneShapeNode* hit;
        FieldVec4B query;

        do
        {
            node = static_cast<FieldPlaneShapeNode*>(node->next);

            if (reinterpret_cast<FieldPlaneShapeNode*>(list) == node)
            {
                break;
            }

            hit = node;
            query.x = matrix_row_vector(source->base_transform, 0).w;
            query.y = matrix_row_vector(source->base_transform, 1).w;
            query.z = matrix_row_vector(source->base_transform, 2).w;
            query.w = 1.0f;
            node->is_point_in_cylinder(&query);
        } while (query_missed(&query));

        if (query.w)
        {
            switch (show_state)
            {
            case 0:
                show_state++;
                break;
            case 1:
                for (s32 i = 0; i < count; i++)
                {
                    if (items[i].state.is_model)
                    {
                        items[i].target->draw_flags &= ~LIB_DRAW_HIDDEN;
                    }
                }

                show_state = 2;
                break;
            }

            FieldObject* object = source_object;

            if (object)
            {
                rotation = object->rotation;
                scale = source_object->scale;
                scale_changed = 1;

                switch ((s32)query.w)
                {
                case 1:
                    position.x = matrix_row_vector(source->base_transform, 0).w;
                    position.y = matrix_row_vector(source->base_transform, 1).w;
                    position.z = matrix_row_vector(source->base_transform, 2).w;
                    position.w = 1.0f;
                    position.y += query.y - position.y;
                    scale.y *= -1.0f;
                    break;
                case 2:
                    FieldExtraMatrixTransform* bound = static_cast<FieldExtraMatrixTransform*>(transform);

                    if (bound)
                    {
                        bound->mirror_matrix.set(hit->mirror_matrix);
                        bound->mirror_enabled = 1;
                        rotation.y *= -1.0f;
                        reinterpret_cast<FieldVec4B&>(position) =
                            hit->mirror_point(source_object->position);
                    }

                    break;
                }

                transform->set_orientation(
                    reinterpret_cast<const LibVector4*>(&rotation));
                transform->set_translation_vector(
                    reinterpret_cast<const LibVector4*>(&position));
                transform->set_scale_vector(
                    reinterpret_cast<const LibVector4*>(&scale));
            }

            for (s32 i = 1; i < count; i++)
            {
                FieldReflectionPart* item = &items[i];
                FieldReflectionPartState* state = &item->state;

                if (state->is_model)
                {
                    s32 mode = state->mode();

                    switch (mode)
                    {
                    case 1:
                        const LibMatrix44Value& matrix = hit->mirror_matrix;
                        static_cast<FieldReflectionShadowModel*>(item->target)->mirror_matrix.set(matrix);
                        break;
                    }
                }
                else
                {
                    FieldExtraMatrixTransform* copy;
                    FieldExtraMatrixTransform* target = static_cast<FieldExtraMatrixTransform*>(item->target);

                    if (target)
                    {
                        copy = static_cast<FieldExtraMatrixTransform*>(item->handle);

                        if (copy && !item->state.is_physique)
                        {
                            target->unk20c = copy->unk20c;
                            lib_transform_set_visibility(target, copy->unk200);
                            target->set_translation_vector(&copy->translation);
                            target->set_orientation(&copy->orientation);
                            target->set_scale_vector(&copy->scale);
                            target->look_rotation.set(copy->look_rotation);
                            target->look_enabled = 1;
                            target->transform_dirty = 1;
                        }
                    }
                }
            }

            return show_state != 0;
        }
    }

    if (show_state)
    {
        for (s32 i = 0; i < count; i++)
        {
            if (items[i].state.is_model)
            {
                items[i].target->draw_flags |= LIB_DRAW_HIDDEN;
            }
        }

        show_state = 0;
    }

    return show_state != 0;
}

/** @brief Follow the source object once this frame, then allow the next frame's update. */
void FieldReflectionObject::update()
{
    if (source_object)
    {
        update_reflection();
        updated = 0;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/shadow_object", func_001E8A70);

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma optimization_level 4
#pragma auto_inline on
/**
 * @brief Count an entry's descendants.
 * @param object Unused; passed down the recursion.
 * @param manager Entry table.
 * @param entry Entry whose descendants are counted.
 * @return Number of entries below the entry.
 */
s32 count_entry_descendants(void* object, LibEntryManager* manager, s32 entry)
{
    s32 total = lib_get_entry_child_count(manager, entry);
    s32 count = total;

    for (s32 i = 0; i < count; i++)
    {
        total += count_entry_descendants(object, manager, lib_get_entry_child_index(manager, entry, i));
    }

    return total;
}
#pragma pop

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/shadow_object", func_001E8E80);

/** @brief Destroy the model. */
FieldReflectionModel::~FieldReflectionModel()
{
}

/**
 * @brief Build the model's packet when the reflection is shown.
 * @param matrix Camera the model is drawn with.
 * @param context Draw context.
 */
void FieldReflectionModel::build_packet(const void* matrix, void* context)
{
    if (static_cast<FieldReflectionObject*>(reflection)->update_reflection())
    {
        LibModel::build_packet(matrix, context);
    }
}

s32 func_001E96B0(void* object)
{
    return 0;
}

s32 func_001E96C0(void* object)
{
    return 0;
}

void* func_001E96D0(void* object, void* value)
{
    return value;
}

void* func_001E96E0(void* object, void* value)
{
    return value;
}

/** @brief Destroy the model. */
FieldReflectionObject::~FieldReflectionObject()
{
}

/** @brief Release the base object, then release every part's copy and free the parts. */
void FieldReflectionObject::release()
{
    FieldObject::release();

    for (int i = 0; i < count; i++)
    {
        if (items[i].target)
        {
            items[i].target->destroy();
            items[i].target = 0;
        }
    }

    if (items)
    {
        delete[] items;
        items = 0;
    }
}
