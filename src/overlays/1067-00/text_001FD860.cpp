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
#include "overlays/1067-00/text_0028E530.h"
#include "overlays/1067-00/text_002764D0.h"
#include "overlays/1067-00/field_class_1539D0.h"
#include "overlays/1067-00/field_class_15B130.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/vector_inlines.h"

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



extern "C" void func_001FF5A0(void*, u32, u32);

extern "C" void func_001FF7F0(FieldFlaggedPointerA0*, u32);

union FieldLocalVector4
{
    u32 words[4];
    FieldLocalQword packed;
};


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

/** Display callback at vtable D_150C30, held in the field context's slot 0x5C. */
class FieldClass150C30 : public FieldClass1DD400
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
    virtual void func_001DDB30(void* arg);

    u32 unk04;
    u32 offset;
    u32 packet;
};

FieldClass150BF0::~FieldClass150BF0()
{
}

/**
 * @brief Apply and store the script setting for each listed object with type bit 0x40000.
 * @param cursor Script operands.
 * @return Always one.
 */
extern "C" s32 func_001FDBF0(FieldScriptCursorU32* cursor)
{
    FieldClass150060* head = (FieldClass150060*)g_field_context_ref->context->unk04;
    FieldClass150060* current = head;

    while (true)
    {
        current = current->unk08;

        if (head == current)
        {
            break;
        }

        FieldClass150F90* object = static_cast<FieldClass150F90*>(current);

        if (object->unk78 & 0x40000)
        {
            object->func_00204370((*cursor->current & 1) != 0, 1);
        }
    }

    return 1;
}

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

/**
 * @brief Replace the field context's display callback with one for the next two script words.
 * @param cursor Script cursor holding the packet word and offset.
 * @return Always one.
 */
extern "C" s32 func_001FDD30(FieldScriptCursorU32* cursor)
{
    FieldClass150C30* callback = new FieldClass150C30;

    if (callback == 0)
    {
        return 1;
    }

    u32 packet = *cursor->current++;
    callback->offset = *cursor->current;
    callback->packet = packet;
    ResidentContext* context = g_field_context_ref->context;
    ::operator delete(context->unk5c);
    context->unk5c = 0;
    g_field_context_ref->context->unk5c = callback;
    return 1;
}

/**
 * @brief Open the event-skip window when the player may act and event skipping is enabled.
 * @param object Script object; its wait time is set.
 * @return Zero while the player may not act, otherwise one.
 */
extern "C" s32 func_001FDDE0(FieldClass1516A0* object)
{
    if (!static_cast<FieldClass152350*>(g_field_context_ref->context->unk18)->func_00204420())
    {
        object->number = 1.0f;
        return 0;
    }

    if (!((LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), 1))->event_skip)
    {
        object->unk424 = 0;
    }
    else
    {
        object->unk5d4 = new (0) FieldClass157160;
        g_update_list->append_node(object->unk5d4, -1);
        object->number = 10.0f;
    }

    return 1;
}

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

/**
 * @brief Start a FieldClass155540 loader and register it for updates once it starts.
 * @param object Script cursor; its wait time is set.
 * @return Always one.
 */
extern "C" s32 func_001FDF20(FieldScriptCursorU32* object)
{
    FieldClass155540* loader = new (0) FieldClass155540;

    if (func_00278760(loader, 0, 0, 0, 50.0f))
    {
        g_update_list->append_node(loader, -1);
    }

    object->unk14 = 1.0f;
    return 1;
}

/**
 * @brief Create a FieldClass15B130 actor at the given position and rotation.
 * @param cursor Script cursor: three position floats, four rotation floats and, with eight operands, flags.
 * @param count Number of operands supplied.
 * @return Always 1.
 */
extern "C" s32 func_001FE010(FieldScriptCursorU32* cursor, u32 count)
{
    FieldClass15B130* actor = new FieldClass15B130;

    if (actor == 0)
    {
        return 1;
    }

    actor->unk70 = 0x7FFFFFFF;
    actor->unk74 = 0xF80C;
    actor->unk3ac = 0xF80C;
    actor->unk3b0 = 0xF80C;
    actor->unk204 |= 8;

    if (!actor->func_00204A10(0xF80C))
    {
        return 1;
    }

    FieldVec4A position;
    FieldVec4A rotation;
    u32 flags = 0;
    position.x = *(float*)cursor->current++;
    position.y = *(float*)cursor->current++;
    position.z = *(float*)cursor->current++;
    rotation.x = *(float*)cursor->current++;
    rotation.y = *(float*)cursor->current++;
    rotation.z = *(float*)cursor->current++;
    rotation.w = *(float*)cursor->current++;

    if (count > 7)
    {
        flags = *cursor->current++;
    }

    actor->func_00205710(&position);
    actor->unk30 = rotation;

    if (flags & 1)
    {
        func_00203E20(reinterpret_cast<FieldItemOwner*>(actor), true);
    }
    else
    {
        func_00203E20(reinterpret_cast<FieldItemOwner*>(actor), false);
    }

    ((LibUpdateList*)g_field_context_ref->context->unk04)->append_node(actor, -1);
    return 1;
}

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

