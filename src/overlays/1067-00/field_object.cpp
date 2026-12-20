#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene_objects.h"
#include "vu0.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/1067-00/delayed_link_list.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/light_list.h"
#include "main/decode.h"
#include "main/heap.h"
#include "main/object.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/field_object.h"
#include "overlays/1067-00/field_loader.h"

/**
 * @brief Report this object's default list kind.
 * @return Always 4.
 */
s32 FieldObject::get_default_list_kind()
{
    return 4;
}

FieldLinkFastForwardRequest::~FieldLinkFastForwardRequest()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 5.
 */
s32 FieldLinkFastForwardRequest::get_default_list_kind()
{
    return 5;
}

/** Bit of the fast-forward request's flags. */
enum
{
    FAST_FORWARD_AT_60_FPS = 0x1
};

/**
 * @brief Start the object's link lists and run them ahead by the stored ticks at 30 or 60 frames a second, then
 * release the request; while the object's activation delay isn't negative yet, wait.
 */
void FieldLinkFastForwardRequest::update()
{
    FieldObject* object = reinterpret_cast<FieldObject*>(
        g_field_context_ref->context->object_manager->find_object_by_id(object_id, -1));

    if (object)
    {
        if (!(object->activation_delay < 0.0f))
        {
            return;
        }

        LibEntryManager* manager = static_cast<LibEntryManager*>(object->scene);

        if (manager)
        {
            s32 count = manager->header->count;
            float frame_seconds = g_frame_seconds;

            if (flags & FAST_FORWARD_AT_60_FPS)
            {
                g_frame_seconds = 1.0f / 60.0f;
            }
            else
            {
                g_frame_seconds = 1.0f / 30.0f;
            }

            for (s32 i = 0; i < count; i++)
            {
                LibManagedEntry* entries = manager->entries;

                if (entries[i].metadata->kind == LIB_SCENE_ENTRY_LINK_LIST)
                {
                    FieldListObject* entry = static_cast<FieldListObject*>(entries[i].handle);
                    static_cast<FieldDelayedLinkList*>(entries[i].handle)->delay = 0.0f;

                    for (float remaining = ticks; remaining > 0.0f; remaining -= 60.0f * g_frame_seconds)
                    {
                        entry->update();
                    }
                }
            }

            g_frame_seconds = frame_seconds;
        }
    }

    lib_object_detach_owner(this);
    release();
}

/** Request that reloads its owner object once the field allows it, with vtable D_150F70 in main data. */
class FieldReloadRequest : public FieldListObject
{
public:
    /** @brief Destroy the request. */
    virtual ~FieldReloadRequest();

    /**
     * @brief Report this request's list kind.
     * @return Fourteen.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the request and queue it for release. */
    virtual void release();

    /** @brief Reload the owner when it is still listed and the field allows it, then release the request. */
    virtual void update();

    FieldObject* target;
};

/** @brief Reload the owner when it is still listed and the field allows it, then release the request. */
void FieldReloadRequest::update()
{
    bool found;
    FieldListLinks* head;
    ResidentContext* context = g_field_context_ref->context;
    ResidentContextStateFlags* flags = &context->state_flags;
    u8 battle_starting = flags->battle_starting;
    FieldListLinks* node;

    if (!battle_starting)
    {
        head = context->object_manager->list_head();
        node = head;
        found = false;

        for (;;)
        {
            node = node->next;

            if (head == node)
            {
                break;
            }

            if (node == target)
            {
                found = true;
                break;
            }
        }

        if (found)
        {
            if (target->is_unloaded)
            {
                if (!battle_starting && !flags->menu_open && context->loader->map_ready)
                {
                    if (!target->reload())
                    {
                        return;
                    }

                    resident_drain_release_queues(g_resident_release_queues);
                }
                else
                {
                    return;
                }
            }

            FieldObject* owner = target;
            owner->is_unloaded = false;
            owner->unload_pending = false;
        }
    }

    lib_object_detach_owner(this);
    release();
}

