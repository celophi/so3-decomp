#include "include_asm.h"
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
#include "main/release_queue.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/script_actor_commands.h"

extern const char g_numbers_format[];
extern const char g_p_format[];
extern const char g_numbers_format_2[];
extern const char g_numbers_format_3[];
extern const char g_polygon_character_cpp_name[];
extern const char g_root_text[];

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

/** @brief Detach the label and queue it for release. */
void FieldObjectLabel::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Report the label's list kind.
 * @return Fourteen.
 */
s32 FieldObjectLabel::get_default_list_kind()
{
    return 14;
}

/**
 * @brief Test a script shape's trigger flags.
 * @param shape Shape to test.
 * @param mask EVENT_TRIGGER_ bits.
 * @return True when any of the bits is set.
 */
template <class Shape>
static inline bool has_triggers(const Shape* shape, u32 mask)
{
    return (shape->triggers & mask) ? true : false;
}

/**
 * @brief Test whether the shape is the end of the circular list.
 * @param list List head.
 * @param shape Shape reached.
 * @return True at the end.
 */
static inline bool is_last_shape(const FieldListLinks* list, const FieldListLinks* shape)
{
    return list == shape ? true : false;
}

/**
 * @brief Read a vector's x component.
 * @param vector Vector to read.
 * @return The component.
 */
static inline float vector_x(const FieldVec4A* vector)
{
    return vector->x;
}

/**
 * @brief Print the object's position beside it when the debug options show this kind of label.
 *
 * The player's label also has the map, heading and rotation. It turns red when a shape that triggers at a script
 * position is near the camera's line of sight and purple when one is a bit further away.
 */
