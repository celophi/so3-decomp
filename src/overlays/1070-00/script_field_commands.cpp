#include "include_asm.h"
#include "overlays/lib/movie_player.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/field_script.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/paired_actors.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/lib/panel.h"
#include "main/utility.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/event_shapes.h"
#include "overlays/1067-00/animation_entries.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/1067-00/field_archive.h"
#include "overlays/lib/scene.h"
#include "main/decode.h"
#include "main/system.h"
#include "overlays/lib/renderer.h"
#include "ee.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "main/main.h"
#include "main/heap.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/color_fade.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "angle.h"
#include "overlays/lib/heap_probe.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/save_data.h"
#include "overlays/1067-00/follow_camera.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/script_field_commands.h"
#include "main/resident_data.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/model.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "main/sound.h"
#include "vu0.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "overlays/lib/depth_of_field.h"
#include "main/entry_table.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/script_command_tables.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/credits.h"
#include "overlays/1067-00/glow_effects.h"
#include "overlays/1067-00/fountain_effect.h"
#include "overlays/1067-00/menu_windows.h"
#include "overlays/1067-00/resource_buffer_loader.h"
#include "overlays/1067-00/script_party_commands.h"
#include "overlays/1067-00/sprite_grid_effect.h"
#include "overlays/1067-00/status_camera.h"
#include "overlays/lib/character.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1070-00/debug_build.h"
#include "main/release_queue.h"
#include "main/object.h"
#include "types.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/1067-00/text_transform.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/object_lists.h"

/** @brief Release the update-list helper and the held pair, then destroy the actor. */
inline FieldNamedActor::~FieldNamedActor()
{
    if (lighting_task != 0)
    {
        lib_object_detach_owner(lighting_task);
        lighting_task->release();
        lighting_task = 0;
    }

    if (shape_root != 0)
    {
        restore_shape_masks(this, shape_root, saved_shape_mask_0, saved_shape_mask_1);
    }
}

inline LibGrowQuadWidget::~LibGrowQuadWidget()
{
}

// TODO: Lib keeps this destructor out of line; this unit inlines it into the field label's destructor.
/** @brief Destroy the text, the frame and the container. */
inline LibFadeLabel::~LibFadeLabel()
{
}

extern const char g_sce_fld_map_cpp_name[];
extern const char g_camera01_text_2[];

/** Bit 31 of a shape owner operand: the id belongs to box and plane shapes rather than capsules. */
enum
{
    SHAPE_OWNER_BOXES = 0x80000000
};

/**
 * One-shot list object with vtable D_1507C0 in main data: on its first update it shows or hides the current map
 * scene's kind-1 entries, then releases itself.
 */
class FieldSceneEntryVisibility : public FieldListObject
{
public:
    /** @brief Destroy the object. */
    virtual ~FieldSceneEntryVisibility();

    /**
     * @brief Report the list kind used when registration requests the default.
     * @return Nine.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the object and queue it for release. */
    virtual void release();

    /** @brief Remove the object, then show or hide the current map's scene entries by mode. */
    virtual void update();

    s32 mode;
    float distance;
};

/** @brief Destroy the object. */
FieldSceneEntryVisibility::~FieldSceneEntryVisibility()
{
}

/** @brief Detach the object and queue it for release. */
void FieldSceneEntryVisibility::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Report the list kind used when registration requests the default.
 * @return Nine.
 */
s32 FieldSceneEntryVisibility::get_default_list_kind()
{
    return 9;
}

/**
 * @brief Script command: have the link system split each step into one substep per frame tick, or not.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::set_physics_substeps(u32 count)
{
    g_physics_substeps = (*current & 1) != 0;
    return 1;
}

/**
 * @brief Script command: remove every delayed field shape with the given owner id.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::remove_shapes_by_owner(u32 count)
{
    const u32* arg = current;
    current = arg + 1;
    u32 key = *arg;

    if (key & SHAPE_OWNER_BOXES)
    {
        key &= ~SHAPE_OWNER_BOXES;

        for (s32 i = 0; i < 64; i++)
        {
            LibLinkCollider* collider = static_cast<LibLinkCollider*>(g_retained_link_colliders[i]);

            if (collider)
            {
                switch (collider->type_id)
                {
                case FIELD_SHAPE_PLANE:
                    if (key == static_cast<FieldDelayedPlane*>(collider)->owner_id)
                    {
                        forget_link_collider(collider);
                        lib_object_detach_owner(collider);
                        collider->destroy();
                    }

                    break;
                case FIELD_SHAPE_BOX:
                    if (key == static_cast<FieldDelayedRect*>(collider)->owner_id)
                    {
                        forget_link_collider(collider);
                        lib_object_detach_owner(collider);
                        collider->destroy();
                    }

                    break;
                }
            }
        }
    }
    else
    {
        for (s32 i = 0; i < 64; i++)
        {
            LibLinkShape* shape = static_cast<LibLinkShape*>(g_retained_link_shapes[i]);

            if (shape && shape->type_id == FIELD_SHAPE_CAPSULE && key == static_cast<FieldDelayedCapsule*>(shape)->owner_id)
            {
                forget_link_shape(shape);
                lib_object_detach_owner(shape);
                shape->destroy();
            }
        }
    }

    return 1;
}

/**
 * @brief Move every delayed field shape with the given owner id to the next three script floats.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::move_shapes_by_owner(u32 count)
{
    u32 owner = *current++;
    s32 shape_count;
    LibVectorEntry position(0.0f, 0.0f, 0.0f, 1.0f);

    position.x = *(const float*)current++;
    position.y = *(const float*)current++;
    position.z = *(const float*)current++;

    if (owner & SHAPE_OWNER_BOXES)
    {
        shape_count = count_link_colliders();

        for (s32 i = 0; i < shape_count; i++)
        {
            LibListObject* object = g_retained_link_colliders[i];

            switch (static_cast<LibTransformOwner*>(object)->type_id)
            {
            case FIELD_SHAPE_PLANE:
                if ((owner & ~SHAPE_OWNER_BOXES) == static_cast<FieldDelayedPlane*>(object)->owner_id)
                {
                    static_cast<FieldDelayedPlane*>(object)->set_translation_vector(reinterpret_cast<LibVector4*>(&position));
                }

                break;
            case FIELD_SHAPE_BOX:
                if ((owner & ~SHAPE_OWNER_BOXES) == static_cast<FieldDelayedRect*>(object)->owner_id)
                {
                    static_cast<FieldDelayedRect*>(object)->set_translation_vector(reinterpret_cast<LibVector4*>(&position));
                }

                break;
            }
        }
    }
    else
    {
        shape_count = count_link_shapes();

        for (s32 i = 0; i < shape_count; i++)
        {
            LibListObject* object = g_retained_link_shapes[i];

            if (static_cast<LibTransformOwner*>(object)->type_id == FIELD_SHAPE_CAPSULE &&
                owner == static_cast<FieldDelayedCapsule*>(object)->owner_id)
            {
                static_cast<FieldDelayedCapsule*>(object)->set_translation_vector(reinterpret_cast<LibVector4*>(&position));
            }
        }
    }

    return 1;
}

/**
 * @brief Create a delayed box shape from the script floats and add it to the update list.
 * @param count Argument count; an eleventh argument is the owner id.
 * @return Always 1.
 */
