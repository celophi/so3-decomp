#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/script_object.h"
#include "angle.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/model.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "main/sound.h"
#include "vu0.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "overlays/lib/depth_of_field.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/actor_look_at.h"

/**
 * @brief Script command: switch the event camera on (bit 0 of the flags) or off. Switching on saves the camera
 * owner's and the field image's state, narrows the camera and resets the player's motion; switching off restores
 * them, drops the depth of field and the player's event state, and restores the display and sound.
 * @param flags Bit 0 switches the camera on; bit 4 skips the mode-one command when switching on.
 */
void FieldDisplayScript::set_event_camera(u32 flags)
{
    u32 on = flags & 1;
    bool enable = on;

    if (enable && g_field_context_ref->context->item_panel)
    {
        g_field_context_ref->context->item_panel->skip_prompt_effect();
    }

    if ((event_active && enable) || (!event_active && !enable))
    {
        return;
    }

    event_active = on != 0;
    FieldCamera* owner = g_field_context_ref->context->camera;
    FieldCameraMotion* motion = &owner->motion;
    FieldMapWindow* image = g_field_context_ref->context->loader->map_window;
    FieldPlayerActor* player = g_field_context_ref->context->player;
    motion->set_range_target(0.0f, 0.0f);

    if (enable)
    {
        motion->script_flag = 0;
        motion->set_range_target(0.0f, 0.0f);
        owner->saved_mode = owner->mode;
        owner->aperture_goal = 22.4f;
        owner->aperture_step = (22.4f - owner->aperture) / 15.0f;
        owner->aperture_ticks = 15.0f;
        owner->track_focus_distance = 1;

        if (owner->active_camera)
        {
            owner->active_camera->track_focus_distance = 1;
        }

        set_depth_range(owner, 0, 40.0f, 1000000.0f);

        if (image)
        {
            u8 previous = image->layout;
            image->previous_layout = previous;
            image->unk13dc[0] = previous;
            image->layout = 2;
        }

        if (!(flags & 0x10))
        {
            FieldDisplayEffectRequest* command = new FieldDisplayEffectRequest;

            if (command)
            {
                command->enabled = 1;
                command->unk19 = 1;
                command->unk1a = 0;
                command->level = 2;
                g_update_list->append_node(command, -1);
            }
        }

        if (player->shadow_switch_pending)
        {
            player->saved_shadow_copies_shown = player->next_shadow_copies_shown;
        }
        else
        {
            player->saved_shadow_copies_shown = player->shadow_copies_shown;
        }

        player->restore_opacity();
        player->displacement = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
        player->correction = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
        player->facing = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
        player->velocity = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
        return;
    }

    owner->mode = owner->saved_mode;
    owner->aperture_goal = 22.4f;
    owner->aperture_step = (22.4f - owner->aperture) / 15.0f;
    owner->aperture_ticks = 15.0f;
    owner->track_focus_distance = 1;

    if (owner->active_camera)
    {
        owner->active_camera->track_focus_distance = 1;
    }

    if (owner->depth_of_field)
    {
        lib_object_detach_owner(owner->depth_of_field);
        owner->depth_of_field->destroy();
        owner->depth_of_field = 0;
    }

    reset_depth_range(owner);
    FieldDisplayEffectRequest* command = new FieldDisplayEffectRequest;

    if (command)
    {
        command->enabled = 0;
        command->unk19 = 1;
        command->unk1a = 0;
        command->level = 2;
        g_update_list->append_node(command, -1);
    }

    motion->motion_flags &= ~0x81;
    motion->turn_duration = 10.0f;
    motion->script_flag = 1;
    motion->commands->release_nodes();
    motion->commands->delay = 0.0f;
    u8 previous = motion->lean_mode;
    motion->lean_mode = false;

    if (previous)
    {
        motion->set_roll_target(0.0f, 30.0f);
    }

    motion->set_range_target(0.0f, 0.0f);
    FieldFollowMotion* look = &owner->focus;

    if (look->followed_key)
    {
        look->select_target(0, 1);
    }
    else
    {
        look->motion_flags |= 0x10;
    }

    look->commands->release_nodes();
    look->commands->delay = 0.0f;

    if (player->idle_commands)
    {
        player->idle_commands->restart_idle_animation();
    }

    player->clear_commands();
    schedule_shadow_switch(player, player->saved_shadow_copies_shown);
    player->actor_flags &= ~(ACTOR_FLAG_NO_COLLISION | ACTOR_FLAG_IN_EVENT | ACTOR_FLAG_NO_FOOT_EFFECTS);
    player->select_step_sound_kind();

    if (player->motion_list)
    {
        player->motion_list->flags |= MOTION_ROOT_MOTION;
    }

    if (player->look_at)
    {
        player->look_at->apply_look_at_settings(0, 0, 0, 0.0f, 1.0f, 1.0f);
    }

    g_field_context_ref->context->time_scale = 1.0f;
    field_set_display_blend(g_field_context_ref->context, 0.0f);

    if (image)
    {
        image->previous_layout = image->layout;
        image->layout = image->unk13dc[0];
    }

    g_field_context_ref->context->menu_camera->button_delay = 60.0f;
    move_level(g_field_context_ref->context->sounds, 100.0f, 0.0f);
    resident_sound_set_listener(g_sound, motion->attached_transform, 300.0f, 1000.0f);
    create_action_prompt(1);
    release_link_shapes(1);
    release_link_colliders(1);
    resident_sound_free_read_ahead(g_sound);
}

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