/** @brief Detach the request and queue it for release. */
void FieldReloadRequest::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Make every kind-1 entry of the scene whose state byte is zero draw in bucket 7, or stop it.
 * @param enabled True to set LIB_DRAW_BUCKET_7, false to clear it.
 */
void FieldObject::force_model_draw_bucket(bool enabled)
{
    if (!scene)
    {
        return;
    }

    s32 count = static_cast<LibScene*>(scene)->header->count;

    for (s32 index = 0; index < count; ++index)
    {
        LibManagedEntry* entries = static_cast<LibScene*>(scene)->entries;
        LibTransformOwner* model = static_cast<LibTransformOwner*>(entries[index].handle);

        if (entries[index].unk00 == 0 && entries[index].metadata->kind == 1)
        {
            if (enabled)
            {
                model->draw_flags |= LIB_DRAW_BUCKET_7;
            }
            else
            {
                model->draw_flags &= ~LIB_DRAW_BUCKET_7;
            }
        }
    }
}

/**
 * @brief Set the default draw bucket of every shadow model in the object's scene.
 * @param bucket Draw bucket.
 */
void FieldObject::set_shadow_draw_bucket(u8 bucket)
{
    for (LibTransformOwner* entry =
             static_cast<LibTransformOwner*>(lib_find_renderable_entry(static_cast<LibEntryManager*>(scene), 0));
         entry != 0;
         entry = static_cast<LibTransformOwner*>(
             lib_find_next_renderable_entry(static_cast<LibEntryManager*>(scene), entry)))
    {
        if (entry->type_id == LIB_SHADOW_MODEL_TYPE)
        {
            static_cast<LibShadowModel*>(entry)->default_draw_bucket = bucket;
        }
    }
}

/**
 * @brief Set whether the object's shadow models also write their shadow into frame alpha, and rebuild them.
 * @param enabled Whether the shadows write frame alpha.
 */
void FieldObject::set_shadow_alpha_write(u8 enabled)
{
    if (scene == 0)
    {
        return;
    }

    for (LibTransformOwner* entry =
             static_cast<LibTransformOwner*>(lib_find_renderable_entry(static_cast<LibEntryManager*>(scene), 0));
         entry != 0;
         entry = static_cast<LibTransformOwner*>(
             lib_find_next_renderable_entry(static_cast<LibEntryManager*>(scene), entry)))
    {
        if (entry->type_id == LIB_SHADOW_MODEL_TYPE)
        {
            LibShadowModel* model = static_cast<LibShadowModel*>(entry);
            model->writes_shadow_alpha = enabled;

            model->invalidate();
        }
    }
}

/** @brief Detach the object, stop its sounds and queue it on the release rings. */
void FieldObject::release()
{
    lib_object_detach_owner(this);
    g_field_context_ref->context->sounds->stop_sounds_with_key(object_id);
    append_to_ring(g_field_context_ref->context->release_rings, this);
}

/**
 * @brief Set the light mask of every renderable entry of the object.
 * @param value Light mask.
 */
void FieldObject::set_light_mask(u32 value)
{
    if (scene == 0)
    {
        return;
    }

    for (LibColorModel* entry =
             static_cast<LibColorModel*>(lib_find_renderable_entry(static_cast<LibEntryManager*>(scene), 0));
         entry != 0;
         entry = static_cast<LibColorModel*>(
             lib_find_next_renderable_entry(static_cast<LibEntryManager*>(scene), entry)))
    {
        entry->light_mask = value;
    }
}

/**
 * @brief Set the start delay of the object's link lists and collision shapes, recording in physics_frozen whether it
 * is negative, which stops them for good.
 * @param object FieldObject with the scene.
 * @param delay Ticks before the physics starts, or negative to keep it stopped.
 */