s32 FieldDisplayScript::add_box_shape(u32 count)
{
    LibVector4 position;
    LibVector4 orientation;

    position.x = *(const float*)current++;
    position.y = *(const float*)current++;
    position.z = *(const float*)current++;
    position.w = 1.0f;
    orientation.x = *(const float*)current++;
    orientation.y = *(const float*)current++;
    orientation.z = *(const float*)current++;
    orientation.w = *(const float*)current++;
    float extent_x = *(const float*)current++;
    float extent_z = *(const float*)current++;
    float bounce = *(const float*)current++;
    s32 owner = -1;

    if (count > 10)
    {
        owner = *(const s32*)current;
    }

    if (extent_x < 0.0f)
    {
        FieldDelayedPlane* shape = new (811, g_sce_fld_map_cpp_name) FieldDelayedPlane;
        shape->set_translation_vector(&position);
        shape->set_orientation(&orientation);
        shape->bounce = bounce;
        shape->owner_id = owner;
        retain_link_collider(shape, 1);
        g_update_list->append_node(shape, -1);
    }
    else
    {
        FieldDelayedRect* shape = new (819, g_sce_fld_map_cpp_name) FieldDelayedRect;
        shape->set_translation_vector(&position);
        shape->set_orientation(&orientation);
        shape->bounce = bounce;
        shape->extent_x = extent_x;
        shape->extent_z = extent_z;
        shape->owner_id = owner;
        retain_link_collider(shape, 1);
        g_update_list->append_node(shape, -1);
    }

    return 1;
}

static inline void copy_vector_with_y(LibVector4* destination, const LibVector4* source, float y)
{
    LibVector4 copy;
    copy_vector(&copy, source);
    copy.y = y;
    copy_vector(destination, &copy);
}

/**
 * @brief Create a delayed capsule shape from the script floats and add it to the update list.
 * @param count Argument count; an eleventh argument is the owner id.
 * @return Always 1.
 */
s32 FieldDisplayScript::add_capsule_shape(u32 count)
{
    LibVector4 position;
    LibVector4 orientation;

    position.x = *(const float*)current++;
    position.y = *(const float*)current++;
    position.z = *(const float*)current++;
    position.w = 1.0f;
    orientation.x = *(const float*)current++;
    orientation.y = *(const float*)current++;
    orientation.z = *(const float*)current++;
    orientation.w = *(const float*)current++;
    float radius = *(const float*)current++;
    float length = *(const float*)current++;
    float bounce = *(const float*)current++;
    s32 owner = -1;

    if (count > 10)
    {
        owner = *(const s32*)current;
    }

    FieldDelayedCapsule* const shape = new (773, g_sce_fld_map_cpp_name) FieldDelayedCapsule;
    LibVector4* axis = &shape->local_axis;
    copy_vector(&shape->local_point, &LibVectorEntry(0.0f, 0.0f, 0.0f, 1.0f));
    copy_vector(axis, &LibVectorEntry(0.0f, 1.0f, 0.0f, 1.0f));
    shape->unretained = 1;
    shape->owner_id = owner;
    shape->set_translation_vector(&position);
    shape->set_orientation(&orientation);
    shape->bounce = bounce;
    shape->radius = radius;
    copy_vector_with_y(axis, &shape->local_axis, length);
    shape->transform_dirty = 1;
    retain_link_shape(shape, 1);
    g_update_list->append_node(shape, -1);
    return 1;
}

/**
 * @brief Script command: remove every occluder with the given id.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::remove_occluders(u32 count)
{
    g_field_context_ref->context->occluders->release_by_id(*current);
    return 1;
}

/**
 * @brief Script command: create an occluder node from the script's id, placement and size, and add it to the
 * context's occluder list.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::add_occluder(u32 count)
{
    LibVector4 translation;
    LibVector4 orientation;
    FieldOccluder* object = new FieldOccluder;

    if (object)
    {
        s32 id = *(const s32*)current++;
        translation.x = *(const float*)current++;
        translation.y = *(const float*)current++;
        translation.z = *(const float*)current++;
        orientation.x = *(const float*)current++;
        orientation.y = *(const float*)current++;
        orientation.z = *(const float*)current++;
        orientation.w = *(const float*)current++;
        float half_width = *(const float*)current++;
        float half_depth = *(const float*)current++;
        object->build_occluder(id, &translation, &orientation, half_width, half_depth, (*current & 1) != 0);
        g_field_context_ref->context->occluders->append_node(object, -1);
    }

    return 1;
}

/** Delayed fade timer that the field's force fields mix in after their Lib base. */
struct FieldTimedFade
{
    /** @brief Start with the fade stopped. */
    FieldTimedFade()
    {
        fade.updating = 0;
    }

    u8 unk00[4];
    FieldTimedValueState fade;
};

