#include "include_asm.h"
#include "overlays/1067-00/text_001FD860.h"
#include "overlays/1067-00/text_001ED7E0.h"
#include "overlays/1067-00/text_002AE9E0.h"
#include "overlays/1067-00/text_002541F0.h"
#include "overlays/1067-00/text_00212560.h"
#include "overlays/1067-00/text_0020E4B0.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "overlays/1067-00/field_shapes.h"
#include "main/resident_data.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/quad_widget.h"

struct FieldScriptCursorU32
{
    u8 unk00[0x14];
    float unk14;
    u8 unk18[0x530];
    u32* current;
};

/** Script cursor whose next argument is a float. */
struct FieldScriptCursorF32
{
    u8 pad[0x548];
    float* current;
};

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

typedef unsigned __int128 FieldLocalQword;

extern "C" s32 func_0022A160(void*);

extern "C" void func_00208C30(void*);

extern "C" void func_00209160(void*, void*, u32);

extern "C" void func_001FF5A0(void*, u32, u32);

extern "C" void func_001FF7F0(FieldFlaggedPointerA0*, u32);

union FieldLocalVector4
{
    u32 words[4];
    FieldLocalQword packed;
};

extern "C" void func_00228DD0(FieldTransform*);

extern "C" bool func_00227280(FieldState3BA*);

struct FieldSlot { u8 pad[0x20]; FieldLocalQword unk20; };
struct FieldState704 { u8 pad[0x704]; u32 unk704; };
struct FieldState79C { u8 pad[0x79C]; u8 unk79c; };
struct FieldState794 { u8 pad[0x794]; u8 unk794; };
struct FieldState570 { u8 pad[0x570]; u8 unk570; };
struct FieldNested634 { u8 pad[0x634]; u32 unk634; };
struct FieldOuter870 { u8 pad[0x838]; FieldNested634* unk838; u8 pad83c[0x34]; void* unk870; };
struct FieldFlagTarget { u8 pad[0x6A]; u16 flags; };
struct FieldItem10 {
    FieldFlagTarget* target;
    u8 pad04[8];
    u8 unk0_1 : 2;
    u8 unk2 : 1;
    u8 unk3_7 : 5;
    u8 pad0d[3];
};
struct FieldListAC { u8 pad[0xA4]; FieldItem10* items; s32 count; };
struct FieldStateAD { u8 pad[0xA0]; void* unka0; u8 pad_a4[9]; u8 unkad_0 : 1; u8 unkad_rest : 7; };
struct FieldState820 { u8 pad[0x820]; void* unk820; };
struct FieldState634 { u8 pad[0x5A0]; u8 unk5a0; u8 pad5a1[0x93]; void* unk634; };
struct FieldState2C { u8 pad[0x1C]; u32 unk1c; u32 unk20; float unk24; u8 pad28[4]; u8 unk2c_0 : 1; u8 unk2c_rest : 7; };

extern "C" int func_00206280(void*);

extern "C" void func_4C9010(FieldOuter870*, void*, void*);

extern "C" void func_4A5E60(FieldState820*, void*, void*);

extern "C" void func_4D5C90(void*);

extern "C" void func_448250(FieldState634*);

struct FieldState544 { u8 pad[0x544]; float source; };
struct FieldMotion {
    FieldState544* source;
    u8 pad04[0x6C];
    u32 flags;
    u8 pad74[0x6C];
    float start;
    float target;
    float duration;
    float step;
};
struct FieldMotion2 {
    u8 pad00[0x70]; u32 flags;
    u8 pad74[0x84]; float current;
    u8 padFC[0xC]; float fallback;
    u8 pad10C[0x14]; float duration;
    float change;
    float target;
};
struct FieldMotion3 {
    u8 pad00[0x70]; u32 flags;
    float duration;
    float change;
    float target;
    u8 pad80[0x74]; float current;
    u8 padF8[0xC]; float fallback;
};
struct FieldMotion4 {
    u8 pad00[0x70]; u32 flags;
    u8 pad74[0x3C]; float current;
    float previous;
    u8 padB8[4]; float duration;
    float change;
    float target;
};

struct FieldCallbackBase { u8 pad[0xC]; };
class FieldCallbackObject : FieldCallbackBase
{
public:
    virtual void action(s32);

    virtual void finish();
};

extern "C" void func_00205260(FieldCallbackState*);

extern "C" void func_00204E40(FieldCallbackState*);

extern "C" void* func_00204A10(void*);

extern "C" void func_45B0E0(void*, void*, bool);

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

/** Partial FieldClass1507A0 object with vtable D_150BF0 in main data. */
class FieldClass150BF0 : public FieldClass1507A0
{
public:
    /** @brief Destroy the object. */
    virtual ~FieldClass150BF0();
};

