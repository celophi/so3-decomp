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
/** Field script seen by queue_event_map_load: the event mode bit and the operand cursor. */
struct FieldFlagScriptCursor
{
    u8 pad[0x4C8];
    u8 event_mode : 1;
    u8 rest : 7;
    u8 pad4C9[0x7F];
    u32* current;
};

/** Field script seen by a command reading a halfword operand. */
struct FieldScriptCursorU16 { u8 pad[0x548]; u16* current; };
/** Field script seen by a command that may wait: its delay and the operand cursor. */
struct FieldScriptCursorF14 { u8 pad[0x14]; float delay; u8 pad18[0x530]; u32* current; };
/** Field script seen by the commands below: its delay and the operand cursor. */
struct FieldScriptCursorU32
{
    /**
     * @brief Script command: allow the action prompt (bit 0 of the operand set) or block it.
     * @return Always 1.
     */
    s32 enable_action_prompt();

    /**
     * @brief Script command: set the packet the script runs once the field menu has closed.
     * @return Always 1.
     */
    s32 set_menu_close_packet();

    /**
     * @brief Script command: set the packet the script runs when the menu button opens the field menu.
     * @return Always 1.
     */
    s32 set_menu_open_packet();

    /**
     * @brief Script command: set the field context's flag bit 5 at 0xDE from the operand.
     * @return Always 1.
     */
    s32 func_001FE230();

    /**
     * @brief Script command: open a field menu, and wait a frame.
     * @param count Argument count; a third argument replaces the default fade time of 20.
     * @return Always 1.
     */
    s32 open_menu(u32 count);

    /**
     * @brief Script command: stop the menu button opening the field menu (bit 0 of the operand set), or allow it again.
     * @return Always 1.
     */
    s32 lock_menu();

    /**
     * @brief Move every delayed field shape with the given owner id to the next three script floats.
     * @return Always 1.
     */
    s32 move_shapes_by_owner();

    /**
     * @brief Script command: set the fog of the first or second renderer pass.
     * @return 1.
     */
    s32 set_pass_fog_command();

    /**
     * @brief Script command: set or clear a flag of the current map's shapes.
     * @return Always 1.
     */
    s32 set_map_shape_flag();

    /**
     * @brief Script command: show or hide every proximity actor.
     * @return Always one.
     */
    s32 show_proximity_actors();

    /**
     * @brief Script command: set the packet the script runs when the timed field transition ends.
     * @return Always one.
     */
    s32 set_transition_packet();

    /**
     * @brief Script command: start a 50-tick timed field transition without its effect, and wait a frame.
     * @return Always one.
     */
    s32 run_timed_transition();

    /**
     * @brief Script command: place a proximity actor at a position and rotation.
     * @param count Number of operands; an eighth one holds flags, bit 0 setting draw flag 0x1000 on its scene entries.
     * @return Always 1.
     */
    s32 add_proximity_actor(u32 count);

    /**
     * @brief Script command: place a treasure chest, unless a chest of the same model is still waiting to activate.
     * @return Zero while the previous chest is waiting, otherwise one.
     */
    s32 add_treasure_chest();

    /**
     * @brief Script command: vibrate the pad.
     * @param count Argument count; a third argument sets the ramp duration.
     * @return Always one.
     */
    s32 vibrate_pad(u32 count);

    /**
     * @brief Script command: open the item creation menu.
     * @return Always 1.
     */
    s32 open_item_creation_menu();

    /**
     * @brief Script command: open the shop menu for the shop the operand names, and wait a frame.
     * @return Always 1.
     */
    s32 open_shop_menu();

    u8 unk00[0x14];
    float unk14;
    u8 unk18[0x530];
    u32* current;
};

/** FieldMapChange seen by on_map_change_loaded, and the loader it is handed. */
struct FieldLatePointer40
{
    char unused00[0x38];
    FieldLatePointer40* loader;
    void* mode;
    void* change_request;
    char unused44[5];
    unsigned char request_done : 1;
};

union FieldLateVec4
{
    u32 words[4];
    unsigned __int128 qword;
};

/** FieldDisplayScript seen by its load_script: the packet flags, the saved player state and the label flag. */
struct FieldLateLarge
{
    u8 unk00[0x5D8];
    s32 unk5D8;
    u8 unk5DC[4];
    FieldLateVec4 saved_player_position;
    FieldLateVec4 saved_player_rotation;
    s32 saved_camera_heading;
    u8 unk604_0 : 1;
};

void func_00217AD0(FieldLateLarge*);

/** FieldResourceRequest seen by field_reset_context_resource_requests. */
struct FieldLateRecord20
{
    u8 unk00[4];
    s32 buffer_base;
    u8 borrows_buffer : 1;
    u8 unk08_rest : 7;
    u8 unk09[3];
    s32 file_key;
    s32 request_address;
    u8 slot_index;
    u8 kind;
    u8 is_loaded : 1;
    u8 release_when_done : 1;
    u8 is_unaligned : 1;
    u8 unk16_rest : 5;
    u8 unk17[9];
};

/** FieldContextResourceLoader seen by field_reset_context_resource_requests. */
struct FieldLateRecords
{
    u8 unk00[0x1C];
    FieldLateRecord20* requests;
    s32 completion_callback;
    s32 request_capacity;
    u8 unk28[5];
    u8 request_count;
    u8 current_request;
    u8 unk2F;
    u8 unk30[8];
    void* preload_area;
    s32 start_delay;
    u8 unk40[4];
    u8 auxiliary_policy;
    u8 load_auxiliary : 1;
};

/** Field script seen by shake_camera: the operand cursor. */
struct FieldLateFloatArgs
{
    u8 unk00[0x548];
    u32* args;
};

/** FieldOccluder seen by its release: only the deleting destructor. */
class FieldLateDeleting
{
public:
    virtual void unk00(s32);
};

/** Delayed field shape seen by remove_shapes_by_owner: its type and the owner id of each shape kind. */
class FieldLateIndexedObject
{
public:
    virtual void unk00();

    virtual void unk04();

    virtual void unk08();

    u8 pad04[0x68];
    u16 type_id;
    u8 unk6E[0x1D6];
    u32 plane_owner_id;
    u8 unk248[0xC];
    u32 box_owner_id;
    u8 unk258[0x1C];
    u32 capsule_owner_id;
};

/** Field script seen by remove_shapes_by_owner: the operand cursor. */
struct FieldLateCommandStream
{
    u8 unk00[0x548];
    u32* args;
};

/** Partial field context object at offset 0x44 with a float at 0x20. */
struct FieldContextObject44
{
    u8 unk00[0x20];
    float unk20;
};

/**
 * @brief Script command: switch the event camera on (bit 0 of the flags) or off. Switching on saves the camera
 * owner's and the field image's state, narrows the camera and resets the player's motion; switching off restores
 * them, drops the depth of field and the player's event state, and restores the display and sound.
 * @param flags Bit 0 switches the camera on; bit 4 skips the mode-one command when switching on.
 */