/** LibDirectionalField force field that removes itself once its fade runs out. */
class FieldFadingDirectionalField : public LibDirectionalField, public FieldTimedFade
{
public:
    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /**
     * @brief Allocate storage through the Lib heap.
     * @param size Bytes to allocate.
     * @return The storage.
     */
    static void* operator new(u32 size);

    FieldFadingDirectionalField()
    {
    }

    /** @brief Destroy the effect and its Lib bases. */
    virtual ~FieldFadingDirectionalField();

    /** @brief Update the effect, then fade its push out and remove it when the fade ends. */
    virtual void update();
};

/** LibRadialField force field that removes itself once its fade runs out. */
class FieldFadingRadialField : public LibRadialField, public FieldTimedFade
{
public:
    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /**
     * @brief Allocate storage through the Lib heap.
     * @param size Bytes to allocate.
     * @return The storage.
     */
    static void* operator new(u32 size);

    FieldFadingRadialField()
    {
    }

    /** @brief Destroy the effect and its Lib bases. */
    virtual ~FieldFadingRadialField();

    /** @brief Update the effect, then fade its push out and remove it when the fade ends. */
    virtual void update();
};

/** LibCylinderField force field that removes itself once its fade runs out. */
class FieldFadingCylinderField : public LibCylinderField, public FieldTimedFade
{
public:
    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /**
     * @brief Allocate storage through the Lib heap.
     * @param size Bytes to allocate.
     * @return The storage.
     */
    static void* operator new(u32 size);

    FieldFadingCylinderField()
    {
    }

    /** @brief Destroy the effect and its Lib bases. */
    virtual ~FieldFadingCylinderField();

    /** @brief Update the effect, then fade its minimum push out and remove it when the fade ends. */
    virtual void update();
};

/**
 * @brief Script command: add a force field (directional, radial or cylinder) with its parameters, fade timing,
 *        position and orientation to the context's object slots.
 * @param count Argument count (unused).
 * @return 1.
 */
s32 FieldDisplayScript::add_force_field(u32 count)
{
    s32 kind = *current++;
    float min_push = *(const float*)current++;
    float push_range = *(const float*)current++;
    float delay = *(const float*)current++;
    float duration = *(const float*)current++;
    FieldVec4A translation;
    translation.x = *(const float*)current++;
    translation.y = *(const float*)current++;
    translation.z = *(const float*)current++;
    translation.w = 1.0f;
    FieldVec4A orientation;
    orientation.x = *(const float*)current++;
    orientation.y = *(const float*)current++;
    orientation.z = *(const float*)current++;
    orientation.w = *(const float*)current++;
    LibForceField* field;

    switch (kind)
    {
    case 0:
    {
        FieldFadingDirectionalField* directional = new FieldFadingDirectionalField;
        directional->set_parameters(min_push, push_range);
        directional->fade.delay_remaining = delay;
        directional->fade.update_remaining = duration;
        field = directional;
        break;
    }
    case 1:
    {
        float third = *(const float*)current;
        FieldFadingRadialField* radial = new FieldFadingRadialField;
        radial->set_parameters(min_push, push_range, third);
        radial->fade.delay_remaining = delay;
        radial->fade.update_remaining = duration;
        field = radial;
        break;
    }
    case 2:
    {
        float third = *(const float*)current++;
        float fourth = *(const float*)current;
        FieldFadingCylinderField* cylinder = new FieldFadingCylinderField;
        cylinder->set_parameters(min_push, push_range, third, fourth);
        cylinder->fade.delay_remaining = delay;
        cylinder->fade.update_remaining = duration;
        field = cylinder;
        break;
    }
    }

    if (!g_field_context_ref->context->object_slots->add_object_slot(field))
    {
        delete field;
    }
    else
    {
        field->set_translation_vector(reinterpret_cast<const LibVector4*>(&translation));
        field->set_orientation(reinterpret_cast<const LibVector4*>(&orientation));
    }

    return 1;
}

/**
 * @brief Set up a renderer blur or glow pass from script flags; only flag 2 updates the settings, and it also sets the
 * enable flag.
 * @param pass Pass to update.
 * @param flags Script flags: 2 enables the pass, 4 masks it by the frame's alpha and 8 uses 16-bit images.
 * @param color Colour (the glow's brightness threshold).
 * @param mode Which blur levels are blended back.
 * @param strength How strongly the levels are blended back.
 * @param level_gain Extra weight each further level gets.
 */
static inline void field_set_screen_pass(LibRendererPass* pass, u32 flags, u32 color, s8 mode, float strength,
                                         float level_gain)
{
    if (flags & 2)
    {
        pass->alpha_masked = (flags & 4) != 0;
        pass->low_precision = (flags & 8) != 0;
        pass->mode = mode;
        pass->color = color;
        pass->strength = strength;
        pass->level_gain = level_gain;
    }

    pass->enabled = (flags & 2) != 0;
}

/**
 * @brief Script command: set up the renderer's glow pass (flags bit 0) or its blur pass.
 * @param count Argument count (unused).
 * @return 1.
 */
s32 FieldDisplayScript::set_screen_pass_command(u32 count)
{
    u32 flags = *current++;
    u32 color = *current & 0xFFFFFF;
    s8 mode = *current++ >> 24;
    float strength = *(const float*)current++;
    float level_gain = *(const float*)current;

    if (flags & 1)
    {
        field_set_screen_pass(static_cast<LibRenderer*>(g_renderer)->glow_pass, flags, color, mode, strength, level_gain);
    }
    else
    {
        field_set_screen_pass(static_cast<LibRenderer*>(g_renderer)->blur_pass, flags, color, mode, strength, level_gain);
    }

    return 1;
}

/**
 * @brief Script command: close the named door of the current map object, waiting until the object is ready.
 * @param count Number of argument words.
 * @return 1 once started, or 0 to retry next frame.
 */