void set_physics_delay(void* object, float delay)
{
    FieldObject* owner = static_cast<FieldObject*>(object);
    LibEntryManager* manager = static_cast<LibEntryManager*>(owner->scene);

    if (!manager)
    {
        return;
    }

    if (delay < 0.0f)
    {
        owner->physics_frozen = 1;
    }
    else
    {
        owner->physics_frozen = 0;
    }

    s32 count = manager->header->count;

    for (s32 i = 0; i < count; i++)
    {
        switch (manager->entries[i].metadata->kind)
        {
        case LIB_SCENE_ENTRY_LINK_LIST:
            static_cast<FieldDelayedLinkList*>(manager->entries[i].handle)->delay = delay;
            break;
        case LIB_SCENE_ENTRY_CAPSULE:
            static_cast<FieldDelayedCapsule*>(manager->entries[i].handle)->delay = delay;
            break;
        case LIB_SCENE_ENTRY_SPHERE:
            static_cast<FieldDelayedSphere*>(manager->entries[i].handle)->delay = delay;
            break;
        case LIB_SCENE_ENTRY_PLANE:
            static_cast<FieldDelayedPlane*>(manager->entries[i].handle)->delay = delay;
            break;
        case LIB_SCENE_ENTRY_BOX:
            static_cast<FieldDelayedBox*>(manager->entries[i].handle)->delay = delay;
            break;
        }
    }
}

/** @brief Re-apply the stored is_hidden and models_hidden settings to a loaded scene. */
void FieldObject::restore_visibility()
{
    if (scene && type_flags != FIELD_TYPE_MAP_OBJECT)
    {
        if (!is_hidden)
        {
            set_visible(1, 0);
        }

        if (models_hidden)
        {
            set_models_visible(0);
        }
    }
}

/**
 * @brief Store !enable in models_hidden, then show or hide the scene's kind-1 shadow models and shadow model copies.
 * @param enable Nonzero to show.
 */
void FieldObject::set_models_visible(u8 enable)
{
    models_hidden = !enable;

    if (scene)
    {
        s32 count = static_cast<LibEntryManager*>(scene)->header->count;

        for (s32 i = 0; i < count; i++)
        {
            LibManagedEntry* entries = static_cast<LibEntryManager*>(scene)->entries;

            if (entries[i].metadata->kind == 1)
            {
                LibTransformOwner* object = static_cast<LibTransformOwner*>(entries[i].handle);

                if (object->type_id == LIB_SHADOW_MODEL_COPY_TYPE || object->type_id == LIB_SHADOW_MODEL_TYPE)
                {
                    if (!enable)
                    {
                        object->draw_flags |= LIB_DRAW_HIDDEN;
                    }
                    else
                    {
                        object->draw_flags &= ~LIB_DRAW_HIDDEN;
                    }
                }
            }
        }
    }
}

/**
 * @brief Show or hide the scene and, when showing, re-apply models_hidden; optionally store the setting.
 * @param enable Nonzero to show.
 * @param update Nonzero to store !enable in is_hidden.
 */
void FieldObject::set_visible(u8 enable, s32 update)
{
    if (scene)
    {
        lib_scene_set_hidden(static_cast<LibEntryManager*>(scene), !enable);

        if (enable)
        {
            set_models_visible(!models_hidden);
        }
    }

    if (update)
    {
        is_hidden = !enable;
    }
}

/**
 * @brief Test whether the object is loaded and its activation delay has run out.
 * @return True when the object has a scene, isn't unloaded and its activation delay isn't positive.
 */
bool FieldObject::is_active()
{
    if (scene == 0)
    {
        return false;
    }

    if (is_unloaded)
    {
        return false;
    }

    return !(activation_delay > 0.0f);
}

s32 func_46F910(LibEntryManager* scene, LibEntryManager* source, s32 flag);

extern const char g_root_name[];

/**
 * @brief Create the object's scene if it has none.
 * @param object Object to check.
 * @return True when the object has a scene.
 */
static inline bool field_object_ensure_scene(FieldObject* object)
{
    if (!object->scene)
    {
        object->scene = new (0) FieldScene;

        if (!object->scene)
        {
            return false;
        }
    }

    return true;
}

/**
 * @brief Bind the object to its scene's 'Root' transform and push its orientation and position to it.
 * @param object Object to bind.
 * @return True when the scene has the transform.
 */