void FieldObjectLabel::update()
{
    char buffer[128];

    FieldDebugState* state = g_field_context_ref->context->debug_state;

    if (!state)
    {
        return;
    }

    if (state->paused || g_field_context_ref->context->unkde_3 || !g_screen_text)
    {
        return;
    }

    if (g_field_context_ref->context->state_flags.menu_active)
    {
        return;
    }

    if (!object)
    {
        return;
    }

    if (!model)
    {
        return;
    }

    if ((field_debug_options(state) & 0x10 && unk18 == 0) ||
        (field_debug_options(g_field_context_ref->context->debug_state) & 0x20 && unk18 == 1) ||
        (field_debug_options(g_field_context_ref->context->debug_state) & 0x40 && unk18 == 2))
    {
        const FieldVec4A* position = &object->position;

        if (object->type_flags & FIELD_TYPE_PLAYER)
        {
            const FieldVec4A* rotation = &object->rotation;
            LibMatrix44Value matrix;

            vu0_start_microprogram_720_vf5(rotation);
            matrix_row_vector(matrix, 3).x = 0.0f;
            matrix_row_vector(matrix, 3).y = 0.0f;
            matrix_row_vector(matrix, 3).z = 0.0f;
            matrix_row_vector(matrix, 3).w = 1.0f;
            vu0_wait_microprogram();
            vu0_store_rows_vf8_vf10(&matrix);
            FieldVec4B forward(0.0f, 0.0f, 1.0f, 1.0f);
            lib_transform_vector(&matrix, &forward, &forward);
            float scaled = 360.0f * -atan2f(forward.x, forward.z);
            // TODO: x is read through a helper and the context reference is kept in a local; written into the call the
            // context load is scheduled two instructions early.
            float x = vector_x(position);
            ResidentContextRef* ref = g_field_context_ref;
            float degrees = scaled / 6.2831855f;
            u32 map_index = ref->context->loader->map_index;
            sprintf(buffer, g_numbers_format, (s32)x, (s32)position->y, (s32)position->z, (s32)degrees, map_index,
                    rotation->x, rotation->y, rotation->z, rotation->w);

            FieldListLinks* list = g_field_context_ref->context->event_shapes->list_head();
            FieldListLinks* node = list;
            FieldVec4B angles(0.0f, 0.0f, 0.0f, 1.0f);
            lib_direction_angles_xz(reinterpret_cast<LibVector4*>(&angles),
                                    reinterpret_cast<const LibVector4*>(&g_field_context_ref->context->camera->view_direction), 0.0f);
            FieldVec4B quaternion;
            lib_quaternion_from_euler(&quaternion, &angles.x);
            LibMatrix44Value view;
            vu0_start_microprogram_720_vf5(&quaternion);
            matrix_row_vector(view, 3).x = 0.0f;
            matrix_row_vector(view, 3).y = 0.0f;
            matrix_row_vector(view, 3).z = 0.0f;
            matrix_row_vector(view, 3).w = 1.0f;
            vu0_wait_microprogram();
            vu0_store_rows_vf8_vf10(&view);
            FieldMapWindow* window = g_field_context_ref->context->loader->map_window;
            s32 explored = window ? window->shows_explored_cells() != 0 : 0;
            bool near_shape = false;
            bool far_shape = false;

            for (;;)
            {
                node = node->next;

                if (is_last_shape(list, node))
                {
                    break;
                }

                FieldEventShape* shape = static_cast<FieldEventShape*>(node);

                if (shape->shape_kind & 1)
                {
                    continue;
                }

                if (shape->shape_kind & 2)
                {
                    FieldScriptRectShape* rect = static_cast<FieldScriptRectShape*>(shape);

                    if (!has_triggers(rect, EVENT_TRIGGER_SCRIPT_POSITION))
                    {
                        continue;
                    }

                    if (!rect->skip_preload)
                    {
                    }
                    else
                    {
                        continue;
                    }
                }
                else
                {
                    FieldScriptCylinderShape* cylinder = static_cast<FieldScriptCylinderShape*>(shape);

                    if (!has_triggers(cylinder, EVENT_TRIGGER_SCRIPT_POSITION) || cylinder->skip_preload)
                    {
                        continue;
                    }
                }

                FieldVec4B offset;
                const FieldVec4B* centre = &shape->centre;
                lib_transform_vector(&view, centre, &offset);
                offset -= reinterpret_cast<const FieldVec4B&>(object->position);
                float distance = field_length_xyz(offset);
                float limit = explored == 0 ? 2500.0f : 500.0f;

                if (distance < limit)
                {
                    near_shape = true;
                }
                else if (distance < 1.5f * limit)
                {
                    far_shape = true;
                }
            }

            if (near_shape)
            {
                g_screen_text->set_style(0x804040FF, -1, -1);
            }
            else if (far_shape)
            {
                g_screen_text->set_style(0x800080FF, -1, -1);
            }
        }
        else
        {
            if (object->type_flags & FIELD_TYPE_ENEMY)
            {
                FieldEnemyActor* enemy = static_cast<FieldEnemyActor*>(object);
                s32 kind = enemy->battle_formation;
                s32 group = enemy->battle_id;
                sprintf(buffer, g_p_format, enemy->object_id - 10000, (s32)position->x, (s32)position->y, (s32)position->z,
                        group, kind);
            }
            else if (object->type_flags & FIELD_TYPE_TREASURE_CHEST)
            {
                sprintf(buffer, g_numbers_format_2, (s32)position->x, (s32)position->y, (s32)position->z,
                        static_cast<FieldTreasureChest*>(object)->reward);
            }
            else
            {
                sprintf(buffer, g_numbers_format_3, (s32)position->x, (s32)position->y, (s32)position->z);
            }

            g_screen_text->set_style(0x80FFFFFF, -1, -1);
        }

        FieldVec4A screen = reinterpret_cast<const FieldVec4A&>(model->unk70);
        screen.x += 290.0f;
        LibDisplay* display = g_display;
        screen.y = (250.0f + screen.y) * (1.3333334f * (1.0714285f * (float)display->display_area.height) / (float)display->display_area.width);

        if (screen.x < 0.0f || screen.x > 640.0f || screen.y < 0.0f || screen.y > 448.0f)
        {
            return;
        }

        g_screen_text->set_position((s32)screen.x, (s32)screen.y);
        g_screen_text->print(buffer);
    }
}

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

/** @brief Detach the request and queue it for release. */
void FieldReloadRequest::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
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