s32 FieldDisplayScript::close_named_door(u32 count)
{
    FieldObject* object = g_field_context_ref->context->loader->current_object;

    if (!object || !object->is_active())
    {
        delay = 1.0f;
        return 0;
    }

    const char* name = reinterpret_cast<const char*>(current);
    current += 4;
    float speed = *(const float*)current++;
    s32 sound = 0;

    if (count > 5)
    {
        sound = *current;
    }

    FieldDoor* door = find_door_by_name(static_cast<FieldMapObject*>(g_field_context_ref->context->loader->current_object), name);

    if (door)
    {
        close_door(door, sound, speed);
    }

    return 1;
}

/**
 * @brief Script command: open the named door of the current map object, waiting until the object is ready.
 * @param count Number of argument words.
 * @return 1 once started, or 0 to retry next frame.
 */
s32 FieldDisplayScript::open_named_door(u32 count)
{
    s32 sound;
    float speed;
    FieldObject* object = g_field_context_ref->context->loader->current_object;

    if (!object || !object->is_active())
    {
        delay = 1.0f;
        return 0;
    }

    const char* name = reinterpret_cast<const char*>(current);
    current += 4;
    speed = *(const float*)current++;
    sound = 0;

    if (count > 5)
    {
        sound = *current;
    }

    FieldDoor* door = find_door_by_name(static_cast<FieldMapObject*>(object), name);

    if (door)
    {
        open_door(door, sound, speed);
    }

    return 1;
}

/**
 * @brief Measure the vector's xyz length.
 * @param v Vector to measure.
 * @return Length of the xyz components.
 */
static inline float field_length(const FieldVec4B& v)
{
    FieldVec4A out;
    vu0_length_xyz(&out, &v);
    return out.x;
}

/**
 * @brief Remove the object, then show or hide the current map scene's kind-1 entries.
 *
 * Mode 0 shows them all, mode 1 hides the ones marked with bit 4, and mode 2 hides the ones whose bounding sphere
 * is at least the distance away from the camera.
 */
void FieldSceneEntryVisibility::update()
{
    FieldObject* field = g_field_context_ref->context->loader->current_object;

    if (!field)
    {
        return;
    }

    LibScene* scene = static_cast<LibScene*>(field->scene);

    if (!scene)
    {
        return;
    }

    lib_object_detach_owner(this);
    release();
    s32 count = scene->header->count;

    switch (mode)
    {
    case 0:
        for (s32 i = 0; i < count; i++)
        {
            LibManagedEntry* entries = scene->entries;
            LibModel* model = static_cast<LibModel*>(entries[i].handle);

            if (entries[i].holds_model_entry == 0 && entries[i].metadata->kind == 1)
            {
                model->draw_flags &= ~LIB_DRAW_HIDDEN;
            }
        }

        break;
    case 1:
        for (s32 i = 0; i < count; i++)
        {
            LibManagedEntry* entries = scene->entries;
            LibModel* model = static_cast<LibModel*>(entries[i].handle);

            if (entries[i].holds_model_entry == 0 && entries[i].metadata->kind == 1)
            {
                if (model->get_draw_flags() & LIB_DRAW_CULLED)
                {
                    model->draw_flags |= LIB_DRAW_HIDDEN;
                }
            }
        }

        break;
    case 2:
    {
        FieldCameraMotion* motion = &g_field_context_ref->context->camera->motion;
        const FieldVec4B& camera = reinterpret_cast<const FieldVec4B&>(motion->current_position);

        for (s32 i = 0; i < count; i++)
        {
            LibManagedEntry* entries = scene->entries;
            LibModel* model = static_cast<LibModel*>(entries[i].handle);

            if (entries[i].holds_model_entry == 0 && entries[i].metadata->kind == 1)
            {
                LibVector4* bounds = &model->bounding_sphere;
                FieldVec4B offset;
                offset.x = model->base_transform.m[0][3];
                offset.y = model->base_transform.m[1][3];
                offset.z = model->base_transform.m[2][3];
                offset.w = 1.0f;
                offset = camera - offset;

                if (field_length(offset) - bounds->w >= distance)
                {
                    model->draw_flags |= LIB_DRAW_HIDDEN;
                }
            }
        }

        break;
    }
    }
}

/**
 * @brief Script command: show or hide the current map scene's kind-1 entries (see FieldSceneEntryVisibility::update).
 * @param count Number of arguments; the distance defaults to 1000.
 * @return 1.
 */
s32 FieldDisplayScript::set_scene_entry_visibility(u32 count)
{
    float distance = 1000.0f;
    s32 mode = *(const s32*)current++;

    if (count > 1)
    {
        distance = *(const float*)current;
    }

    FieldSceneEntryVisibility* object = new (536, g_sce_fld_map_cpp_name) FieldSceneEntryVisibility;
    object->mode = mode;
    object->distance = distance;
    g_update_list->append_node(object, -1);
    return 1;
}

/**
 * @brief Script command: add map flags to the current map object and apply the newly set ones.
 *
 * Bit 3 rebuilds the field's model entries, bit 4 those of every listed actor that wants it, bit 6 goes to the
 * context's FieldItemPanel, bit 8 turns on the model lights, bit 11 sets the clear colour from the model, and
 * bits 24 and 25 move the sound listener.
 * @param count Argument count (unused).
 * @return 1, or 0 with the wait cleared when there is no current field.
 */
