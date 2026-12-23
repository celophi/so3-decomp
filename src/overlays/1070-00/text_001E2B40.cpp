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

/** Sizes of the dictionary's lists. */
enum FieldDictionaryLimit
{
    NEW_TERM_SLOTS = 20,
    DICTIONARY_VISIBLE_ROWS = 13,
    DICTIONARY_LIST_ROWS = 15
};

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


extern FieldMenuRuntime* g_menu_runtime;

void func_494D80(void* object);

extern u8 D_179B40[];

void func_001E5080(void* object, s32 value);

void func_001F1380(void* object, s32 value);

s32 func_001FD640(void);

void func_46E730(void* object, void* value, s32 enabled);

void func_002F4250(void* object);

void func_002F4580(void* object);

void func_4E8EE0(void* object, ...);

void func_001FCCA0(void* object);

s32 func_001FCF10(void);

void func_001FD9E0(void* object);

void func_001FE050(void);

void func_001FDE00(void* object);

void* operator new(u32 size, s32 line, const char* file);

void* func_001E4EB0(void* object);

void func_115C20(s32 error, const char* file, s32 code, s32 arg3, s32 arg4, s32 arg5,
                             s32 arg6);

extern u8 D_51E050[];
extern char D_334380[];
extern char D_16AAD0[];
extern float D_001B66B4;
extern void* D_001B661C;

void func_120ED0(void* object);

extern void* D_001B6620;

void func_121E80(void* owner, void* object);

void func_43AC90(void* object);

void func_001EEA50(void* object);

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

/** Minimal observed prefix containing the byte fields accessed here. */
struct FieldByteClear60
{
    u8 unk00[0x60];
    u8 unk60;
};

/** Minimal observed prefix containing the byte fields accessed here. */
struct FieldByteCopyA8
{
    u8 unk00[0x60];
    u8 unk60;
    u8 unk61[0x47];
    u8 unka8;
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

/** Observed signed input halfwords and the stored result bits. */
struct FieldHalfwordUpdate114
{
    u8 unk00[0xF0];
    u8 unkf0;
    u8 unkf1[0x1F];
    s16 unk110;
    s16 unk112;
    u16 unk114;
};

/** Minimal observed prefix containing the eight cleared word slots. */
struct FieldWordReset30
{
    u8 unk00[0x14];
    u32 unk14;
    u32 unk18;
    u32 unk1c;
    u32 unk20;
    u32 unk24;
    u32 unk28;
    u32 unk2c;
    u32 unk30;
};

/** Minimal observed prefix containing the accessed word bits. */
struct FieldWordAccess20
{
    u8 unk00[0x20];
    u32 unk20;
};

/** Minimal observed prefix containing the accessed word bits. */
struct FieldWordAccess24
{
    u8 unk00[0x24];
    u32 unk24;
};

/** Minimal observed prefix containing the accessed byte. */
struct FieldByteStore28
{
    u8 unk00[0x28];
    u8 unk28;
};

/** Minimal observed prefix containing the accessed byte. */
struct FieldSignedByteRead28
{
    u8 unk00[0x28];
    s8 unk28;
};

/** Minimal observed prefix containing the unsigned byte. */
struct FieldUnsignedByteAccess0C
{
    u8 unk00[0x0C];
    u8 unk0C;
};

/** Minimal observed prefix containing the unsigned byte. */
struct FieldUnsignedByteAccess08
{
    u8 unk00[0x08];
    u8 unk08;
};

/** Minimal observed prefix containing the unsigned halfword. */
struct FieldUnsignedHalfwordAccess0A
{
    u8 unk00[0x0A];
    u16 unk0A;
};

/** Minimal observed prefix containing the accessed word. */
struct FieldWordAccess98
{
    u8 unk00[0x98];
    u32 unk98;
};

/** Minimal observed prefix containing the accessed word. */
struct FieldWordAccess9C
{
    u8 unk00[0x9C];
    u32 unk9C;
};

/** Minimal observed prefix containing the accessed word. */
struct FieldWordAccess04
{
    u8 unk00[0x04];
    u32 unk04;
};

/** Minimal observed prefix containing the accessed word. */
struct FieldWordRead10
{
    u8 unk00[0x10];
    u32 unk10;
};

/** Minimal observed prefix containing the unsigned byte. */
struct FieldUnsignedByteAccess0D
{
    u8 unk00[0x0D];
    u8 unk0D;
};

/** Minimal observed prefix containing the unsigned byte. */
struct FieldByteStore12C
{
    u8 unk00[0x12C];
    u8 unk12C;
};

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E2B40);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E2FC0);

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

s32 func_001E3090(void* object)
{
    return 3;
}

void func_001E30A0(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

void func_001E30D0(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E30E0);

u8 func_001E3660(const FieldByteState14* object)
{
    return object->unk14;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E3670);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E3A70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E3AB0);

/** @brief Release both owned list objects, then destroy the controller. */
FieldMenuCamera::~FieldMenuCamera()
{
    if (saved_blur)
    {
        saved_blur->destroy();
        saved_blur = 0;
    }

    if (saved_glow)
    {
        saved_glow->destroy();
        saved_glow = 0;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E41C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E4390);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E43F0);

void func_001E4440(void* object)
{
}

s32 func_001E4450(void* object)
{
    return 3;
}

void func_001E4460(void* object)
{
    if (object != 0)
    {
        ((FieldUnaryCallback*)object)->callback(1);
    }
}

void func_001E4490(void* object)
{
}

/** @brief Destroy the object. */
FieldBoundShapeChannel::~FieldBoundShapeChannel()
{
}

void* func_001E4540(void* object)
{
    return (u8*)object + 0x90;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E4550);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E45F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", __dt__24FieldGsRegisterTransformFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E4790);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E4820);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E48B0);

void func_001E4A00(unsigned __int128* first, unsigned __int128* second, const unsigned __int128* source)
{
    unsigned __int128 value = *source;
    *second = value;
    *first = value;
}

/**
 * @brief Copy the corners, the sphere and the half size.
 * @param other Box to copy.
 * @return This box.
 */