/**
 * @brief Create a named actor unless the actor it replaces is still fading out.
 * @param cursor Script cursor: key, heading (degrees) and name id, two words, a position, a word and the flags, then
 *        an optional word when flag bit 3 is set.
 * @return Zero while the previous actor is waiting, otherwise one.
 */
extern "C" s32 func_001FE3A0(FieldScriptCursorU32* cursor)
{
    u32 key = *cursor->current++;
    s32 name = ((*cursor->current >> 16) & 0xFF) + 0xF800;
    FieldClass150F90* previous = (FieldClass150F90*)func_001DDF50((FieldFlaggedListObject*)g_field_context_ref->context->unk04, name);

    if (previous && !(previous->unk90 <= 0.0f))
    {
        cursor->unk14 = 1.0f;
        return 0;
    }

    FieldClass1539D0* actor = new FieldClass1539D0;
    float heading = 6.2831855f * ((float)*(s16*)cursor->current++ / 360.0f);
    u32 first = *cursor->current++;
    s32 second = *cursor->current++;
    FieldVec4A position;
    position.x = (float)(s32)*cursor->current++;
    position.y = (float)(s32)*cursor->current++;
    position.z = (float)(s32)*cursor->current++;
    u32 third = *cursor->current++;
    u32 flags = *cursor->current++;
    u32 extra = 0;

    if (flags & 8)
    {
        extra = *cursor->current;
    }

    actor->unk5a8 = first;
    actor->unk5b4 = third;
    actor->unk5b8 = second;
    actor->unk5ac = flags;
    actor->unk5b0 = extra;
    actor->unk70 = key;

    if (!actor->func_00204A10(name))
    {
        delete actor;
        cursor->unk14 = 1.0f;
        return 1;
    }

    actor->func_00205710(&position);
    func_00227610(actor, heading, 0.0f);

    if (!func_002CAE30())
    {
        cursor->unk14 = 1.0f;
        return 1;
    }

    ((LibUpdateList*)g_field_context_ref->context->unk04)->append_node(actor, -1);
    return 1;
}

// TODO: The actor destructors are out of line in other units but inlined into the named actor's destructor here,
// so they are only inline in this unit.
/** @brief Destroy the object. */
inline FieldClass15AC40::~FieldClass15AC40()
{
}