s32 FieldDisplayScript::add_map_flags(u32 count)
{
    u32 old_flags;
    u32 flags;
    FieldListLinks* head;
    FieldListLinks* link;
    FieldMapObject* field;

    field = static_cast<FieldMapObject*>(g_field_context_ref->context->loader->current_object);

    if (!field)
    {
        delay = 1.0f;
        return 0;
    }

    old_flags = field->map_flags;
    flags = *current;
    set_map_flags(field, flags | old_flags);

    if (!(old_flags & 0x8) && (flags & 0x8))
    {
        lib_scene_set_part_markers(static_cast<LibEntryManager*>(field->scene));
    }

    if (!(old_flags & 0x10) && (flags & 0x10))
    {
        head = g_field_context_ref->context->object_manager->list_head();
        link = head;

        while (true)
        {
            link = link->next;

            if (head == link)
            {
                break;
            }

            FieldObject* actor = static_cast<FieldObject*>(link);

            if ((actor->type_flags & FIELD_TYPE_CHARACTER) && !(actor->type_flags & FIELD_TYPE_PLAYER) && actor->is_active() && actor->scene)
            {
                lib_scene_set_part_markers(static_cast<LibEntryManager*>(actor->scene));
            }
        }
    }

    g_field_context_ref->context->item_panel->on_map_load((flags & 0x40) != 0);

    if (flags & 0x100)
    {
        field->enable_model_lights();
    }

    if (flags & 0x800)
    {
        u32 color = static_cast<LibScene*>(field->scene)->unk98;
        g_display->set_clear_color(color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF, 0x7F);
        g_field_context_ref->context->loader->uses_scene_clear_color = 1;
    }

    if (flags & 0x10000)
    {
        resident_sound_set_listener(g_sound, g_field_context_ref->context->camera->active_camera, 0.0f, 0.0f);
    }

    if (flags & 0x20000)
    {
        resident_sound_set_listener(g_sound, g_field_context_ref->context->camera->motion.attached_transform, 300.0f, 1000.0f);
    }

    return 1;
}

/**
 * @brief Script command: set the map's step ground kind and step sound bank, leaving either alone when negative.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::set_step_sounds(u32 count)
{
    s32 ground_kind = *current++;
    s32 sound_bank = *(const s32*)current;

    if (ground_kind >= 0)
    {
        g_field_context_ref->context->loader->step_ground_kind = ground_kind;
    }

    if (sound_bank >= 0)
    {
        g_field_context_ref->context->loader->step_sound_bank = sound_bank;
    }

    return 1;
}

/**
 * @brief Script command: move the map's light scale to a target over a duration.
 * @param count Number of arguments; with one, the target is the map's base light scale.
 * @return 1.
 */
s32 FieldDisplayScript::fade_light_scale(u32 count)
{
    FieldLoader* loader = g_field_context_ref->context->loader;
    float duration = *(const u32*)current++;
    FieldVec4A target;

    if (count > 1)
    {
        target.x = *(const float*)current++;
        target.y = *(const float*)current++;
        target.z = *(const float*)current;
    }
    else
    {
        target = *reinterpret_cast<FieldVec4A*>(&loader->base_light_scale);
    }

    move_light_scale(loader, duration, reinterpret_cast<FieldVec4B*>(&target));
    return 1;
}

/**
 * @brief Script command: during an event, start loading a map's resources.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::queue_event_map_load(u32 count)
{
    if (!event_active)
    {
        return 1;
    }

    start_field_transition(g_field_context_ref->context->loader, *current, 0, 0);
    return 1;
}

/** @brief Blend the ambient colour and the map's colour modulation toward the tint, then release once there. */
void FieldMapTint::update()
{
    FieldMapObject* field = static_cast<FieldMapObject*>(g_field_context_ref->context->loader->current_object);

    if (!field)
    {
        lib_object_detach_owner(this);
        release();
        return;
    }

    FieldVec4B ambient;
    FieldVec4B colour;

    if (elapsed < duration || !field)
    {
        elapsed += g_frame_ticks;
        ambient = (target_ambient - start_ambient) * (elapsed / duration) + start_ambient;
        colour = (target_colour - start_colour) * (elapsed / duration) + start_colour;
        // TODO: The fourth component starts from the ambient colour's, not the object colour's; I think that's a
        // slip in the original.
        colour.w = start_ambient.w + (target_colour.w - start_colour.w) * (elapsed / duration);
    }
    else
    {
        ambient.set(target_ambient);
        colour.set(target_colour);
        lib_object_detach_owner(this);
        release();
    }

    LibLightList* lights = g_light_list;
    float red;
    float green;
    float blue;
    red = ambient.x;
    blue = ambient.z;
    green = ambient.y;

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
    field->set_colour_modulation(reinterpret_cast<const LibVector4*>(&colour));
}

/** @brief Detach the object and queue it for release. */
void FieldMapTint::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Multiply the first three components of two vectors, keeping the left vector's fourth.
 * @param left Vector to scale.
 * @param right Per-component factors.
 * @return The product.
 */
static inline FieldVec4B multiply_xyz(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4B result(left);
    result.x *= right.x;
    result.y *= right.y;
    result.z *= right.z;
    return result;
}

/**
 * @brief Start tinting the map toward a colour over a duration, from the colours it has now.
 * @param colour Packed red, green and blue, 128 for full; bit 24 instead goes back to the map's own lighting.
 * @param duration Time the tint takes.
 */
void FieldMapTint::start_tint(u32 colour, float duration)
{
    if (colour & 0x1000000)
    {
        target_ambient.set(g_field_context_ref->context->loader->base_light_scale);
        target_colour.set(FieldVec4B(1.0f, 1.0f, 1.0f, 1.0f));
    }
    else
    {
        target_colour.x = (colour & 0xFF) / 128.0f;
        target_colour.y = ((colour >> 8) & 0xFF) / 128.0f;
        target_colour.z = ((colour >> 16) & 0xFF) / 128.0f;
        target_colour.w = 1.0f;
        target_ambient = multiply_xyz(target_colour, g_field_context_ref->context->loader->base_light_scale);
    }

    target_ambient.w = 1.0f;
    this->duration = duration;
}

/** Script attachment key of the map tint. */
enum
{
    MAP_TINT_KEY = 0x39
};

/** @brief Use the map tint key and copy the ambient colour and the field object's colour. */
inline FieldMapTint::FieldMapTint()
{
    key = MAP_TINT_KEY;
    FieldMapObject* field = static_cast<FieldMapObject*>(g_field_context_ref->context->loader->current_object);

    if (field)
    {
        start_ambient.set(reinterpret_cast<const FieldVec4A&>(g_light_list->ambient));
        start_colour.set(field->color_modulation);
    }

    elapsed = 0;
}

/**
 * @brief Script command: tint the map toward a colour over a duration, reusing the script's tint if it has one.
 * @param count Argument count (unused).
 * @return One, or zero (waiting a frame) when there is no memory for the tint.
 */