static inline bool field_object_bind_transform(FieldObject* object)
{
    object->transform = lib_find_transform_entry(static_cast<LibEntryManager*>(object->scene), g_root_name);

    if (object->transform)
    {
        static_cast<LibTransformOwner*>(object->transform)->set_orientation(
            reinterpret_cast<const LibVector4*>(&object->rotation));
        object->position.w = 1.0f;
        static_cast<LibTransformOwner*>(object->transform)->set_translation_vector(
            reinterpret_cast<const LibVector4*>(&object->position));

        if (object->scale.x != 1.0f || object->scale.y != 1.0f || object->scale.z != 1.0f)
        {
            object->scale_changed = 1;
        }

        static_cast<LibTransformOwner*>(object->transform)->update_transform_matrix();
    }
    else
    {
        return false;
    }

    return true;
}

/**
 * @brief Copy another object's scene into this one through a temporary renderer and bind the copy.
 * @param other Object whose scene is copied.
 * @return One on success, zero when the scene cannot be created, copied or bound.
 */
s32 FieldObject::copy_from(void* other)
{
    FieldObject* source = static_cast<FieldObject*>(other);

    if (!field_object_ensure_scene(this))
    {
        return 0;
    }

    resource_key = source->resource_key;
    LibRenderer* renderer = new (0) LibRenderer(g_display);
    static_cast<LibScene*>(source->scene)->renderer = renderer;

    if (!func_46F910(static_cast<LibEntryManager*>(scene), static_cast<LibEntryManager*>(source->scene), 1))
    {
        return 0;
    }

    LibListSentinel* entry;
    LibListSentinel* next = renderer->sentinel.previous;

    for (;;)
    {
        if (&renderer->sentinel == next)
        {
            break;
        }

        entry = next;
        next = next->previous;
        lib_object_detach_owner(entry);
        static_cast<LibRenderer*>(g_renderer)->insert_node_after(g_renderer, entry, -1);
    }

    delete renderer;
    static_cast<LibScene*>(scene)->renderer = static_cast<LibRenderer*>(g_renderer);
    static_cast<LibScene*>(source->scene)->renderer = static_cast<LibRenderer*>(g_renderer);

    s32 count = static_cast<LibEntryManager*>(scene)->header->count;

    for (s32 i = 0; i < count; i++)
    {
        LibTransformOwner* object =
            static_cast<LibTransformOwner*>(static_cast<LibEntryManager*>(scene)->entries[i].handle);

        if (object && object->type_id == 0x100)
        {
            static_cast<LibModel*>(object)->create_render_channels();
        }
    }

    for (LibTransformOwner* object = static_cast<LibTransformOwner*>(
             lib_find_renderable_entry(static_cast<LibEntryManager*>(scene), 0));
         object != 0;
         object = static_cast<LibTransformOwner*>(
             lib_find_next_renderable_entry(static_cast<LibEntryManager*>(scene), object)))
    {
        static_cast<LibModel*>(object)->create_render_channels();
    }

    copy_source = source;
    is_copy = 1;
    is_loaded = 1;
    lib_scene_set_fog(static_cast<LibEntryManager*>(scene),
                  g_field_context_ref->context->camera->active_camera->fog_enabled, 0);

    if (!field_object_bind_transform(this))
    {
        return 0;
    }

    return 1;
}

extern LibRenderer* g_active_renderer;

/**
 * @brief Build an object's scene objects, either straight into the main renderer or through a temporary one.
 *
 * With a temporary renderer the build runs in the resident heap when the field heap has less than 256 KB free, and
 * the built objects are moved into the main renderer afterwards. Shadow models then get mode 2.
 * @param separate True to build through a temporary renderer.
 * @param flag Build flag.
 * @return 1 on success, 0 when the renderer or the build fails.
 */