FieldBoxBounds& FieldBoxBounds::operator=(const FieldBoxBounds& other)
{
    min = other.min;
    max = other.max;
    sphere = other.sphere;
    half_size = other.half_size;
    return *this;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", fit_channel_spheres__FP22FieldBoundShapeChannel);

/**
 * @brief Set a box's sphere: the scaled sum of its corners, with the length of the scaled half diagonal as w.
 * @param bounds Box whose corners are set.
 * @param scale Scale for the sum and difference of the corners.
 */
static inline void field_set_bounds_sphere(FieldBoxBounds* bounds, float scale)
{
    FieldVec4A scale_vector;
    scale_vector.x = scale;
    bounds->sphere.x = scale * (bounds->min.x + bounds->max.x);
    bounds->sphere.y = scale * (bounds->min.y + bounds->max.y);
    bounds->sphere.z = scale * (bounds->min.z + bounds->max.z);
    vu0_bounds_sphere(&bounds->sphere, &bounds->min, &bounds->max, &scale_vector);
}

/**
 * @brief Set a box's corners, then derive the sphere around it and its half size.
 * @param min Minimum corner.
 * @param max Maximum corner.
 */
void FieldBoxBounds::set_box(const FieldVec4A* min, const FieldVec4A* max)
{
    reinterpret_cast<FieldVec4B&>(this->min) = *min;
    reinterpret_cast<FieldVec4B&>(this->max) = *max;
    field_set_bounds_sphere(this, 0.5f);
    half_size.x = 0.5f * (this->max.x - this->min.x);
    half_size.y = 0.5f * (this->max.y - this->min.y);
    half_size.z = 0.5f * (this->max.z - this->min.z);
    half_size.w = 1.0f;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E4EB0);

/**
 * @brief Copy an aligned 16-byte value to offset 0x20.
 * @param object Receiver containing the aligned destination value.
 * @param source Aligned value to copy.
 */
void func_001E5000(FieldCopy5000* object, const unsigned __int128* source)
{
    object->unk20 = *source;
}

/**
 * @brief Copy an aligned 16-byte value to offset 0x20.
 * @param object Receiver containing the aligned destination value.
 * @param source Aligned value to copy.
 */
void func_001E5010(FieldCopy5010* object, const unsigned __int128* source)
{
    object->unk20 = *source;
}

/**
 * @brief Store three floating-point values and set the following value to one.
 * @param object Receiver whose values are initialized.
 * @param first Value to store at offset 0x20.
 * @param second Value to store at offset 0x24.
 * @param third Value to store at offset 0x28.
 */
void func_001E5020(FieldFloatValues20* object, float first, float second, float third)
{
    object->unk20 = first;
    object->unk24 = second;
    object->unk28 = third;
    object->unk2c = 1.0f;
}

void func_001E5040(void* object)
{
}

void func_001E5050(void* object)
{
    func_001E5080(object, 1);
}

s32 func_001E5070(void* object)
{
    return 8;
}

/**
 * @brief Release and delete the queued objects: at most six in all when limited, otherwise every one, draining the
 *        resident release queues after each.
 * @param limited Nonzero stops after six objects.
 */
void FieldReleaseRings::release_queued(s32 limited)
{
    s8 count = 0;

    if (rings_pending(this))
    {
        FlushCache(0);
    }

    for (;;)
    {
        s32 next = ring_next(release_read);

        if (next == release_write)
        {
            break;
        }

        void** slot = &releases[next];
        static_cast<FieldReleaseEntry*>(*slot)->unload(0);
        *slot = 0;
        release_read = next;

        if (limited)
        {
            if (++count >= 6)
            {
                return;
            }
        }
        else
        {
            resident_drain_release_queues(g_resident_release_queues);
        }
    }

    for (;;)
    {
        s32 next = ring_next(delete_read);

        if (next == delete_write)
        {
            break;
        }

        FieldListObject** slot = &deletes[next];
        delete *slot;

        *slot = 0;
        delete_read = next;
        delete_count--;

        if (limited)
        {
            if (++count >= 6)
            {
                return;
            }
        }
        else
        {
            resident_drain_release_queues(g_resident_release_queues);
        }
    }
}

/**
 * @brief Test whether the release ring is full.
 * @param rings Queue to test.
 * @return True when the write index has caught up with the read index.
 */
static inline bool release_full(const FieldReleaseRings* rings)
{
    return rings->release_read == rings->release_write;
}

/**
 * @brief Queue an object to be released.
 * @param queue Release queue.
 * @param object Object to queue; null succeeds without queueing.
 * @return One when queued or null, zero when the ring is full.
 */
s32 field_release_queue_push(void* queue, void* object)
{
    FieldReleaseRings* rings = static_cast<FieldReleaseRings*>(queue);

    if (object == 0)
    {
        return 1;
    }

    if (release_full(rings))
    {
        return 0;
    }

    rings->releases[rings->release_write++] = object;

    if (rings->release_write >= RELEASE_RING_SIZE)
    {
        rings->release_write = 0;
    }

    return 1;
}

/**
 * @brief Test whether the delete ring is full.
 * @param rings Queue to test.
 * @return True when the write index has caught up with the read index.
 */
static inline bool delete_full(const FieldReleaseRings* rings)
{
    return rings->delete_read == rings->delete_write;
}

/**
 * @brief Queue an object to be deleted.
 * @param queue Release queue.
 * @param object Object to queue; null succeeds without queueing.
 * @return One when queued or null, zero when the ring is full.
 */
s32 append_to_ring(void* queue, void* object)
{
    FieldReleaseRings* rings = static_cast<FieldReleaseRings*>(queue);

    if (object == 0)
    {
        return 1;
    }

    if (delete_full(rings))
    {
        return 0;
    }

    rings->deletes[rings->delete_write++] = static_cast<FieldListObject*>(object);

    if (rings->delete_write >= RELEASE_RING_SIZE)
    {
        rings->delete_write = 0;
    }

    rings->delete_count++;
    return 1;
}

/** @brief Delete and release everything still queued, then destroy the queue. */
FieldReleaseRings::~FieldReleaseRings()
{
    release_queued(0);
}

/** @brief Start both rings empty. */
FieldReleaseRings::FieldReleaseRings()
{
    delete_write = 1;
    delete_read = 0;
    release_write = 1;
    release_read = 0;
    delete_count = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", apply_offset__16FieldCameraShakeFv);

/**
 * @brief Set the update byte to one and copy an aligned 16-byte value.
 * @param object Receiver containing the update byte and destination value.
 * @param source Aligned value to copy.
 */
void func_001E5750(FieldCopy5750* object, const unsigned __int128* source)
{
    object->unk50 = 1;
    object->unk20 = *source;
}

/**
 * @brief Ramp the strength in (or fade it out and release the object once it reaches zero), pick a new random
 *        target offset scaled by the strength every four time units, and drift the offset towards it.
 */
void FieldCameraShake::update()
{
    float level;

    if (duration != 0.0f && !(elapsed < duration))
    {
        strength -= 0.1f * g_frame_ticks;

        if (strength <= 0.0f)
        {
            lib_object_detach_owner(this);
            release();
            return;
        }

        level = strength;
    }
    else
    {
        elapsed += g_frame_ticks;

        if (ramp_duration == 0.0f)
        {
            level = strength;
        }
        else if (!(ramp_elapsed < ramp_duration))
        {
            level = strength;
        }
        else
        {
            ramp_elapsed += g_frame_ticks;
            level = previous_strength + (strength - previous_strength) * ramp_elapsed / ramp_duration;
        }
    }

    retarget_timer -= speed * g_frame_ticks;

    if (retarget_timer <= 0.0f)
    {
        s32 seed = field_random();
        FieldVec4B target;
        target.x = 0.075f * ((seed & 0xFF) % 20 - 10) * level;
        target.y = 0.075f * ((seed >> 8 & 0xFF) % 20 - 10) * level;
        target.z = 0.075f * ((seed >> 16 & 0xFF) % 20 - 10) * level;
        target -= reinterpret_cast<const FieldVec4B&>(offset);
        reinterpret_cast<FieldVec4B&>(offset_step) = target * (1.0f / (retarget_timer = 4.0f));
    }

    reinterpret_cast<FieldVec4B&>(offset) += reinterpret_cast<const FieldVec4B&>(offset_step) * speed * g_frame_ticks;
    offset.w = 1.0f;
    apply_offset();
}

/** @brief Clear the offset, apply it once more, then add this object to the resident queue. */
void FieldCameraShake::release()
{
    offset = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    apply_offset();
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Restart the shake, ramping from the current strength to a new one.
 * @param strength Strength to shake at.
 * @param duration Time before the shake fades out, or zero to shake until stopped.
 * @param ramp_duration Time to reach the new strength, or zero to switch at once.
 * @param speed How fast the offset moves and picks new targets.
 */
void FieldCameraShake::start(float strength, float duration, float ramp_duration, float speed)
{
    previous_strength = this->strength;
    reset();
    this->strength = strength;
    this->duration = duration;
    this->ramp_duration = ramp_duration;
    this->speed = speed;
}

/** @brief Destroy the object. */
FieldCameraShake::~FieldCameraShake()
{
}

/** @brief Clear the queued object's state. */
FieldCameraShake::FieldCameraShake()
{
    key = 5;
    reset();
}

/**
 * Update-list task that streams a character in or out, with vtable D_152EB0 in main data: it reloads the actor once
 * enough memory is free, or unloads it after a short delay and then releases its resources.
 */
class FieldCharacterUnloadRequest : public FieldListObject
{
public:
    /** @brief Start with no delays. */
    FieldCharacterUnloadRequest()
    {
        release_delay = 0;
        unload_delay = 0;
    }

    /** @brief Destroy the object. */
    virtual ~FieldCharacterUnloadRequest();

    /**
     * @brief Report the list kind a stream request goes in.
     * @return Always 9.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the request and add it to the resident release queue. */
    virtual void release();

    /**
     * @brief Step the request through its memory check, delay and release stages; free it when done or when the actor is gone.
     */
    virtual void update();

    /**
     * @brief Bind the request to an actor and remember the actor's id.
     * @param actor Actor to bind.
     * @param kind First stage (FieldStreamStage).
     */
    void bind(FieldCharacterActor* actor, u8 kind)
    {
        owner = actor;
        stage = kind;
        release_delay = 0;
        actor_id = owner->object_id;
    }

    FieldCharacterActor* owner;
    s32 actor_id;
    s32 release_delay;
    s32 unload_delay;
    u8 stage;
    u8 unk25[3];
};


INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", __dt__27FieldCharacterUnloadRequestFv);

void func_001E5DA0(void* object)
{
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E5DC0);

void FieldUpdateList::release_nodes()
{
    FieldListLinks* list = list_head();
    FieldListLinks* current;
    FieldListLinks* node = list->next;

    for (;;)
    {
        current = node;

        if (!node || list == node)
        {
            break;
        }

        node = node->next;
        lib_object_detach_owner(current);
        static_cast<FieldListObject*>(current)->release();
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E5EE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E60B0);

/** @brief Clear the first two object lists, then destroy the lists and the script context. */
FieldSavedState::~FieldSavedState()
{
    list0.release_nodes();
    list1.release_nodes();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E6410);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E6C80);

s32 func_001E6D10(void* object)
{
    return 1;
}

s32 func_001E6D20(void* object)
{
    return 1;
}

float func_001E6D30(void* object)
{
    return D_001B66B4;
}

void func_001E6D40(void* object)
{
    func_121E80(D_001B6620, object);
}

void func_001E6D60(FieldWordState70* object, u32 value)
{
    object->unk70 = value;
}

void func_001E6D70(void* object)
{
}

/** @brief Destroy the animation. */
FieldKeyedAnimationEntry::~FieldKeyedAnimationEntry()
{
    if (animation)
    {
        animation->destroy();
        animation = 0;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E6E30);

void func_001E7020(FieldKeyedFlagElement28* object, s32 value)
{
    object->unk1c = 0.0f;
    object->unk20 = 0;
    object->unk24 = (float)value;
    object->unk2c_0 = 1;
}

/**
 * @brief Start with no animation, waiting to load the given resource.
 * @param data Animation resource, aligned to 128 bytes when loaded.
 * @param key Key the owner looks this entry up by.
 */
FieldKeyedAnimationEntry::FieldKeyedAnimationEntry(void* data, u32 key)
{
    frame = 0;
    unk20 = 0;
    unk24 = 1.0f;
    animation = 0;
    playing = false;
    pending = false;
    this->key = 0;
    this->data = 0;
    this->data = data;
    this->key = key;
    pending = true;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E7110);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E7190);

FieldMapAnimationList::~FieldMapAnimationList()
{
    if (animation)
    {
        animation->stop();

        if (animation)
        {
            animation->destroy();
            animation = 0;
        }
    }

    release_nodes();
}

s32 func_001E73D0(void* object)
{
    return 4;
}

/** @brief Destroy the inherited input node. */
FieldInputState::~FieldInputState()
{
}

s32 func_001E7480(void* object)
{
    return 0;
}

void func_001E7490(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

/**
 * @brief Read the pressure of one pad button.
 * @param object Unused.
 * @param slot Pad slot.
 * @param button Single button bit.
 * @return The button's pressure, 0 for no button or an unpressurised one, or -1 when the pad is not analog.
 */
s32 read_button_pressure(void* object, s32 slot, u32 button)
{
    u8 pressures[12];

    if (!button)
    {
        return 0;
    }

    if (!resident_pad_get_pressures(g_input_system, slot, pressures, 0, 11))
    {
        return -1;
    }

    switch (button)
    {
    case 0x20:
        return pressures[0];
    case 0x80:
        return pressures[1];
    case 0x10:
        return pressures[2];
    case 0x40:
        return pressures[3];
    case 0x1000:
        return pressures[4];
    case 0x2000:
        return pressures[5];
    case 0x4000:
        return pressures[6];
    case 0x8000:
        return pressures[7];
    case 0x400:
        return pressures[8];
    case 0x800:
        return pressures[9];
    case 0x100:
        return pressures[10];
    case 0x200:
        return pressures[11];
    }

    return 0;
}

void func_001E7600(void* object, s32 value)
{
    FieldWordReset30* state = (FieldWordReset30*)object;

    state->unk14 = 0;
    state->unk18 = 0;
    state->unk1c = 0;
    state->unk20 = 0;
    state->unk24 = 0;
    state->unk28 = 0;
    state->unk2c = 0;
    state->unk30 = 0;
}

/** @brief Read both pads' button masks and the first pad's sticks, then clear the latched presses. */
void FieldInputState::update()
{
    if (0.0f == g_frame_ticks)
    {
        held[0] = 0;
        held[1] = 0;
        held_since_clear[0] = 0;
        held_since_clear[1] = 0;
        pressed[0] = 0;
        pressed[1] = 0;
        repeated[0] = 0;
        repeated[1] = 0;
    }
    else
    {
        held[0] = resident_pad_get_held(g_input_system, 0);
        held_since_clear[0] = resident_pad_get_held_since_clear(g_input_system, 0);
        pressed[0] = resident_pad_get_pressed(g_input_system, 0);
        repeated[0] = resident_pad_get_repeated(g_input_system, 0);
    }

    held[1] = resident_pad_get_held(g_input_system, 1);
    held_since_clear[1] = resident_pad_get_held_since_clear(g_input_system, 1);
    pressed[1] = resident_pad_get_pressed(g_input_system, 1);
    repeated[1] = resident_pad_get_repeated(g_input_system, 1);
    resident_pad_get_sticks(g_input_system, 0, &right_x, &right_y, &left_x, &left_y);
    g_field_runtime->read_pads();
    resident_pad_clear_latched(g_input_system, 0);
    resident_pad_clear_latched(g_input_system, 1);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", __dt__26FieldReflectionShadowModelFv);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E7AC0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E82C0);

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

#pragma push
#pragma optimization_level 4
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
#pragma pop

/** @brief Follow the source object once this frame, then allow the next frame's update. */
void FieldReflectionObject::update()
{
    if (source_object)
    {
        update_reflection();
        updated = 0;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E8A70);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E8E80);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E9870);

void func_001E9AE0(void* object)
{
}

s32 func_001E9AF0(void* object)
{
    return 2;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E9B00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E9B70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E9C70);

extern LibCamera* g_scene_camera;

#pragma push
#pragma optimization_level 4
#pragma inline_depth(6)
#pragma auto_inline on
/**
 * @brief Set a camera's pixel aspect from the display size, widened for a 16:9 screen, then reset the scene camera to
 * the plain 4:3 aspect and a 90 degree field of view.
 * @param camera Camera to update, or null for the controller's own.
 */
void FieldCamera::set_pixel_aspect(LibCamera* camera)
{
    if (!camera)
    {
        camera = active_camera;
    }

    LibSystemSettings* settings =
        (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), 1);

    if (settings->widescreen)
    {
        camera->pixel_aspect = (1.7777778f * (1.3333334f * (1.0714285f * (float)g_display->display_area.height) /
                                              (float)g_display->display_area.width)) /
                               1.3333334f;
    }
    else
    {
        camera->pixel_aspect =
            (1.3333334f * (1.0714285f * (float)g_display->display_area.height)) / (float)g_display->display_area.width;
    }

    g_scene_camera->pixel_aspect =
        (1.3333334f * (1.0714285f * (float)g_display->display_area.height)) / (float)g_display->display_area.width;
    g_scene_camera->horizontal_fov = 1.5707964f;
}
#pragma pop

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E9F30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EA040);

/**
 * @brief Transform a direction by the camera's matrix and reverse it, with negative zeros cleared and w = 1.
 * @param direction Direction to transform.
 * @return The reversed, transformed direction.
 */
FieldVec4B FieldCamera::transform_direction(FieldVec4B direction)
{
    lib_transform_vector(&motion.yaw_matrix, &direction, &direction);
    direction *= -1.0f;

    if (ee_abs(direction.x) == 0.0f)
    {
        direction.x = 0.0f;
    }

    if (ee_abs(direction.y) == 0.0f)
    {
        direction.y = 0.0f;
    }

    if (ee_abs(direction.z) == 0.0f)
    {
        direction.z = 0.0f;
    }

    direction.w = 1.0f;
    return direction;
}

/**
 * @brief Queue a switch to a scene camera, unless it is the active one, keeping its name for the switch.
 * @param object Field camera.
 * @param handle Scene camera to switch to.
 * @param flags Switch options; 4 aims the camera motion at the new camera over the duration.
 * @param duration Time the aim takes.
 * @return One when queued, zero when the camera is already active.
 */
s32 queue_camera_switch(void* object, void* handle, u32 flags, float duration)
{
    if (static_cast<FieldCamera*>(object)->active_camera == handle)
    {
        return 0;
    }

    lib_copy_handle_entry_name(
        static_cast<const LibEntryManager*>(g_field_context_ref->context->loader->current_object->scene), handle,
        static_cast<FieldCamera*>(object)->next_camera_name);
    static_cast<FieldCamera*>(object)->next_camera = static_cast<LibCamera*>(handle);
    static_cast<FieldCamera*>(object)->next_flags = flags;
    static_cast<FieldCamera*>(object)->next_duration = duration;
    return 1;
}

void* find_scene_camera_entry(FieldLoader* loader, const char* name);

/**
 * @brief Queue a switch to the current scene's camera with a name.
 * @param camera Field camera.
 * @param name Camera name, up to 16 characters.
 * @param flags Switch options.
 * @return Always one.
 */
s32 queue_named_camera_switch(FieldCamera* camera, const char* name, u32 flags)
{
    camera->next_camera = static_cast<LibCamera*>(find_scene_camera_entry(g_field_context_ref->context->loader, name));
    memcpy(camera->next_camera_name, name, 0x11);
    camera->next_flags = flags;
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EA2F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EA7B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", __dt__11FieldCameraFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EAA80);

void func_001EAD20(void* object)
{
    func_002F4250(object);
    func_002F4580(object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EAD50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EAE30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EB2D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", __dt__17FieldFollowMotionFv);

/** @brief Destroy the callback object. */
FieldDisplayEffectRequest::~FieldDisplayEffectRequest()
{
}

/** @brief Apply the packed callback fields, then unlink and release this object. */
void FieldDisplayEffectRequest::update()
{
    g_display_manager->set_display_effect(g_display, enabled != 0, unk19 != 0, unk1a != 0, level, 0xFFFFFF);
    lib_object_detach_owner(this);
    release();
}

s32 func_001EB5A0(void* object)
{
    return 16;
}

void func_001EB5B0(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

void func_001EB5E0(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", set_selection__20FieldSelectionWidgetFUs);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EB690);

u16 func_001EB720(const FieldHalfwordState94* object)
{
    return object->unk94;
}

static const float CURSOR_GLIDE_SECONDS = 0.05f;

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", move_selection__20FieldSelectionWidgetFUs);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EB8B0);

/** @brief Destroy the selector. */
FieldSelectionWidget::~FieldSelectionWidget()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EBA50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EBB00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", __dt__16LibMovementStateFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EBBF0);

static const float UNDERLINE_HEIGHT = 2.2f;

static const float GLYPH_HEIGHT = 24.0f;

/**
 * @brief Move the marker over its target text.
 * @param marker Marker to move.
 */
static inline void follow_target(FieldTextUnderline* marker)
{
    LibTextWidget* text = static_cast<LibTextWidget*>(marker->target);

    if (text != 0)
    {
        marker->set_rect(text->rect.x, text->draw_scale_y + (text->rect.y + GLYPH_HEIGHT * text->draw_scale_y), text->extent.width, UNDERLINE_HEIGHT);
    }
}

/**
 * @brief Set the marker's target text and move the marker over it.
 * @param target Text to follow, or null.
 */
void FieldTextUnderline::set_underline_target(LibTextWidget* target)
{
    this->target = target;

    if (this->target != 0)
    {
        follow_target(this);
    }
}

/**
 * @brief Attach the marker to a target text and place it there.
 * @param target Text to follow, or null to place the marker at the origin with no size.
 * @param color Packed marker color.
 */
void FieldTextUnderline::init_text_underline(LibTextWidget* target, u32 color)
{
    this->target = target;

    if (this->target != 0)
    {
        lib_marker_init_rectangle(this, target->extent.unk00, target->extent.unk04, target->extent.width, UNDERLINE_HEIGHT);
    }
    else
    {
        lib_marker_init_rectangle(this, 0.0f, 0.0f, 0.0f, 0.0f);
    }

    set_bright_color(color);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", __dt__24FieldImageResourceWidgetFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", __ct__18FieldTextUnderlineFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EBE20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EBE90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EBFA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EC010);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EC1B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EC280);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EC300);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", __ct__18FieldGridUnderlineFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EC3F0);

void func_001EC4D0(void* object)
{
    func_43AC90(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", process_direction__24FieldSteppedGridSelectorFs);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EC700);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EC820);

/** @brief Run the cursor owner's states. */
void FieldCursorParker::update()
{
    LibSelectionCursor* current;

    switch (state)
    {
    case CURSOR_PARKER_IDLE:
        break;
    case CURSOR_PARKER_PARK:
        current = cursor;

        if (current->arrived)
        {
            current->position.x = CURSOR_PARK_POSITION;
            current->position.y = CURSOR_PARK_POSITION;
            current->arrived = 1;
            current->geometry_dirty = 1;
            cursor->draws_enabled = 0;
            state = CURSOR_PARKER_PARKED;
        }

        break;
    case CURSOR_PARKER_PARKED:
        break;
    case CURSOR_PARKER_READY:
        break;
    case 4:
        break;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EC980);

/** @brief Destroy the cursor owner. */
FieldCursorParker::~FieldCursorParker()
{
}

/** @brief Start without a cursor. */
FieldCursorParker::FieldCursorParker()
    : cursor(0), state(0)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001ECB90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001ECD70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001ECE10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001ECEA0);

void func_001ED200(void* object)
{
    FieldHalfwordUpdate114* state = (FieldHalfwordUpdate114*)object;

    state->unk114 = state->unk110 * state->unkf0 + state->unk112;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001ED220);

#pragma push
#pragma auto_inline on
/**
 * @brief Move the grid selection once the previous move has arrived.
 * @param direction Direction to move in.
 * @return One while still moving, otherwise the step's result.
 */
s16 FieldGridSelector::process_direction(s16 direction)
{
    if (LibMovementState::arrived == 0)
    {
        return 1;
    }

    move_result = GRID_MOVE_DONE;

    switch (layout)
    {
    case GRID_LAYOUT_LIST:
    case GRID_LAYOUT_GRID:
        move_result = move_selection(direction);
        break;
    case GRID_LAYOUT_TWO_ROWS:
        move_result = move_two_row_selection(direction);
        break;
    }

    if (move_result != 1)
    {
        field_play_menu_sound(g_menu_runtime->manager, MENU_SOUND_CURSOR);
    }

    return move_result;
}
#pragma pop

void func_001ED580(FieldDimensionState* object, float first, float second)
{
    object->unkfc = first;
    object->unk100 = second;
}

void func_001ED590(FieldDimensionState* object, float first, float second)
{
    object->unkf4 = first;
    object->unkf8 = second;
}

void func_001ED5A0(FieldDimensionState* object, s32 first, s32 second)
{
    object->unkf0 = first;
    object->unkf1 = second;
    object->unk10c = object->unkf0 * object->unkf1 - 1;
}

void func_001ED5C0(FieldByteStateAD* object, u8 value)
{
    object->unkad = value;
}

s32 func_001ED5D0(FieldDimensionUpdateState* object, float first, float second)
{
    object->unkf4 = first;
    object->unkf8 = second;
    object->unkc0 = object->unkf4;
    object->unkc4 = second;
    object->unke5 = 1;
    object->unkae = 1;
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001ED600);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001ED680);

/**
 * @brief Clear the grid layout, start the cursor at a position and queue it for display.
 * @param x Cursor's horizontal position.
 * @param y Cursor's vertical position.
 */
void FieldGridSelector::init_grid_selector(float x, float y)
{
    width = 0;
    height = 0;
    layout = GRID_LAYOUT_LIST;
    move_result = GRID_MOVE_DONE;
    origin_x = CURSOR_PARK_POSITION;
    origin_y = CURSOR_PARK_POSITION;
    x_spacing = 0;
    y_spacing = 0;
    last_index = 0;
    unk10e = 0;
    row_count = 0;
    index = 0;
    selected = 0;
    max_scroll = 0;
    unk118 = 1;
    wrap = 1;
    short_last_row = 0;
    saved_rows = 0;
    saved_columns = 0;
    saved_y_spacing = 0;
    saved_x_spacing = 0;
    init(1, 0, 0, x, y, 0.0f);
    lib_queue_display_object(g_field_runtime, this);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001ED7F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001ED8E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001ED9A0);

void func_001EDA00(void* object)
{
    FieldByteClear60* state = (FieldByteClear60*)object;

    state->unk60 = 0;
}

void func_001EDA10(void* object)
{
}

s32 func_001EDA20(void* object)
{
    return 0;
}

bool func_001EDA30(float value)
{
    return value < 0.0f;
}

void* func_001EDA50(void)
{
    return D_51E050;
}

void func_001EDA60(void* object)
{
}

s32 func_001EDA70(void* object)
{
    return 0;
}

void func_001EDA80(void* object)
{
}

void func_001EDA90(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EDAA0);

void func_001EDB10(void* object)
{
}

void func_001EDB20(void* object)
{
    FieldByteCopyA8* state = (FieldByteCopyA8*)object;

    state->unk60 = state->unka8;
}

s32 func_001EDB30(void* object)
{
    return 4;
}

/** @brief Destroy the cursor, detach this object and add it to the resident release queue. */
void FieldCursorParker::release()
{
    cursor->destroy();
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EDB90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EDBA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EDBB0);

s32 func_001EDBD0(const FieldTimeState* object)
{
    s32 value = 0;
    value += object->hours * 3600;
    value += object->minutes * 60;
    value += object->seconds;
    return value;
}

void func_001EDC10(FieldTimeState* object, u32 value)
{
    object->unk00 = value;
}

void func_001EDC20(FieldTimeState* object, u32 seconds)
{
    if (seconds == 0)
    {
        object->unk00 = object->hours = object->minutes = object->seconds = 0;
    }
    else
    {
        object->seconds = seconds % 60;
        object->minutes = (seconds / 60) % 60;

        if (seconds >= 3600000)
        {
            object->hours = 999;
            object->minutes = 59;
            object->seconds = 59;
        }
        else
        {
            object->hours = seconds / 3600;
        }
    }
}

void func_001EDCE0(void)
{
    func_120ED0(D_001B661C);
}

s16 FieldDuration::second_digit(s32 position)
{
    if (seconds <= 0)
    {
        return 0;
    }

    switch (position)
    {
    case 0:
        return seconds;
    case 1:
        return seconds % 10;
    case 2:
        return seconds / 10;
    case 3:
        break;
    }

    return -1;
}

s16 FieldDuration::minute_digit(s32 position)
{
    if (minutes <= 0)
    {
        return 0;
    }

    switch (position)
    {
    case 0:
        return minutes;
    case 1:
        return minutes % 10;
    case 2:
        return minutes / 10;
    case 3:
        break;
    }

    return -1;
}

s16 FieldDuration::hour_digit(s32 position)
{
    s16 value = hours;

    if (value <= 0)
    {
        return 0;
    }

    switch (position)
    {
    case 0:
        return value;
    case 1:
        return value % 10;
    case 2:
        value %= 100;
        return value / 10;
    case 3:
        return value / 100;
    }

    return -1;
}

void FieldDuration::reset_seconds(u32 value)
{
    unk00 = hours = minutes = seconds = 0;
    split_seconds(value);
}

void FieldDuration::load_play_time()
{
    u32 value = resident_input_get_seconds(g_input_system);

    if (value == 0)
    {
        unk00 = hours = minutes = seconds = 0;
    }
    else
    {
        split_seconds(value);
    }
}

FieldDuration::~FieldDuration()
{
}

FieldDuration::FieldDuration()
{
    unk00 = hours = minutes = seconds = 0;
}

void func_001EE190(void* object, u32 value)
{
    FieldWordAccess20* state = (FieldWordAccess20*)object;

    state->unk20 = value;
}

u32 func_001EE1A0(const void* object)
{
    const FieldWordAccess20* state = (const FieldWordAccess20*)object;

    return state->unk20;
}

void func_001EE1B0(void* object, u32 value)
{
    FieldWordAccess24* state = (FieldWordAccess24*)object;

    state->unk24 = value;
}

u32 func_001EE1C0(const void* object)
{
    const FieldWordAccess24* state = (const FieldWordAccess24*)object;

    return state->unk24;
}

void func_001EE1D0(void* object, u32 value)
{
    FieldByteStore28* state = (FieldByteStore28*)object;

    state->unk28 = value;
}

s32 func_001EE1E0(const void* object)
{
    const FieldSignedByteRead28* state = (const FieldSignedByteRead28*)object;

    return state->unk28;
}

s32 func_001EE1F0(void* object)
{
    return 0;
}

s32 func_001EE200(void* object)
{
    return 0;
}

s32 func_001EE210(void* object)
{
    return 0;
}

s32 func_001EE220(void* object)
{
    return 0;
}

s32 func_001EE230(void* object)
{
    return 0;
}

s32 func_001EE240(void* object)
{
    return 0;
}

void func_001EE250(void* object)
{
}

s32 func_001EE260(void* object)
{
    return 0;
}

void func_001EE270(void* object)
{
}

void func_001EE280(void* object)
{
}

void func_001EE290(void* object)
{
}

s32 func_001EE2A0(void* object)
{
    return 0;
}

s32 func_001EE2B0(void* object)
{
    return 0;
}

s32 func_001EE2C0(void* object)
{
    return 0;
}

/** @brief Destroy the cursor grid, release the cursor parker and destroy every window. */
void FieldMenuController::destroy_menu()
{
    if (cursor_grid != 0)
    {
        cursor_grid->destroy();
    }

    if (cursor_parker != 0)
    {
        cursor_parker->release();
    }

    void* child = 0;

    while (windows.pop_window(&child))
    {
        static_cast<FieldMenuWindow*>(child)->destroy_window();
    }
}

/**
 * @brief Show or hide every widget of every window.
 * @param flag Visibility flag.
 */
void FieldMenuController::set_windows_visible(u32 flag)
{
    for (FieldListNode* node = windows.head->next; node != 0; node = node->next)
    {
        static_cast<FieldMenuWindow*>(node->value)->set_lists_visible(flag, WINDOW_LIST_ALL);
    }
}

void func_001EE3D0(void* object)
{
}

/** @brief Park the cursor once it stops moving, then update every window once they are ready. */
void FieldMenuController::update_windows()
{
    if (park_cursor == 1)
    {
        FieldGridSelector* grid = cursor_grid;

        if (grid->is_moving() == false)
        {
            grid->position.x = CURSOR_PARK_POSITION;
            grid->position.y = CURSOR_PARK_POSITION;
            grid->arrived = 1;
            grid->geometry_dirty = 1;
            park_cursor = 0;
        }
    }

    if (windows_ready() != false)
    {
        for (FieldListNode* node = windows.head->next; node != 0; node = node->next)
        {
            static_cast<FieldMenuWindow*>(node->value)->update();
        }
    }
}

void func_001EE490(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EE4A0);

/**
 * @brief Initialize the receiver's child at 0x14 when enabled.
 * @param object Receiver containing the child storage.
 * @param enabled Whether the child should be initialized.
 * @return One when initialized, otherwise zero.
 */
s32 func_001EE530(void* object, s32 enabled)
{
    if (enabled == 0)
    {
        return 0;
    }

    func_001EEA50((u8*)object + 0x14);
    return 1;
}

/**
 * @brief Destroy every window of the menu.
 * @return Always one.
 */
s32 FieldMenuController::release_children()
{
    void* child = 0;

    while (windows.pop_window(&child))
    {
        static_cast<FieldMenuWindow*>(child)->destroy_window();
    }

    return 1;
}

/**
 * @brief Delete every window of the menu.
 * @return Always one.
 */
s32 FieldMenuController::delete_children()
{
    FieldMenuWindow* child = 0;

    while (windows.pop_window(reinterpret_cast<void**>(&child)))
    {
        if (child != 0)
        {
            delete child;
            child = 0;
        }
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EE670);

/**
 * @brief Invoke the receiver's callback at vtable offset 0x5C.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_001EE7D0(void* object)
{
    ((FieldCallbackDispatch5C*)object)->callback();
}

FieldMenuController::~FieldMenuController()
{
}

FieldMenuController::FieldMenuController()
{
    focus = 0;
    menu_argument = -128;
    help = 0;
    cursor_grid = 0;
    park_cursor = 0;
    cursor_parker = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EE930);

FieldMenuWindowList::~FieldMenuWindowList()
{
    clear_windows();

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EEA50);

/**
 * @brief Unlink and free a node.
 * @param node Node to remove.
 * @return One when the node was found, otherwise zero.
 */
s32 FieldCountedList::remove_window_node(FieldListNode* node)
{
    FieldListNode* previous = head;
    FieldListNode* current = previous->next;

    if (current == 0 || node == 0)
    {
        return 0;
    }

    while (current != node)
    {
        if (current->next == 0)
        {
            return 0;
        }

        previous = current;
        current = current->next;
    }

    previous->next = current->next;
    delete current;
    count--;
    return 1;
}

/**
 * @brief Delete every node after the head node and reset the count.
 */
void FieldCountedList::clear_windows()
{
    FieldListNode* node = head->next;

    if (node == 0)
    {
        return;
    }

    while (node != 0)
    {
        FieldListNode* next = node->next;
        delete node;
        node = next;
    }

    head->next = 0;
    count = 0;
}

/**
 * @brief Find the node holding a value.
 * @param value Value to find.
 * @param after Node to search after, or null to search from the start.
 * @return The matching node, or null.
 */
FieldListNode* FieldCountedList::find_window(void* value, FieldListNode* after)
{
    FieldListNode* node = head->next;

    if (after != 0)
    {
        node = after->next;
    }

    while (node != 0)
    {
        if (value == node->value)
        {
            return node;
        }

        node = node->next;
    }

    return 0;
}

/**
 * @brief Remove the first value from the list.
 * @param value Receives the removed value.
 * @return One when a value was removed, otherwise zero.
 */
s32 FieldCountedList::pop_window(void** value)
{
    FieldListNode* node = head->next;

    if (node != 0)
    {
        *value = node->value;
    }
    else
    {
        return 0;
    }

    head->next = node->next;
    delete node;
    count--;
    return 1;
}

/** @brief Destroy the list receiver. */
LibListReceiver::~LibListReceiver()
{
}

void func_001EED50(void* object, u32 value)
{
    FieldUnsignedByteAccess0C* state = (FieldUnsignedByteAccess0C*)object;

    state->unk0C = value;
}

u32 func_001EED60(const void* object)
{
    const FieldUnsignedByteAccess0C* state = (const FieldUnsignedByteAccess0C*)object;

    return state->unk0C;
}

void func_001EED70(void* object, u32 value)
{
    FieldUnsignedByteAccess08* state = (FieldUnsignedByteAccess08*)object;

    state->unk08 = value;
}

u32 func_001EED80(const void* object)
{
    const FieldUnsignedByteAccess08* state = (const FieldUnsignedByteAccess08*)object;

    return state->unk08;
}

void func_001EED90(void* object, u32 value)
{
    FieldUnsignedHalfwordAccess0A* state = (FieldUnsignedHalfwordAccess0A*)object;

    state->unk0A = value;
}

u32 func_001EEDA0(const void* object)
{
    const FieldUnsignedHalfwordAccess0A* state = (const FieldUnsignedHalfwordAccess0A*)object;

    return state->unk0A;
}

void func_001EEDB0(void* object, u32 value)
{
    FieldWordAccess98* state = (FieldWordAccess98*)object;

    state->unk98 = value;
}

u32 func_001EEDC0(const void* object)
{
    const FieldWordAccess98* state = (const FieldWordAccess98*)object;

    return state->unk98;
}

void func_001EEDD0(void* object, u32 value)
{
    FieldWordAccess9C* state = (FieldWordAccess9C*)object;

    state->unk9C = value;
}

u32 func_001EEDE0(const void* object)
{
    const FieldWordAccess9C* state = (const FieldWordAccess9C*)object;

    return state->unk9C;
}

void func_001EEDF0(void* object, u32 value)
{
    FieldWordAccess04* state = (FieldWordAccess04*)object;

    state->unk04 = value;
}

u32 func_001EEE00(const void* object)
{
    const FieldWordAccess04* state = (const FieldWordAccess04*)object;

    return state->unk04;
}

u32 func_001EEE10(const void* object)
{
    const FieldWordRead10* state = (const FieldWordRead10*)object;

    return state->unk10;
}

void func_001EEE20(void* object)
{
}

void func_001EEE30(void* object)
{
}

void func_001EEE40(void* object)
{
}

void func_001EEE50(void* object)
{
}

void func_001EEE60(void* object)
{
}

void func_001EEE70(void* object)
{
}

void func_001EEE80(void* object)
{
}

void func_001EEE90(void* object)
{
}

void func_001EEEA0(void* object)
{
}

void func_001EEEB0(void* object)
{
}

void func_001EEEC0(void* object)
{
}

void func_001EEED0(void* object)
{
}

void func_001EEEE0(void* object)
{
}

void func_001EEEF0(void* object)
{
}

void func_001EEF00(void* object)
{
}

void func_001EEF10(void* object)
{
}

void func_001EEF20(void* object)
{
}

void func_001EEF30(void* object)
{
}

void func_001EEF40(void* object)
{
}

void func_001EEF50(void* object)
{
}

s32 func_001EEF60(void* object)
{
    return 0;
}

s32 func_001EEF70(void* object)
{
    return 0;
}

s32 func_001EEF80(void* object)
{
    return 0;
}

s32 func_001EEF90(void* object)
{
    return 0;
}

s32 func_001EEFA0(void* object)
{
    return 0;
}

s32 func_001EEFB0(void* object)
{
    return 0;
}

s32 func_001EEFC0(void* object)
{
    return 0;
}

s32 func_001EEFD0(void* object)
{
    return 0;
}

s32 func_001EEFE0(void* object)
{
    return 0;
}

s32 func_001EEFF0(void* object)
{
    return 0;
}

void func_001EF000(void* object)
{
}

void func_001EF010(void* object)
{
}

u32 func_001EF020(const void* object)
{
    const FieldUnsignedByteAccess0D* state = (const FieldUnsignedByteAccess0D*)object;

    return state->unk0D;
}

void func_001EF030(void* object, u32 value)
{
    FieldUnsignedByteAccess0D* state = (FieldUnsignedByteAccess0D*)object;

    state->unk0D = value;
}

void func_001EF040(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", on_cancel__29FieldCommunicatorNoticeWindowFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", on_confirm__29FieldCommunicatorNoticeWindowFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EF170);

/**
 * Notice that the compact communicator doesn't work inside Firewall, shown for Invention Info; vtable D_153ED0 in main
 * data.
 */
class FieldCommunicatorNoticeWindow : public FieldMenuWindow
{
public:
    /** @brief Create the window. */
    FieldCommunicatorNoticeWindow()
    {
    }

    /** @brief Destroy the window. */
    virtual ~FieldCommunicatorNoticeWindow();

    /**
     * @brief Restore the parent window and hide this window.
     * @return One.
     */
    virtual u8 on_confirm();

    /**
     * @brief Restore the parent window and hide this window.
     * @return Two.
     */
    virtual u8 on_cancel();

    /**
     * @brief Create the panel and its text.
     * @param slot Resource slot for the text.
     * @return One after creating the displays, or zero when the panel allocation fails.
     */
    virtual s32 create_widgets(u32 slot);
};


FieldCommunicatorNoticeWindow::~FieldCommunicatorNoticeWindow()
{
}

/** @brief Queue the window for release through its callback-transform base. */
void FieldAttachedMessageWindow::destroy()
{
    resident_enqueue_object(g_resident_release_queues, static_cast<LibCallbackTransform*>(this));
}

/** @brief Play the menu sound and notify the attached window when the text ends. */
void FieldAttachedMessageWindow::on_text_end()
{
    if (window != 0)
    {
        field_play_menu_sound(g_menu_runtime->manager, 1);
        window->on_cancel();
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", __dt__27FieldNotifyingMessageWindowFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EF4F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EF580);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EF5F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EF660);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EF6C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EF770);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EF8E0);

void* func_001EF980(void* object)
{
    func_494D80(object);
    *(void**)object = D_179B40;
    *(u32*)((u8*)object + 0x44) = 0;
    *((u8*)object + 0x3C) = 4;
    return object;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EF9C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EFA40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EFAB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", unlock_linked_terms__25FieldDictionaryTermWindowFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", update__25FieldDictionaryTermWindowFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EFD70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", on_cancel__25FieldDictionaryTermWindowFv);

void func_001F00D0(void* object, u32 value)
{
    FieldByteStore12C* state = (FieldByteStore12C*)object;

    state->unk12C = value;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F00E0);

/**
 * Dictionary term window: the term's name and description over its explanation in a message window; vtable D_1540B0 in
 * main data. Partial.
 */
class FieldDictionaryTermWindow : public FieldMenuWindow
{
public:
    /**
     * @brief Create the detail window for a menu controller.
     * @param owner Controller that owns the window.
     */
    FieldDictionaryTermWindow(FieldMainMenu* owner)
    {
        controller = owner;
        term_index = 0;
        x = 0.0f;
        y = 0.0f;
        message = 0;
        term_code = 0;
        runtime_values = 0;
    }

    /** @brief Destroy the window. */
    virtual ~FieldDictionaryTermWindow();

    /** @brief Check whether this window is the controller's current one; nothing else is done. */
    virtual void update();

    /**
     * @brief Close the details and give the input back to the list window.
     * @return Always 2.
     */
    virtual u8 on_cancel();

    /**
     * @brief Create the detail panels and the name and description text.
     * @param slot Resource slot for the text.
     * @return One after creating the displays, or zero when the resident entry is missing.
     */
    virtual s32 create_widgets(u32 slot);

    /** @brief Unlock the terms linked to the one being shown and add them to New Terms, then clear the shown code. */
    void unlock_linked_terms();

    /**
     * @brief Show the selected term's name, description and explanation, or close them and refresh the list.
     * @param visible Nonzero to show the details.
     */
    void show_details(u32 visible);

    FieldMainMenu* controller;
    LibTextWidget* name;
    LibTextWidget* description;
    FieldAttachedMessageWindow* message;
    u16 term_index;
    u8 unkba[2];
    float x;
    float y;
    u16 term_code;
    u8 unkc6[2];
    FieldRuntimeValues* runtime_values;
};


FieldDictionaryTermWindow::~FieldDictionaryTermWindow()
{
}

/**
 * @brief Position the name and description of every row, 28 units apart.
 * @param start Vertical offset of the first row.
 */
void FieldDictionaryListWindow::set_scroll_position(float start)
{
    s32 row = 0;
    float y = start + 16.0f;

    do
    {
        LibWidget* row_widget = row_texts[row];
        row_widget->rect.x = name_x;
        row_widget->rect.y = y;
        row_widget->needs_redraw = 1;
        row_widget = descriptions[row];
        row_widget->rect.x = 32.0f;
        row_widget->rect.y = y;
        row_widget->needs_redraw = 1;
        y += 28.0f;
        row++;
    } while (row <= DICTIONARY_LIST_ROWS - 1);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F0540);

#pragma push
#pragma optimization_level 4
/**
 * @brief Show a category: size the visible rows, hide every row, then pull the category's saved scroll start and
 *        selected row back inside the list before applying them.
 * @param category Category to show.
 */
void FieldDictionaryListWindow::show_category(u8 category)
{
    row_count = 0;

    if (FieldMenuListNavigator::list_entry_count >= DICTIONARY_VISIBLE_ROWS)
    {
        row_count = DICTIONARY_VISIBLE_ROWS;
    }
    else
    {
        row_count = FieldMenuListNavigator::list_entry_count;
    }

    configure_list_layout(&static_cast<FieldMenuListState&>(*this), 1, row_count, 378, 28);

    for (s32 i = 0; i <= DICTIONARY_LIST_ROWS - 1; i++)
    {
        row_texts[i]->visible = 0;
        descriptions[i]->visible = 0;
    }

    FieldMenuListNavigator::list_category = category;

    while (FieldMenuListNavigator::list_entry_count < saved_start[FieldMenuListNavigator::list_category] + DICTIONARY_VISIBLE_ROWS)
    {
        if (saved_start[FieldMenuListNavigator::list_category] <= 0)
        {
            break;
        }

        saved_start[FieldMenuListNavigator::list_category]--;

        if (saved_selected[FieldMenuListNavigator::list_category] > 0)
        {
            saved_selected[FieldMenuListNavigator::list_category]--;
        }
    }

    while (saved_start[FieldMenuListNavigator::list_category] + saved_selected[FieldMenuListNavigator::list_category] >= FieldMenuListNavigator::list_entry_count)
    {
        if (saved_selected[FieldMenuListNavigator::list_category] <= 0)
        {
            break;
        }

        saved_selected[FieldMenuListNavigator::list_category]--;
    }

    configure_selection(FieldMenuListNavigator::list_entry_count, saved_start[FieldMenuListNavigator::list_category], saved_selected[FieldMenuListNavigator::list_category]);
    this->category = category;
}
#pragma pop

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", on_cancel__25FieldDictionaryListWindowFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F0930);

/** Text tints the menu windows use, packed as 0xBBGGRR with 0x80 for full intensity. */
enum FieldMenuTint
{
    MENU_TINT_NORMAL = 0x808080,
    MENU_TINT_HIGHLIGHT = 0x288080,
    MENU_TINT_DISABLED = 0x505050,
    MENU_TINT_GREEN = 0x508050,
    MENU_TINT_RED = 0x505080,
    MENU_TINT_LABEL = 0x806080
};


/** @brief While this is the focused window, run the list update and keep the selection marker on the selected row. */
void FieldDictionaryListWindow::update()
{
    if (g_menu_runtime->manager->controller->get_focus_window() != this)
    {
        return;
    }

    FieldMenuListWindow::update();
    LibWidget* row = row_texts[FieldMenuListNavigator::cursor_cell];

    if (row == 0)
    {
        return;
    }

    if (row_count > 0)
    {
        set_selection_marker(static_cast<LibDrawWidget*>(row), MENU_TINT_NORMAL);
    }
    else
    {
        set_selection_marker(0, MENU_TINT_NORMAL);
    }
}

static const float MENU_ALPHA_DIM = 64.0f;

static const float MENU_ALPHA_FULL = 128.0f;


/**
 * @brief Show or hide the panel, the rows, the selection marker, the cursor and the scroll indicator.
 * @param value Nonzero to show them.
 * @param alternate Nonzero for a full-brightness cursor, zero for a dimmed one.
 */
void FieldDictionaryListWindow::set_list_visible(u32 value, u32 alternate)
{
    if (panel != 0)
    {
        panel->visible = value;
    }

    // TODO: guessed shape; only the explicit mask gives the row loop's single hoisted byte conversion.
    for (s32 i = 0; i < row_count; i++)
    {
        row_texts[i]->visible = value & 0xFF;
        descriptions[i]->visible = value & 0xFF;
    }

    if (row_count == DICTIONARY_VISIBLE_ROWS && controller->term_codes[row_count] != 0)
    {
        row_texts[row_count]->visible = value;
        descriptions[row_count]->visible = value;
    }

    if (value != 0)
    {
        if (selection_marker != 0)
        {
            selection_marker->enabled = 1;
        }
    }
    else if (selection_marker != 0)
    {
        selection_marker->enabled = 0;
    }

    if (FieldMenuListNavigator::list_cursor != 0)
    {
        FieldMenuListNavigator::list_cursor->visible = value;

        if (alternate != 0)
        {
            LibMovingWidget* cursor = static_cast<LibMovingWidget*>(FieldMenuListNavigator::list_cursor);
            cursor->LibMovementState::alpha = MENU_ALPHA_FULL;
            cursor->needs_redraw = 1;
        }
        else
        {
            LibMovingWidget* cursor = static_cast<LibMovingWidget*>(FieldMenuListNavigator::list_cursor);
            cursor->LibMovementState::alpha = MENU_ALPHA_DIM;
            cursor->needs_redraw = 1;
        }
    }

    if (FieldMenuListNavigator::scroll_indicator != 0)
    {
        FieldMenuListNavigator::scroll_indicator->visible = value;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F0CC0);

/** @brief Destroy the list window. */
FieldDictionaryListWindow::~FieldDictionaryListWindow()
{
}

/** Categories of the dictionary, in the category window's order. */
enum FieldDictionaryCategory
{
    DICTIONARY_NEW_TERMS,
    DICTIONARY_PLACES,
    DICTIONARY_PEOPLE,
    DICTIONARY_RACES,
    DICTIONARY_MISCELLANEOUS,
    DICTIONARY_CATEGORY_COUNT
};

/**
 * @brief Create the list window for a menu controller.
 * @param owner Controller that owns the window.
 */
FieldDictionaryListWindow::FieldDictionaryListWindow(FieldMainMenu* owner)
{
    FieldMenuListState::marker_tracks = 1;
    controller = 0;
    controller = owner;
    name_x = 0.0f;
    panel = 0;

    for (s32 i = 0; i < 14; i++)
    {
        descriptions[i] = 0;
    }

    // TODO: The game builds and destroys an unused FieldMenuListWindow temporary here; I don't know why.
    FieldMenuListWindow();
    runtime_values = 0;
    row_count = 0;
    category = 0;

    for (s32 i = 0; i < DICTIONARY_CATEGORY_COUNT; i++)
    {
        saved_start[i] = 0;
        saved_selected[i] = 0;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", step_category__29FieldDictionaryCategoryWindowFUs);

void func_001F1500(void* object)
{
    func_001F1380(object, 1);
}

void func_001F1520(void* object)
{
    func_001F1380(object, 0);
}

/**
 * Dictionary category window: New Terms and the four term categories, filling the term list; vtable D_1542D0 in main
 * data. Partial.
 */
class FieldDictionaryCategoryWindow : public FieldMenuWindow
{
public:
    /**
     * @brief Create the category window for a menu controller.
     * @param owner Controller that owns the window.
     */
    FieldDictionaryCategoryWindow(FieldMainMenu* owner)
    {
        selector = 0;
        marker = 0;
        count = 0;
        controller = owner;
        runtime_values = 0;
    }

    /** @brief Destroy the window. */
    virtual ~FieldDictionaryCategoryWindow();

    /** @brief Step the category selector back. */
    virtual void on_up_repeat();

    /** @brief Step the category selector forward. */
    virtual void on_down_repeat();

    virtual u8 on_confirm();

    /**
     * @brief Close the window and hand focus back to its parent.
     * @return Always 2.
     */
    virtual u8 on_cancel();

    /**
     * @brief Create the category panel, its rows, the selector and the marker.
     * @param slot Resource slot for the text.
     * @return One when the resident entry is present, or zero otherwise.
     */
    virtual s32 create_widgets(u32 slot);

    /**
     * @brief Step the category selector and refill the list window for the new category.
     * @param direction Direction passed to the selector.
     */
    void step_category(u16 direction);

    /**
     * @brief Fill the controller's term list with the new terms, or with the unlocked terms of one category.
     * @param category Zero for New Terms, 1 to 4 for a category table.
     * @return Number of terms in the list.
     */
    u16 collect_terms(u16 category);

    FieldSelectionWidget* selector;
    FieldTextUnderline* marker;
    u16 count;
    u8 unkb2[2];
    FieldRuntimeValues* runtime_values;
    FieldMainMenu* controller;
};


/**
 * @brief Close the window and hand focus back to its parent.
 * @return Always 2.
 */
u8 FieldDictionaryCategoryWindow::on_cancel()
{
    set_visible(0);
    FieldMenuWindow* parent = static_cast<FieldMenuWindow*>(get_parent_window());

    if (parent != 0)
    {
        parent->on_focus_returned();
        g_menu_runtime->manager->controller->set_focus_window(parent);
    }

    return 2;
}

/**
 * @brief Collect the selected category's term codes and store their count in the list window.
 * @param window Category window.
 */
static inline void fill_list(FieldDictionaryCategoryWindow* window)
{
    u16 category = window->selector->get_selection();
    memset(window->controller->term_codes, 0, sizeof(window->controller->term_codes));
    u16 count = window->collect_terms(category);
    FieldDictionaryListWindow* list = static_cast<FieldDictionaryListWindow*>(window->get_next_window());

    if (list != 0)
    {
        list->list_entry_count = count;
    }
}

/**
 * @brief Fill and show the term list for the selected category and give it the input.
 * @return One, or zero without a controller.
 */
u8 FieldDictionaryCategoryWindow::on_confirm()
{
    if (controller == 0)
    {
        return 0;
    }

    set_visible(0);
    u16 selected = selector->get_selection();
    FieldDictionaryListWindow* list = static_cast<FieldDictionaryListWindow*>(get_next_window());
    fill_list(this);
    list->show_category(selected);
    list->set_list_visible(1, 1);
    list->set_input_active(1);
    g_menu_runtime->manager->controller->set_focus_window(list);
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F16F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F19D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F1E10);

/**
 * Card choice window: Save or Load, with Save greyed out where the game can't be saved; vtable D_1544D0 in main data.
 * Partial.
 */
class FieldCardChoiceWindow : public FieldMenuWindow
{
public:
    /** @brief Create the window with nothing selected, no widgets, at the origin. */
    FieldCardChoiceWindow()
    {
        selected = -1;
        origin.x = 0.0f;
        origin.y = 0.0f;
        grid = 0;
        cursor = 0;
        marker = 0;
        selected_width = 0.0f;
    }

    /** @brief Destroy the window. */
    virtual ~FieldCardChoiceWindow();

    /**
     * @brief Set the position the window opens from.
     * @param x Horizontal position.
     * @param y Vertical position.
     */
    void set_origin(float x, float y)
    {
        origin.x = x;
        origin.y = y;
    }

    /** @brief While this is the current window, settle the cursor and follow the grid selection. */
    virtual void update();

    /** @brief Move the selection up, unless saving isn't allowed and Load is the only choice. */
    virtual void on_up_repeat();

    /** @brief Move the selection down, unless saving isn't allowed and Load is the only choice. */
    virtual void on_down_repeat();

    /**
     * @brief Confirm the selected choice unless the system is marked as tampered.
     * @return One.
     */
    virtual u8 on_confirm();

    /**
     * @brief Hide this window, restore its parent and queue this window for removal.
     * @return Two.
     */
    virtual u8 on_cancel();

    /**
     * @brief Tint every choice and remember the selected choice's width.
     * @param selected Selected choice index.
     */
    void update_choices(s32 selected);

    /**
     * @brief Create the four resource displays of the choice window.
     * @return One after creating them, or zero when an allocation fails.
     */
    s32 create_resource_displays();

    /**
     * @brief Create the choice panel, its two labels, the marker, the grid and the cursor.
     * @param slot Resource slot for the text.
     * @return One after creating the displays, or zero when an allocation fails.
     */
    virtual s32 create_widgets(u32 slot);

    FieldGridSelector* grid;
    FieldGridSelector* cursor;
    s16 selected;
    u8 unkb2[2];
    LibPoint2 origin;
    float selected_width;
    FieldGridUnderline* marker;
};


FieldCardChoiceWindow::~FieldCardChoiceWindow()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F1EE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F1FC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F20A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F2180);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F22F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F2440);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F25B0);

FieldDictionaryCategoryWindow::~FieldDictionaryCategoryWindow()
{
}

/** Tactics choice window: Tactics, Replace or Formation; vtable D_1543D0 in main data. Partial. */

class FieldTacticsChoiceWindow : public FieldMenuWindow
{
public:
    /** @brief Create the window with no widgets at the origin. */
    FieldTacticsChoiceWindow()
    {
        grid = 0;
        cursor = 0;
        origin.x = 0.0f;
        origin.y = 0.0f;
    }

    /** @brief Destroy the window. */
    virtual ~FieldTacticsChoiceWindow();

    /**
     * @brief Set the position the window opens from.
     * @param x Horizontal position.
     * @param y Vertical position.
     */
    void set_origin(float x, float y)
    {
        origin.x = x;
        origin.y = y;
    }

    /** @brief While this is the current window, park the cursor once it has arrived. */
    virtual void update();

    /** @brief Move the selection up and highlight the selected choice. */
    virtual void on_up_repeat();

    /** @brief Move the selection down and highlight the selected choice. */
    virtual void on_down_repeat();

    /**
     * @brief Open the tactics menu at the selected page.
     * @return Always 1.
     */
    virtual u8 on_confirm();

    /**
     * @brief Close the window and hand focus back to its parent.
     * @return Always 2.
     */
    virtual u8 on_cancel();

    /**
     * @brief Create the option panel, its three labels, the grid, the cursor and the marker.
     * @param slot Resource slot for the text.
     * @return One after creating the displays, or zero when an allocation fails.
     */
    virtual s32 create_widgets(u32 slot);

    /**
     * @brief Create the three resource displays down the window's left edge.
     * @return One after creating them, or zero when an allocation fails.
     */
    s32 create_resource_displays();

    FieldGridSelector* grid;
    FieldGridSelector* cursor;
    FieldGridUnderline* marker;
    LibPoint2 origin;
};


/** @brief While this is the focused window, park the cursor off screen once it has arrived. */
void FieldTacticsChoiceWindow::update()
{
    if (g_menu_runtime->manager->controller->get_focus_window() != this)
    {
        return;
    }

    if (cursor->is_moving() == false)
    {
        cursor->draws_enabled = 0;
        LibSelectionCursor* current = cursor;
        current->position.x = CURSOR_PARK_POSITION;
        current->position.y = CURSOR_PARK_POSITION;
        current->arrived = 1;
        current->geometry_dirty = 1;
    }
}

/** @brief Move the selection down and highlight the selected choice. */
void FieldTacticsChoiceWindow::on_down_repeat()
{
    if (static_cast<s16>(grid->process_direction(1)) == 1)
    {
        return;
    }

    s32 index = 0;
    s32 selected = grid->selected;
    FieldListNode* node = texts.head->next;

    for (; node != 0; node = node->next, index++)
    {
        LibTextWidget* text = static_cast<LibTextWidget*>(node->value);

        if (index == selected)
        {
            marker->move_grid_underline(index, lib_text_measure_bounds(text)->width);
            text->set_tint(MENU_TINT_HIGHLIGHT);
        }
        else
        {
            text->set_tint(MENU_TINT_NORMAL);
        }
    }
}

/** @brief Move the selection up and highlight the selected choice. */
void FieldTacticsChoiceWindow::on_up_repeat()
{
    if (static_cast<s16>(grid->process_direction(0)) == 1)
    {
        return;
    }

    s32 index = 0;
    s32 selected = grid->selected;
    FieldListNode* node = texts.head->next;

    for (; node != 0; node = node->next, index++)
    {
        LibTextWidget* text = static_cast<LibTextWidget*>(node->value);

        if (index == selected)
        {
            marker->move_grid_underline(index, lib_text_measure_bounds(text)->width);
            text->set_tint(MENU_TINT_HIGHLIGHT);
        }
        else
        {
            text->set_tint(MENU_TINT_NORMAL);
        }
    }
}