s32 FieldDisplayScript::tint_map(u32 count)
{
    FieldMapTint* object = static_cast<FieldMapTint*>(find_attached_object(this, MAP_TINT_KEY));

    if (!object)
    {
        object = new FieldMapTint;

        if (!object)
        {
            debug_report_error(371, g_sce_fld_map_cpp_name, 0xA068, 0, 0, 0, 0);
            delay = 1.0f;
            return 0;
        }

        static_cast<FieldUpdateList&>(*this).append_node(object, -1);
    }

    object->start_tint(current[0], current[1]);
    return 1;
}

/**
 * @brief Advance the scene-change callback: wait for the loader, let the sound list and sound system settle, start
 *        the scene load, then restore the camera heading, save the player's position for the script context and
 *        release the callback. After 900 frames the step it hangs in is reported.
 */
void FieldMapChange::update_map_change()
{
    wait_time += 1.0f;

    if (wait_time > 900.0f)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_MAP_CHANGE_STUCK, step, 0);
    }

    FieldActor* player = g_field_context_ref->context->player;

    switch (step)
    {
    case 0:
        step = 1;
    case 1:
        if (!request_done)
        {
            break;
        }

        step = 2;
    case 2:
        if (g_field_context_ref->context->sounds->node_count)
        {
            break;
        }

        step = 3;
    case 3:
    {
        ResidentSound* sound = g_sound;
        resident_sound_update(sound, 0);

        if (sound->state == 9)
        {
            break;
        }

        step = 4;
    }
    case 4:
        g_field_context_ref->context->debug_state->warnings.release_nodes();
        g_field_context_ref->context->loader
            ->start_scene(loader, &position, camera_name[0] == 0 ? (char*)0 : camera_name, start_heading);
        step = 5;
        break;
    case 5:
        if (g_field_context_ref->context->loader->is_loading)
        {
            break;
        }

        step = 6;
    case 6:
    {
        loader->request_removal();
        FieldCamera* owner = g_field_context_ref->context->camera;

        if (!(heading < 0.0f))
        {
            FieldVec4A rotation(0.0f, TWO_PI * heading / 360.0f, 0.0f, 1.0f);
            owner->motion.set_rotation(rotation);
        }

        g_field_context_ref->context->update_callback = 0;
        float camera_heading = owner->motion.rotation.y - owner->motion.heading;
        FieldDisplayScript* script = g_field_context_ref->context->script;
        script->return_position = player->position;
        script->return_rotation = player->rotation;
        script->return_camera_heading = camera_heading;
        g_field_context_ref->context->is_suspended = 0;
        release_map_change();
    }
    }
}

/** @brief Free the map change through the Lib heap. */
void FieldMapChange::release_map_change()
{
    lib_free(this);
}

/**
 * @brief Take the loader the change request finished with and hand it the change mode.
 * @param arg Loader of the finished change request.
 */
void FieldMapChange::on_notify(void* arg)
{
    request_done = 1;
    loader = static_cast<FieldContextResourceLoader*>(arg);
    loader->load_options = mode;
}

/** @brief Clear the retained resource selection and reset the loader. */
inline FieldContextResourceLoader::FieldContextResourceLoader()
{
    resource_index = 0;
    load_options = 0;
    load_kind = 1;
    reset_requests();
}

/**
 * @brief Start changing the map: queue the change request, release the field's objects, sounds and requests,
 * and suspend the field until the new map starts.
 * @param map_index Resource index of the map to load.
 * @param position Player start position.
 * @param heading Camera heading in degrees once the map starts, or negative to keep it.
 * @param start_heading Player heading passed to FieldLoader::start_scene.
 * @param mode Mode bits; bits 16-23 keep the loaded resources.
 * @param camera_name Name of the map's camera, 16 characters, or null for "Camera01".
 * @param after_movie Nonzero when a movie just finished.
 */
void FieldMapChange::start_map_change(s32 map_index, const FieldVec4B* position, float heading, float start_heading,
                                             u32 mode, const void* camera_name, u32 after_movie)
{
    this->map_index = map_index;
    this->position = *reinterpret_cast<const FieldVec4A*>(position);
    this->heading = heading;
    this->start_heading = start_heading;
    request_done = 0;
    this->mode = mode;

    if (camera_name)
    {
        strncpy(this->camera_name, static_cast<const char*>(camera_name), 0x10);
    }
    else
    {
        strcpy(this->camera_name, g_camera01_text_2);
    }

    if (after_movie)
    {
        keep_resources = 0;
    }
    else
    {
        keep_resources = (mode & 0xFF0000) != 0;
    }

    FieldChangeRequest* change =
        new FieldChangeRequest(map_index, ((!after_movie ? 4 : 0) | 2) | (keep_resources ? 8 : 0));

    if (!change)
    {
        debug_report_error(237, g_sce_fld_map_cpp_name, 0xA0F9, 0, 0, 0, 0);
        return;
    }

    if (after_movie)
    {
        unload_player = 1;
    }
    else if (change->loader)
    {
        unload_player = change->loader->load_auxiliary;
    }
    else
    {
        unload_player = 0;
    }

    change->done_callback = this;
    g_update_list->append_node(change, -1);

    g_field_context_ref->context->object_manager->release_character_reflections();
    g_field_context_ref->context->object_manager->list_head()->release_objects(1);
    g_field_context_ref->context->effects->release_nodes();
    g_field_context_ref->context->is_suspended = 1;

    if (keep_resources)
    {
        FieldContextResourceLoader* loader = new FieldContextResourceLoader;

        if (!loader)
        {
            return;
        }

        loader->resource_index = this->map_index;
        loader->request_state = 5;
        change->loader = loader;
    }

    FieldSharedCameraImage* held = g_shared_camera_image;

    if (held)
    {
        lib_object_detach_owner(held);
        reinterpret_cast<FieldListObject*>(held)->release();
    }

    g_shared_camera_image = 0;
    FieldLoaderStorage* storage =
        reinterpret_cast<FieldLoaderStorage*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 6));

    storage->reset();
    storage->state = 5;
    g_field_context_ref->context->camera->reset_to_default(0);
    g_field_context_ref->context->sounds->stop_sounds();
    g_field_context_ref->context->script->stop_voices(-1, 1);
    g_field_context_ref->context->player->set_visible(0, 1);
    release_resource_buffers(g_field_context_ref->context->loader, keep_resources, 0);

    g_field_context_ref->context->item_panel->release_retained_objects();
    g_field_context_ref->context->controllers->release_nodes();
    release_script_label(g_field_context_ref->context->script);
    g_field_context_ref->context->script->load_script(0, 0);
    FieldActor* player = g_field_context_ref->context->player;

    if (unload_player)
    {
        player->unload(0);
    }

    player->stop_motion();
}

