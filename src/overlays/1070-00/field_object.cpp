#include "include_asm.h"
#include "overlays/1070-00/text_001F2BB0.h"
#include "overlays/1070-00/text_00284BF0.h"
#include "overlays/lib/render_channels.h"
#include "main/resident_data.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/lib/heap_probe.h"
#include "vu0.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/script_object.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/look_at_transform.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/save_data.h"
#include "angle.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/menu_windows.h"
#include "types.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/field_save.h"
#include "overlays/1067-00/field_duration.h"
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
#include "overlays/1067-00/field_object.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene_objects.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/1067-00/delayed_link_list.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/light_list.h"
#include "main/decode.h"
#include "main/heap.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/camera_commands.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/resource_channel.h"
#include "overlays/lib/message_window.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/quaternion_inlines.h"
#include "main/entry_table.h"
#include "main/utility.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/shape_channel.h"
#include "overlays/1067-00/field_delta.h"
#include "clamp.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/particle_effects.h"

extern void* D_001B6620;

void func_121E80(void* owner, void* object);

/** @brief Destroy the printer: free the font image unless it is shared, and the packet. */
LibScreenText::~LibScreenText()
{
    if (!shared_font)
    {
        delete font_image;
    }

    delete packet;
}

/** @brief Free the packet storage unless it is borrowed. */
LibPacketBuffer::~LibPacketBuffer()
{
    if (!unk14)
    {
        delete unk04;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_object", func_001FBD30);

void func_001FBDC0(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

s32 func_001FBDF0(void* object)
{
    return 14;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_object", func_001FBE00);

/** Bit of the fast-forward request's flags. */
enum
{
    FAST_FORWARD_AT_60_FPS = 0x1
};

/**
 * @brief Start the object's link lists and run them ahead by the stored ticks at 30 or 60 frames a second, then
 * release the request; while the object's activation delay is still positive, wait.
 */
void FieldLinkFastForwardRequest::update()
{
    FieldObject* object = reinterpret_cast<FieldObject*>(
        g_field_context_ref->context->object_manager->find_object_by_id(object_id, -1));

    if (object)
    {
        if (!(object->activation_delay <= 0.0f))
        {
            return;
        }

        LibEntryManager* manager = object->scene;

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

void func_001FC8E0(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

/**
 * @brief Set the default draw bucket of every shadow model in the object's scene.
 * @param bucket Draw bucket.
 */
void FieldObject::set_shadow_draw_bucket(u8 bucket)
{
    for (LibTransformOwner* entry =
             static_cast<LibTransformOwner*>(lib_find_renderable_entry(scene, 0));
         entry != 0;
         entry = static_cast<LibTransformOwner*>(
             lib_find_next_renderable_entry(scene, entry)))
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
             static_cast<LibTransformOwner*>(lib_find_renderable_entry(scene, 0));
         entry != 0;
         entry = static_cast<LibTransformOwner*>(
             lib_find_next_renderable_entry(scene, entry)))
    {
        if (entry->type_id == LIB_SHADOW_MODEL_TYPE)
        {
            LibShadowModel* model = static_cast<LibShadowModel*>(entry);
            model->writes_shadow_alpha = enabled;

            model->invalidate();
        }
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_object", func_001FCA80);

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
             static_cast<LibColorModel*>(lib_find_renderable_entry(scene, 0));
         entry != 0;
         entry = static_cast<LibColorModel*>(
             lib_find_next_renderable_entry(scene, entry)))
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
    LibEntryManager* manager = owner->scene;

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
        s32 count = scene->header->count;

        for (s32 i = 0; i < count; i++)
        {
            LibManagedEntry* entries = scene->entries;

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
        lib_scene_set_hidden(scene, !enable);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_object", func_001FCF10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_object", func_001FD1C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_object", func_001FD390);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_object", func_001FD640);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_object", func_001FD930);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_object", func_001FD9E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_object", func_001FDA90);

/**
 * @brief Push the object's position, rotation and scale to its bound transform.
 */
void FieldObject::push_transform()
{
    if (transform)
    {
        transform->set_orientation(
            reinterpret_cast<const LibVector4*>(&rotation));
        position.w = 1.0f;
        transform->set_translation_vector(
            reinterpret_cast<const LibVector4*>(&position));

        if (transform_locked)
        {
            transform->set_scale_vector(
                reinterpret_cast<const LibVector4*>(&scale));
        }
        else if (scale_changed && scene)
        {
            if (scale.x == 1.0f && scale.y == 1.0f && scale.z == 1.0f)
            {
                scale_changed = 0;
            }

            s32 count = scene->header->count;

            for (s32 i = 0; i < count; i++)
            {
                LibManagedEntry* entries = scene->entries;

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_object", func_001FDE00);

/** @brief Destroy the scene, then the list object. */
FieldObject::~FieldObject()
{
    if (scene)
    {
        scene->destroy();
        scene = 0;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_object", func_001FE050);
