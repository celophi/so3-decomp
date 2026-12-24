#include "include_asm.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "overlays/1070-00/debug_build.h"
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

s32 func_001FD640(void);

void func_46E730(void* object, void* value, s32 enabled);

void func_001FCCA0(void* object);

s32 func_001FCF10(void);

void func_001FD9E0(void* object);

void func_001FE050(void);

void func_001FDE00(void* object);

void* operator new(u32 size, s32 line, const char* file);

void* func_001E4EB0(void* object);

void func_115C20(s32 error, const char* file, s32 code, s32 arg3, s32 arg4, s32 arg5,
                             s32 arg6);

extern char D_334380[];

extern char D_16AAD0[];

void func_46E760(void* object, s32 value);

void func_46E860(void* object, s32 value);

void func_001E4A50(void* object);

/** Partial callback interface with a virtual method at offset 0x5C. */
class FieldCallbackDispatch5C
{
public:
    virtual void slot08();

    virtual void slot0c();

    virtual void slot10();

    virtual void slot14();

    virtual void slot18();

    virtual void slot1c();

    virtual void slot20();

    virtual void slot24();

    virtual void slot28();

    virtual void slot2c();

    virtual void slot30();

    virtual void slot34();

    virtual void slot38();

    virtual void slot3c();

    virtual void slot40();

    virtual void slot44();

    virtual void slot48();

    virtual s32 slot4c();

    virtual void slot50();

    virtual void slot54();

    virtual void slot58();

    virtual void callback();
};

/** Secondary callback interface with a vtable following three leading words. */
class FieldSecondaryCallback08
{
public:
    u32 unk00;
    u32 unk04;
    u32 unk08;

    virtual void slot08(s32 value);

    virtual void slot0c();

    virtual void slot10();

    virtual void slot14(void* value);

    virtual void slot18();

    virtual void slot1c(void* value);

    u32 unk10;
    void* unk14;
};

/** Partial receiver with a child pointer and update flag at offsets 0xA8/0xB0. */
struct FieldConditionalProcessorA8
{
    u8 unk00[0xA8];
    void* unka8;
    u8 unkac[4];
    u32 unkb0;
};

/** Partial receiver with a child callback at 0xA8 and a value at 0x80. */
struct FieldProcessingReceiver2C60
{
    u8 unk00[0x80];
    void* unk80;
    u8 unk84[0x24];
    FieldSecondaryCallback08* unka8;
};

/** Partial input containing the optional child callback at 0xA8. */
struct FieldProcessingSourceA8
{
    u8 unk00[0xA8];
    void* unka8;
};

/** Partial receiver holding its allocated child pointer at offset 0xA8. */
struct FieldOwnedChildA8
{
    u8 unk00[0xA8];
    void* unka8;
};

/** Partial initialization state with its vtable, flag, and float fields. */
struct FieldInitializationState3030
{
    void* vtable;
    u8 unk04[0x74];
    u32 unk78;
    u8 unk7c[0x24];
    float unkA0;
    float unkA4;
    void* unka8;
    u32 unkac;
    u32 unkb0;
};

/** Receiver fields read while processing its optional child. */
struct FieldProcessingReceiver2E80
{
    u8 unk00[0x4C];
    u8 unk4c;
    u8 unk4d[0x2F];
    s32 unk7c;
    void* unk80;
    u8 unk84[0x1C];
    float unkA0;
    float unkA4;
    FieldSecondaryCallback08* unka8;
    u8 unkac[4];
    s32 unkb0;
};

/** Child values copied or updated during receiver processing. */
struct FieldProcessingChild2E80
{
    u8 unk00[0x14];
    void* unk14;
    u8 unk18[0x3C];
    float unk54;
    u8 unk58[0x14];
    float unk6C;
};

/** @brief Delete the optional channel and destroy the inherited field object. */
FieldShapedObject::~FieldShapedObject()
{
    if (shape_channel)
    {
        delete shape_channel;
        shape_channel = 0;
    }
}

s32 func_001E2C20(void* object)
{
    return 4;
}

void func_001E2C30(void* object)
{
}

/**
 * @brief Copy an aligned 16-byte value to offset 0x20.
 * @param object Receiver containing the aligned destination value.
 * @param source Aligned value to copy.
 */
void func_001E2C40(FieldCopy2C40* object, const unsigned __int128* source)
{
    object->unk20 = *source;
}

void func_001E2C50(void* object)
{
}