s32 FieldObject::build_scene_objects(bool separate, s32 flag)
{
    FlushCache(0);

    if (separate)
    {
        void* heap = resident_exchange_allocation_heap(0);
        LibRenderer* renderer = new (0) LibRenderer(g_display);
        resident_exchange_allocation_heap(heap);

        if (!renderer)
        {
            return 0;
        }

        heap = resident_get_allocation_heap();
        s32 free_bytes;
        s32 used_bytes;
        resident_heap_measure(g_field_context_ref->context->resident_heap, &free_bytes, &used_bytes);

        if (free_bytes < 0x40000)
        {
            resident_exchange_allocation_heap(0);
        }

        g_active_renderer = renderer;

        if (!lib_scene_build_objects(static_cast<LibScene*>(scene), g_display, g_update_list, g_light_list,
                                     g_display_manager, renderer, flag != 0))
        {
            g_active_renderer = 0;
            resident_exchange_allocation_heap(heap);
            return 0;
        }

        resident_exchange_allocation_heap(heap);
        g_active_renderer = 0;

        LibListSentinel* entry;
        LibListSentinel* next = renderer->sentinel.previous;

        for (;;)
        {
            if (&renderer->sentinel == next)
            {
                break;
            }

            entry = next;
            next = next->previous;
            lib_object_detach_owner(entry);
            static_cast<LibRenderer*>(g_renderer)->insert_node_after(g_renderer, entry, -1);
        }

        static_cast<LibScene*>(scene)->renderer = static_cast<LibRenderer*>(g_renderer);
        delete renderer;
    }
    else if (!lib_scene_build_objects(static_cast<LibScene*>(scene), g_display, g_update_list, g_light_list,
                                      g_display_manager, static_cast<LibRenderer*>(g_renderer), flag != 0))
    {
        return 0;
    }

    (static_cast<LibEntryManager*>(scene))->func_00472720(1);

    for (LibColorModel* model =
             static_cast<LibColorModel*>(lib_find_renderable_entry(static_cast<LibEntryManager*>(scene), 0));
         model != 0;
         model = static_cast<LibColorModel*>(
             lib_find_next_renderable_entry(static_cast<LibEntryManager*>(scene), model)))
    {
        if (model->type_id == LIB_SHADOW_MODEL_TYPE)
        {
            model->dest_alpha_test = 2;
            model->header_dirty = 1;
        }
    }

    return 1;
}

extern FieldObject* g_building_object;

/**
 * @brief Set the scene's fog setting, when the object has a scene.
 * @param object Object to update.
 * @param enabled Nonzero to enable fog.
 */
static inline void field_object_apply_fog(FieldObject* object, s32 enabled)
{
    if (object->scene)
    {
        lib_scene_set_fog(static_cast<LibEntryManager*>(object->scene), enabled != 0, 0);
    }
}

/**
 * @brief Load the actor resource selected by its key into a fresh scene and bind the scene.
 *
 * The global light colour is kept across the build, clamped to non-negative values.
 * @param key Resource key, or -1 for no resource.
 * @return One on success or for key -1, zero when the resource, the scene build or the binding fails.
 */