/** Bit 31 of a shape owner operand: the id belongs to box and plane shapes rather than capsules. */
enum
{
    SHAPE_OWNER_BOXES = 0x80000000
};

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
        FieldDelayedPlane* shape = new (0) FieldDelayedPlane;
        shape->set_translation_vector(&position);
        shape->set_orientation(&orientation);
        shape->bounce = bounce;
        shape->owner_id = owner;
        retain_link_collider(shape, 1);
        g_update_list->append_node(shape, -1);
    }
    else
    {
        FieldDelayedRect* shape = new (0) FieldDelayedRect;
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

    FieldDelayedCapsule* const shape = new (0) FieldDelayedCapsule;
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

    FieldSceneEntryVisibility* object = new (0) FieldSceneEntryVisibility;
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

    if (g_field_context_ref->context->item_panel)
    {
        g_field_context_ref->context->item_panel->on_map_load((flags & 0x40) != 0);
    }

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

    if (flags & 0x1000000)
    {
        resident_sound_set_listener(g_sound, g_field_context_ref->context->camera->active_camera, 0.0f, 0.0f);
    }

    if (flags & 0x2000000)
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
 * @return 1.
 */
s32 FieldDisplayScript::tint_map(u32 count)
{
    FieldMapTint* object = static_cast<FieldMapTint*>(find_attached_object(this, MAP_TINT_KEY));

    if (!object)
    {
        object = new FieldMapTint;
        static_cast<FieldUpdateList&>(*this).append_node(object, -1);
    }

    object->start_tint(current[0], current[1]);
    return 1;
}

/**
 * @brief Advance the scene-change callback: wait for the loader (replacing it after 120 stalled frames), let the
 *        sound list and sound system settle, start the scene load, then restore the camera heading, save the player's
 *        position for the script context and release the callback.
 */
void FieldMapChange::update_map_change()
{
    FieldActor* player = g_field_context_ref->context->player;

    switch (step)
    {
    case 0:
        step = 1;
    case 1:
    {
        FieldResourceLoadTask* request_loader;

        if (!unload_player && change_request && (request_loader = change_request->loader) && !request_loader->request_state)
        {
            stall_frames++;

            if (stall_frames > 120)
            {
                player = g_field_context_ref->context->player;

                if (player->motion_track)
                {
                    player->motion_track->clear();
                }

                player->unload(0);
                player->stop_motion();

                if (g_field_context_ref->context->archives)
                {
                    g_field_context_ref->context->archives->destroy_listed(0);
                }

                request_loader->request_removal();
                change_request->loader =
                    static_cast<FieldContextResourceLoader*>(start_field_transition(g_field_context_ref->context->loader, map_index, 0, 1));
                stall_frames = 0;
                unload_player = 1;
                break;
            }
        }

        if (!request_done)
        {
            break;
        }

        step = 2;
    }
    case 2:
        if (g_field_context_ref->context->sounds->node_count)
        {
            g_field_context_ref->context->sounds->stop_sounds();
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
 * @brief Release the player's attached models, then unload it as a character.
 * @param mode Unload mode.
 */
void FieldPlayerActor::unload(s32 mode)
{
    release_attached_models(mode);
    FieldCharacterActor::unload(mode);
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
    change_request = 0;
}

extern const char g_camera01_text[];

/** @brief Clear the retained resource selection and reset the loader. */
inline FieldContextResourceLoader::FieldContextResourceLoader()
{
    resource_index = 0;
    load_options = 0;
    load_kind = 1;
    reset_requests();
}

/**
 * @brief Start changing the map: queue the change request, release the field's objects, sounds and requests unless
 * the mode keeps them, and suspend the field until the new map starts.
 * @param map_index Resource index of the map to load.
 * @param position Player start position.
 * @param heading Camera heading in degrees once the map starts, or negative to keep it.
 * @param start_heading Player heading passed to FieldLoader::start_scene.
 * @param mode Mode bits; 0x8000 keeps the field's objects and loader storage.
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
    stall_frames = 0;

    if (camera_name)
    {
        strncpy(this->camera_name, static_cast<const char*>(camera_name), 0x10);
    }
    else
    {
        strcpy(this->camera_name, g_camera01_text);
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
        new FieldChangeRequest(map_index, (keep_resources ? 8 : 0) | ((!(this->mode & 0x8000) ? 2 : 0) | (!after_movie ? 4 : 0)));
    change_request = change;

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

    if (!(this->mode & 0x8000))
    {
        g_field_context_ref->context->object_manager->release_character_reflections();
        g_field_context_ref->context->object_manager->list_head()->release_objects(1);
        g_field_context_ref->context->effects->release_nodes();
    }

    g_field_context_ref->context->is_suspended = 1;

    if (keep_resources)
    {
        FieldContextResourceLoader* loader = new FieldContextResourceLoader;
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

    if (!(this->mode & 0x8000))
    {
        memset(storage->commands, 0, sizeof(storage->commands));
        memset(storage->positions, 0, sizeof(storage->positions));
        storage->position_count = 0;
        storage->command_count = 0;
        storage->battle_result = 0;
        storage->battle_setup.reset();
        storage->state = 5;
        g_field_context_ref->context->camera->reset_to_default(0);
        g_field_context_ref->context->controllers->release_nodes();
    }
    else
    {
        storage->state = 2;
    }

    g_field_context_ref->context->sounds->stop_sounds();
    g_field_context_ref->context->script->stop_voices(-1, 1);
    g_field_context_ref->context->player->set_visible(0, 1);
    release_resource_buffers(g_field_context_ref->context->loader, keep_resources, 0);

    if (g_field_context_ref->context->item_panel)
    {
        g_field_context_ref->context->item_panel->release_retained_objects();
    }

    if (g_field_context_ref->context->loader->map_window)
    {
        g_field_context_ref->context->loader->map_window->release_texts();
    }

    release_script_label(g_field_context_ref->context->script);

    if (!(this->mode & 0x8000))
    {
        g_field_context_ref->context->script->load_script(0, 0, 0);
    }

    FieldActor* player = g_field_context_ref->context->player;

    if (unload_player)
    {
        if (player->motion_track)
        {
            player->motion_track->clear();
        }

        player->unload(0);
    }

    player->stop_motion();
}

/**
 * @brief Load script data as FieldScript::load_script does, then clear the saved player state and the script label.
 * @param data Script data.
 * @param fallback_resources Resource data loaded when the script data has none.
 * @param keep_state Nonzero keeps the instruction index, the delay and the stack.
 */
void FieldDisplayScript::load_script(void* data, void* fallback_resources, s32 keep_state)
{
    FieldScript::load_script(data, fallback_resources, keep_state);
    return_position = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    return_rotation = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    return_camera_heading = 0.0f;
    event_call_flags = 0;
    rising_message_open = 0;
    release_script_label(this);
}

/** @brief Destroy the image object, then detach this object and queue it for release. */
void FieldSharedCameraImage::release()
{
    release_held_object();
    users = 0;
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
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
 * @brief Script command: show a script text as the map window's caption.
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

    map->set_caption(*current);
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
    FieldObject* object = g_field_context_ref->context->loader->current_object;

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

// TODO: The game calls the grandparent shape's inline destructor out of line here, which only an inline depth of
// one reproduces; I don't know what the original did here.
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

/**
 * Callback with vtable D_150C30 in main data, kept as the field context's transition_callback: when the timed field
 * transition ends it runs a script packet.
 */
class FieldTransitionPacket : public FieldCallback
{
public:
    static void* operator new(u32 size);

    FieldTransitionPacket()
    {
        offset = 0;
    }

    /**
     * @brief Run the stored packet in the field script.
     * @param arg Unused.
     */
    virtual void on_notify(void* arg);

    u32 unk04;
    u32 offset;
    u32 packet;
};

FieldMapTint::~FieldMapTint()
{
}

/**
 * @brief Script command: show or hide every save point.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::show_save_points(u32 count)
{
    FieldListLinks* head = g_field_context_ref->context->object_manager->list_head();
    FieldListLinks* current = head;

    while (true)
    {
        current = current->next;

        if (head == current)
        {
            break;
        }

        FieldObject* object = static_cast<FieldObject*>(current);

        if (object->type_flags & FIELD_TYPE_PROXIMITY_ACTOR)
        {
            object->set_visible((*this->current & 1) != 0, 1);
        }
    }

    return 1;
}

/**
 * @brief Script command: allow the action prompt (bit 0 of the operand set) or block it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::enable_action_prompt(u32 count)
{
    bool enabled = (*current & 1) != 0;
    g_field_context_ref->context->action_prompt_disabled = !enabled;
    return 1;
}

/**
 * @brief Script command: set the packet the script runs once the field menu has closed.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::set_menu_close_packet(u32 count)
{
    u32 offset;
    const u32* words = current;
    offset = words[1];
    u32 packet = words[0];
    FieldMenuCamera* menu = g_field_context_ref->context->menu_camera;
    menu->close_packet = packet;
    menu->close_packet_offset = offset;
    return 1;
}

/**
 * @brief Script command: set the packet the script runs when the menu button opens the field menu.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::set_menu_open_packet(u32 count)
{
    u32 offset;
    const u32* words = current;
    offset = words[1];
    FieldMenuCamera* menu = g_field_context_ref->context->menu_camera;
    u32 packet = words[0];
    menu->open_packet = packet;
    menu->open_packet_offset = offset;
    return 1;
}

/**
 * @brief Script command: set the packet the script runs when the timed field transition ends.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::set_transition_packet(u32 count)
{
    FieldTransitionPacket* callback = new FieldTransitionPacket;

    if (callback == 0)
    {
        return 1;
    }

    u32 packet = *current++;
    callback->offset = *current;
    callback->packet = packet;
    ResidentContext* context = g_field_context_ref->context;
    ::operator delete(context->transition_callback);
    context->transition_callback = 0;
    g_field_context_ref->context->transition_callback = callback;
    return 1;
}

/**
 * @brief Open the event-skip window when the player may act and event skipping is enabled.
 * @param count Argument count (unused).
 * @return Zero while the player may not act, otherwise one.
 */
s32 FieldDisplayScript::open_event_skip_window(u32 count)
{
    if (!g_field_context_ref->context->player->is_active())
    {
        delay = 1.0f;
        return 0;
    }

    if (!((LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), 1))->event_skip)
    {
        result = 0;
    }
    else
    {
        event_skip_prompt = new (0) FieldEventSkipPrompt;
        g_update_list->append_node(event_skip_prompt, -1);
        delay = 10.0f;
    }

    return 1;
}

/**
 * @brief Script command: set the player's walk and run scales, leaving either alone unless positive.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::set_player_move_scales(u32 count)
{
    float walk_scale = *(const float*)current++;
    float run_scale = *(const float*)current;
    FieldPlayerActor* player = g_field_context_ref->context->player;

    if (walk_scale > 0.0f)
    {
        player->walk_scale = walk_scale;
    }

    if (run_scale > 0.0f)
    {
        player->run_scale = run_scale;
    }

    return 1;
}

/**
 * @brief Script command: start a 50-tick timed field transition without its effect, and wait a frame.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::run_timed_transition(u32 count)
{
    FieldReturnTransition* transition = new (0) FieldReturnTransition;

    if (start_timed_transition(transition, 0, 0, 0, 50.0f))
    {
        g_update_list->append_node(transition, -1);
    }

    delay = 1.0f;
    return 1;
}

/** Resource of the save point add_save_point places. */
enum
{
    SAVE_POINT_RESOURCE = 0xF80C
};

/**
 * @brief Script command: place a save point at a position and rotation.
 * @param count Number of operands; an eighth one holds flags, bit 0 setting draw flag 0x1000 on its scene entries.
 * @return Always 1.
 */
s32 FieldDisplayScript::add_save_point(u32 count)
{
    FieldSavePoint* actor = new FieldSavePoint;

    if (actor == 0)
    {
        return 1;
    }

    actor->object_id = 0x7FFFFFFF;
    actor->resource_key = SAVE_POINT_RESOURCE;
    actor->motion_set = SAVE_POINT_RESOURCE;
    actor->default_motion_set = SAVE_POINT_RESOURCE;
    actor->actor_flags |= ACTOR_FLAG_NO_COLLISION;

    if (!actor->load_resource(SAVE_POINT_RESOURCE))
    {
        return 1;
    }

    FieldVec4A position;
    FieldVec4A rotation;
    u32 flags = 0;
    position.x = *(float*)current++;
    position.y = *(float*)current++;
    position.z = *(float*)current++;
    rotation.x = *(float*)current++;
    rotation.y = *(float*)current++;
    rotation.z = *(float*)current++;
    rotation.w = *(float*)current++;

    if (count > 7)
    {
        flags = *current++;
    }

    actor->set_position(&position);
    actor->rotation = rotation;

    if (flags & 1)
    {
        actor->force_model_draw_bucket(true);
    }
    else
    {
        actor->force_model_draw_bucket(false);
    }

    g_field_context_ref->context->object_manager->append_node(actor, LibUpdateList::DEFAULT_NODE_KIND);
    return 1;
}

/**
 * @brief Script command: set the context's script map flag from the operand. Nothing in the field reads it; a
 *        retained map keeps it and a fresh map load clears it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::set_script_map_flag(u32 count)
{
    g_field_context_ref->context->script_map_flag = *current != 0;
    return 1;
}

/**
 * @brief Script command: open a field menu, and wait a frame.
 * @param count Argument count; a third argument replaces the default fade time of 20.
 * @return Always 1.
 */
s32 FieldDisplayScript::open_menu(u32 count)
{
    u32 menu = *current++;
    u32 argument = *current++;
    float fade_duration = 20.0f;

    if (count > 2)
    {
        fade_duration = (float)*(s32*)current;
    }

    open_field_menu(g_field_context_ref->context->menu_camera, menu, argument, fade_duration);
    delay = 1.0f;
    return 1;
}

/**
 * @brief Set the display blend alpha from the current script float.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::set_blend_alpha(u32 count)
{
    field_set_display_blend(g_field_context_ref->context, *(const float*)current);
    return 1;
}

/**
 * @brief Set the field time scale from the current script float and reapply the time step.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::set_time_scale(u32 count)
{
    g_field_context_ref->context->time_scale = *(const float*)current;
    field_update_time_step(g_field_context_ref->context, 0.0f);
    return 1;
}

/**
 * @brief Script command: stop the menu button opening the field menu (bit 0 of the operand set), or allow it again.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::lock_menu(u32 count)
{
    FieldMenuCamera* menu = g_field_context_ref->context->menu_camera;
    s32 locked = (*current & 1) != 0;
    menu->menu_locked = locked ? 1 : 0;
    return 1;
}

/**
 * @brief Script command: place a treasure chest, unless a chest of the same model is still waiting to activate.
 * @param count Argument count (unused).
 * @return Zero while the previous chest is waiting, otherwise one.
 */
s32 FieldDisplayScript::add_treasure_chest(u32 count)
{
    u32 key = *current++;
    s32 resource = ((*current >> 16) & 0xFF) + 0xF800;
    FieldObject* previous = g_field_context_ref->context->object_manager->find_loaded_object_by_resource(resource);

    if (previous && !(previous->activation_delay <= 0.0f))
    {
        delay = 1.0f;
        return 0;
    }

    FieldTreasureChest* actor = new FieldTreasureChest;
    float heading = 6.2831855f * ((float)*(s16*)current++ / 360.0f);
    u32 reward = *current++;
    s32 opened_flag = *current++;
    FieldVec4A position;
    position.x = (float)(s32)*current++;
    position.y = (float)(s32)*current++;
    position.z = (float)(s32)*current++;
    u32 message_key = *current++;
    u32 flags = *current++;
    u32 script_argument = 0;

    if (flags & 8)
    {
        script_argument = *current;
    }

    actor->reward = reward;
    actor->message_key = message_key;
    actor->opened_flag = opened_flag;
    actor->chest_flags = flags;
    actor->script_argument = script_argument;
    actor->object_id = key;

    if (!actor->load_resource(resource))
    {
        delete actor;
        delay = 1.0f;
        return 1;
    }

    actor->set_position(&position);
    actor->set_heading(heading, 0.0f);

    if (!create_singleton_effects())
    {
        delay = 1.0f;
        return 1;
    }

    g_field_context_ref->context->object_manager->append_node(actor, LibUpdateList::DEFAULT_NODE_KIND);
    return 1;
}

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

/** @brief Detach the object and add it to the resident release queue. */
void FieldLightingTask::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Destroy the named actor. */
FieldTreasureChest::~FieldTreasureChest()
{
}

/**
 * @brief Script command: vibrate the pad.
 * @param count Argument count; a third argument sets the ramp duration.
 * @return Always one.
 */
s32 FieldDisplayScript::vibrate_pad(u32 count)
{
    bool small_motor = *(u8*)current != 0;
    u8 large_motor = *current++ >> 8;
    float duration = *(s32*)current++;
    float ramp = 0.0f;

    if (count > 2)
    {
        ramp = *current;
    }

    start_vibration(this, small_motor, large_motor, duration, ramp);
    return 1;
}

/**
 * @brief Script command: wait while a screen transition runs.
 * @param has_index Nonzero when the command has an operand: the effect slot, or -1 for the texture transition.
 * @param count Argument count.
 * @return Zero while the transition runs, otherwise one.
 */
s32 FieldDisplayScript::wait_for_transition(u32 count)
{
    s32 index = 0;

    if (count)
    {
        index = *current;
    }

    if (index == -1)
    {
        if (texture_transition)
        {
            delay = 1.0f;
            return 0;
        }
    }
    else
    {
        FieldColorTransition* transition = effects.transitions[index];

        if (!transition)
        {
            return 1;
        }

        if (is_transition_running(transition))
        {
            delay = 1.0f;
            return 0;
        }
    }

    return 1;
}

/**
 * @brief Start a screen transition from the script operands.
 * @param count Argument count; a fifth and sixth argument set the last two transition values.
 * @return Always one.
 */
s32 FieldDisplayScript::start_transition(u32 count)
{
    float y = 0.0f;
    float z = y;
    u32 first = *current++;
    u32 second = *current++;
    float x = *current++;
    u32 word = *current;
    s8 mode = word & 0xFF;
    s32 fifth = (s8)((word >> 8) & 0xFF);
    u32 kind = (word >> 16) & 0xFF;
    u32 sixth = (*current++ >> 24) & 0xFF;

    if (count > 4)
    {
        const float* extra = (const float*)current;

        for (u32 i = 4; i < count; i++)
        {
            switch (i)
            {
            case 4:
                y = *extra++;
                break;

            case 5:
                z = *extra++;
                break;
            }
        }
    }

    start_screen_transition(this, kind, first, second, mode, fifth, sixth, x, y, z);

    if (mode == 3)
    {
        delay = 8.0f;
    }

    return 1;
}

/**
 * @brief Skip a packet aimed at an object kind-2 lookup can't find, and mark packet mode 3, before passing it on.
 * @param offset Display offset.
 * @param packet Packet word: mode in bits 0-7, kind in bits 8-15, object key in bits 16-31.
 */
void FieldDisplayScript::select_packet(u32 offset, u32 packet)
{
    switch ((packet >> 8) & 0xFF)
    {
    case 2:
        u32 key = (packet >> 16) & 0xFFFF;

        if (g_field_context_ref->context->object_manager
                ->find_object_by_id(key == 0xFFFF ? (active_packet >> 16) & 0xFFFF : key, 2) == 0)
        {
            return;
        }
    }

    if ((packet & 0xFF) == 3)
    {
        event_call_flags |= 1;
    }

    FieldScript::select_packet(offset, packet);
}

/**
 * @brief Return from a script call; leaving a mode-3 call refreshes the caller's object and the focus.
 * @param count Number of command operand words.
 * @return The base command's result.
 */
s32 FieldDisplayScript::pop_call_frame(u32 count)
{
    u32 call = active_packet;
    s32 result = (u8)FieldScript::pop_call_frame(count);

    if ((call & 0xFF) == 3 && (u8)active_packet != 3)
    {
        event_call_flags &= ~1;
        FieldActor* object =
            static_cast<FieldActor*>(g_field_context_ref->context->object_manager->find_object_by_id((call >> 16) & 0xFFFF, 2));

        if (object != 0)
        {
            object->end_event();
        }

        g_field_context_ref->context->player->end_event();
    }

    return result;
}

/** @brief End the player's event: clear ACTOR_FLAG_IN_EVENT. */
void FieldPlayerActor::end_event()
{
    actor_flags &= ~ACTOR_FLAG_IN_EVENT;
}

/** @brief End the actor's event: clear ACTOR_FLAG_IN_EVENT. */
void FieldActor::end_event()
{
    actor_flags &= ~ACTOR_FLAG_IN_EVENT;
}

/**
 * @brief Run the stored packet in the field script.
 * @param arg Unused.
 */
void FieldTransitionPacket::on_notify(void* arg)
{
    g_field_context_ref->context->script->select_packet(offset, packet);
}

/**
 * @brief Script command: open the item creation menu.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::open_item_creation_menu(u32 count)
{
    open_field_menu(g_field_context_ref->context->menu_camera, FIELD_MENU_ITEM_CREATION, 0, 8.0f);
    return 1;
}

/**
 * @brief Script command: open the shop menu for the shop the operand names, and wait a frame.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::open_shop_menu(u32 count)
{
    open_field_menu(g_field_context_ref->context->menu_camera, FIELD_MENU_SHOP, *current, 8.0f);
    delay = 1.0f;
    return 1;
}

/**
 * @brief Destroy the script's label, if it has one.
 * @param owner Field script.
 */
void release_script_label(FieldDisplayScript* owner)
{
    if (owner->label != 0)
    {
        owner->label->destroy();
        owner->label = 0;
    }
}

/**
 * @brief Replace the script's fade label with a new one showing a text of the script's text slot.
 * @param object Script; the next two words are the style (corner bits, then the frame color) and the text key.
 * @param count Argument count (unused).
 * @return Always 1.
 */
// TODO: The game calls LibFadeLabel's constructor out of line here but inlines its members' constructors in
// that copy, which only comes out with the depth held to one level.
#pragma push
#pragma inline_depth(1)
s32 FieldDisplayScript::show_script_label(u32 count)
{
    u32 style = *current++;
    u32 key = *current;

    if (resource_slot == 0)
    {
        return 1;
    }

    if (label != 0)
    {
        label->destroy();
        label = 0;
    }

    label = new (0) FieldScriptLabel;
    static_cast<LibFadeLabel*>(label)->init(style & 0xFF, (style >> 8) & 0xFF, resource_slot, key);
    lib_queue_display_object(g_field_runtime, label);
    return 1;
}
#pragma pop

inline LibGrowQuadWidget::~LibGrowQuadWidget()
{
}

/**
 * @brief Run the base message-window command unless message windows are blocked.
 * @param count Number of command operand words.
 * @return 1 while blocked, otherwise the base command's result.
 */
s32 FieldDisplayScript::show_message(u32 count)
{
    if (g_field_context_ref->context->movie_skipped)
    {
        return 1;
    }

    return FieldScript::show_message(count);
}

// TODO: This is this overlay's own copy of LibCallbackTransform's default slot, used only by the vtables in main
// data. Defining it as a member here would make this unit emit LibCallbackTransform's vtables.

/**
 * @brief Draw the transform in its default bucket.
 * @param transform Transform to update.
 */
void callback_transform_set_default_draw_bucket(LibCallbackTransform* transform)
{
    transform->draw_bucket = transform->default_draw_bucket;
}

// TODO: Lib keeps this destructor out of line; this unit inlines it into the field label's destructor.
/** @brief Destroy the text, the frame and the container. */
inline LibFadeLabel::~LibFadeLabel()
{
}

/** @brief Clear the field script's pointer to this label. */
FieldScriptLabel::~FieldScriptLabel()
{
    FieldDisplayScript* script = g_field_context_ref->context->script;

    if (script != 0)
    {
        script->label = 0;
    }
}