void FieldScriptCommandState::set_event_camera(u32 flags)
{
    u32 on = flags & 1;
    bool enable = on;

    if (enable && g_field_context_ref->context->item_panel)
    {
        reinterpret_cast<FieldItemPanel*>(g_field_context_ref->context->item_panel)->skip_prompt_effect();
    }

    if ((event_mode && enable) || (!event_mode && !enable))
    {
        return;
    }

    event_mode = on != 0;
    FieldCamera* owner = static_cast<FieldCamera*>(g_field_context_ref->context->camera);
    FieldCameraMotion* motion = &owner->motion;
    FieldMapWindow* image = g_field_context_ref->context->loader->map_window;
    FieldPlayerActor* player = static_cast<FieldPlayerActor*>(g_field_context_ref->context->player);
    reinterpret_cast<FieldMotionRange*>(motion)->set_range_target(0.0f, 0.0f);

    if (enable)
    {
        motion->unk210_2 = 0;
        reinterpret_cast<FieldMotionRange*>(motion)->set_range_target(0.0f, 0.0f);
        owner->saved_mode = owner->mode;
        owner->unk338 = 22.4f;
        owner->unk33c = (22.4f - owner->unk334) / 15.0f;
        owner->unk340 = 15.0f;
        owner->unk370_0 = 1;

        if (owner->active_camera)
        {
            owner->active_camera->unk3d3 = 1;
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

        if (player->outline_pending)
        {
            player->saved_outline_enabled = player->stored_outline_enabled;
        }
        else
        {
            player->saved_outline_enabled = player->outline_enabled;
        }

        player->restore_opacity();
        player->displacement = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
        player->correction = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
        player->facing = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
        player->velocity = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
        return;
    }

    owner->mode = owner->saved_mode;
    owner->unk338 = 22.4f;
    owner->unk33c = (22.4f - owner->unk334) / 15.0f;
    owner->unk340 = 15.0f;
    owner->unk370_0 = 1;

    if (owner->active_camera)
    {
        owner->active_camera->unk3d3 = 1;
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
    motion->unk210_2 = 1;
    motion->commands->release_nodes();
    motion->commands->delay = 0.0f;
    u8 previous = motion->lean_mode;
    motion->lean_mode = false;

    if (previous)
    {
        reinterpret_cast<FieldMotionAngle*>(motion)->set_angle_target(0.0f, 30.0f);
    }

    reinterpret_cast<FieldMotionRange*>(motion)->set_range_target(0.0f, 0.0f);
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
        reinterpret_cast<FieldIdleCommandList*>(player->idle_commands)->restart_idle_animation();
    }

    player->clear_commands();
    arm_outline(player, player->saved_outline_enabled);
    player->actor_flags &= ~0x80048;
    select_step_sound_kind(reinterpret_cast<FieldObject228E0*>(player));

    if (player->motion_list)
    {
        player->motion_list->flags |= 0x100;
    }

    if (player->look_at)
    {
        static_cast<FieldLookAtState*>(player->look_at)->apply_look_at_settings(0, 0, 0, 0.0f, 1.0f, 1.0f);
    }

    g_field_context_ref->context->time_scale = 1.0f;
    field_set_display_blend(g_field_context_ref->context, 0.0f);

    if (image)
    {
        image->previous_layout = image->layout;
        image->layout = image->unk13dc[0];
    }

    reinterpret_cast<FieldContextObject44*>(g_field_context_ref->context->menu_camera)->unk20 = 60.0f;
    move_level(g_field_context_ref->context->sounds, 100.0f, 0.0f);
    resident_sound_set_listener(g_sound, motion->attached_transform, 300.0f, 1000.0f);
    create_action_prompt(1);
    func_00428B90(1);
    func_004288C0(1);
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
 * @param cursor Script cursor; bit 0 of the operand turns the substeps on.
 * @return Always 1.
 */
s32 set_physics_substeps(FieldScriptCursorU32* cursor)
{
    D_001B6518 = (*cursor->current & 1) != 0;
    return 1;
}

/** Bit 31 of a shape owner operand: the id belongs to box and plane shapes rather than capsules. */
enum
{
    SHAPE_OWNER_BOXES = 0x80000000
};

/**
 * @brief Script command: remove every delayed field shape with the given owner id.
 * @param stream Script cursor; reads the owner id, with SHAPE_OWNER_BOXES for box and plane shapes.
 * @return Always 1.
 */
s32 remove_shapes_by_owner(FieldLateCommandStream* stream)
{
    u32* arg = stream->args;
    stream->args = arg + 1;
    u32 key = *arg;

    if (key & SHAPE_OWNER_BOXES)
    {
        key &= ~SHAPE_OWNER_BOXES;

        for (s32 i = 0; i < 64; i++)
        {
            FieldLateIndexedObject* entry = reinterpret_cast<FieldLateIndexedObject*>(D_00507E50[i]);

            if (entry)
            {
                switch (entry->type_id)
                {
                case FIELD_SHAPE_PLANE:
                    if (key == entry->plane_owner_id)
                    {
                        func_004289B0(reinterpret_cast<LibListObject*>(entry));
                        lib_object_detach_owner(entry);
                        entry->unk08();
                    }

                    break;
                case FIELD_SHAPE_BOX:
                    if (key == entry->box_owner_id)
                    {
                        func_004289B0(reinterpret_cast<LibListObject*>(entry));
                        lib_object_detach_owner(entry);
                        entry->unk08();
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
            FieldLateIndexedObject* entry = reinterpret_cast<FieldLateIndexedObject*>(D_00507CD0[i]);

            if (entry && entry->type_id == FIELD_SHAPE_CAPSULE && key == entry->capsule_owner_id)
            {
                func_00428C80(reinterpret_cast<LibListObject*>(entry));
                lib_object_detach_owner(entry);
                entry->unk08();
            }
        }
    }

    return 1;
}

/**
 * @brief Move every delayed field shape with the given owner id to the next three script floats.
 * @return Always 1.
 */
s32 FieldScriptCursorU32::move_shapes_by_owner()
{
    u32 owner = *current++;
    s32 count;
    LibClass173490Entry position(0.0f, 0.0f, 0.0f, 1.0f);

    position.x = *reinterpret_cast<float*>(current++);
    position.y = *reinterpret_cast<float*>(current++);
    position.z = *reinterpret_cast<float*>(current++);

    if (owner & SHAPE_OWNER_BOXES)
    {
        count = func_00428AF0();

        for (s32 i = 0; i < count; i++)
        {
            LibListObject* object = D_00507E50[i];

            switch (static_cast<LibTransformOwner*>(object)->type_id)
            {
            case FIELD_SHAPE_PLANE:
                if ((owner & ~SHAPE_OWNER_BOXES) == static_cast<FieldDelayedPlane*>(object)->owner_id)
                {
                    static_cast<FieldDelayedPlane*>(object)->set_translation_vector(reinterpret_cast<LibVector4*>(&position));
                }

                break;
            case FIELD_SHAPE_BOX:
                if ((owner & ~SHAPE_OWNER_BOXES) == static_cast<FieldDelayedBox*>(object)->owner_id)
                {
                    static_cast<FieldDelayedBox*>(object)->set_translation_vector(reinterpret_cast<LibVector4*>(&position));
                }

                break;
            }
        }
    }
    else
    {
        count = func_00428B40();

        for (s32 i = 0; i < count; i++)
        {
            LibListObject* object = D_00507CD0[i];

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
 * @param cursor Script cursor: position, orientation, the two extents, unk214 and an optional owner id.
 * @param count Argument count; an eleventh argument is the owner id.
 * @return Always 1.
 */
s32 add_box_shape(FieldScriptCursorF32* cursor, u32 count)
{
    LibVector4 position;
    LibVector4 orientation;

    position.x = *cursor->current++;
    position.y = *cursor->current++;
    position.z = *cursor->current++;
    position.w = 1.0f;
    orientation.x = *cursor->current++;
    orientation.y = *cursor->current++;
    orientation.z = *cursor->current++;
    orientation.w = *cursor->current++;
    float extent_x = *cursor->current++;
    float extent_z = *cursor->current++;
    float unk214 = *cursor->current++;
    s32 owner = -1;

    if (count > 10)
    {
        owner = *reinterpret_cast<s32*>(cursor->current);
    }

    if (extent_x < 0.0f)
    {
        FieldDelayedPlane* shape = new (0) FieldDelayedPlane;
        shape->set_translation_vector(&position);
        shape->set_orientation(&orientation);
        shape->unk214 = unk214;
        shape->owner_id = owner;
        func_00428A50(shape, 1);
        g_update_list->append_node(shape, -1);
    }
    else
    {
        FieldDelayedBox* shape = new (0) FieldDelayedBox;
        shape->set_translation_vector(&position);
        shape->set_orientation(&orientation);
        shape->unk214 = unk214;
        shape->extent_x = extent_x;
        shape->extent_z = extent_z;
        shape->owner_id = owner;
        func_00428A50(shape, 1);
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
 * @param cursor Script cursor: position, orientation, radius, length, unk214 and an optional owner id.
 * @param count Argument count; an eleventh argument is the owner id.
 * @return Always 1.
 */
s32 add_capsule_shape(FieldScriptCursorF32* cursor, u32 count)
{
    LibVector4 position;
    LibVector4 orientation;

    position.x = *cursor->current++;
    position.y = *cursor->current++;
    position.z = *cursor->current++;
    position.w = 1.0f;
    orientation.x = *cursor->current++;
    orientation.y = *cursor->current++;
    orientation.z = *cursor->current++;
    orientation.w = *cursor->current++;
    float radius = *cursor->current++;
    float length = *cursor->current++;
    float unk214 = *cursor->current++;
    s32 owner = -1;

    if (count > 10)
    {
        owner = *reinterpret_cast<s32*>(cursor->current);
    }

    FieldDelayedCapsule* const shape = new (0) FieldDelayedCapsule;
    LibVector4* axis = &shape->local_axis;
    copy_vector(&shape->local_point, &LibClass173490Entry(0.0f, 0.0f, 0.0f, 1.0f));
    copy_vector(axis, &LibClass173490Entry(0.0f, 1.0f, 0.0f, 1.0f));
    shape->unk210 = 1;
    shape->owner_id = owner;
    shape->set_translation_vector(&position);
    shape->set_orientation(&orientation);
    shape->unk214 = unk214;
    shape->unk220 = radius;
    copy_vector_with_y(axis, &shape->local_axis, length);
    shape->transform_dirty = 1;
    func_00428D20(shape, 1);
    g_update_list->append_node(shape, -1);
    return 1;
}

s32 remove_occluders(FieldScriptCursorU32* cursor)
{
    reinterpret_cast<FieldOccluder*>(g_field_context_ref->context->occluders)->release_by_id(*cursor->current);
    return 1;
}

/**
 * @brief Script command: create an occluder node from the script's id, placement and size, and add it to the
 * context's occluder list.
 * @param cursor Script cursor: id, position, orientation, half width, half depth and a flag word.
 * @return Always 1.
 */
s32 add_occluder(FieldScriptCursorF32* cursor)
{
    LibVector4 translation;
    LibVector4 orientation;
    FieldOccluder* object = new FieldOccluder;

    if (object)
    {
        s32 id = *reinterpret_cast<s32*>(cursor->current++);
        translation.x = *cursor->current++;
        translation.y = *cursor->current++;
        translation.z = *cursor->current++;
        orientation.x = *cursor->current++;
        orientation.y = *cursor->current++;
        orientation.z = *cursor->current++;
        orientation.w = *cursor->current++;
        float half_width = *cursor->current++;
        float half_depth = *cursor->current++;
        object->build_occluder(id, &translation, &orientation, half_width, half_depth, (*reinterpret_cast<u32*>(cursor->current) & 1) != 0);
        g_field_context_ref->context->occluders->append_node(object, -1);
    }

    return 1;
}

/** Delayed fade timer that the field light effects mix in after their Lib base. */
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

/** LibClass172C60 field effect that removes itself once its fade runs out. */
class FieldClass1507E0 : public LibClass172C60, public FieldTimedFade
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

    FieldClass1507E0()
    {
    }

    /** @brief Destroy the effect and its Lib bases. */
    virtual ~FieldClass1507E0();

    /** @brief Update the effect, then advance the fade on unk270 and remove the effect when it ends. */
    virtual void update();
};

/** LibClass172B40 field effect that removes itself once its fade runs out. */
class FieldClass150870 : public LibClass172B40, public FieldTimedFade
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

    FieldClass150870()
    {
    }

    /** @brief Destroy the effect and its Lib bases. */
    virtual ~FieldClass150870();

    /** @brief Update the effect, then advance the fade on unk220 and remove the effect when it ends. */
    virtual void update();
};

/** LibClass172CF0 field effect that removes itself once its fade runs out. */
class FieldClass150900 : public LibClass172CF0, public FieldTimedFade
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

    FieldClass150900()
    {
    }

    /** @brief Destroy the effect and its Lib bases. */
    virtual ~FieldClass150900();

    /** @brief Update the effect, then advance the fade on unk220 and remove the effect when it ends. */
    virtual void update();
};

/**
 * @brief Script command: add a field light effect (kind 0, 1 or 2) with its parameters, fade timing, position and
 *        orientation to the context's object slots.
 * @return 1.
 */
s32 FieldScriptCommandState::add_light_effect()
{
    s32 kind = *current++;
    float first = *(const float*)current++;
    float second = *(const float*)current++;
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
    LibClass172BD0* light;

    switch (kind)
    {
    case 0:
    {
        FieldClass150900* point = new FieldClass150900;
        point->set_parameters(first, second);
        point->fade.delay_remaining = delay;
        point->fade.update_remaining = duration;
        light = point;
        break;
    }
    case 1:
    {
        float third = *(const float*)current;
        FieldClass150870* spot = new FieldClass150870;
        spot->set_parameters(first, second, third);
        spot->fade.delay_remaining = delay;
        spot->fade.update_remaining = duration;
        light = spot;
        break;
    }
    case 2:
    {
        float third = *(const float*)current++;
        float fourth = *(const float*)current;
        FieldClass1507E0* area = new FieldClass1507E0;
        area->set_parameters(first, second, third, fourth);
        area->fade.delay_remaining = delay;
        area->fade.update_remaining = duration;
        light = area;
        break;
    }
    }

    if (!g_field_context_ref->context->object_slots->field_add_object_slot(light))
    {
        delete light;
    }
    else
    {
        light->set_translation_vector(reinterpret_cast<const LibVector4*>(&translation));
        light->set_orientation(reinterpret_cast<const LibVector4*>(&orientation));
    }

    return 1;
}

/**
 * @brief Set a renderer pass's fog from script flags; only flag 2 updates the settings, and it also sets the
 * enable flag.
 * @param pass Pass to update.
 * @param flags Script flags: 2 enables fog, 4 and 8 set the two mode flags.
 * @param color Fog colour.
 * @param level Fog level.
 * @param near_distance Near fog distance.
 * @param far_distance Far fog distance.
 */
static inline void field_set_pass_fog(LibRendererPass* pass, u32 flags, u32 color, s8 level, float near_distance,
                                      float far_distance)
{
    if (flags & 2)
    {
        pass->unkae = (flags & 4) != 0;
        pass->unkad = (flags & 8) != 0;
        pass->unkac = level;
        pass->unka8 = color;
        pass->unka0 = near_distance;
        pass->unka4 = far_distance;
    }

    pass->unkaf = (flags & 2) != 0;
}

/**
 * @brief Script command: set the fog of the first or second renderer pass.
 * @return 1.
 */
s32 FieldScriptCursorU32::set_pass_fog_command()
{
    u32 flags = *current++;
    u32 color = *current & 0xFFFFFF;
    s8 level = *current++ >> 24;
    float near_distance = *reinterpret_cast<float*>(current++);
    float far_distance = *reinterpret_cast<float*>(current);

    if (flags & 1)
    {
        field_set_pass_fog(static_cast<LibRenderer*>(g_renderer)->unk4468, flags, color, level, near_distance, far_distance);
    }
    else
    {
        field_set_pass_fog(static_cast<LibRenderer*>(g_renderer)->unk4464, flags, color, level, near_distance, far_distance);
    }

    return 1;
}

/**
 * @brief Script command: close the named door of the current map object, waiting until the object is ready.
 * @param cursor Script cursor; reads a 16-byte name, the swing speed, then the close sound when given.
 * @param count Number of argument words.
 * @return 1 once started, or 0 to retry next frame.
 */
s32 close_named_door(FieldScriptCursorF14* cursor, u32 count)
{
    FieldObject* object = g_field_context_ref->context->loader->current_object;

    if (!object || !object->is_active())
    {
        cursor->delay = 1.0f;
        return 0;
    }

    const char* name = reinterpret_cast<const char*>(cursor->current);
    cursor->current += 4;
    float speed = *reinterpret_cast<float*>(cursor->current++);
    s32 sound = 0;

    if (count > 5)
    {
        sound = *cursor->current;
    }

    FieldDoorState* door = static_cast<FieldDoorState*>(find_door_by_name(
        reinterpret_cast<FieldMapObjectDoorsView*>(g_field_context_ref->context->loader->current_object), name));

    if (door)
    {
        close_door(door, sound, speed);
    }

    return 1;
}

/**
 * @brief Script command: open the named door of the current map object, waiting until the object is ready.
 * @param cursor Script cursor; reads a 16-byte name, the swing speed, then the open sound when given.
 * @param count Number of argument words.
 * @return 1 once started, or 0 to retry next frame.
 */
s32 open_named_door(FieldScriptCursorF14* cursor, u32 count)
{
    s32 sound;
    float speed;
    FieldObject* object = g_field_context_ref->context->loader->current_object;

    if (!object || !object->is_active())
    {
        cursor->delay = 1.0f;
        return 0;
    }

    const char* name = reinterpret_cast<const char*>(cursor->current);
    cursor->current += 4;
    speed = *reinterpret_cast<float*>(cursor->current++);
    sound = 0;

    if (count > 5)
    {
        sound = *cursor->current;
    }

    FieldDoorState* door =
        static_cast<FieldDoorState*>(find_door_by_name(reinterpret_cast<FieldMapObjectDoorsView*>(object), name));

    if (door)
    {
        open_door(door, sound, speed);
    }

    return 1;
}

/** Partial field item: hidden flag in bit 0 of unk6a, world matrix at 0xD0 and bounding sphere at 0x7B0. */
struct FieldSceneItem
{
    /**
     * @brief Read the flag word.
     * @return The flags at offset 0x6A.
     */
    u16 flags() const
    {
        return unk6a;
    }

    u8 unk00[0x6A];
    u16 unk6a;
    u8 unk6c[0x64];
    float matrix[4][4];
    u8 unk110[0x6A0];
    FieldVec4A bounds;
};

/** Partial item kind with its mode byte at offset 0xF. */
struct FieldSceneItemKind
{
    u8 unk00[0xF];
    u8 unk0f;
};

/** Sixteen-byte item record. */
struct FieldSceneItemRecord
{
    u8 unk00;
    u8 unk01[7];
    FieldSceneItem* item;
    FieldSceneItemKind* kind;
};

/** Partial item count holder. */
struct FieldSceneItemCount
{
    u32 unk00;
    s32 unk04;
};

/** Partial item table: records at offset 0x18 and their count holder at offset 0x20. */
struct FieldSceneItemTable
{
    u8 unk00[0x18];
    FieldSceneItemRecord* records;
    u32 unk1c;
    FieldSceneItemCount* count;
};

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

    FieldSceneItemTable* table = static_cast<FieldSceneItemTable*>(field->scene);

    if (!table)
    {
        return;
    }

    lib_object_detach_owner(this);
    release();
    s32 count = table->count->unk04;

    switch (mode)
    {
    case 0:
        for (s32 i = 0; i < count; i++)
        {
            FieldSceneItemRecord* records = table->records;
            FieldSceneItem* item = records[i].item;

            if (records[i].unk00 == 0 && records[i].kind->unk0f == 1)
            {
                item->unk6a &= ~1;
            }
        }

        break;
    case 1:
        for (s32 i = 0; i < count; i++)
        {
            FieldSceneItemRecord* records = table->records;
            FieldSceneItem* item = records[i].item;

            if (records[i].unk00 == 0 && records[i].kind->unk0f == 1)
            {
                if (item->flags() & 0x10)
                {
                    item->unk6a |= 1;
                }
            }
        }

        break;
    case 2:
    {
        FieldCameraMotion* motion = &static_cast<FieldCamera*>(g_field_context_ref->context->camera)->motion;
        const FieldVec4B& camera = reinterpret_cast<const FieldVec4B&>(motion->current_position);

        for (s32 i = 0; i < count; i++)
        {
            FieldSceneItemRecord* records = table->records;
            FieldSceneItem* item = records[i].item;

            if (records[i].unk00 == 0 && records[i].kind->unk0f == 1)
            {
                FieldVec4A* bounds = &item->bounds;
                FieldVec4B offset;
                offset.x = item->matrix[0][3];
                offset.y = item->matrix[1][3];
                offset.z = item->matrix[2][3];
                offset.w = 1.0f;
                offset = camera - offset;

                if (field_length(offset) - bounds->w >= distance)
                {
                    item->unk6a |= 1;
                }
            }
        }

        break;
    }
    }
}

/**
 * @brief Script command: show or hide the current map scene's kind-1 entries (see FieldSceneEntryVisibility::update).
 * @param cursor Script cursor; reads the mode, then the distance when given.
 * @param count Number of arguments; the distance defaults to 1000.
 * @return 1.
 */
s32 set_scene_entry_visibility(FieldScriptCursorS32* cursor, u32 count)
{
    float distance = 1000.0f;
    s32 mode = *cursor->current++;

    if (count > 1)
    {
        distance = *reinterpret_cast<float*>(cursor->current);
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
 * @param cursor Script cursor; reads the flags.
 * @return 1, or 0 with the wait cleared when there is no current field.
 */
s32 add_map_flags(FieldScriptCursorF14* cursor)
{
    u32 old_flags;
    u32 flags;
    FieldListLinks* head;
    FieldListLinks* current;
    FieldMapObject* field;

    field = static_cast<FieldMapObject*>(g_field_context_ref->context->loader->current_object);

    if (!field)
    {
        cursor->delay = 1.0f;
        return 0;
    }

    old_flags = field->map_flags;
    flags = *cursor->current;
    set_map_flags(reinterpret_cast<FieldMapObjectDataView*>(field), flags | old_flags);

    if (!(old_flags & 0x8) && (flags & 0x8))
    {
        func_004724A0(static_cast<LibEntryManager*>(field->scene));
    }

    if (!(old_flags & 0x10) && (flags & 0x10))
    {
        head = static_cast<FieldListLinks*>(g_field_context_ref->context->object_manager);
        current = head;

        while (true)
        {
            current = current->next;

            if (head == current)
            {
                break;
            }

            FieldObject* actor = static_cast<FieldObject*>(current);

            if ((actor->type_flags & FIELD_TYPE_CHARACTER) && !(actor->type_flags & FIELD_TYPE_PLAYER) && actor->is_active() && actor->scene)
            {
                func_004724A0(static_cast<LibEntryManager*>(actor->scene));
            }
        }
    }

    if (g_field_context_ref->context->item_panel)
    {
        reinterpret_cast<FieldItemPanel*>(g_field_context_ref->context->item_panel)->on_map_load((flags & 0x40) != 0);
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
        resident_sound_set_listener(g_sound, static_cast<FieldCamera*>(g_field_context_ref->context->camera)->active_camera, 0.0f, 0.0f);
    }

    if (flags & 0x2000000)
    {
        resident_sound_set_listener(g_sound, static_cast<FieldCamera*>(g_field_context_ref->context->camera)->motion.attached_transform, 300.0f, 1000.0f);
    }

    return 1;
}

/**
 * @brief Script command: set the map's step ground kind and step sound bank, leaving either alone when negative.
 * @param cursor Script cursor; reads the ground kind, then the sound bank.
 * @return Always 1.
 */
s32 set_step_sounds(FieldScriptCursorS32* cursor)
{
    s32* arg = cursor->current;
    cursor->current = arg + 1;
    s32 ground_kind = *arg;
    s32 sound_bank = *cursor->current;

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
 * @param cursor Script cursor; reads the duration, then the target unless only one argument was given.
 * @param count Number of arguments; with one, the target is the map's base light scale.
 * @return 1.
 */
s32 fade_light_scale(FieldScriptCursorF32* cursor, u32 count)
{
    FieldLoader* loader = reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader);
    float duration = *reinterpret_cast<u32*>(cursor->current++);
    FieldVec4A target;

    if (count > 1) {
        target.x = *cursor->current++;
        target.y = *cursor->current++;
        target.z = *cursor->current;
    } else {
        target = *reinterpret_cast<FieldVec4A*>(&loader->base_light_scale);
    }

    move_light_scale(loader, duration, reinterpret_cast<FieldVec4B*>(&target));
    return 1;
}

/**
 * @brief Script command: during an event, start loading a map's resources.
 * @param cursor Script cursor; reads the map's resource index.
 * @return Always 1.
 */
s32 queue_event_map_load(FieldFlagScriptCursor* cursor)
{
    if (!cursor->event_mode)
    {
        return 1;
    }

    start_field_transition(g_field_context_ref->context->loader, *cursor->current, 0, 0);
    return 1;
}

/** @brief Blend the ambient colour and the map's colour modulation toward the tint, then release once there. */
void FieldMapTint::update()
{
    FieldMapObjectShapeView* field = reinterpret_cast<FieldMapObjectShapeView*>(g_field_context_ref->context->loader->current_object);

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

    lights->unk310.x = red;
    lights->unk310.y = green;
    lights->unk310.z = blue;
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
        target_ambient.set(reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader)->base_light_scale);
        target_colour.set(FieldVec4B(1.0f, 1.0f, 1.0f, 1.0f));
    }
    else
    {
        target_colour.x = (colour & 0xFF) / 128.0f;
        target_colour.y = ((colour >> 8) & 0xFF) / 128.0f;
        target_colour.z = ((colour >> 16) & 0xFF) / 128.0f;
        target_colour.w = 1.0f;
        target_ambient = multiply_xyz(target_colour, reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader)->base_light_scale);
    }

    target_ambient.w = 1.0f;
    this->duration = duration;
}

/** @brief Use key 0x39 and copy the ambient colour and the field object's colour. */
inline FieldMapTint::FieldMapTint()
{
    key = 0x39;
    FieldMapObject* field = static_cast<FieldMapObject*>(reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader)->current_object);

    if (field)
    {
        start_ambient.set(reinterpret_cast<const FieldVec4A&>(g_light_list->unk310));
        start_colour.set(field->color_modulation);
    }

    elapsed = 0;
}

/**
 * @brief Script command: tint the map toward a colour over a duration, reusing the script's tint if it has one.
 * @return 1.
 */
s32 FieldScript::tint_map()
{
    FieldMapTint* object = static_cast<FieldMapTint*>(find_attached_object(this, 0x39));

    if (!object)
    {
        object = new FieldMapTint;
        static_cast<FieldUpdateList&>(*this).append_node(object, -1);
    }

    object->start_tint(current[0], current[1]);
    return 1;
}

/** Partial view of the context's sound list: the word at 0x20 is nonzero while it holds nodes. */
struct FieldSoundList58
{
    u8 unk00[0x20];
    void* unk20;
};

/** Partial view of the field script context (FieldDisplayScript) holding the player state saved at a scene change. */
struct FieldScriptContext5E0
{
    u8 unk00[0x5E0];
    FieldVec4A saved_player_position;
    FieldVec4A saved_player_rotation;
    float saved_camera_heading;
};

/**
 * @brief Advance the scene-change callback: wait for the loader (replacing it after 120 stalled frames), let the
 *        sound list and sound system settle, start the scene load, then restore the camera heading, save the player's
 *        position for the script context and release the callback.
 * @param callback Scene-change callback.
 */
void update_map_change(FieldMapChange* callback)
{
    FieldActor* player = static_cast<FieldActor*>(g_field_context_ref->context->player);

    switch (callback->step)
    {
    case 0:
        callback->step = 1;
    case 1:
    {
        FieldResourceLoadTask* loader;

        if (!callback->unload_player && callback->change_request && (loader = callback->change_request->loader) && !loader->request_state)
        {
            callback->stall_frames++;

            if (callback->stall_frames > 120)
            {
                player = static_cast<FieldActor*>(g_field_context_ref->context->player);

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

                loader->request_removal();
                callback->change_request->loader =
                    static_cast<FieldContextResourceLoader*>(start_field_transition(g_field_context_ref->context->loader, callback->map_index, 0, 1));
                callback->stall_frames = 0;
                callback->unload_player = 1;
                break;
            }
        }

        if (!callback->request_done)
        {
            break;
        }

        callback->step = 2;
    }
    case 2:
        if (reinterpret_cast<FieldSoundList58*>(g_field_context_ref->context->sounds)->unk20)
        {
            reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->stop_sounds();
            break;
        }

        callback->step = 3;
    case 3:
    {
        ResidentSound* sound = g_sound;
        resident_sound_update(sound, 0);

        if (sound->state == 9)
        {
            break;
        }

        callback->step = 4;
    }
    case 4:
        reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader)
            ->start_scene(static_cast<FieldContextResourceLoader*>(callback->loader), &callback->position, callback->camera_name[0] == 0 ? (char*)0 : callback->camera_name,
                          callback->start_heading);
        callback->step = 5;
        break;
    case 5:
        if (g_field_context_ref->context->loader->load_flags & 1)
        {
            break;
        }

        callback->step = 6;
    case 6:
    {
        callback->loader->request_removal();
        FieldCamera* owner = static_cast<FieldCamera*>(g_field_context_ref->context->camera);

        if (!(callback->heading < 0.0f))
        {
            FieldVec4A rotation(0.0f, TWO_PI * callback->heading / 360.0f, 0.0f, 1.0f);
            owner->motion.set_rotation(rotation);
        }

        g_field_context_ref->context->update_callback = 0;
        float camera_heading = owner->motion.rotation.y - owner->motion.heading;
        FieldScriptContext5E0* script = reinterpret_cast<FieldScriptContext5E0*>(g_field_context_ref->context->script);
        script->saved_player_position = player->position;
        script->saved_player_rotation = player->rotation;
        script->saved_camera_heading = camera_heading;
        g_field_context_ref->context->is_suspended = 0;
        callback->release_map_change();
    }
    }
}

/**
 * @brief Release the map change.
 * @param object Map change to release.
 */
void release_map_change(void* object)
{
    func_004DB570(object);
}

/**
 * @brief Release the player's attached models, then unload it as a character.
 * @param player Player to unload.
 * @param mode Unload mode.
 */
void unload_player_actor(FieldPlayerActor* player, s32 mode)
{
    player->release_attached_models(mode);
    player->FieldCharacterActor::unload(mode);
}

/**
 * @brief Take the loader the change request finished with and hand it the change mode.
 * @param object Map change.
 * @param target Loader of the finished change request.
 */
void on_map_change_loaded(FieldLatePointer40* object, FieldLatePointer40* target)
{
    object->request_done = 1;
    object->loader = target;
    object->loader->change_request = object->mode;
    object->change_request = 0;
}

extern const char D_31A810[];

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
        strncpy_guess(this->camera_name, static_cast<const char*>(camera_name), 0x10);
    }
    else
    {
        strcpy_guess(this->camera_name, D_31A810);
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
        static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager)->release_character_shadows();
        reinterpret_cast<FieldListLinks*>(g_field_context_ref->context->object_manager)->field_release_objects(1);
        static_cast<FieldEffectList*>(g_field_context_ref->context->effects)->release_nodes();
    }

    g_field_context_ref->context->is_suspended = 1;

    if (keep_resources)
    {
        FieldContextResourceLoader* loader = new FieldContextResourceLoader;
        loader->resource_index = this->map_index;
        loader->request_state = 5;
        change->loader = loader;
    }

    FieldSharedCameraImageRef* held = D_001B645C;

    if (held)
    {
        lib_object_detach_owner(held);
        reinterpret_cast<FieldListObject*>(held)->release();
    }

    D_001B645C = 0;
    FieldLoaderStorage* storage =
        reinterpret_cast<FieldLoaderStorage*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 6));

    if (!(this->mode & 0x8000))
    {
        memset_guess(storage->commands, 0, sizeof(storage->commands));
        memset_guess(storage->positions, 0, sizeof(storage->positions));
        storage->position_count = 0;
        storage->command_count = 0;
        storage->battle_result = 0;
        storage->battle_setup.func_003F5AC0();
        storage->state = 5;
        (static_cast<FieldCamera*>(g_field_context_ref->context->camera))->reset_to_default(0);
        g_field_context_ref->context->controllers->release_nodes();
    }
    else
    {
        storage->state = 2;
    }

    reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->stop_sounds();
    reinterpret_cast<FieldScript*>(g_field_context_ref->context->script)->stop_voices(-1, 1);
    static_cast<FieldActor*>(g_field_context_ref->context->player)->set_visible(0, 1);
    release_resource_buffers(reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader), keep_resources, 0);

    if (g_field_context_ref->context->item_panel)
    {
        reinterpret_cast<FieldItemPanel*>(g_field_context_ref->context->item_panel)->release_retained_objects();
    }

    if (g_field_context_ref->context->loader->map_window)
    {
        field_map_release_texts(reinterpret_cast<FieldMapWindowTexts*>(g_field_context_ref->context->loader->map_window));
    }

    release_script_label(reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script));

    if (!(this->mode & 0x8000))
    {
        reinterpret_cast<FieldScript*>(g_field_context_ref->context->script)->load_script(0, 0, 0);
    }

    FieldActor* player = static_cast<FieldActor*>(g_field_context_ref->context->player);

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
 * @param object Field script.
 */