s32 FieldObject::load_resource(s32 key)
{
    if (scene)
    {
        lib_scene_release_entries(static_cast<LibEntryManager*>(scene));
    }

    resource_key = key;

    if (resource_key == -1)
    {
        return 1;
    }

    void* resource = g_field_context_ref->context->archives->find_entry_data('CHAR', key, 0);

    if (!resource)
    {
        return 0;
    }

    if (!field_object_ensure_scene(this))
    {
        return 0;
    }

    lib_scene_use_data(static_cast<LibEntryManager*>(scene), (u8*)RESIDENT_ALIGN_RESOURCE(resource));
    float red = g_light_list->ambient.x;
    float green = g_light_list->ambient.y;
    float blue = g_light_list->ambient.z;
    u8 saved_flag = D_001B655C;
    s32 build_flag = (type_flags & (FIELD_TYPE_PLAYER | FIELD_TYPE_MAP_OBJECT)) != 0;
    g_building_object = this;

    if (!build_scene_objects(!(type_flags & FIELD_TYPE_PLAYER), build_flag))
    {
        return 0;
    }

    if (!(type_flags & FIELD_TYPE_PLAYER))
    {
        set_visible(0, 0);
    }

    g_building_object = 0;
    is_loaded = 1;
    LibLightList* lights = g_light_list;

    if (red < 0.0f)
    {
        red = 0.0f;
    }

    if (green < 0.0f)
    {
        green = 0.0f;
    }

    if (blue < 0.0f)
    {
        blue = 0.0f;
    }

    lights->ambient.x = red;
    lights->ambient.y = green;
    lights->ambient.z = blue;
    static_cast<LibRenderer*>(g_renderer)->unk4458->unk9d = saved_flag;
    field_object_apply_fog(this, g_field_context_ref->context->camera->active_camera->fog_enabled);

    FieldMapObject* focus = static_cast<FieldMapObject*>(g_field_context_ref->context->loader->current_object);

    if (focus && (focus->map_flags & 0x10) && !(type_flags & FIELD_TYPE_PLAYER))
    {
        func_004724A0(static_cast<LibEntryManager*>(scene));
    }

    ResidentContext* context = g_field_context_ref->context;

    if (context->wait_skip_count < 2)
    {
        context->wait_skip_count = 2;
    }

    lib_scene_set_fog(static_cast<LibEntryManager*>(scene),
                  g_field_context_ref->context->camera->active_camera->fog_enabled, 0);

    if (!field_object_bind_transform(this))
    {
        return 0;
    }

    return 1;
}

/**
 * @brief Create the object's scene if it has none.
 * @param object FieldObject to give a scene.
 * @return 1 when the object has a scene, 0 when it cannot be allocated.
 */
u32 create_object_scene(void* object)
{
    FieldObject* owner = static_cast<FieldObject*>(object);

    if (!owner->scene)
    {
        owner->scene = new (0) FieldScene;

        if (!owner->scene)
        {
            return 0;
        }
    }

    return 1;
}

/**
 * @brief Destroy the scene, mark the object as unloaded and reset the activation delay to 3.0.
 * @param value Release mode; the release ring passes zero.
 */
void FieldObject::unload(s32 value)
{
    if (scene)
    {
        static_cast<LibEntryManager*>(scene)->destroy();
        scene = 0;
    }

    is_unloaded = 1;
    is_loaded = false;
    transform = 0;
    activation_delay = 3.0f;
}

/**
 * @brief Store the blend mode unless it is -1, then apply the blend mode and the object's color to every renderable
 *        entry of the scene; LibShadowModelCopy entries only take the color's w.
 * @param arg Blend mode, or -1 to keep the stored one.
 */
void FieldObject::apply_blend_mode(void* arg)
{
    if ((s32)arg != -1)
    {
        blend_mode = (u32)arg;
    }

    if (scene)
    {
        for (LibColorModel* model =
                 static_cast<LibColorModel*>(lib_find_renderable_entry(static_cast<LibEntryManager*>(scene), 0));
             model;
             model = static_cast<LibColorModel*>(
                 lib_find_next_renderable_entry(static_cast<LibEntryManager*>(scene), model)))
        {
            if (model->type_id == LIB_SHADOW_MODEL_COPY_TYPE)
            {
                static_cast<LibShadowModelCopy*>(model)->opacity = color.w;
            }
            else
            {
                model->set_blend_mode(blend_mode);
                copy_vector(&model->color_modulation, reinterpret_cast<const LibVector4*>(&color));
                model->update_combined_color_factor();
            }
        }
    }
}

/** @brief Store the component product of the base color factor and the modulation. */
void LibColorModel::update_combined_color_factor()
{
    vu0_multiply_xyzw(&combined_color_factor, &base_color_factor, &color_modulation);
}

/**
 * @brief Push the object's position, rotation and scale to its bound transform.
 */