/** @brief Release the debug label and the object's sounds, then queue the object for release. */
void FieldObject::release()
{
    lib_object_detach_owner(this);

    if (unk90)
    {
        lib_object_detach_owner(unk90);
        unk90->release();
        unk90 = 0;
    }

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

/**
 * @brief Create the object's scene if it has none.
 * @param object Object to check.
 * @return True when the object has a scene.
 */
static inline bool field_object_ensure_scene(FieldObject* object)
{
    if (!object->scene)
    {
        object->scene = new (199, g_polygon_character_cpp_name) FieldScene;

        if (!object->scene)
        {
            debug_report_error(202, g_polygon_character_cpp_name, 0xA05A, 0, 0, 0, 0);
            return false;
        }
    }

    return true;
}

s32 lib_scene_copy(LibEntryManager* scene, LibEntryManager* source, s32 flag);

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
    LibRenderer* renderer = new (377, g_polygon_character_cpp_name) LibRenderer(g_display);

    if (!renderer)
    {
        debug_report_error(380, g_polygon_character_cpp_name, 0xA0E8, 0, 0, 0, 0);
        return 0;
    }

    source->scene->renderer = renderer;

    if (!lib_scene_copy(scene, source->scene, 1))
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
    scene->renderer = static_cast<LibRenderer*>(g_renderer);
    source->scene->renderer = static_cast<LibRenderer*>(g_renderer);

    s32 count = scene->header->count;

    for (s32 i = 0; i < count; i++)
    {
        LibTransformOwner* object =
            static_cast<LibTransformOwner*>(scene->entries[i].handle);

        if (object && object->type_id == LIB_MODEL_TYPE)
        {
            static_cast<LibModel*>(object)->create_render_channels();
        }
    }

    for (LibTransformOwner* object = static_cast<LibTransformOwner*>(
             lib_find_renderable_entry(scene, 0));
         object != 0;
         object = static_cast<LibTransformOwner*>(
             lib_find_next_renderable_entry(scene, object)))
    {
        static_cast<LibModel*>(object)->create_render_channels();
    }

    copy_source = source;
    is_copy = 1;
    is_loaded = 1;
    return bind_scene_transform() != 0;
}

/**
 * @brief Set the scene's fog, bind the object to the scene's 'Root' transform and give the object its debug label.
 * @return One on success, zero when the scene has no such transform.
 */