void load_display_script(FieldLateLarge* object)
{
    func_00217AD0(object);
    FieldLateVec4 position;
    position.words[0] = 0;
    position.words[1] = 0;
    position.words[2] = 0;
    position.words[3] = 0;
    object->saved_player_position.qword = position.qword;
    FieldLateVec4 rotation;
    rotation.words[0] = 0;
    rotation.words[1] = 0;
    rotation.words[2] = 0;
    rotation.words[3] = 0;
    object->saved_player_rotation.qword = rotation.qword;
    object->saved_camera_heading = 0;
    object->unk5D8 = 0;
    object->unk604_0 = 0;
    release_script_label(reinterpret_cast<FieldDisplayScript*>(object));
}

void FieldSharedCameraImageRef::func_001FC980()
{
    field_held_object_release();
    users = 0;
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Reset request slots, counts, and auxiliary-file settings.
 * Existing buffer addresses are cleared without freeing their storage.
 * @param object Context loader view containing the allocated request slots.
 */
void field_reset_context_resource_requests(FieldLateRecords* object)
{
    if (object->requests != 0)
    {
        for (int i = 0; i < object->request_capacity; i++)
        {
            FieldLateRecord20* record = &object->requests[i];
            record->file_key = -1;
            record->buffer_base = 0;
            record->request_address = 0;
            record->is_loaded = 0;
            record->release_when_done = 1;
            record->borrows_buffer = 0;
            record->is_unaligned = 0;
            record->slot_index = 0;
            record->kind = 0;
        }
    }

    object->completion_callback = 0;
    object->unk2F = 0;
    object->request_count = 0;
    object->current_request = 0;
    object->preload_area = 0;
    object->unk2F = 1;
    object->load_auxiliary = 0;
    object->start_delay = 10;
    object->auxiliary_policy = 0;
}

/** @brief Initialize the inherited resource loader. */
FieldHeapSceneResourceLoader::FieldHeapSceneResourceLoader()
{
}

/**
 * @brief Script command: show a script text as the map window's caption.
 * @param cursor Script cursor; reads the text key, or -1 for none.
 * @return Always 1.
 */
s32 set_map_caption(FieldScriptCursorU32* cursor)
{
    FieldMapWindowTexts* map = reinterpret_cast<FieldMapWindowTexts*>(g_field_context_ref->context->loader->map_window);

    if (map == 0)
    {
        return 1;
    }

    field_map_set_caption(map, *cursor->current);
    return 1;
}

/**
 * @brief Script command: wait while one of the current map's animations plays.
 * @param cursor Script cursor; reads the animation key.
 * @return Zero while the animation plays, otherwise one.
 */
s32 wait_for_map_animation(FieldScriptCursorF14* cursor)
{
    if (is_map_animation_playing(g_field_context_ref->context->loader->current_object, *cursor->current))
    {
        cursor->delay = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Script command: start one of the current map's animations.
 * @param cursor Script cursor; reads the animation key, then the value passed to start_map_animation.
 * @return Always 1.
 */
s32 play_map_animation(FieldScriptCursorU32* cursor)
{
    u32* arg = cursor->current;
    cursor->current = arg + 1;
    u32 key = *arg;
    start_map_animation(g_field_context_ref->context->loader->current_object, key, *cursor->current);
    return 1;
}

/**
 * @brief Script command: set or clear a flag of the current map's shapes.
 * @return Always 1.
 */
s32 FieldScriptCursorU32::set_map_shape_flag()
{
    FieldCallbackState* object = reinterpret_cast<FieldCallbackState*>(g_field_context_ref->context->loader->current_object);
    u32 context = *current++;
    set_shape_record_flag(object, reinterpret_cast<void*>(context), *reinterpret_cast<u8*>(current));
    return 1;
}

/**
 * @brief Script command: remove a shape from the current map.
 * @param cursor Script cursor; reads the shape's key.
 * @return Always 1.
 */
s32 remove_map_shape(FieldScriptCursorU16* cursor)
{
    remove_shape_by_key(g_field_context_ref->context->loader->current_object, *cursor->current);
    return 1;
}

/**
 * @brief Script command: add a shape to the current map unless it has one with the key, waiting until the map is
 * ready.
 * @param cursor Script cursor; reads the key, the shape word (type, kind, then a byte for both unk08 bytes), the
 * scale, the position, the extent and a 16-byte transform name.
 * @return 1 once handled, or 0 to retry next frame.
 */
s32 add_map_shape(FieldScriptCursorF14* cursor)
{
    FieldObject* object = g_field_context_ref->context->loader->current_object;

    if (!object->is_active())
    {
        cursor->delay = 1.0f;
        return 0;
    }

    FieldMapShapeChannel* shapes = reinterpret_cast<FieldMapObjectShapeView*>(object)->shape_channel;

    if (!shapes)
    {
        cursor->delay = 1.0f;
        return 0;
    }

    u16 key = *reinterpret_cast<u16*>(cursor->current++);

    if (has_shape_entry_with_id(reinterpret_cast<FieldCbOwner*>(shapes), key))
    {
        return 1;
    }

    FieldShapeEntry* entry = new FieldShapeEntry;
    entry->record.info.unk02 = key;
    FieldShapeOwner18* shape = &entry->shape;
    FieldShapeRecord20* record = &entry->record;
    FieldShapeLabel* label = &entry->label;
    FieldShapeRecordInfo* info = &record->info;
    info->shape_type = *cursor->current;
    info->is_last = 1;
    info->unk00_6 = 1;
    info->every_third_frame = 0;
    shape->record_index = 0;
    shape->kind = *cursor->current >> 8;
    shape->unk08[0] = *cursor->current >> 16;
    shape->unk08[1] = *cursor->current >> 16;
    shape->flags = 0x60;
    cursor->current++;
    label->unk00 = *reinterpret_cast<float*>(cursor->current++);

    FieldVec4A position;
    position.x = *reinterpret_cast<s32*>(cursor->current++);
    position.y = *reinterpret_cast<s32*>(cursor->current++);
    position.z = *reinterpret_cast<s32*>(cursor->current++);
    position.w = 1.0f;

    FieldVec4A extent;
    FieldVec4A length;
    extent.x = *cursor->current++;
    extent.y = *cursor->current++;
    extent.z = *cursor->current++;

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
    record->unk00 = extent.x;
    record->unk04 = extent.y;
    record->unk08 = extent.z;
    // TODO: Same FieldVec4B copy as the FieldShapeEntry constructor.
    reinterpret_cast<FieldVec4B&>(shape->bounding_sphere) = position;
    strncpy_guess(label->name, reinterpret_cast<const char*>(cursor->current), 0x10);
    label->name[0x10] = 0;
    bind_entry_transform(entry, reinterpret_cast<const char*>(cursor->current));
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
s32 FieldScriptCommandState::change_map(u32 count)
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
 * @param object Field script.
 * @return One.
 */
s32 stop_camera_shake(void* object)
{
    FieldScriptAttachment* shake = find_attached_object(static_cast<FieldScript*>(object), 5);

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
 * @param object Field script.
 * @param count Number of arguments.
 * @return One.
 */
s32 shake_camera(FieldLateFloatArgs* object, u32 count)
{
    float speed = 1.0f;
    float ramp_duration = 0.0f;
    u32* first = object->args;
    object->args = first + 1;
    float strength = (float)*first;
    u32* second = object->args;
    object->args = second + 1;
    float duration = (float)*second;

    if (count > 2)
    {
        u32* third = object->args;
        object->args = third + 1;
        ramp_duration = (float)*third;

        if (count > 3)
        {
            speed = *(float*)object->args;
        }
    }

    start_camera_shake(reinterpret_cast<ResidentContextScript*>(object), strength, duration, ramp_duration, speed);
    return 1;
}

/** @brief Destroy the effect and its Lib bases. */
FieldClass1507E0::~FieldClass1507E0()
{
}

/** @brief Update the effect, then advance the fade on unk270 and remove the effect when it ends. */
void FieldClass1507E0::update()
{
    LibClass172C60::update();
    float value = unk270;

    if (fade.field_update_timed_value(&value))
    {
        g_field_context_ref->context->object_slots->field_request_object_slot_removal(this);
    }
    else
    {
        unk270 = value;
    }
}

/** @brief Destroy the effect and its Lib bases. */
FieldClass150870::~FieldClass150870()
{
}

/** @brief Update the effect, then advance the fade on unk220 and remove the effect when it ends. */
void FieldClass150870::update()
{
    LibClass172B40::update();
    float value = unk220;

    if (fade.field_update_timed_value(&value))
    {
        g_field_context_ref->context->object_slots->field_request_object_slot_removal(this);
    }
    else
    {
        unk220 = value;
    }
}

/** @brief Destroy the effect and its Lib bases. */
FieldClass150900::~FieldClass150900()
{
}

/** @brief Update the effect, then advance the fade on unk220 and remove the effect when it ends. */
void FieldClass150900::update()
{
    LibClass172CF0::update();
    float value = unk220;

    if (fade.field_update_timed_value(&value))
    {
        g_field_context_ref->context->object_slots->field_request_object_slot_removal(this);
    }
    else
    {
        unk220 = value;
    }
}

/**
 * @brief Release the occluder: drop its renderer occluder, detach it and delete it.
 * @param object Occluder to release.
 */
void release_occluder(FieldLateDeleting* object)
{
    field_release_attached_object(object);
    lib_object_detach_owner(object);

    if (object)
    {
        object->unk00(1);
    }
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
        LibClass172FC0::update();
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
FieldDelayedBox::~FieldDelayedBox()
{
}
#pragma pop

void FieldDelayedBox::update()
{
    if (elapsed())
    {
        LibClass172D80::update();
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
        LibClass172EA0::update();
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
 * @brief Script command: show or hide every proximity actor.
 * @return Always one.
 */
s32 FieldScriptCursorU32::show_proximity_actors()
{
    FieldListLinks* head = (FieldListLinks*)g_field_context_ref->context->object_manager;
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
 * @return Always 1.
 */
s32 FieldScriptCursorU32::enable_action_prompt()
{
    bool enabled = (*current & 1) != 0;
    g_field_context_ref->context->action_prompt_disabled = !enabled;
    return 1;
}

/**
 * @brief Script command: set the packet the script runs once the field menu has closed.
 * @return Always 1.
 */
s32 FieldScriptCursorU32::set_menu_close_packet()
{
    u32 offset;
    u32* words = current;
    offset = words[1];
    u32 packet = words[0];
    ResidentContextMenuCamera* menu = g_field_context_ref->context->menu_camera;
    menu->close_packet = packet;
    menu->close_packet_offset = offset;
    return 1;
}

/**
 * @brief Script command: set the packet the script runs when the menu button opens the field menu.
 * @return Always 1.
 */
s32 FieldScriptCursorU32::set_menu_open_packet()
{
    u32 offset;
    u32* words = current;
    offset = words[1];
    ResidentContextMenuCamera* menu = g_field_context_ref->context->menu_camera;
    u32 packet = words[0];
    menu->open_packet = packet;
    menu->open_packet_offset = offset;
    return 1;
}

/**
 * @brief Script command: set the packet the script runs when the timed field transition ends.
 * @return Always one.
 */
s32 FieldScriptCursorU32::set_transition_packet()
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
 * @return Zero while the player may not act, otherwise one.
 */
s32 FieldDisplayScript::open_event_skip_window()
{
    if (!static_cast<FieldPlayerActor*>(g_field_context_ref->context->player)->is_active())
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
 * @param object Script cursor; reads the walk scale, then the run scale.
 * @return Always 1.
 */
s32 set_player_move_scales(FieldScriptCursorF32* object)
{
    float walk_scale = *object->current++;
    float run_scale = *object->current;
    FieldPlayerActor* player = static_cast<FieldPlayerActor*>(g_field_context_ref->context->player);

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
 * @return Always one.
 */
s32 FieldScriptCursorU32::run_timed_transition()
{
    FieldReturnTransition* transition = new (0) FieldReturnTransition;

    if (start_timed_transition(transition, 0, 0, 0, 50.0f))
    {
        g_update_list->append_node(transition, -1);
    }

    unk14 = 1.0f;
    return 1;
}

/** Resource of the actor add_proximity_actor places. */
enum
{
    PROXIMITY_ACTOR_RESOURCE = 0xF80C
};

/**
 * @brief Script command: place a proximity actor at a position and rotation.
 * @param count Number of operands; an eighth one holds flags, bit 0 setting draw flag 0x1000 on its scene entries.
 * @return Always 1.
 */
s32 FieldScriptCursorU32::add_proximity_actor(u32 count)
{
    FieldProximityActor* actor = new FieldProximityActor;

    if (actor == 0)
    {
        return 1;
    }

    actor->object_id = 0x7FFFFFFF;
    actor->resource_key = PROXIMITY_ACTOR_RESOURCE;
    actor->motion_set = PROXIMITY_ACTOR_RESOURCE;
    actor->shared_motion_set = PROXIMITY_ACTOR_RESOURCE;
    actor->actor_flags |= ACTOR_FLAG_NO_COLLISION;

    if (!actor->load_resource(PROXIMITY_ACTOR_RESOURCE))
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
        func_00203E20(reinterpret_cast<FieldItemOwner*>(actor), true);
    }
    else
    {
        func_00203E20(reinterpret_cast<FieldItemOwner*>(actor), false);
    }

    ((LibUpdateList*)g_field_context_ref->context->object_manager)->append_node(actor, -1);
    return 1;
}

/**
 * @brief Script command: set the field context's flag bit 5 at 0xDE from the operand.
 * @return Always 1.
 */
s32 FieldScriptCursorU32::func_001FE230()
{
    g_field_context_ref->context->unkde_5 = *current != 0;
    return 1;
}

/**
 * @brief Script command: open a field menu, and wait a frame.
 * @param count Argument count; a third argument replaces the default fade time of 20.
 * @return Always 1.
 */
s32 FieldScriptCursorU32::open_menu(u32 count)
{
    u32 menu = *current++;
    u32 argument = *current++;
    float fade_duration = 20.0f;

    if (count > 2)
    {
        fade_duration = (float)*(s32*)current;
    }

    open_field_menu(g_field_context_ref->context->menu_camera, menu, argument, fade_duration);
    unk14 = 1.0f;
    return 1;
}

/**
 * @brief Set the display blend alpha from the current script float.
 * @param object Receiver containing the current script argument pointer.
 * @return Always 1.
 */
s32 set_blend_alpha(FieldScriptCursorF32* object)
{
    field_set_display_blend(g_field_context_ref->context, *object->current);
    return 1;
}

/**
 * @brief Set the field time scale from the current script float and reapply the time step.
 * @param object Receiver containing the current script argument pointer.
 * @return Always 1.
 */
s32 set_time_scale(FieldScriptCursorF32* object)
{
    g_field_context_ref->context->time_scale = *object->current;
    field_update_time_step(g_field_context_ref->context, 0.0f);
    return 1;
}

/**
 * @brief Script command: stop the menu button opening the field menu (bit 0 of the operand set), or allow it again.
 * @return Always 1.
 */
s32 FieldScriptCursorU32::lock_menu()
{
    ResidentContextMenuCamera* menu = g_field_context_ref->context->menu_camera;
    s32 locked = (*current & 1) != 0;
    menu->menu_locked = locked ? 1 : 0;
    return 1;
}

/**
 * @brief Script command: place a treasure chest, unless a chest of the same model is still waiting to activate.
 * @return Zero while the previous chest is waiting, otherwise one.
 */
s32 FieldScriptCursorU32::add_treasure_chest()
{
    u32 key = *current++;
    s32 resource = ((*current >> 16) & 0xFF) + 0xF800;
    FieldObject* previous = (FieldObject*)static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager)->find_loaded_object_by_resource(resource);

    if (previous && !(previous->activation_delay <= 0.0f))
    {
        unk14 = 1.0f;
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
        unk14 = 1.0f;
        return 1;
    }

    actor->set_position(&position);
    update_heading(actor, heading, 0.0f);

    if (!create_singleton_effects())
    {
        unk14 = 1.0f;
        return 1;
    }

    ((LibUpdateList*)g_field_context_ref->context->object_manager)->append_node(actor, -1);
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
        restore_shape_bytes(this, static_cast<FieldPairAt08*>(shape_root), saved_shape_mask_0, saved_shape_mask_1);
    }
}

/**
 * @brief Detach the object and add it to the resident release queue.
 * @param object Object to release.
 */
void func_001FE7A0(void* object)
{
    lib_object_detach_owner(object);
    resident_enqueue_object(g_resident_release_queues, object);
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
s32 FieldScriptCursorU32::vibrate_pad(u32 count)
{
    bool small_motor = *(u8*)current != 0;
    u8 large_motor = *current++ >> 8;
    float duration = *(s32*)current++;
    float ramp = 0.0f;

    if (count > 2)
    {
        ramp = *current;
    }

    start_vibration((ResidentContextScript*)this, small_motor, large_motor, duration, ramp);
    return 1;
}

/**
 * @brief Script command: wait while a screen transition runs.
 * @param object Field script.
 * @param has_index Nonzero when the command has an operand: the effect slot, or -1 for the texture transition.
 * @return Zero while the transition runs, otherwise one.
 */
s32 wait_for_transition(u8* object, s32 has_index)
{
    FieldDisplayScript* script = reinterpret_cast<FieldDisplayScript*>(object);
    s32 index = 0;

    if (has_index)
    {
        index = *script->current;
    }

    if (index == -1)
    {
        if (script->texture_transition)
        {
            script->delay = 1.0f;
            return 0;
        }
    }
    else
    {
        FieldColorTransition* transition = script->effects.transitions[index];

        if (!transition)
        {
            return 1;
        }

        if (is_transition_running(transition))
        {
            script->delay = 1.0f;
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

        if (static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager)
                ->find_object_by_id(key == 0xFFFF ? (active_packet >> 16) & 0xFFFF : key, 2) == 0)
        {
            return;
        }
    }

    if ((packet & 0xFF) == 3)
    {
        unk5d8 |= 1;
    }

    FieldScript::select_packet(offset, packet);
}

/**
 * @brief Return from a script call; leaving a mode-3 call refreshes the caller's object and the focus.
 * @param count Number of command operand words.
 * @return The base command's result.
 */
u8 FieldDisplayScript::return_from_call(u32 count)
{
    u32 call = active_packet;
    u8 result = ((FieldScriptCommandState*)this)->pop_call_frame(count);

    if ((call & 0xFF) == 3 && (u8)active_packet != 3)
    {
        unk5d8 &= ~1;
        FieldActor* object =
            (FieldActor*)static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager)->find_object_by_id((call >> 16) & 0xFFFF, 2);

        if (object != 0)
        {
            object->clear_event_flag();
        }

        static_cast<FieldActor*>(g_field_context_ref->context->player)->clear_event_flag();
    }

    return result;
}

void func_001FECE0(u8* object)
{
    *(u32*)(object + 0x204) &= ~0x40u;
}

/** @brief Clear bit 0x40 of the flags at 0x204. */
void FieldActor::clear_event_flag()
{
    actor_flags &= ~0x40u;
}

/**
 * @brief Run the stored packet in the field script.
 * @param arg Unused.
 */
void FieldTransitionPacket::on_notify(void* arg)
{
    reinterpret_cast<FieldScript*>(g_field_context_ref->context->script)->select_packet(offset, packet);
}

/**
 * @brief Script command: open the item creation menu.
 * @return Always 1.
 */
s32 FieldScriptCursorU32::open_item_creation_menu()
{
    open_field_menu(g_field_context_ref->context->menu_camera, FIELD_MENU_ITEM_CREATION, 0, 8.0f);
    return 1;
}

/**
 * @brief Script command: open the shop menu for the shop the operand names, and wait a frame.
 * @return Always 1.
 */
s32 FieldScriptCursorU32::open_shop_menu()
{
    open_field_menu(g_field_context_ref->context->menu_camera, FIELD_MENU_SHOP, *current, 8.0f);
    unk14 = 1.0f;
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
 * @return Always 1.
 */
// TODO: The game calls LibClass1746D0's constructor out of line here but inlines its members' constructors in
// that copy, which only comes out with the depth held to one level.
#pragma push
#pragma inline_depth(1)
s32 FieldDisplayScript::show_script_label()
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
    static_cast<LibClass1746D0*>(label)->init(style & 0xFF, (style >> 8) & 0xFF, resource_slot, key);
    lib_queue_display_object(g_field_runtime, label);
    return 1;
}
#pragma pop

inline LibClass174790::~LibClass174790()
{
}

/**
 * @brief Run the base message-window command unless message windows are blocked.
 * @param count Number of command operand words.
 * @return 1 while blocked, otherwise the base command's result.
 */
s32 FieldScript::run_message_window(u32 count)
{
    if (g_field_context_ref->context->movie_skipped)
    {
        return 1;
    }

    return this->FieldScript::show_message(count);
}

void func_001FF110(u8* object)
{
    object[0x60] = object[0xA8];
}

// TODO: Lib keeps this destructor out of line; this unit inlines it into the field label's destructor.
/** @brief Destroy the text, the frame and the container. */
inline LibClass1746D0::~LibClass1746D0()
{
}

/** @brief Clear the field script's pointer to this label. */
FieldScriptLabel::~FieldScriptLabel()
{
    FieldDisplayScript* script = reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script);

    if (script != 0)
    {
        script->label = 0;
    }
}
