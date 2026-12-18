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
struct FieldFlagScriptCursor
{
    u8 pad[0x4C8];
    u8 bit0 : 1;
    u8 rest : 7;
    u8 pad4C9[0x7F];
    u32* current;
};

struct FieldScriptCursorU16 { u8 pad[0x548]; u16* current; };
struct FieldScriptCursorF14 { u8 pad[0x14]; float value; u8 pad18[0x530]; u32* current; };
struct FieldScriptCursorU32
{
    s32 func_001FDC90();

    s32 func_001FDCD0();

    s32 func_001FDD00();

    s32 func_001FE230();

    /**
     * @brief Move the camera to the next two script words, at an optional speed.
     * @param count Argument count; a third argument replaces the default speed of 20.
     * @return Always 1.
     */
    s32 func_001FE270(u32 count);

    /**
     * @brief Set the camera's first flag bit from the current script word.
     * @return Always 1.
     */
    s32 func_001FE360();

    /**
     * @brief Move every delayed field shape with the given owner id to the next three script floats.
     * @return Always 1.
     */
    s32 func_001FA460();

    /**
     * @brief Script command: set the fog of the first or second renderer pass.
     * @return 1.
     */
    s32 func_001FB090();

    /**
     * @brief Pass the next script word and the following script byte to the current object's callback.
     * @return Always 1.
     */
    s32 func_001FCCD0();

    /**
     * @brief Apply and store the script setting for each listed object with type bit 0x40000.
     * @return Always one.
     */
    s32 func_001FDBF0();

    /**
     * @brief Replace the field context's display callback with one for the next two script words.
     * @return Always one.
     */
    s32 func_001FDD30();

    /**
     * @brief Start a FieldDelayedObject loader and register it for updates once it starts.
     * @return Always one.
     */
    s32 func_001FDF20();

    /**
     * @brief Create a FieldClass15B130 actor at the given position and rotation.
     * @param count Number of operands supplied.
     * @return Always 1.
     */
    s32 func_001FE010(u32 count);

    /**
     * @brief Create a named actor unless the actor it replaces is still fading out.
     * @return Zero while the previous actor is waiting, otherwise one.
     */
    s32 func_001FE3A0();

    /**
     * @brief Start pad vibration from the script operands.
     * @param count Argument count; a third argument sets the ramp duration.
     * @return Always one.
     */
    s32 func_001FE8B0(u32 count);

    /**
     * @brief Move the camera to mode 12 at speed 8.
     * @return Always 1.
     */
    s32 func_001FED60();

    /**
     * @brief Move the camera to mode 11 with the current script word, at speed 8.
     * @return Always 1.
     */
    s32 func_001FEDA0();

    u8 unk00[0x14];
    float unk14;
    u8 unk18[0x530];
    u32* current;
};

struct FieldContext68 { u8 pad[0x68]; void* target; };
struct FieldContext08E0 { u8 pad[0xE0]; FieldOwner24E860* target; };
struct FieldContext08Flags { u8 pad[0xF3]; u8 valueF3; u8 valueF4; };

struct FieldLatePointer40
{
    char unused00[0x38];
    FieldLatePointer40* unk38;
    void* unk3C;
    void* unk40;
    char unused44[5];
    unsigned char unk49_0 : 1;
};

union FieldLateVec4
{
    u32 words[4];
    unsigned __int128 qword;
};

struct FieldLateLarge
{
    u8 unk00[0x5D8];
    s32 unk5D8;
    u8 unk5DC[4];
    FieldLateVec4 unk5E0;
    FieldLateVec4 unk5F0;
    s32 unk600;
    u8 unk604_0 : 1;
};

void func_00217AD0(FieldLateLarge*);

struct FieldLateRecord20
{
    u8 unk00[4];
    s32 unk04;
    u8 unk08_0 : 1;
    u8 unk08_rest : 7;
    u8 unk09[3];
    s32 unk0C;
    s32 unk10;
    u8 unk14;
    u8 unk15;
    u8 unk16_0 : 1;
    u8 unk16_1 : 1;
    u8 unk16_2 : 1;
    u8 unk16_rest : 5;
    u8 unk17[9];
};

struct FieldLateRecords
{
    u8 unk00[0x1C];
    FieldLateRecord20* records;
    s32 unk20;
    s32 count;
    u8 unk28[5];
    u8 unk2D;
    u8 unk2E;
    u8 unk2F;
    u8 unk30[8];
    void* unk38;
    s32 unk3C;
    u8 unk40[4];
    u8 unk44;
    u8 unk45_0 : 1;
};

struct FieldLateFloatArgs
{
    u8 unk00[0x548];
    u32* args;
};

class FieldLateDeleting
{
public:
    virtual void unk00(s32);
};

class FieldLateIndexedObject
{
public:
    virtual void unk00();

    virtual void unk04();

    virtual void unk08();