s32 FieldObject::bind_scene_transform()
{
    lib_scene_set_fog(scene, g_field_context_ref->context->camera->active_camera->fog_enabled, 0);
    transform = static_cast<LibTransform*>(lib_find_transform_entry(scene, g_root_text));

    if (transform)
    {
        transform->set_orientation(reinterpret_cast<const LibVector4*>(&rotation));
        position.w = 1.0f;
        transform->set_translation_vector(reinterpret_cast<const LibVector4*>(&position));

        if (scale.x != 1.0f || scale.y != 1.0f || scale.z != 1.0f)
        {
            scale_changed = 1;
        }

        if (!unk90)
        {
            unk90 = new (356, g_polygon_character_cpp_name) FieldObjectLabel;
            g_update_list->append_node(unk90, -1);
            unk90->object = this;
            unk90->model = static_cast<LibColorModel*>(lib_find_renderable_entry(scene, 0));
        }
    }
    else
    {
        debug_report_error(363, g_polygon_character_cpp_name, 0xA033, 0, 0, 0, 0);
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
        LibRenderer* renderer = new (267, g_polygon_character_cpp_name) LibRenderer(g_display);
        resident_exchange_allocation_heap(heap);

        if (!renderer)
        {
            return 0;
        }

        heap = resident_get_allocation_heap();
        s32 free_bytes;
        s32 used_bytes;
        g_field_context_ref->context->resident_heap->get_usage(&free_bytes, &used_bytes);

        if (free_bytes < 0x40000)
        {
            resident_exchange_allocation_heap(0);
        }

        g_active_renderer = renderer;

        if (!lib_scene_build_objects(scene, g_display, g_update_list, g_light_list,
                                     g_display_manager, renderer, flag != 0))
        {
            g_active_renderer = 0;
            resident_exchange_allocation_heap(heap);
            debug_report_error(281, g_polygon_character_cpp_name, 0xA031, resource_key, 0, 0, 0);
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

        scene->renderer = static_cast<LibRenderer*>(g_renderer);
        delete renderer;
    }
    else if (!lib_scene_build_objects(scene, g_display, g_update_list, g_light_list,
                                      g_display_manager, static_cast<LibRenderer*>(g_renderer), flag != 0))
    {
        debug_report_error(303, g_polygon_character_cpp_name, 0xA031, 0, 0, 0, 0);
        ResidentHeap* heap = static_cast<ResidentHeap*>(resident_exchange_allocation_heap(0));
        heap->report_used_blocks();
        resident_exchange_allocation_heap(heap);
        return 0;
    }

    (scene)->skip_static_model_updates(1);

    for (LibColorModel* model =
             static_cast<LibColorModel*>(lib_find_renderable_entry(scene, 0));
         model != 0;
         model = static_cast<LibColorModel*>(
             lib_find_next_renderable_entry(scene, model)))
    {
        if (model->type_id == LIB_SHADOW_MODEL_TYPE)
        {
            model->dest_alpha_test = 2;
            model->header_dirty = 1;
        }
    }

    return 1;
}

/**
 * @brief Set the scene's fog setting, when the object has a scene.
 * @param object Object to update.
 * @param enabled Nonzero to enable fog.
 */
static inline void field_object_apply_fog(FieldObject* object, s32 enabled)
{
    if (object->scene)
    {
        lib_scene_set_fog(object->scene, enabled != 0, 0);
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
        lib_scene_release_entries(scene);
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

    lib_scene_use_data(scene, (u8*)RESIDENT_ALIGN_RESOURCE(resource));
    float red = g_light_list->ambient.x;
    float green = g_light_list->ambient.y;
    float blue = g_light_list->ambient.z;
    u8 saved_flag = g_frame_capture_mode;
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
        lib_scene_set_part_markers(scene);
    }

    ResidentContext* context = g_field_context_ref->context;

    if (context->wait_skip_count < 2)
    {
        context->wait_skip_count = 2;
    }

    if (!bind_scene_transform())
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
        owner->scene = new (199, g_polygon_character_cpp_name) FieldScene;

        if (!owner->scene)
        {
            debug_report_error(202, g_polygon_character_cpp_name, 0xA05A, 0, 0, 0, 0);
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
        scene->destroy();
        scene = 0;
    }

    if (unk90)
    {
        lib_object_detach_owner(unk90);
        unk90->release();
        unk90 = 0;
    }

    is_unloaded = 1;
    is_loaded = false;
    transform = 0;
    activation_delay = 3.0f;
}

/**
 * @brief Store the blend mode unless it is BLEND_MODE_KEEP, then apply the blend mode and the object's color to every renderable
 *        entry of the scene; LibShadowModelCopy entries only take the color's w.
 * @param mode Blend mode, or BLEND_MODE_KEEP to keep the stored one.
 */
void FieldObject::apply_blend_mode(s32 mode)
{
    if (mode != BLEND_MODE_KEEP)
    {
        blend_mode = mode;
    }

    if (scene)
    {
        for (LibColorModel* model =
                 static_cast<LibColorModel*>(lib_find_renderable_entry(scene, 0));
             model;
             model = static_cast<LibColorModel*>(
                 lib_find_next_renderable_entry(scene, model)))
        {
            if (model->type_id == LIB_SHADOW_MODEL_COPY_TYPE)
            {
                static_cast<LibShadowModelCopy*>(model)->opacity = color.w;
            }
            else
            {
                model->set_blend_mode(blend_mode);
                copy_vector(&model->color_modulation, reinterpret_cast<const LibVector4*>(&color));
                vu0_multiply_xyzw(&model->combined_color_factor, &model->base_color_factor, &model->color_modulation);
            }
        }
    }
}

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
 * @return False when the source is not ready or loading fails.
 */
bool FieldObject::reload()
{
    if (is_copy)
    {
        if (!(copy_source->activation_delay <= 0.0f))
        {
            return false;
        }

        if (!copy_from(copy_source))
        {
            return false;
        }
    }
    else if (!load_resource(resource_key))
    {
        return false;
    }

    apply_blend_mode(blend_mode);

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

    return true;
}

/**
 * @brief Queue a reload request once the object is marked unloaded, then count the activation delay down and restore
 *        the object's visibility when it runs out.
 */
void FieldObject::update()
{
    if (is_unloaded && !unload_pending && !g_field_context_ref->context->state_flags.menu_open &&
        !g_field_context_ref->context->state_flags.exit_pending)
    {
        unload_pending = 1;
        FieldReloadRequest* request = new (67, g_polygon_character_cpp_name) FieldReloadRequest;

        if (!request)
        {
            debug_report_error(70, g_polygon_character_cpp_name, 0xA0E7, 0, 0, 0, 0);
            return;
        }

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
        scene->destroy();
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
    unk90 = 0;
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