s32 func_001E2C60(void* receiver, void* source)
{
    FieldProcessingReceiver2C60* object = (FieldProcessingReceiver2C60*)receiver;
    FieldProcessingSourceA8* input = (FieldProcessingSourceA8*)source;

    if (func_001FCF10() == 0)
    {
        return 0;
    }

    void* child = input->unka8;

    if (child != 0)
    {
        if (((FieldCallbackDispatch5C*)object)->slot4c() == 0)
        {
            return 0;
        }

        object->unka8->unk14 = object->unk80;
        object->unka8->slot14(child);
        object->unka8->slot1c(object->unk80);
    }

    return 1;
}

void func_001E2D20(void* object)
{
}

void func_001E2D30(void* object)
{
}

void func_001E2D40(void* receiver)
{
    FieldConditionalProcessorA8* object = (FieldConditionalProcessorA8*)receiver;
    func_001FCCA0(object);

    if (object->unkb0 != 0 && object->unka8 == 0)
    {
        ((FieldCallbackDispatch5C*)object)->slot48();
    }
}

void func_001E2D90(void* receiver)
{
    FieldConditionalProcessorA8* object = (FieldConditionalProcessorA8*)receiver;
    func_001FDE00(object);

    if (object->unka8 != 0)
    {
        ((FieldSecondaryCallback08*)object->unka8)->slot10();
    }
}

void func_001E2DD0(void* object)
{
}

s32 func_001E2DE0(void)
{
    return func_001FD640() != 0;
}

void func_001E2E00(void* receiver, void* value, s32 enabled)
{
    FieldConditionalProcessorA8* object = (FieldConditionalProcessorA8*)receiver;

    if (object->unkb0 != 0)
    {
        func_46E730(object->unka8, value, enabled != 0);
    }
}

void func_001E2E30(void* receiver)
{
    FieldConditionalProcessorA8* object = (FieldConditionalProcessorA8*)receiver;
    func_001FD9E0(object);
    object->unkb0 = 0;

    if (object->unka8 != 0)
    {
        ((FieldSecondaryCallback08*)object->unka8)->slot08(1);
    }

    object->unka8 = 0;
}

void func_001E2E80(void* receiver)
{
    FieldProcessingReceiver2E80* object = (FieldProcessingReceiver2E80*)receiver;

    if (((FieldCallbackDispatch5C*)object)->slot4c() != 0)
    {
        FieldProcessingChild2E80* child = (FieldProcessingChild2E80*)object->unka8;
        ((FieldSecondaryCallback08*)child)->slot1c(object->unk80);
        func_46E860(child, object->unkb0);
        func_46E760(child, object->unk7c);
        func_001E4A50(child);
        child->unk14 = object->unk80;
        object->unkA4 = 2.0f * child->unk54;
        object->unkA0 = child->unk6C;
    }
}

void func_001E2F20(FieldWordStateD4* object, u32 value)
{
    object->unkd4 = value;
}

s32 func_001E2F30(void* receiver)
{
    FieldOwnedChildA8* object = (FieldOwnedChildA8*)receiver;
    void* child = operator new(0x150, 0x2B, D_334380);

    if (child != 0)
    {
        child = func_001E4EB0(child);
    }

    object->unka8 = child;

    if (object->unka8 == 0)
    {
        func_115C20(0x2E, D_334380, 0xA081, 0, 0, 0, 0);
        return 0;
    }

    return 1;
}

/**
 * @brief Store the shape resource and its 128-byte aligned data, and report data that isn't version 2.
 * @param resource Shape resource.
 */
void FieldShapedObject::set_shape_resource(void* resource)
{
    shape_resource = resource;
    shape_data = (void*)(((u32)resource + 0x7F) & ~0x7F);
    const LibResourceChunkHeader* chunk = static_cast<const LibResourceChunkHeader*>(shape_data);

    if (*reinterpret_cast<const u8*>(chunk + 1) != 2)
    {
        func_002BB300(g_field_context_ref->context->debug_state, 0x60, 0, 0);
        return;
    }
}

void* func_001E3030(void* receiver)
{
    FieldInitializationState3030* object = (FieldInitializationState3030*)receiver;
    func_001FE050();
    object->vtable = D_16AAD0;
    object->unkac = 0;
    object->unkb0 = 0;
    object->unka8 = 0;
    object->unkA0 = 50.0f;
    object->unkA4 = 180.0f;
    object->unk78 |= 1;
    return object;
}