    u8 pad04[0x68];
    u16 kind;
    u8 unk6E[0x1D6];
    u32 key244;
    u8 unk248[0xC];
    u32 key254;
    u8 unk258[0x1C];
    u32 key274;
};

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
        reinterpret_cast<FieldItemPanel*>(g_field_context_ref->context->item_panel)->func_002D2020();
    }

    if ((unk4C8_0 && enable) || (!unk4C8_0 && !enable))
    {
        return;
    }

    unk4C8_0 = on != 0;
    FieldCamera* owner = static_cast<FieldCamera*>(g_field_context_ref->context->camera);
    FieldCameraMotion* motion = &owner->unk30;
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

        if (owner->unk308)
        {
            owner->unk308->unk3d3 = 1;
        }

        set_depth_range(owner, 0, 40.0f, 1000000.0f);

        if (image)
        {
            u8 previous = image->unk13d9;
            image->unk13da = previous;
            image->unk13dc[0] = previous;
            image->unk13d9 = 2;
        }

        if (!(flags & 0x10))
        {
            FieldClass150630* command = new FieldClass150630;

            if (command)
            {
                command->unk18 = 1;
                command->unk19 = 1;
                command->unk1a = 0;
                command->unk1c = 2;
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

        player->func_0021FE90();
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

    if (owner->unk308)
    {
        owner->unk308->unk3d3 = 1;
    }

    if (owner->depth_of_field)
    {
        lib_object_detach_owner(owner->depth_of_field);
        owner->depth_of_field->destroy();
        owner->depth_of_field = 0;
    }

    reset_depth_range(owner);
    FieldClass150630* command = new FieldClass150630;

    if (command)
    {
        command->unk18 = 0;
        command->unk19 = 1;
        command->unk1a = 0;
        command->unk1c = 2;
        g_update_list->append_node(command, -1);
    }

    motion->unk70 &= ~0x81;
    motion->unk184 = 10.0f;
    motion->unk210_2 = 1;
    motion->unk04->release_nodes();
    motion->unk04->unk78 = 0.0f;
    u8 previous = motion->unk210_0_1;
    motion->unk210_0_1 = false;

    if (previous)
    {
        reinterpret_cast<FieldMotionAngle*>(motion)->set_angle_target(0.0f, 30.0f);
    }

    reinterpret_cast<FieldMotionRange*>(motion)->set_range_target(0.0f, 0.0f);
    FieldFollowMotion* look = &owner->unk250;

    if (look->unka4)
    {
        look->select_target(0, 1);
    }
    else
    {
        look->unk70 |= 0x10;
    }

    look->unk04->release_nodes();
    look->unk04->unk78 = 0.0f;

    if (player->idle_commands)
    {
        reinterpret_cast<FieldIdleCommandList*>(player->idle_commands)->restart_idle_animation();
    }

    player->clear_commands();
    func_00220150(player, player->saved_outline_enabled);
    player->actor_flags &= ~0x80048;
    func_002228E0(reinterpret_cast<FieldObject228E0*>(player));

    if (player->motion_list)
    {
        player->motion_list->unkb4 |= 0x100;
    }

    if (player->look_at)
    {
        static_cast<FieldLookAt588*>(player->look_at)->apply_look_at_settings(0, 0, 0, 0.0f, 1.0f, 1.0f);
    }

    g_field_context_ref->context->time_scale = 1.0f;
    field_set_display_blend(g_field_context_ref->context, 0.0f);

    if (image)
    {
        image->unk13da = image->unk13d9;
        image->unk13d9 = image->unk13dc[0];
    }

    reinterpret_cast<FieldContextObject44*>(g_field_context_ref->context->menu_camera)->unk20 = 60.0f;
    move_level(g_field_context_ref->context->sounds, 100.0f, 0.0f);
    resident_sound_set_listener(g_sound, motion->unk00, 300.0f, 1000.0f);
    create_action_prompt(1);
    func_00428B90(1);
    func_004288C0(1);
    resident_sound_free_read_ahead(g_sound);
}

/** Partial FieldListObject subclass with vtable D_1507C0 in main data. */
class FieldClass1507C0 : public FieldListObject
{
public:
    /** @brief Destroy the object. */
    virtual ~FieldClass1507C0();

    /**
     * @brief Report the list kind used when registration requests the default.
     * @return Nine.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the object and queue it for release. */
    virtual void release();

    /** @brief Remove the object, then show or hide the current field's items by mode. */
    virtual void update();

    s32 unk14;
    float unk18;
};

/** @brief Destroy the object. */
FieldClass1507C0::~FieldClass1507C0()
{
}

/** @brief Detach the object and queue it for release. */
void FieldClass1507C0::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Report the list kind used when registration requests the default.
 * @return Nine.
 */
s32 FieldClass1507C0::get_default_list_kind()
{
    return 9;
}

s32 func_001FA2B0(FieldScriptCursorU32* cursor)
{
    D_001B6518 = (*cursor->current & 1) != 0;
    return 1;
}

s32 func_001FA2D0(FieldLateCommandStream* stream)
{
    u32* arg = stream->args;
    stream->args = arg + 1;
    u32 key = *arg;

    if (key & 0x80000000)
    {
        key &= 0x7FFFFFFF;

        for (s32 i = 0; i < 64; i++)
        {
            FieldLateIndexedObject* entry = reinterpret_cast<FieldLateIndexedObject*>(D_00507E50[i]);

            if (entry)
            {
                switch (entry->kind)
                {
                case 0x4041:
                    if (key == entry->key244)
                    {
                        func_004289B0(reinterpret_cast<LibListObject*>(entry));
                        lib_object_detach_owner(entry);
                        entry->unk08();
                    }

                    break;
                case 0x4042:
                    if (key == entry->key254)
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

            if (entry && entry->kind == 0x4040 && key == entry->key274)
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
s32 FieldScriptCursorU32::func_001FA460()
{
    u32 owner = *current++;
    s32 count;
    LibClass173490Entry position(0.0f, 0.0f, 0.0f, 1.0f);

    position.x = *reinterpret_cast<float*>(current++);
    position.y = *reinterpret_cast<float*>(current++);
    position.z = *reinterpret_cast<float*>(current++);

    if (owner & 0x80000000)
    {
        count = func_00428AF0();

        for (s32 i = 0; i < count; i++)
        {
            LibListObject* object = D_00507E50[i];

            switch (static_cast<LibTransformOwner*>(object)->type_id)
            {
            case 0x4041:
                if ((owner & 0x7FFFFFFF) == static_cast<FieldClass150B60*>(object)->owner_id)
                {
                    static_cast<FieldClass150B60*>(object)->set_translation_vector(reinterpret_cast<LibVector4*>(&position));
                }

                break;
            case 0x4042:
                if ((owner & 0x7FFFFFFF) == static_cast<FieldClass150AD0*>(object)->owner_id)
                {
                    static_cast<FieldClass150AD0*>(object)->set_translation_vector(reinterpret_cast<LibVector4*>(&position));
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

            if (static_cast<LibTransformOwner*>(object)->type_id == 0x4040 &&
                owner == static_cast<FieldClass150A40*>(object)->owner_id)
            {
                static_cast<FieldClass150A40*>(object)->set_translation_vector(reinterpret_cast<LibVector4*>(&position));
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
s32 func_001FA630(FieldScriptCursorF32* cursor, u32 count)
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
        FieldClass150B60* shape = new (0) FieldClass150B60;
        shape->set_translation_vector(&position);
        shape->set_orientation(&orientation);
        shape->unk214 = unk214;
        shape->owner_id = owner;
        func_00428A50(shape, 1);
        g_update_list->append_node(shape, -1);
    }
    else
    {
        FieldClass150AD0* shape = new (0) FieldClass150AD0;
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
s32 func_001FA8E0(FieldScriptCursorF32* cursor, u32 count)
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

    FieldClass150A40* const shape = new (0) FieldClass150A40;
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

s32 func_001FAB10(FieldScriptCursorU32* cursor)
{
    static_cast<FieldOccluder*>(((FieldContext68*)g_field_context_ref->context)->target)->release_by_id(*cursor->current);
    return 1;
}

/**
 * @brief Script command: create an occluder node from the script's id, placement and size, and add it to the
 * context's occluder list.
 * @param cursor Script cursor: id, position, orientation, half width, half depth and a flag word.
 * @return Always 1.
 */
s32 func_001FAB40(FieldScriptCursorF32* cursor)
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
    s32 kind = *unk548++;
    float first = *(const float*)unk548++;
    float second = *(const float*)unk548++;
    float delay = *(const float*)unk548++;
    float duration = *(const float*)unk548++;
    FieldVec4A translation;
    translation.x = *(const float*)unk548++;
    translation.y = *(const float*)unk548++;
    translation.z = *(const float*)unk548++;
    translation.w = 1.0f;
    FieldVec4A orientation;
    orientation.x = *(const float*)unk548++;
    orientation.y = *(const float*)unk548++;
    orientation.z = *(const float*)unk548++;
    orientation.w = *(const float*)unk548++;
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
        float third = *(const float*)unk548;
        FieldClass150870* spot = new FieldClass150870;
        spot->set_parameters(first, second, third);
        spot->fade.delay_remaining = delay;
        spot->fade.update_remaining = duration;
        light = spot;
        break;
    }
    case 2:
    {
        float third = *(const float*)unk548++;
        float fourth = *(const float*)unk548;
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
s32 FieldScriptCursorU32::func_001FB090()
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
 * @brief Script command: start the named fade state's first transition on the current object, waiting until the
 * object is ready.
 * @param cursor Script cursor; reads a 16-byte name, the time, then the value when given.
 * @param count Number of argument words.
 * @return 1 once started, or 0 to retry next frame.
 */
s32 func_001FB180(FieldScriptCursorF14* cursor, u32 count)
{
    FieldObject* object = g_field_context_ref->context->loader->current_object;

    if (!object || !object->is_active())
    {
        cursor->value = 1.0f;
        return 0;
    }

    const char* name = reinterpret_cast<const char*>(cursor->current);
    cursor->current += 4;
    float time = *reinterpret_cast<float*>(cursor->current++);
    s32 value = 0;

    if (count > 5)
    {
        value = *cursor->current;
    }

    FieldFadeState289EF0* state = static_cast<FieldFadeState289EF0*>(find_state_by_name(
        reinterpret_cast<FieldKeyedStateOwner26F870*>(g_field_context_ref->context->loader->current_object), name));

    if (state)
    {
        fade_out(state, value, time);
    }

    return 1;
}

/**
 * @brief Script command: start the named fade state's second transition on the current object, waiting until the
 * object is ready.
 * @param cursor Script cursor; reads a 16-byte name, the time, then the value when given.
 * @param count Number of argument words.
 * @return 1 once started, or 0 to retry next frame.
 */
s32 func_001FB260(FieldScriptCursorF14* cursor, u32 count)
{
    s32 value;
    float time;
    FieldObject* object = g_field_context_ref->context->loader->current_object;

    if (!object || !object->is_active())
    {
        cursor->value = 1.0f;
        return 0;
    }

    const char* name = reinterpret_cast<const char*>(cursor->current);
    cursor->current += 4;
    time = *reinterpret_cast<float*>(cursor->current++);
    value = 0;

    if (count > 5)
    {
        value = *cursor->current;
    }

    FieldFadeState289EF0* state =
        static_cast<FieldFadeState289EF0*>(find_state_by_name(reinterpret_cast<FieldKeyedStateOwner26F870*>(object), name));

    if (state)
    {
        fade_in(state, value, time);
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
 * @brief Remove the object, then show or hide the current field's mode-one items.
 *
 * Mode 0 shows them all, mode 1 hides the ones marked with bit 4, and mode 2 hides the ones whose bounding sphere
 * is at least unk18 away from the camera.
 */
void FieldClass1507C0::update()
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

    switch (unk14)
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
        FieldCameraMotion* motion = &static_cast<FieldCamera*>(g_field_context_ref->context->camera)->unk30;
        const FieldVec4B& camera = reinterpret_cast<const FieldVec4B&>(motion->unk10);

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

                if (field_length(offset) - bounds->w >= unk18)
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
 * @brief Script command: add a FieldClass1507C0 to the update list with a value and a duration.
 * @param cursor Script cursor; reads the value, then the duration when given.
 * @param count Number of arguments; the duration defaults to 1000.
 * @return 1.
 */
s32 func_001FB5D0(FieldScriptCursorS32* cursor, u32 count)
{
    float duration = 1000.0f;
    s32 value = *cursor->current++;

    if (count > 1)
    {
        duration = *reinterpret_cast<float*>(cursor->current);
    }

    FieldClass1507C0* object = new (0) FieldClass1507C0;
    object->unk14 = value;
    object->unk18 = duration;
    g_update_list->append_node(object, -1);
    return 1;
}

/**
 * @brief Script command: add state flags to the current field and apply the newly set ones.
 *
 * Bit 3 rebuilds the field's model entries, bit 4 those of every listed actor that wants it, bit 6 goes to the
 * context's FieldItemPanel, bit 8 turns on the model lights, bit 11 sets the clear colour from the model, and
 * bits 24 and 25 move the sound listener.
 * @param cursor Script cursor; reads the flags.
 * @return 1, or 0 with the wait cleared when there is no current field.
 */
s32 func_001FB6A0(FieldScriptCursorF14* cursor)
{
    u32 old_flags;
    u32 flags;
    FieldListLinks* head;
    FieldListLinks* current;
    FieldMapObject* field;

    field = static_cast<FieldMapObject*>(g_field_context_ref->context->loader->current_object);

    if (!field)
    {
        cursor->value = 1.0f;
        return 0;
    }

    old_flags = field->unk1e0;
    flags = *cursor->current;
    func_00270EB0(reinterpret_cast<FieldState270EE0*>(field), flags | old_flags);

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

            if ((actor->type_flags & 0x8) && !(actor->type_flags & 0x10) && actor->is_active() && actor->scene)
            {
                func_004724A0(static_cast<LibEntryManager*>(actor->scene));
            }
        }
    }

    if (g_field_context_ref->context->item_panel)
    {
        reinterpret_cast<FieldItemPanel*>(g_field_context_ref->context->item_panel)->func_002D2210((flags & 0x40) != 0);
    }

    if (flags & 0x100)
    {
        field->enable_model_lights();
    }

    if (flags & 0x800)
    {
        u32 color = static_cast<LibScene*>(field->scene)->unk98;
        g_display->set_clear_color(color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF, 0x7F);
        g_field_context_ref->context->loader->unkf5_4 = 1;
    }

    if (flags & 0x1000000)
    {
        resident_sound_set_listener(g_sound, static_cast<FieldCamera*>(g_field_context_ref->context->camera)->unk308, 0.0f, 0.0f);
    }

    if (flags & 0x2000000)
    {
        resident_sound_set_listener(g_sound, static_cast<FieldCamera*>(g_field_context_ref->context->camera)->unk30.unk00, 300.0f, 1000.0f);
    }

    return 1;
}

s32 func_001FB8C0(FieldScriptCursorS32* cursor)
{
    s32* arg = cursor->current;
    cursor->current = arg + 1;
    s32 first = *arg;
    s32 second = *cursor->current;

    if (first >= 0)
    {
        ((FieldContext08Flags*)g_field_context_ref->context->loader)->valueF3 = first;
    }

    if (second >= 0)
    {
        ((FieldContext08Flags*)g_field_context_ref->context->loader)->valueF4 = second;
    }

    return 1;
}

/**
 * @brief Script command: move the camera towards a target over a duration.
 * @param cursor Script cursor; reads the duration, then the target unless only one argument was given.
 * @param count Number of arguments.
 * @return 1.
 */
s32 func_001FB910(FieldScriptCursorF32* cursor, u32 count)
{
    FieldLoader* camera = reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader);
    float duration = *reinterpret_cast<u32*>(cursor->current++);
    FieldVec4A target;

    if (count > 1) {
        target.x = *cursor->current++;
        target.y = *cursor->current++;
        target.z = *cursor->current;
    } else {
        target = *reinterpret_cast<FieldVec4A*>(&camera->base_light_scale);
    }

    move_to_target(camera, duration, reinterpret_cast<FieldVec4B*>(&target));
    return 1;
}

s32 func_001FB9D0(FieldFlagScriptCursor* cursor)
{
    if (!cursor->bit0)
    {
        return 1;
    }

    start_field_transition(g_field_context_ref->context->loader, *cursor->current, 0, 0);
    return 1;
}

/** @brief Blend the ambient colour and the field object's colour toward their targets. */
void FieldClass150BF0::update()
{
    FieldRoot26FF70* field = reinterpret_cast<FieldRoot26FF70*>(g_field_context_ref->context->loader->current_object);

    if (!field)
    {
        lib_object_detach_owner(this);
        release();
        return;
    }

    FieldVec4B ambient;
    FieldVec4B colour;

    if (unk64 < unk60 || !field)
    {
        unk64 += g_frame_ticks;
        ambient = (unk40 - unk20) * (unk64 / unk60) + unk20;
        colour = (unk50 - unk30) * (unk64 / unk60) + unk30;
        // TODO: The fourth component starts from the ambient colour's, not the object colour's; I think that's a
        // slip in the original.
        colour.w = unk20.w + (unk50.w - unk30.w) * (unk64 / unk60);
    }
    else
    {
        ambient.set(unk40);
        colour.set(unk50);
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
void FieldClass150BF0::release()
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
 * @brief Start a key-0x39 object.
 * @param word Script word.
 * @param count Second script word as a float.
 */
void FieldClass150BF0::start_key39_object(u32 word, float count)
{
    if (word & 0x1000000)
    {
        unk40.set(reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader)->base_light_scale);
        unk50.set(FieldVec4B(1.0f, 1.0f, 1.0f, 1.0f));
    }
    else
    {
        unk50.x = (word & 0xFF) / 128.0f;
        unk50.y = ((word >> 8) & 0xFF) / 128.0f;
        unk50.z = ((word >> 16) & 0xFF) / 128.0f;
        unk50.w = 1.0f;
        unk40 = multiply_xyz(unk50, reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader)->base_light_scale);
    }

    unk40.w = 1.0f;
    unk60 = count;
}

/** @brief Use key 0x39 and copy the ambient colour and the field object's colour. */
inline FieldClass150BF0::FieldClass150BF0()
{
    unk18 = 0x39;
    FieldMapObject* field = static_cast<FieldMapObject*>(reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader)->current_object);

    if (field)
    {
        unk20.set(reinterpret_cast<const FieldVec4A&>(g_light_list->unk310));
        unk30.set(field->unkc0);
    }

    unk64 = 0;
}

/**
 * @brief Script command: find or create the script's key-0x39 object, then start it with the next word and the
 * argument count.
 * @return 1.
 */
s32 FieldScript::start_key39_object()
{
    FieldClass150BF0* object = static_cast<FieldClass150BF0*>(find_attached_object(this, 0x39));

    if (!object)
    {
        object = new FieldClass150BF0;
        static_cast<FieldUpdateList&>(*this).append_node(object, -1);
    }

    object->start_key39_object(current[0], current[1]);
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
    FieldVec4A unk5e0;
    FieldVec4A unk5f0;
    float unk600;
};

/**
 * @brief Advance the scene-change callback: wait for the loader (replacing it after 120 stalled frames), let the
 *        sound list and sound system settle, start the scene load, then restore the camera heading, save the player's
 *        position for the script context and release the callback.
 * @param callback Scene-change callback.
 */
void func_001FC020(FieldClass150C10* callback)
{
    FieldActor* player = static_cast<FieldActor*>(g_field_context_ref->context->player);

    switch (callback->unk48)
    {
    case 0:
        callback->unk48 = 1;
    case 1:
    {
        FieldResourceLoadTask* loader;

        if (!callback->unk49_1 && callback->unk40 && (loader = callback->unk40->loader) && !loader->request_state)
        {
            callback->unk44++;

            if (callback->unk44 > 120)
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
                callback->unk40->loader =
                    static_cast<FieldContextResourceLoader*>(start_field_transition(g_field_context_ref->context->loader, callback->unk1c, 0, 1));
                callback->unk44 = 0;
                callback->unk49_1 = 1;
                break;
            }
        }

        if (!callback->unk49_0)
        {
            break;
        }

        callback->unk48 = 2;
    }
    case 2:
        if (reinterpret_cast<FieldSoundList58*>(g_field_context_ref->context->sounds)->unk20)
        {
            reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->stop_sounds();
            break;
        }

        callback->unk48 = 3;
    case 3:
    {
        ResidentSound* sound = g_sound;
        resident_sound_update(sound, 0);

        if (sound->state == 9)
        {
            break;
        }

        callback->unk48 = 4;
    }
    case 4:
        reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader)
            ->start_scene(static_cast<FieldContextResourceLoader*>(callback->unk38), &callback->unk20, callback->unk08[0] == 0 ? (char*)0 : callback->unk08,
                          callback->unk34);
        callback->unk48 = 5;
        break;
    case 5:
        if (g_field_context_ref->context->loader->load_flags & 1)
        {
            break;
        }

        callback->unk48 = 6;
    case 6:
    {
        callback->unk38->request_removal();
        FieldCamera* owner = static_cast<FieldCamera*>(g_field_context_ref->context->camera);

        if (!(callback->unk30 < 0.0f))
        {
            FieldVec4A rotation(0.0f, TWO_PI * callback->unk30 / 360.0f, 0.0f, 1.0f);
            owner->unk30.set_rotation(rotation);
        }

        g_field_context_ref->context->update_callback = 0;
        float height = owner->unk30.unk140.y - owner->unk30.unk130;
        FieldScriptContext5E0* script = reinterpret_cast<FieldScriptContext5E0*>(g_field_context_ref->context->script);
        script->unk5e0 = player->position;
        script->unk5f0 = player->rotation;
        script->unk600 = height;
        g_field_context_ref->context->is_suspended = 0;
        callback->func_001FC370();
    }
    }
}

void func_001FC370(void* object)
{
    func_004DB570(object);
}

void func_001FC390(FieldPlayerActor* player, s32 mode)
{
    player->release_attached_models(mode);
    player->FieldCharacterActor::unload(mode);
}

void func_001FC3D0(FieldLatePointer40* object, FieldLatePointer40* target)
{
    object->unk49_0 = 1;
    object->unk38 = target;
    object->unk38->unk40 = object->unk3C;
    object->unk40 = 0;
}

extern const char D_31A810[];

/** @brief Clear the retained resource selection and reset the loader. */
inline FieldContextResourceLoader::FieldContextResourceLoader()
{
    resource_index = 0;
    unk40 = 0;
    load_kind = 1;
    reset_requests();
}

/**
 * @brief Set up a field update callback.
 * @param kind Callback kind.
 * @param position Centre position.
 * @param range Range.
 * @param angle Angle in radians.
 * @param mode Mode bits.
 * @param extra Extra argument words, or null.
 * @param flag Context flag 2 at offset 0xDD.
 */
void FieldClass150C10::setup_update_callback(s32 kind, const FieldVec4B* position, float range, float angle, u32 mode, const void* extra, u32 flag)
{
    unk1c = kind;
    unk20 = *reinterpret_cast<const FieldVec4A*>(position);
    unk30 = range;
    unk34 = angle;
    unk49_0 = 0;
    unk3c = mode;
    unk44 = 0;

    if (extra)
    {
        strncpy_guess(unk08, static_cast<const char*>(extra), 0x10);
    }
    else
    {
        strcpy_guess(unk08, D_31A810);
    }

    if (flag)
    {
        unk49_2 = 0;
    }
    else
    {
        unk49_2 = (mode & 0xFF0000) != 0;
    }

    FieldChangeRequest* change = new FieldChangeRequest(kind, (unk49_2 ? 8 : 0) | ((!(unk3c & 0x8000) ? 2 : 0) | (!flag ? 4 : 0)));
    unk40 = change;

    if (flag)
    {
        unk49_1 = 1;
    }
    else if (change->loader)
    {
        unk49_1 = change->loader->load_auxiliary;
    }
    else
    {
        unk49_1 = 0;
    }

    change->unk18 = this;
    g_update_list->append_node(change, -1);

    if (!(unk3c & 0x8000))
    {
        static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager)->release_character_shadows();
        reinterpret_cast<FieldListLinks*>(g_field_context_ref->context->object_manager)->field_release_objects(1);
        static_cast<FieldEffectList*>(g_field_context_ref->context->effects)->release_nodes();
    }

    g_field_context_ref->context->is_suspended = 1;

    if (unk49_2)
    {
        FieldContextResourceLoader* loader = new FieldContextResourceLoader;
        loader->resource_index = unk1c;
        loader->request_state = 5;
        change->loader = loader;
    }

    FieldHeldObject20* held = D_001B645C;

    if (held)
    {
        lib_object_detach_owner(held);
        reinterpret_cast<FieldListObject*>(held)->release();
    }

    D_001B645C = 0;
    FieldLoaderStorage* storage =
        reinterpret_cast<FieldLoaderStorage*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 6));

    if (!(unk3c & 0x8000))
    {
        memset_guess(storage->commands, 0, sizeof(storage->commands));
        memset_guess(storage->positions, 0, sizeof(storage->positions));
        storage->position_count = 0;
        storage->command_count = 0;
        storage->unk17e4 = 0;
        storage->buffer.func_003F5AC0();
        storage->state = 5;
        (static_cast<FieldCamera*>(g_field_context_ref->context->camera))->reset_to_default(0);
        g_field_context_ref->context->context_loaders->release_nodes();
    }
    else
    {
        storage->state = 2;
    }

    reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->stop_sounds();
    reinterpret_cast<FieldScript*>(g_field_context_ref->context->script)->clear_field_requests(-1, 1);
    static_cast<FieldActor*>(g_field_context_ref->context->player)->set_visible(0, 1);
    release_resource_buffers(reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader), unk49_2, 0);

    if (g_field_context_ref->context->item_panel)
    {
        reinterpret_cast<FieldItemPanel*>(g_field_context_ref->context->item_panel)->release_retained_objects();
    }

    if (g_field_context_ref->context->loader->map_window)
    {
        func_0024E7C0(reinterpret_cast<FieldOwner24E860*>(g_field_context_ref->context->loader->map_window));
    }

    func_001FEDF0(reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script));

    if (!(unk3c & 0x8000))
    {
        reinterpret_cast<FieldScript*>(g_field_context_ref->context->script)->func_00217AD0(0, 0, 0);
    }

    FieldActor* player = static_cast<FieldActor*>(g_field_context_ref->context->player);

    if (unk49_1)
    {
        if (player->motion_track)
        {
            player->motion_track->clear();
        }

        player->unload(0);
    }

    player->stop_motion();
}

void func_001FC900(FieldLateLarge* object)
{
    func_00217AD0(object);
    FieldLateVec4 first;
    first.words[0] = 0;
    first.words[1] = 0;
    first.words[2] = 0;
    first.words[3] = 0;
    object->unk5E0.qword = first.qword;
    FieldLateVec4 second;
    second.words[0] = 0;
    second.words[1] = 0;
    second.words[2] = 0;
    second.words[3] = 0;
    object->unk5F0.qword = second.qword;
    object->unk600 = 0;
    object->unk5D8 = 0;
    object->unk604_0 = 0;
    func_001FEDF0(reinterpret_cast<FieldDisplayScript*>(object));
}

void FieldHeldObject20::func_001FC980()
{
    field_held_object_release();
    unk250 = 0;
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
    if (object->records != 0)
    {
        for (int i = 0; i < object->count; i++)
        {
            FieldLateRecord20* record = &object->records[i];
            record->unk0C = -1;
            record->unk04 = 0;
            record->unk10 = 0;
            record->unk16_0 = 0;
            record->unk16_1 = 1;
            record->unk08_0 = 0;
            record->unk16_2 = 0;
            record->unk14 = 0;
            record->unk15 = 0;
        }
    }

    object->unk20 = 0;
    object->unk2F = 0;
    object->unk2D = 0;
    object->unk2E = 0;
    object->unk38 = 0;
    object->unk2F = 1;
    object->unk45_0 = 0;
    object->unk3C = 10;
    object->unk44 = 0;
}

/** @brief Initialize the inherited resource loader. */
FieldHeapSceneResourceLoader::FieldHeapSceneResourceLoader()
{
}

s32 func_001FCBD0(FieldScriptCursorU32* cursor)
{
    FieldOwner24E860* target = ((FieldContext08E0*)g_field_context_ref->context->loader)->target;

    if (target == 0)
    {
        return 1;
    }

    func_0024E860(target, *cursor->current);
    return 1;
}

s32 func_001FCC20(FieldScriptCursorF14* cursor)
{
    if (field_context_test_entry_flag(g_field_context_ref->context->loader->current_object, *cursor->current))
    {
        cursor->value = 1.0f;
        return 0;
    }

    return 1;
}

s32 func_001FCC80(FieldScriptCursorU32* cursor)
{
    u32* arg = cursor->current;
    cursor->current = arg + 1;
    u32 key = *arg;
    field_context_apply_entry_value(g_field_context_ref->context->loader->current_object, key, *cursor->current);
    return 1;
}

/**
 * @brief Pass the next script word and the following script byte to the current object's callback.
 * @return Always 1.
 */
s32 FieldScriptCursorU32::func_001FCCD0()
{
    FieldCallbackState* object = reinterpret_cast<FieldCallbackState*>(g_field_context_ref->context->loader->current_object);
    u32 context = *current++;
    func_0020BDD0(object, reinterpret_cast<void*>(context), *reinterpret_cast<u8*>(current));
    return 1;
}

s32 func_001FCD20(FieldScriptCursorU16* cursor)
{
    func_0026FF10(g_field_context_ref->context->loader->current_object, *cursor->current);
    return 1;
}

/**
 * @brief Script command: add a shape entry to the current object's shape list unless one of the kind exists,
 * waiting until the object is ready.
 * @param cursor Script cursor; reads the kind, the flags word, the scale, the position, the extent and a 16-byte
 * transform name.
 * @return 1 once handled, or 0 to retry next frame.
 */
s32 func_001FCD60(FieldScriptCursorF14* cursor)
{
    FieldObject* object = g_field_context_ref->context->loader->current_object;

    if (!object->is_active())
    {
        cursor->value = 1.0f;
        return 0;
    }

    FieldMapShapeChannel* shapes = reinterpret_cast<FieldRoot26FF70*>(object)->unkA8;

    if (!shapes)
    {
        cursor->value = 1.0f;
        return 0;
    }

    u16 kind = *reinterpret_cast<u16*>(cursor->current++);

    if (func_0020CB20(reinterpret_cast<FieldCbOwner*>(shapes), kind))
    {
        return 1;
    }

    FieldShapeEntry* entry = new FieldShapeEntry;
    entry->record.unk0c.unk02 = kind;
    FieldShapeOwner18* shape = &entry->shape;
    FieldShapeRecord20* record = &entry->record;
    FieldShapeLabel* label = &entry->label;
    FieldShapeRecordInfo* info = &record->unk0c;
    info->unk00_0_3 = *cursor->current;
    info->unk00_5 = 1;
    info->unk00_6 = 1;
    info->unk00_4 = 0;
    shape->unk0e = 0;
    shape->unk0b = *cursor->current >> 8;
    shape->unk08[0] = *cursor->current >> 16;
    shape->unk08[1] = *cursor->current >> 16;
    shape->unk0a = 0x60;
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

    switch (info->unk00_0_3)
    {
    case 0:
        vu0_length_xyz(&length, &extent);
        position.w = length.x;
        break;
    case 1:
        position.w = extent.x;
        break;
    }

    record->unk10 = position;
    record->unk00 = extent.x;
    record->unk04 = extent.y;
    record->unk08 = extent.z;
    // TODO: Same FieldVec4B copy as the FieldShapeEntry constructor.
    reinterpret_cast<FieldVec4B&>(shape->unk10) = position;
    strncpy_guess(label->name, reinterpret_cast<const char*>(cursor->current), 0x10);
    label->name[0x10] = 0;
    func_0020CA10(entry, reinterpret_cast<const char*>(cursor->current));
    shape->unk00 = 0;
    func_0020E0D0(shapes, entry);
    return 1;
}

/** Argument words of the script command that starts a field update callback. */
struct FieldCallbackArguments
{
    s32 kind;
    u32 mode;
    s32 x;
    s32 y;
    s32 z;
    s32 range;
    s32 angle;
    u8 extra[4];
};

/**
 * @brief Script command: start a field update callback at a position, with an optional angle in degrees and extra
 * words, and clear context flag 2 at offset 0xDD.
 * @param count Number of argument words.
 * @return Always 1.
 */
s32 FieldScriptCommandState::start_update_callback(u32 count)
{
    FieldClass150C10* callback = new FieldClass150C10;
    const FieldCallbackArguments* arguments = reinterpret_cast<const FieldCallbackArguments*>(unk548);
    s32 kind = arguments->kind;
    u32 mode = arguments->mode >> 8;
    FieldVec4B position(arguments->x, arguments->y, arguments->z, 1.0f);
    float range = arguments->range;
    float angle = range;
    const void* extra = 0;

    if (count > 6)
    {
        s32 degrees = reinterpret_cast<const FieldCallbackArguments*>(unk548)->angle;

        if (degrees < 0)
        {
            angle = range;
        }
        else
        {
            angle = TWO_PI * degrees / 360.0f;
        }

        if (count > 7)
        {
            extra = reinterpret_cast<const FieldCallbackArguments*>(unk548)->extra;
        }
    }

    callback->setup_update_callback(kind, &position, range, angle, mode, extra, g_field_context_ref->context->state_flags.movie_finished);
    field_set_update_callback(g_field_context_ref->context, callback);
    g_field_context_ref->context->state_flags.movie_finished = 0;
    unk14 = 1.0f;
    return 1;
}

/**
 * @brief Stop the script's camera shake, if it has one.
 * @param object Field script.
 * @return One.
 */
s32 stop_camera_shake(void* object)
{
    FieldClass1507A0* shake = find_attached_object(static_cast<FieldScript*>(object), 5);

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

void func_001FD780(FieldLateDeleting* object)
{
    func_002D47A0(object);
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

struct FieldContextDE
{
    u8 pad[0xDE];
    u8 unkde_0_4 : 5;
    u8 unkde_5 : 1;
    u8 unkde_6_7 : 2;
};

struct FieldContextBit4
{
    u8 pad[0xDE];
    u8 unkde_0_3 : 4;
    u8 unkde_4 : 1;
    u8 unkde_5_7 : 3;
};

// TODO: The game calls the grandparent shape's inline destructor out of line here, which only an inline depth of
// one reproduces; I don't know what the original did here.
#pragma push
#pragma inline_depth(1)
FieldClass150A40::~FieldClass150A40()
{
}
#pragma pop

void FieldClass150A40::update()
{
    if (elapsed())
    {
        LibClass172FC0::update();
    }
}

s32 func_001FD950(void)
{
    return 4;
}

// TODO: The game calls the grandparent shape's inline destructor out of line here, which only an inline depth of
// one reproduces; I don't know what the original did here.
#pragma push
#pragma inline_depth(1)
FieldClass150AD0::~FieldClass150AD0()
{
}
#pragma pop

void FieldClass150AD0::update()
{
    if (elapsed())
    {
        LibClass172D80::update();
    }
}

s32 func_001FDA50(void)
{
    return 4;
}

// TODO: The game calls the grandparent shape's inline destructor out of line here, which only an inline depth of
// one reproduces; I don't know what the original did here.
#pragma push
#pragma inline_depth(1)
FieldClass150B60::~FieldClass150B60()
{
}
#pragma pop

void FieldClass150B60::update()
{
    if (elapsed())
    {
        LibClass172EA0::update();
    }
}

/** Display callback at vtable D_150C30, held in the field context's slot 0x5C. */
class FieldClass150C30 : public FieldCallback
{
public:
    static void* operator new(u32 size);

    FieldClass150C30()
    {
        offset = 0;
    }

    /**
     * @brief Pass the stored offset and packet word to the field display.
     * @param arg Unused.
     */
    virtual void on_notify(void* arg);

    u32 unk04;
    u32 offset;
    u32 packet;
};

FieldClass150BF0::~FieldClass150BF0()
{
}

/**
 * @brief Apply and store the script setting for each listed object with type bit 0x40000.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001FDBF0()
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

        if (object->type_flags & 0x40000)
        {
            object->set_visible((*this->current & 1) != 0, 1);
        }
    }

    return 1;
}

s32 FieldScriptCursorU32::func_001FDC90()
{
    bool low_bit = (*current & 1) != 0;
    ((FieldContextBit4*)g_field_context_ref->context)->unkde_4 = !low_bit;
    return 1;
}

s32 FieldScriptCursorU32::func_001FDCD0()
{
    u32 second;
    u32* words = current;
    second = words[1];
    u32 first = words[0];
    ResidentContextMenuCamera* target = g_field_context_ref->context->menu_camera;
    target->unk40 = first;
    target->unk3c = second;
    return 1;
}

s32 FieldScriptCursorU32::func_001FDD00()
{
    u32 second;
    u32* words = current;
    second = words[1];
    ResidentContextMenuCamera* target = g_field_context_ref->context->menu_camera;
    u32 first = words[0];
    target->unk38 = first;
    target->unk34 = second;
    return 1;
}

/**
 * @brief Replace the field context's display callback with one for the next two script words.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001FDD30()
{
    FieldClass150C30* callback = new FieldClass150C30;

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
        number = 1.0f;
        return 0;
    }

    if (!((LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), 1))->event_skip)
    {
        unk424 = 0;
    }
    else
    {
        unk5d4 = new (0) FieldListWindowOpener;
        g_update_list->append_node(unk5d4, -1);
        number = 10.0f;
    }

    return 1;
}

/**
 * @brief Set the field focus's two positive limits from the next two script floats.
 * @param object Receiver containing the current script argument pointer.
 * @return Always 1.
 */
s32 func_001FDEC0(FieldScriptCursorF32* object)
{
    float first = *object->current++;
    float second = *object->current;
    FieldPlayerActor* focus = static_cast<FieldPlayerActor*>(g_field_context_ref->context->player);

    if (first > 0.0f)
    {
        focus->walk_scale = first;
    }

    if (second > 0.0f)
    {
        focus->run_scale = second;
    }

    return 1;
}

/**
 * @brief Start a FieldDelayedObject loader and register it for updates once it starts.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001FDF20()
{
    FieldDelayedObject* loader = new (0) FieldDelayedObject;

    if (start_timed_transition(loader, 0, 0, 0, 50.0f))
    {
        g_update_list->append_node(loader, -1);
    }

    unk14 = 1.0f;
    return 1;
}

/**
 * @brief Create a FieldClass15B130 actor at the given position and rotation.
 * @param count Number of operands supplied.
 * @return Always 1.
 */
s32 FieldScriptCursorU32::func_001FE010(u32 count)
{
    FieldClass15B130* actor = new FieldClass15B130;

    if (actor == 0)
    {
        return 1;
    }

    actor->object_id = 0x7FFFFFFF;
    actor->resource_key = 0xF80C;
    actor->motion_set = 0xF80C;
    actor->shared_motion_set = 0xF80C;
    actor->actor_flags |= 8;

    if (!actor->load_resource(0xF80C))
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

s32 FieldScriptCursorU32::func_001FE230()
{
    ((FieldContextDE*)g_field_context_ref->context)->unkde_5 = *current != 0;
    return 1;
}

/**
 * @brief Move the camera to the next two script words, at an optional speed.
 * @param count Argument count; a third argument replaces the default speed of 20.
 * @return Always 1.
 */
s32 FieldScriptCursorU32::func_001FE270(u32 count)
{
    u32 first = *current++;
    u32 second = *current++;
    float speed = 20.0f;

    if (count > 2)
    {
        speed = (float)*(s32*)current;
    }

    func_00254230(g_field_context_ref->context->menu_camera, first, second, speed);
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
 * @brief Set the camera's first flag bit from the current script word.
 * @return Always 1.
 */
s32 FieldScriptCursorU32::func_001FE360()
{
    ResidentContextMenuCamera* camera = g_field_context_ref->context->menu_camera;
    s32 low_bit = (*current & 1) != 0;
    camera->unk51_0 = low_bit ? 1 : 0;
    return 1;
}

/**
 * @brief Create a named actor unless the actor it replaces is still fading out.
 * @return Zero while the previous actor is waiting, otherwise one.
 */
s32 FieldScriptCursorU32::func_001FE3A0()
{
    u32 key = *current++;
    s32 name = ((*current >> 16) & 0xFF) + 0xF800;
    FieldObject* previous = (FieldObject*)static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager)->find_loaded_object_by_resource(name);

    if (previous && !(previous->activation_delay <= 0.0f))
    {
        unk14 = 1.0f;
        return 0;
    }

    FieldEventActor* actor = new FieldEventActor;
    float heading = 6.2831855f * ((float)*(s16*)current++ / 360.0f);
    u32 first = *current++;
    s32 second = *current++;
    FieldVec4A position;
    position.x = (float)(s32)*current++;
    position.y = (float)(s32)*current++;
    position.z = (float)(s32)*current++;
    u32 third = *current++;
    u32 flags = *current++;
    u32 extra = 0;

    if (flags & 8)
    {
        extra = *current;
    }

    actor->unk5a8 = first;
    actor->unk5b4 = third;
    actor->unk5b8 = second;
    actor->unk5ac = flags;
    actor->unk5b0 = extra;
    actor->object_id = key;

    if (!actor->load_resource(name))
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
    if (unk588 != 0)
    {
        lib_object_detach_owner(unk588);
        unk588->release();
        unk588 = 0;
    }

    if (unk448 != 0)
    {
        func_0024A8A0(this, static_cast<FieldPairAt08*>(unk448), unk58e, unk58f);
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
FieldEventActor::~FieldEventActor()
{
}

/**
 * @brief Start pad vibration from the script operands.
 * @param count Argument count; a third argument sets the ramp duration.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001FE8B0(u32 count)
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

s32 func_001FE950(u8* object, s32 has_index)
{
    s32 index = 0;
    if (has_index) index = **(s32**)(object + 0x548);

    if (index == -1) {
        if (*(u32*)(object + 0x5C4)) {
            *(float*)(object + 0x14) = 1.0f;
            return 0;
        }
    } else {
        void** items = (void**)(object + 0x5A4);
        void* item = items[index];
        if (!item) return 1;

        if (func_0022A160(item)) {
            *(float*)(object + 0x14) = 1.0f;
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

    func_0020F230(this, kind, first, second, mode, fifth, sixth, x, y, z);

    if (mode == 3)
    {
        number = 8.0f;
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
                ->find_object_by_id(key == 0xFFFF ? (unk420 >> 16) & 0xFFFF : key, 2) == 0)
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
    u32 call = unk420;
    u8 result = ((FieldScriptCommandState*)this)->pop_float_and_words(count);

    if ((call & 0xFF) == 3 && (u8)unk420 != 3)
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
 * @brief Pass the callback's offset and packet word to the field display.
 * @param arg Unused.
 */
void FieldClass150C30::on_notify(void* arg)
{
    reinterpret_cast<FieldScript*>(g_field_context_ref->context->script)->select_packet(offset, packet);
}

/**
 * @brief Move the camera to mode 12 at speed 8.
 * @return Always 1.
 */
s32 FieldScriptCursorU32::func_001FED60()
{
    func_00254230(g_field_context_ref->context->menu_camera, 12, 0, 8.0f);
    return 1;
}

/**
 * @brief Move the camera to mode 11 with the current script word, at speed 8.
 * @return Always 1.
 */
s32 FieldScriptCursorU32::func_001FEDA0()
{
    func_00254230(g_field_context_ref->context->menu_camera, 11, *current, 8.0f);
    unk14 = 1.0f;
    return 1;
}

/**
 * @brief Release the field object's Lib container.
 * @param owner Field object owning the container.
 */
void func_001FEDF0(FieldDisplayScript* owner)
{
    if (owner->unk5c8 != 0)
    {
        owner->unk5c8->destroy();
        owner->unk5c8 = 0;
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
s32 FieldDisplayScript::func_001FEE30()
{
    u32 style = *current++;
    u32 key = *current;

    if (unk550 == 0)
    {
        return 1;
    }

    if (unk5c8 != 0)
    {
        unk5c8->destroy();
        unk5c8 = 0;
    }

    unk5c8 = new (0) FieldScriptLabel;
    static_cast<LibClass1746D0*>(unk5c8)->init(style & 0xFF, (style >> 8) & 0xFF, unk550, key);
    lib_queue_display_object(g_field_runtime, unk5c8);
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

    return this->FieldScript::func_slot394(count);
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
        script->unk5c8 = 0;
    }
}