/** @brief Release the update-list helper and the held pair, then destroy the actor. */
inline FieldClass153400::~FieldClass153400()
{
    if (unk588 != 0)
    {
        lib_object_detach_owner(unk588);
        unk588->func_001DD7B0();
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
extern "C" void func_001FE7A0(void* object)
{
    lib_object_detach_owner(object);
    resident_enqueue_object(g_resident_release_queues, object);
}

/** @brief Destroy the named actor. */
FieldClass1539D0::~FieldClass1539D0()
{
}

/**
 * @brief Start pad vibration from the script operands.
 * @param cursor Script cursor holding the motor word, the duration and an optional ramp duration.
 * @param count Argument count; a third argument sets the ramp duration.
 * @return Always one.
 */
extern "C" s32 func_001FE8B0(FieldScriptCursorU32* cursor, u32 count)
{
    bool small_motor = *(u8*)cursor->current != 0;
    u8 large_motor = *cursor->current++ >> 8;
    float duration = *(s32*)cursor->current++;
    float ramp = 0.0f;

    if (count > 2)
    {
        ramp = *cursor->current;
    }

    func_0020F110((ResidentContextObject38*)cursor, small_motor, large_motor, duration, ramp);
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
 * @param script Script receiver.
 * @param count Argument count; a fifth and sixth argument set the last two transition values.
 * @return Always one.
 */
extern "C" s32 func_001FE9F0(FieldClass1516A0* script, u32 count)
{
    float y = 0.0f;
    float z = y;
    u32 first = *script->current++;
    u32 second = *script->current++;
    float x = *script->current++;
    u32 word = *script->current;
    s8 mode = word & 0xFF;
    s32 fifth = (s8)((word >> 8) & 0xFF);
    u32 kind = (word >> 16) & 0xFF;
    u32 sixth = (*script->current++ >> 24) & 0xFF;

    if (count > 4)
    {
        const float* extra = (const float*)script->current;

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

    func_0020F230(script, kind, first, second, mode, fifth, sixth, x, y, z);

    if (mode == 3)
    {
        script->number = 8.0f;
    }

    return 1;
}

/**
 * @brief Skip a packet aimed at an object kind-2 lookup can't find, and mark packet mode 3, before passing it on.
 * @param offset Display offset.
 * @param packet Packet word: mode in bits 0-7, kind in bits 8-15, object key in bits 16-31.
 */
void FieldClass1516A0::func_0021DC60(u32 offset, u32 packet)
{
    switch ((packet >> 8) & 0xFF)
    {
    case 2:
        u32 key = (packet >> 16) & 0xFFFF;

        if (func_001DEE30((FieldFlaggedListObject*)g_field_context_ref->context->unk04,
                          key == 0xFFFF ? (unk420 >> 16) & 0xFFFF : key, 2) == 0)
        {
            return;
        }
    }

    if ((packet & 0xFF) == 3)
    {
        unk5d8 |= 1;
    }

    FieldClass151D40::func_0021DC60(offset, packet);
}

/**
 * @brief Return from a script call; leaving a mode-3 call refreshes the caller's object and the focus.
 * @param script Script receiver.
 * @param count Number of command operand words.
 * @return The base command's result.
 */
extern "C" u8 func_001FEC10(FieldClass1516A0* script, u32 count)
{
    u32 call = script->unk420;
    u8 result = func_0021DE70((FieldScriptObject151D40*)script, count);

    if ((call & 0xFF) == 3 && (u8)script->unk420 != 3)
    {
        script->unk5d8 &= ~1;
        FieldClass152430* object = (FieldClass152430*)func_001DEE30(
            (FieldFlaggedListObject*)g_field_context_ref->context->unk04, (call >> 16) & 0xFFFF, 2);

        if (object != 0)
        {
            object->func_001FED00();
        }

        static_cast<FieldClass152430*>(g_field_context_ref->context->unk18)->func_001FED00();
    }

    return result;
}

void func_001FECE0(u8* object)
{
    *(u32*)(object + 0x204) &= ~0x40u;
}

/** @brief Clear bit 0x40 of the flags at 0x204. */
void FieldClass152430::func_001FED00()
{
    unk204 &= ~0x40u;
}

/**
 * @brief Pass the callback's offset and packet word to the field display.
 * @param arg Unused.
 */
void FieldClass150C30::func_001DDB30(void* arg)
{
    reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38)->func_0021DC60(offset, packet);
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

/**
 * @brief Replace the script's fade label with a new one showing a text of the script's text slot.
 * @param object Script; the next two words are the style (corner bits, then the frame color) and the text key.
 * @return Always 1.
 */
// TODO: The game calls LibClass1746D0's constructor out of line here but inlines its members' constructors in
// that copy, which only comes out with the depth held to one level.
#pragma push
#pragma inline_depth(1)
extern "C" s32 func_001FEE30(FieldClass1516A0* object)
{
    u32 style = *object->current++;
    u32 key = *object->current;

    if (object->unk550 == 0)
    {
        return 1;
    }

    if (object->unk5c8 != 0)
    {
        object->unk5c8->destroy();
        object->unk5c8 = 0;
    }

    object->unk5c8 = new (0) FieldClass150C40;
    static_cast<LibClass1746D0*>(object->unk5c8)->init(style & 0xFF, (style >> 8) & 0xFF, object->unk550, key);
    lib_queue_display_object(g_field_runtime, object->unk5c8);
    return 1;
}
#pragma pop

inline LibClass174790::~LibClass174790()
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

// TODO: Lib keeps this destructor out of line; this unit inlines it into the field label's destructor.
/** @brief Destroy the text, the frame and the container. */
inline LibClass1746D0::~LibClass1746D0()
{
}

/** @brief Clear the field script's pointer to this label. */
FieldClass150C40::~FieldClass150C40()
{
    FieldClass1516A0* script = reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38);

    if (script != 0)
    {
        script->unk5c8 = 0;
    }
}