/**
 * @brief Reset the request slots and counts as the scene loader does, then the preload area, start delay and
 *        auxiliary-file settings. Buffer addresses are cleared without freeing their storage.
 */
void FieldContextResourceLoader::reset_requests()
{
    if (requests != 0)
    {
        for (s32 i = 0; i < request_capacity; i++)
        {
            requests[i].reset_request();
        }
    }

    completion_callback = 0;
    keep_buffer = 0;
    request_count = 0;
    current_request = 0;
    preload_area = 0;
    keep_buffer = 1;
    load_auxiliary = 0;
    start_delay = 10;
    auxiliary_policy = 0;
}

/** @brief Initialize the inherited resource loader. */
FieldHeapSceneResourceLoader::FieldHeapSceneResourceLoader()
{
}

/**
 * @brief Script command: show the text in the operand words as the map window's caption.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::set_map_caption(u32 count)
{
    FieldMapWindow* map = g_field_context_ref->context->loader->map_window;

    if (map == 0)
    {
        return 1;
    }

    map->set_caption(reinterpret_cast<const char*>(current));
    return 1;
}

/**
 * @brief Script command: wait while one of the current map's animations plays.
 * @param count Argument count (unused).
 * @return Zero while the animation plays, otherwise one.
 */
s32 FieldDisplayScript::wait_for_map_animation(u32 count)
{
    if (static_cast<FieldMapObject*>(g_field_context_ref->context->loader->current_object)->is_animation_playing(*current))
    {
        delay = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Script command: start one of the current map's animations.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::play_map_animation(u32 count)
{
    const u32* arg = current;
    current = arg + 1;
    u32 key = *arg;
    static_cast<FieldMapObject*>(g_field_context_ref->context->loader->current_object)->start_animation(key, *current);
    return 1;
}

/**
 * @brief Script command: set or clear a flag of the current map's shapes.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::set_map_shape_flag(u32 count)
{
    FieldShapedObject* object = static_cast<FieldShapedObject*>(g_field_context_ref->context->loader->current_object);
    s32 id = *current++;
    set_shape_record_flag(object, id, *(const u8*)current);
    return 1;
}

/**
 * @brief Script command: remove a shape from the current map.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::remove_map_shape(u32 count)
{
    remove_shape_by_key(static_cast<FieldMapObject*>(g_field_context_ref->context->loader->current_object), *(const u16*)current);
    return 1;
}

/**
 * @brief Script command: add a shape to the current map unless it has one with the key, waiting until the map is
 * ready.
 * @param count Argument count (unused).
 * @return 1 once handled, or 0 to retry next frame.
 */
s32 FieldDisplayScript::add_map_shape(u32 count)
{
    FieldLoader* loader = g_field_context_ref->context->loader;
    FieldObject* object = loader->current_object;

    if (!object)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_MAP_FOR_SHAPE, 0, 0);
        delay = 1.0f;
        return 0;
    }

    if (!object->is_active())
    {
        delay = 1.0f;
        return 0;
    }

    FieldMapShapeChannel* shapes = static_cast<FieldMapShapeChannel*>(static_cast<FieldMapObject*>(object)->shape_channel);

    if (!shapes)
    {
        delay = 1.0f;
        return 0;
    }

    u16 key = *(const u16*)current++;

    if (has_shape_entry_with_id(shapes, key))
    {
        return 1;
    }

    FieldShapeEntry* entry = new FieldShapeEntry;

    if (!entry)
    {
        debug_report_error(118, g_sce_fld_map_cpp_name, 0xA0F8, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    entry->record.info.id = key;
    FieldShapeDescriptor* shape = &entry->shape;
    FieldShapeRecord* record = &entry->record;
    FieldShapeLabel* label = &entry->label;
    FieldShapeRecordInfo* info = &record->info;
    info->shape_type = *current;
    info->is_last = 1;
    info->unk00_6 = 1;
    info->every_third_frame = 0;
    shape->record_index = 0;
    shape->kind = *current >> 8;
    shape->shape_masks[0] = *current >> 16;
    shape->shape_masks[1] = *current >> 16;
    shape->flags = 0x60;
    current++;
    label->unk00 = *(const float*)current++;

    FieldVec4A position;
    position.x = *(const s32*)current++;
    position.y = *(const s32*)current++;
    position.z = *(const s32*)current++;
    position.w = 1.0f;

    FieldVec4A extent;
    FieldVec4A length;
    extent.x = *current++;
    extent.y = *current++;
    extent.z = *current++;

    switch (info->shape_type)
    {
    case 0:
        vu0_length_xyz(&length, &extent);
        position.w = length.x;
        break;
    case 1:
        position.w = extent.x;
        break;
    }

    record->centre = position;
    record->half_x = extent.x;
    record->half_y = extent.y;
    record->half_z = extent.z;
    // TODO: Same FieldVec4B copy as the FieldShapeEntry constructor.
    reinterpret_cast<FieldVec4B&>(shape->bounding_sphere) = position;
    strncpy(label->name, reinterpret_cast<const char*>(current), 0x10);
    label->name[0x10] = 0;
    bind_entry_transform(entry, reinterpret_cast<const char*>(current));
    shape->children = 0;
    add_shape_entry(shapes, entry);
    return 1;
}

/** Argument words of the script command that changes the map. */
struct FieldCallbackArguments
{
    s32 map_index;
    u32 mode;
    s32 x;
    s32 y;
    s32 z;
    s32 camera_heading;
    s32 start_degrees;
    u8 camera_name[4];
};

/**
 * @brief Script command: change to another map with the player at a position, with an optional camera heading, scene
 * angle in degrees and camera name, and clear the context's movie-finished flag.
 * @param count Number of argument words.
 * @return Always 1.
 */
s32 FieldDisplayScript::change_map(u32 count)
{
    FieldMapChange* callback = new FieldMapChange;

    if (!callback)
    {
        debug_report_error(64, g_sce_fld_map_cpp_name, 0xA067, 0, 0, 0, 0);
        delay = 1.0f;
        return 0;
    }

    const FieldCallbackArguments* arguments = reinterpret_cast<const FieldCallbackArguments*>(current);
    s32 map_index = arguments->map_index;
    u32 mode = arguments->mode >> 8;
    FieldVec4B position(arguments->x, arguments->y, arguments->z, 1.0f);
    float heading = arguments->camera_heading;
    float start_heading = heading;
    const void* camera_name = 0;

    if (count > 6)
    {
        s32 degrees = reinterpret_cast<const FieldCallbackArguments*>(current)->start_degrees;

        if (degrees < 0)
        {
            start_heading = heading;
        }
        else
        {
            start_heading = TWO_PI * degrees / 360.0f;
        }

        if (count > 7)
        {
            camera_name = reinterpret_cast<const FieldCallbackArguments*>(current)->camera_name;
        }
    }

    callback->start_map_change(map_index, &position, heading, start_heading, mode, camera_name,
                                    g_field_context_ref->context->state_flags.movie_finished);
    field_set_update_callback(g_field_context_ref->context, callback);
    g_field_context_ref->context->state_flags.movie_finished = 0;
    delay = 1.0f;
    return 1;
}

/**
 * @brief Stop the script's camera shake, if it has one.
 * @param count Argument count (unused).
 * @return One.
 */
s32 FieldDisplayScript::stop_camera_shake(u32 count)
{
    FieldScriptAttachment* shake = find_attached_object(this, 5);

    if (shake)
    {
        lib_object_detach_owner(shake);
        shake->release();
    }

    return 1;
}

/**
 * @brief Start a camera shake from the script's arguments: strength and duration, then optionally the ramp duration
 *        and a raw float speed (zero and one when left out).
 * @param count Number of arguments.
 * @return One.
 */
s32 FieldDisplayScript::shake_camera(u32 count)
{
    float speed = 1.0f;
    float ramp_duration = 0.0f;
    const u32* first = current;
    current = first + 1;
    float strength = (float)*first;
    const u32* second = current;
    current = second + 1;
    float duration = (float)*second;

    if (count > 2)
    {
        const u32* third = current;
        current = third + 1;
        ramp_duration = (float)*third;

        if (count > 3)
        {
            speed = *(const float*)current;
        }
    }

    start_camera_shake(this, strength, duration, ramp_duration, speed);
    return 1;
}

/** @brief Destroy the effect and its Lib bases. */
FieldFadingCylinderField::~FieldFadingCylinderField()
{
}

/** @brief Update the effect, then fade its minimum push out and remove it when the fade ends. */
void FieldFadingCylinderField::update()
{
    LibCylinderField::update();
    float value = min_push;

    if (fade.update(&value))
    {
        g_field_context_ref->context->object_slots->request_object_slot_removal(this);
    }
    else
    {
        min_push = value;
    }
}

/** @brief Destroy the effect and its Lib bases. */
FieldFadingRadialField::~FieldFadingRadialField()
{
}

/** @brief Update the effect, then fade its push out and remove it when the fade ends. */
void FieldFadingRadialField::update()
{
    LibRadialField::update();
    float value = min_push;

    if (fade.update(&value))
    {
        g_field_context_ref->context->object_slots->request_object_slot_removal(this);
    }
    else
    {
        min_push = value;
    }
}

/** @brief Destroy the effect and its Lib bases. */
FieldFadingDirectionalField::~FieldFadingDirectionalField()
{
}

/** @brief Update the effect, then fade its push out and remove it when the fade ends. */
void FieldFadingDirectionalField::update()
{
    LibDirectionalField::update();
    float value = min_push;

    if (fade.update(&value))
    {
        g_field_context_ref->context->object_slots->request_object_slot_removal(this);
    }
    else
    {
        min_push = value;
    }
}

/** @brief Release the occluder: drop its renderer occluder, detach it and delete it. */
void FieldOccluder::release()
{
    release_renderer_occluder();
    lib_object_detach_owner(this);
    delete this;
}

/** @brief Destroy the object. */
FieldOccluder::~FieldOccluder()
{
}

#pragma push
#pragma inline_depth(1)
FieldDelayedCapsule::~FieldDelayedCapsule()
{
}
#pragma pop

void FieldDelayedCapsule::update()
{
    if (elapsed())
    {
        LibCapsuleShape::update();
    }
}

/**
 * @brief Report the list kind of a capsule shape.
 * @return Four.
 */
s32 capsule_shape_list_kind(void)
{
    return 4;
}

// TODO: The game calls the grandparent shape's inline destructor out of line here, which only an inline depth of
// one reproduces; I don't know what the original did here.
#pragma push
#pragma inline_depth(1)
FieldDelayedRect::~FieldDelayedRect()
{
}
#pragma pop

void FieldDelayedRect::update()
{
    if (elapsed())
    {
        LibRectCollider::update();
    }
}

/**
 * @brief Report the list kind of a box or plane shape.
 * @return Four.
 */
s32 box_shape_list_kind(void)
{
    return 4;
}

// TODO: The game calls the grandparent shape's inline destructor out of line here, which only an inline depth of
// one reproduces; I don't know what the original did here.
#pragma push
#pragma inline_depth(1)
FieldDelayedPlane::~FieldDelayedPlane()
{
}
#pragma pop

void FieldDelayedPlane::update()
{
    if (elapsed())
    {
        LibPlaneCollider::update();
    }
}

FieldMapTint::~FieldMapTint()
{
}