void FieldObject::push_transform()
{
    if (transform)
    {
        static_cast<LibTransformOwner*>(transform)->set_orientation(
            reinterpret_cast<const LibVector4*>(&rotation));
        position.w = 1.0f;
        static_cast<LibTransformOwner*>(transform)->set_translation_vector(
            reinterpret_cast<const LibVector4*>(&position));

        if (transform_locked)
        {
            static_cast<LibTransformOwner*>(transform)->set_scale_vector(
                reinterpret_cast<const LibVector4*>(&scale));
        }
        else if (scale_changed && scene)
        {
            if (scale.x == 1.0f && scale.y == 1.0f && scale.z == 1.0f)
            {
                scale_changed = 0;
            }

            s32 count = static_cast<LibEntryManager*>(scene)->header->count;

            for (s32 i = 0; i < count; i++)
            {
                LibManagedEntry* entries = static_cast<LibEntryManager*>(scene)->entries;

                if (entries[i].metadata->kind == 1)
                {
                    LibTransformOwner* entry = static_cast<LibTransformOwner*>(entries[i].handle);

                    if (entry)
                    {
                        entry->set_scale_vector(reinterpret_cast<const LibVector4*>(&scale));
                    }
                }
            }
        }
    }
}

/**
 * @brief Load the object again, from its copy source when it is a copy or from its resource key otherwise, then
 *        re-apply the stored blend mode and visibility settings.
 * @return One on success, zero when the source is not ready or loading fails.
 */
s32 FieldObject::reload()
{
    if (is_copy)
    {
        if (!(copy_source->activation_delay <= 0.0f))
        {
            return 0;
        }

        if (!copy_from(copy_source))
        {
            return 0;
        }
    }
    else if (!load_resource(resource_key))
    {
        return 0;
    }

    apply_blend_mode((void*)blend_mode);

    if (is_hidden)
    {
        set_visible(0, 0);
    }

    if (models_hidden)
    {
        set_models_visible(0);
    }

    if (physics_frozen)
    {
        set_physics_delay(this, -1.0f);
    }

    return 1;
}

/**
 * @brief Queue a reload request once the object is marked unloaded, then count the activation delay down and restore
 *        the object's visibility when it runs out.
 */
void FieldObject::update()
{
    if (is_unloaded && !unload_pending && !keep_unloaded && !g_field_context_ref->context->state_flags.menu_open &&
        !g_field_context_ref->context->state_flags.exit_pending)
    {
        unload_pending = 1;
        FieldReloadRequest* request = new (0) FieldReloadRequest;
        request->target = this;
        g_update_list->append_node(request, -1);
    }

    if (is_loaded)
    {
        if (activation_delay > 0.0f)
        {
            activation_delay -= g_frame_ticks;

            if (activation_delay <= 0.0f)
            {
                activation_delay = 0.0f;
                restore_visibility();
            }
        }
        else
        {
            activation_delay -= g_frame_ticks;
        }
    }
}

/** @brief Destroy the scene, then the list object. */
FieldObject::~FieldObject()
{
    if (scene)
    {
        static_cast<LibEntryManager*>(scene)->destroy();
        scene = 0;
    }
}

/** @brief Set the default vectors, clear the scene pointers and flags, and set no resource and a 3.0 delay. */
FieldObject::FieldObject()
{
    scene = 0;
    transform = 0;
    copy_source = 0;
    position = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    scale = FieldVec4A(1.0f, 1.0f, 1.0f, 1.0f);
    rotation = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    initial_color = color = FieldVec4A(1.0f, 1.0f, 1.0f, 1.0f);
    blend_mode = 0;
    type_flags = 0;
    resource_key = -1;
    activation_delay = 3.0f;
    is_copy = 0;
    is_unloaded = 0;
    unload_pending = 0;
    is_loaded = false;
    scale_changed = 0;
    is_hidden = 0;
    models_hidden = 0;
    physics_frozen = 0;
    transform_locked = 0;
    keep_unloaded = 0;
}

/** @brief Destroy the request. */
FieldReloadRequest::~FieldReloadRequest()
{
}

/**
 * @brief Report this request's list kind.
 * @return Fourteen.
 */
s32 FieldReloadRequest::get_default_list_kind()
{
    return 14;
}

/**
 * @brief Move the object.
 * @param value New position.
 */
void FieldObject::set_position(const FieldVec4A* value)
{
    position = *value;
}