FieldClass150BF0::~FieldClass150BF0()
{
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_001FD860", func_001FDBF0);

s32 func_001FDC90(FieldScriptCursorU32* object)
{
    bool low_bit = (*object->current & 1) != 0;
    ((FieldContextBit4*)g_field_context_ref->context)->unkde_4 = !low_bit;
    return 1;
}

s32 func_001FDCD0(FieldScriptCursorU32* object)
{
    u32 second;
    u32* words = object->current;
    second = words[1];
    u32 first = words[0];
    ResidentContextObject52* target = g_field_context_ref->context->unk44;
    target->unk40 = first;
    target->unk3c = second;
    return 1;
}

s32 func_001FDD00(FieldScriptCursorU32* object)
{
    u32 second;
    u32* words = object->current;
    second = words[1];
    ResidentContextObject52* target = g_field_context_ref->context->unk44;
    u32 first = words[0];
    target->unk38 = first;
    target->unk34 = second;
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_001FD860", func_001FDD30);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_001FD860", func_001FDDE0);

/**
 * @brief Set the field focus's two positive limits from the next two script floats.
 * @param object Receiver containing the current script argument pointer.
 * @return Always 1.
 */
extern "C" s32 func_001FDEC0(FieldScriptCursorF32* object)
{
    float first = *object->current++;
    float second = *object->current;
    FieldClass152350* focus = static_cast<FieldClass152350*>(g_field_context_ref->context->unk18);

    if (first > 0.0f)
    {
        focus->unk630 = first;
    }

    if (second > 0.0f)
    {
        focus->unk634 = second;
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_001FD860", func_001FDF20);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_001FD860", func_001FE010);

s32 func_001FE230(FieldScriptCursorU32* object)
{
    ((FieldContextDE*)g_field_context_ref->context)->unkde_5 = *object->current != 0;
    return 1;
}

/**
 * @brief Move the camera to the next two script words, at an optional speed.
 * @param object Receiver containing the script argument pointer and wait time.
 * @param count Argument count; a third argument replaces the default speed of 20.
 * @return Always 1.
 */
s32 func_001FE270(FieldScriptCursorU32* object, u32 count)
{
    u32 first = *object->current++;
    u32 second = *object->current++;
    float speed = 20.0f;

    if (count > 2)
    {
        speed = (float)*(s32*)object->current;
    }

    func_00254230(g_field_context_ref->context->unk44, first, second, speed);
    object->unk14 = 1.0f;
    return 1;
}

/**
 * @brief Set the display blend alpha from the current script float.
 * @param object Receiver containing the current script argument pointer.
 * @return Always 1.
 */
s32 func_001FE2F0(FieldScriptCursorF32* object)
{
    field_set_display_blend(g_field_context_ref->context, *object->current);
    return 1;
}

/**
 * @brief Set the field time scale from the current script float and reapply the time step.
 * @param object Receiver containing the current script argument pointer.
 * @return Always 1.
 */
s32 func_001FE320(FieldScriptCursorF32* object)
{
    g_field_context_ref->context->time_scale = *object->current;
    field_update_time_step(g_field_context_ref->context, 0.0f);
    return 1;
}

/**
 * @brief Set the camera's first flag bit from the current script word.
 * @param object Receiver containing the current script word pointer.
 * @return Always 1.
 */
s32 func_001FE360(FieldScriptCursorU32* object)
{
    ResidentContextObject52* camera = g_field_context_ref->context->unk44;
    s32 low_bit = (*object->current & 1) != 0;
    camera->unk51_0 = low_bit ? 1 : 0;
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_001FD860", func_001FE3A0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_001FD860", func_001FE6D0);

/**
 * @brief Detach the object and add it to the resident release queue.
 * @param object Object to release.
 */
extern "C" void func_001FE7A0(void* object)
{
    lib_object_detach_owner(object);
    resident_enqueue_object(g_resident_release_queues, object);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_001FD860", func_001FE7D0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_001FD860", func_001FE8B0);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_001FD860", func_001FE9F0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_001FD860", func_001FEB50);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_001FD860", func_001FEC10);

void func_001FECE0(u8* object)
{
    *(u32*)(object + 0x204) &= ~0x40u;
}

void func_001FED00(u8* object)
{
    *(u32*)(object + 0x204) &= ~0x40u;
}

/** Partial update callback holding a display offset and packet word. */
struct FieldDisplayCallback150C10
{
    u8 unk00[8];
    u32 offset;
    u32 packet;
};

/**
 * @brief Pass the callback's offset and packet word to the field display.
 * @param callback Update callback.
 */
extern "C" void func_001FED20(FieldDisplayCallback150C10* callback)
{
    reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38)->func_0021DC60(callback->offset, callback->packet);
}

/**
 * @brief Move the camera to mode 12 at speed 8.
 * @param object Script command receiver; unused.
 * @return Always 1.
 */
extern "C" s32 func_001FED60(FieldScriptCursorU32* object)
{
    func_00254230(g_field_context_ref->context->unk44, 12, 0, 8.0f);
    return 1;
}

/**
 * @brief Move the camera to mode 11 with the current script word, at speed 8.
 * @param object Receiver containing the script argument pointer and wait time.
 * @return Always 1.
 */
extern "C" s32 func_001FEDA0(FieldScriptCursorU32* object)
{
    func_00254230(g_field_context_ref->context->unk44, 11, *object->current, 8.0f);
    object->unk14 = 1.0f;
    return 1;
}

/**
 * @brief Release the field object's Lib container.
 * @param owner Field object owning the container.
 */
void func_001FEDF0(FieldClass1516A0* owner)
{
    if (owner->unk5c8 != 0)
    {
        owner->unk5c8->destroy();
        owner->unk5c8 = 0;
    }
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_001FD860", func_001FEE30);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_001FD860", func_001FEF40);

LibClass174790::~LibClass174790()
{
}

/**
 * @brief Run the base message-window command unless message windows are blocked.
 * @param script Script receiver.
 * @param count Number of command operand words.
 * @return 1 while blocked, otherwise the base command's result.
 */
extern "C" s32 func_001FF0D0(FieldClass151D40* script, u32 count)
{
    if (g_field_context_ref->context->unkdf_2)
    {
        return 1;
    }

    return script->FieldClass151D40::func_slot394(count);
}

void func_001FF110(u8* object)
{
    object[0x60] = object[0xA8];
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_001FD860", func_001FF120);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_001FD860", func_001FF220);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_001FD860", func_001FF230);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_001FD860", func_001FF240);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_001FD860", func_001FF250);
