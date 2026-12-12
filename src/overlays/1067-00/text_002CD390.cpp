#include "include_asm.h"
#include "overlays/1067-00/text_002CD390.h"
#include "overlays/1067-00/text_0023B1D0.h"
#include "overlays/1067-00/text_0020E4B0.h"
#include "main/resident_data.h"
#include "overlays/1067-00/text_002541F0.h"
#include "overlays/1067-00/text_marker.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/text_widget.h"
#include "overlays/lib/moving_widget.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/1067-00/text_002180F0.h"

extern "C" void func_420D20(ItemCreationClass172870* object, u32 color);

extern "C" s32 func_002CF190(FieldCountedList* list, void** object);

extern "C" s32 func_002CEFA0(FieldCountedList* list, void** object);

extern "C" bool func_002CDB20(FieldClass15AE60* object);

extern "C" void func_002CE010(FieldClass15AE60* object);

struct FieldListInputFlags
{
    u16 unk00;
    u16 unk02;
};
struct FieldListInputRuntime
{
    u8 pad00[0x554];
    FieldListInputFlags* flags;
    u8 pad558[0x9A];
    u16 mask;
};


/** Partial receiver with a float at 0x14 and a state bit at 0x604. */
struct FieldStateCD390
{
    u8 pad00[0x14];
    float value;
    u8 pad18[0x5EC];
    u8 enabled : 1;
    u8 other : 7;
};


struct FieldTable14
{
    u8 pad[0x14];
    u8* entries;
};

struct FieldGrid20
{
    u8 pad[0x10];
    u32 rows;
    u8 pad14[0xC];
    u8* entries;
};

struct FieldWord1C
{
    u8 pad[0x1C];
    u32 value;
};

struct FieldWord0C
{
    u8 pad[0xC];
    u32 value;
};

struct FieldWord10
{
    u8 pad[0x10];
    u32 value;
};

struct FieldWord14
{
    u8 pad[0x14];
    u32 value;
};

struct FieldFlags1C
{
    u8 pad[0x1C];
    u32 flags;
};

struct FieldByteCB
{
    u8 pad[0xCB];
    u8 value;
};

struct FieldBytePtr10
{
    u8 pad[0x10];
    FieldByteCB* target;
};

struct FieldBitFlags1C
{
    u8 pad[0x1C];
    u8 active : 1;
    u8 reserved : 7;
};

struct FieldInputBlock
{
    u8 pad[0x2C];
    const u8* data;
    s32 count;
    u8 unk34;
};

struct FieldEntry90
{
    u8 data[0x90];
};

struct FieldCollection90
{
    u8 pad[0x14];
    FieldEntry90* entries;
};

struct FieldCell40
{
    u8 data[0x40];
};

struct FieldGrid40
{
    u8 pad[0x10];
    s32 width;
    u8 pad14[0xC];
    FieldCell40* cells;
};

struct FieldSignedWord1C
{
    u8 pad[0x1C];
    s32 value;
};

struct FieldSignedWord0C
{
    u8 pad[0xC];
    s32 value;
};

struct FieldSignedWord10
{
    u8 pad[0x10];
    s32 value;
};

struct FieldPointer14
{
    u8 pad[0x14];
    void* value;
};

struct FieldState100
{
    u8 pad[0x3B];
    u8 unk3b;
    u8 pad3c[0x34];
    s32 unk70;
    u8 pad74[0x44];
    s32 unkB8;
    u8 padBC[0x44];
    s32 unk100;
};

struct FieldFloat2C
{
    u8 pad[0x2C];
    float value;
};

struct FieldEntry50
{
    u8 data[0x50];
};

struct FieldCollection50
{
    u8 pad[0x14];
    FieldEntry50* entries;
};


extern "C" void func_4C74E0(FieldState100* state);

extern "C" void func_462320(FieldState100* state, s32, s32);

struct FieldWord28
{
    u8 pad[0x28];
    u32 value;
};

struct FieldInputState
{
    u8 pad[0x2C];
    u8* input;
    u32 unk30;
    u8 mode;
};

struct FieldCollection
{
    u8 pad00[0xC];
    s32 unk0C;
    s32 unk10;
    char* unk14;
    u8 pad18[4];
    s32 unk1C;
    char* unk20;
};

struct FieldThing
{
    u8 pad00[0x45];
    s8 unk45;
};

struct FieldPair
{
    u8 pad00[0x40];
    FieldThing* first;
    FieldThing* second;
    u8 pad48[5];
    u8 flag0 : 1;
    u8 flag1 : 1;
    u8 flag2 : 1;
    u8 flag3 : 1;
    u8 flag4 : 1;
    u8 flag5 : 1;
    u8 flag6 : 1;
    u8 flag7 : 1;
};

struct FieldMotion
{
    u8 pad00[0x28];
    s32 unk28;
    u8 pad2C[4];
    float unk30;
    u8 pad34[8];
    s16 unk3C;
    s16 unk3E;
    u8 unk40;
    u8 unk41;
    u8 pad42[4];
    u8 unk46;
    u8 flag0 : 1;
    u8 flag1 : 1;
    u8 flag2 : 1;
    u8 flag3 : 1;
    u8 flag4 : 1;
    u8 flag5 : 1;
    u8 flag6 : 1;
    u8 flag7 : 1;
};

struct FieldNode
{
    u8 pad00[8];
    FieldNode* next;
    u8 pad0C[0x10];
    u32 flags;
    u8 pad20[0x44];
    u8 unk64;
};

struct FieldList
{
    u8 pad00[0x20];
    FieldNode sentinel;
    u8 pad88[0x9E];
    u8 unk126;
};

struct FieldState28
{
    u8 pad00[0x28];
    s32 unk28;
};

struct FieldSelector
{
    u8 pad00[0x2C];
    const u8* unk2C;
    void* unk30;
    u8 unk34;
};
extern "C" s8 D_30EAFC[];

extern "C" s32 func_002CD390(FieldStateCD390* object)
{
    if (object->enabled)
    {
        object->value = 1.0f;
        return 0;
    }

    return 1;
}

/** One-shot callback that clears the script flags at 0x4C8 (when it set it) and 0x604, then deletes itself. */
class FieldClass15AD30 : public FieldClass1DD400
{
public:
    /**
     * @brief Clear the flags set when the object was created, then delete this object.
     * @param arg Unused.
     */
    /** @brief Take the script's message flags, remembering whether the hold flag at 0x4C8 was free. */
    FieldClass15AD30()
    {
        restore = !reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38)->unk4c8_0;

        if (restore)
        {
            reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38)->unk4c8_0 = 1;
        }

        reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38)->unk604_0 = 1;
    }

    virtual void func_001DDB30(void* arg);

    u8 restore : 1;
};

/**
 * @brief Clear the flags set when the object was created, then delete this object.
 * @param arg Unused.
 */
void FieldClass15AD30::func_001DDB30(void* arg)
{
    if (restore)
    {
        reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38)->unk4c8_0 = 0;
    }

    reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38)->unk604_0 = 0;
    delete this;
}

/**
 * @brief Load the script's text resource slot unless it is already loaded.
 * @param script Script that owns the slot.
 */
static inline void load_text_slot(FieldClass1516A0* script)
{
    if ((s32)script->unk550 > 0)
    {
        return;
    }

    if (static_cast<u32*>(script->script_data)[1])
    {
        u8* data = static_cast<u8*>(script->script_data);
        script->unk550 = lib_load_resource_slot(g_field_runtime, data + static_cast<u32*>(script->script_data)[1]);
    }
    else if (script->unk59d_3 && script->unk54c)
    {
        script->unk550 = lib_load_resource_slot(g_field_runtime, script->unk54c);
    }
}

// TODO: The game colours the window's register as if it came out of an inline helper; this one is my guess.
/**
 * @brief Allocate a message window.
 * @return The window, or null.
 */
static inline FieldClass1538D0* create_window()
{
    return new (0) FieldClass1538D0;
}

/**
 * @brief Return the field script's text resource slot, loading it first when it isn't loaded yet.
 * @return Resource slot.
 */
static inline u32 field_script_text_source()
{
    FieldClass1516A0* script = reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38);

    if ((s32)script->unk550 <= 0 && script->script_data)
    {
        load_text_slot(script);
    }

    return script->unk550;
}

/**
 * @brief Script command: open a rising message window for a text key, taking the field's message hold flag.
 * @param object Script command receiver.
 * @param count Number of argument words.
 * @return Zero when the command can't run yet, otherwise one.
 */
extern "C" s32 func_002CD440(FieldScriptObject151D40* object, u32 count)
{
    if (func_00218D30(object, count))
    {
        u32 flags = object->unk548[2];
        s32 lines = object->unk548[1];

        if (!(flags & 2) && lines > 0)
        {
            s32 key = 0;

            if (count > 3)
            {
                key = object->unk548[3];
            }

            FieldClass1538D0* window = create_window();
            FieldClass15AD30* callback = new (0) FieldClass15AD30;

            if (!window || !callback)
            {
                return 1;
            }

            s8 sound_type = (object->unk548[0] & 0x80000000) ? 0x7F : (s8)(flags >> 24);
            window->init(callback, field_script_text_source(), key, 1, sound_type, 1);
            static_cast<LibRenderer*>(g_renderer)->append_node(static_cast<LibCallbackTransform*>(window), -1);
            object->unk14 = 1.0f;
        }

        return 1;
    }

    return 0;
}

/**
 * @brief Move the camera to mode 8 with option 2 and no speed.
 * @param object Script command receiver; unused.
 * @return Always 1.
 */
extern "C" s32 func_002CD740(void* object)
{
    func_00254230(g_field_context_ref->context->unk44, 8, 2, 0.0f);
    return 1;
}

extern "C" void func_002CD780(void* object) {}

extern "C" void func_002CD790(void* object) {}

extern "C" void func_002CD7A0(void* object) {}

extern "C" void func_002CD7B0(void* object) {}

void FieldClass15AD40::func_slot5c()
{
    if (this->FieldClass15AE60::unk2c)
    {
        this->FieldClass15AE60::unk2c--;
    }

    if (this->FieldClass15AE60::unk84)
    {
        s32 active = ((FieldState23B3A0*)this->FieldClass15AE60::unk04)->unk75 != 0;
        active = active ? this->FieldClass15AE60::pad29[1] == 0 : active;

        if (active)
        {
            this->FieldClass15AE60::unk24 = this->FieldClass15AE60::unk28 + this->FieldClass15AE60::unk22 * this->FieldClass15AE60::unk26;
            FieldListInputRuntime* runtime = (FieldListInputRuntime*)g_field_runtime;
            FieldListInputFlags* flags = runtime->flags;
            u16 mask = runtime->mask;

            if (!(mask & flags->unk00) && (mask & flags->unk02))
            {
                this->FieldClass15AE60::unk24 = -1;
            }

            func_002CDB20(&static_cast<FieldClass15AE60&>(*this));
        }

        func_002CE010(&static_cast<FieldClass15AE60&>(*this));
    }
    else if (this->FieldClass15AE60::unk85)
    {
        this->refresh_rows(this->FieldClass15AE60::unk22);
        this->FieldClass15AE60::unk85 = 0;
    }
}

void FieldClass15AD40::set_selection_marker(LibDrawWidget* target, u32 color)
{
    if (!this->selection_marker)
    {
        this->selection_marker = new (0) FieldClass153170;
        func_0023B850((FieldObject23B850*)this->selection_marker, (FieldTarget23B850*)target, color);
        lib_container_attach_widget(this->FieldClass15AE70::unk10, this->selection_marker);

        if (this->FieldClass15AE60::unk3c)
        {
            this->selection_marker->unk5c = 1;
        }
    }

    if (target)
    {
        if (this->FieldClass15AE60::pad29[1] == 0 || this->FieldClass15AE60::unk3c)
        {
            this->selection_marker->visible = 1;

            if (this->FieldClass15AE60::unk3c && this->FieldClass15AE60::pad29[1] == 2 && (s8)this->FieldClass15AE60::pad29[0] > 0)
            {
                this->selection_marker->visible = 0;
            }

            func_0023B7E0((FieldObject23B950*)this->selection_marker, (FieldTarget23B850*)target);
            func_420D20(this->selection_marker, color);
            func_0023B780((FieldObject23B950*)this->selection_marker);
        }
    }
    else
    {
        this->selection_marker->visible = 0;
    }
}

extern "C" int func_002CD9E0(void* object) { return 1; }

/** @brief Release the list window and its base display lists. */
FieldClass15AD40::~FieldClass15AD40()
{
}

/** @brief Initialize the list window and its display slots. */
FieldClass15AD40::FieldClass15AD40()
{
    FieldClass15AE60::unk04 = 0;
    FieldClass15AE60::unk00 = 0;
    selection_marker = 0;
    unk88 = 0;
    FieldClass15AE60::unk2b = 0;
    FieldClass15AE60::pad30[0] = 0;
    unk84 = 0;
    unk85 = 0;
    FieldClass15AE60::unk8c = 0xFF;

    for (s32 i = 0; i <= 14; i++)
    {
        unk48[i] = 0;
    }

    FieldClass15AE70();
    FieldClass15AE60::unk3c = 0;
}

/**
 * @brief Move the list selection with the direction buttons and page with the shoulder buttons.
 * @param object List state.
 * @return True when the selection, scroll or page changed (a cursor sound is played).
 */
extern "C" bool func_002CDB20(FieldClass15AE60* object)
{
    if (object->unk18 < 2)
    {
        return false;
    }

    bool changed = false;
    bool enabled = true;

    if (object->pad30[0])
    {
        u16 first = g_field_runtime->inputs[0].unk00;
        u16 second = g_field_runtime->inputs[0].unk02;

        if (g_field_runtime->inputs[0].unk04 & 0xFF00)
        {
            enabled = false;
        }

        if (first & 0xFF00)
        {
            enabled = false;
        }

        if (second & 0xFF00)
        {
            enabled = false;
        }
    }

    s32 index = object->unk28;
    s32 scroll = 0;
    s32 page = 0;
    u16 buttons = g_field_runtime->inputs[0].unk04;

    if (buttons & 0x10)
    {
        if ((object->unk2b & 1) && enabled)
        {
            if (index < object->unk26)
            {
                scroll--;
            }
            else
            {
                index -= object->unk26;
            }
        }
    }
    else if (buttons & 0x40)
    {
        if ((object->unk2b & 2) && enabled)
        {
            if (index >= object->unk26 * (object->unk27 - 1))
            {
                scroll++;
            }
            else
            {
                index += object->unk26;
            }
        }
    }
    else if (buttons & 0x80)
    {
        if ((object->unk2b & 4) && enabled)
        {
            if (object->unk26 > 1)
            {
                if (index == 0)
                {
                    index = object->unk26 - 1;
                    scroll--;
                }
                else
                {
                    index--;
                }
            }
        }
    }
    else if (buttons & 0x20)
    {
        if ((object->unk2b & 8) && enabled)
        {
            if (object->unk26 > 1)
            {
                if (index == object->unk26 * object->unk27 - 1)
                {
                    index = object->unk26 * (object->unk27 - 1);
                    scroll++;
                }
                else
                {
                    index++;
                }
            }
        }
    }
    else if ((buttons & 0x400) && object->unk2c == 0)
    {
        object->unk2c = 4;

        if (object->unk22 > 0)
        {
            page--;
        }
        else
        {
            index = index % object->unk26;
        }
    }
    else if ((buttons & 0x800) && object->unk2c == 0)
    {
        object->unk2c = 4;

        if (object->unk22 < object->unk20)
        {
            page++;
        }
        else
        {
            index = index % object->unk26 + object->unk26 * (object->unk27 - 1);
        }
    }

    if (index != object->unk28)
    {
        object->unk28 = index;
        float duration = scroll ? 0.06666667f : 0.05f;
        ItemCreationClass175030* selector = (ItemCreationClass175030*)object->unk04;
        selector->set_move_target(object->unk08 + (float)(object->unk1a * (index % object->unk26)),
                                  object->unk0c + (float)(object->unk1c * (index / object->unk26)), duration);
        changed = true;
    }

    if ((scroll < 0 && object->unk22 > 0) || (scroll > 0 && object->unk22 < object->unk20))
    {
        object->pad29[0] = scroll;
        changed = true;
        object->pad29[1] = 1;
    }

    if (page != 0)
    {
        if (page < 0)
        {
            object->unk22 -= object->unk27;

            if (object->unk22 < 0)
            {
                object->unk22 = 0;
            }
        }
        else
        {
            object->unk22 += object->unk27;

            if (object->unk22 > object->unk20)
            {
                object->unk22 = object->unk20;
            }
        }

        object->refresh_rows(object->unk22);
        LibListIndicator* indicator = (LibListIndicator*)object->unk00;
        indicator->position = 100.0f * (object->unk14 + (float)(object->unk22 * object->unk1c)) / (float)(object->unk1e * object->unk1c);
        indicator->needs_redraw = 1;
        changed = true;
    }

    if (changed)
    {
        resident_sound_play(g_sound, 0, 0, 0, 127, 64, 0);
    }

    return changed;
}

/**
 * @brief Recompute the selected index and test the runtime input mask against two input words.
 * @param object List state.
 * @return 1 when the first word matches, 0xFFFF (index set to -1) when only the second does, otherwise 0.
 */
extern "C" u16 func_002CDFB0(FieldStateCE420* object)
{
    object->unk24 = object->unk28 + object->unk22 * object->unk26;
    FieldListInputRuntime* runtime = (FieldListInputRuntime*)g_field_runtime;
    FieldListInputFlags* flags = runtime->flags;
    u16 mask = runtime->mask;
    s32 result = 0;

    if (mask & flags->unk00)
    {
        result = 1;
    }
    else if (mask & flags->unk02)
    {
        result = -1;
        object->unk24 = result;
    }

    return result;
}

/**
 * @brief Step the list's row scroll and move the scroll indicator with it.
 * @param object List state.
 */
extern "C" void func_002CE010(FieldClass15AE60* object)
{
    if (object->pad29[1] == 1)
    {
        object->unk14 = 0.0f;
        object->pad29[1] = 2;

        if ((s8)object->pad29[0] < 0)
        {
            object->refresh_rows(object->unk22 - 1);
            object->unk10 = -object->unk1c;
        }
    }

    if (object->pad29[1] == 2)
    {
        float step = (float)(u32)object->unk1c / 4.0f * g_field_runtime->rate;

        if ((s8)object->pad29[0] < 0)
        {
            object->unk14 -= step;
            object->unk10 += step;

            if (object->unk10 >= 0.0f)
            {
                object->unk10 = 0.0f;
                object->unk14 = 0.0f;
                object->unk22--;
                object->pad29[1] = 0;
            }
        }
        else
        {
            object->unk14 += step;
            float position = object->unk10 - step;
            object->unk10 = position;

            if (position <= -(float)(u32)object->unk1c)
            {
                object->unk10 = 0.0f;
                object->unk14 = 0.0f;
                object->unk22++;
                object->refresh_rows(object->unk22);
                object->pad29[1] = 0;
            }
        }

        object->set_scroll_position(object->unk10);
        LibListIndicator* indicator = (LibListIndicator*)object->unk00;
        indicator->position = 100.0f * (object->unk14 + (float)(object->unk22 * object->unk1c)) / (float)(object->unk1e * object->unk1c);
        indicator->needs_redraw = 1;
    }
}

/**
 * @brief Store the selector coordinates and enable position updates.
 * @param selector Selector widget to update.
 * @param x Horizontal position.
 * @param y Vertical position.
 */
static inline void set_selector_position(ItemCreationClass175030* selector, float x, float y)
{
    selector->LibMovementState::position.x = x;
    selector->LibMovementState::position.y = y;
    selector->arrived = 1;
    selector->needs_redraw = 1;
}

void FieldClass15AE60::configure_selection(s32 count, s32 start, s32 selected)
{
    this->unk18 = count;
    this->unk1e = (this->unk18 + this->unk26 - 1) / this->unk26;
    this->unk20 = this->unk1e - this->unk27;

    if (this->unk20 < 0)
    {
        this->unk20 = 0;
    }

    this->unk22 = start;
    this->refresh_rows(this->unk22);
    this->unk14 = 0.0f;
    this->unk10 = 0.0f;
    this->pad29[1] = 0;
    this->set_scroll_position(this->unk10);
    this->unk28 = selected;
    ItemCreationClass175030* selector = (ItemCreationClass175030*)this->unk04;
    set_selector_position(selector,
                          this->unk08 + (float)(this->unk1a * (this->unk28 % this->unk26)),
                          this->unk0c + (float)(this->unk1c * (this->unk28 / this->unk26)));
    this->unk04->needs_redraw = 1;
    LibListIndicator* indicator = (LibListIndicator*)this->unk00;
    indicator->extent = 100.0f * (u32)this->unk27 / (u32)this->unk1e;
    indicator->needs_redraw = 1;
    indicator = (LibListIndicator*)this->unk00;
    indicator->position = 100.0f * (this->unk14 + (float)(this->unk22 * this->unk1c)) / (float)(this->unk1e * this->unk1c);
    indicator->needs_redraw = 1;
}

extern "C" void func_002CE420(FieldStateCE420* object, u8 first, u32 second, u16 third, u16 fourth)
{
    object->unk26 = first;
    object->unk27 = second;
    object->unk1a = third;
    object->unk1c = fourth;
    object->unk08 = object->unk34;
    object->unk0c = object->unk38;
    object->unk22 = 0;
    object->unk28 = 0;
    object->unk2c = 0;
}

/**
 * @brief Find the final window in the associated-window chain.
 * @return Last window, including this window when it has no association.
 */
void* FieldClass15AE70::func_slot3c()
{
    FieldClass15AE70* window = this;

    if (window->func_slot44())
    {
        do
        {
            window = (FieldClass15AE70*)window->func_slot44();
        } while (window->func_slot44());
    }

    return window;
}

/**
 * @brief Enable window control and store the state code and flags.
 * @param code Byte state code.
 * @param flags Halfword state flags.
 */
void FieldClass15AE70::set_state(u8 code, u16 flags)
{
    func_slot24(1);
    unk08 = code;
    unk0a = flags;
}

/**
 * @brief Store the low byte of the activation value in the nested display.
 * @param object Receiver containing the display.
 * @param value Activation value.
 */
extern "C" void func_002CE510(FieldBytePtr10* object, u32 value)
{
    if (object->target)
    {
        object->target->value = value;
    }
}

/**
 * @brief Set display flags on the selected window lists.
 * @param flag Flag word forwarded to grids; its low byte updates other displays.
 * @param list_mask List groups selected by bits 0 through 6.
 */
void FieldClass15AE70::func_slot18(u32 flag, u32 list_mask)
{
    if (list_mask & 1)
    {
        FieldListNode* node = unk14.head->next;
        u8 value = flag;

        for (; node; node = node->next)
        {
            static_cast<LibWidget*>(node->value)->visible = value;
        }
    }

    if (list_mask & 2)
    {
        FieldListNode* node = unk2c.head->next;
        u8 value = flag;

        for (; node; node = node->next)
        {
            static_cast<LibWidget*>(node->value)->visible = value;
        }
    }

    if (list_mask & 4)
    {
        for (FieldListNode* node = unk74.head->next; node; node = node->next)
        {
            func_0023CEA0(static_cast<FieldObject23CEA0*>(node->value), flag);
        }

        FieldListNode* node = unk80.head->next;
        u8 value = flag;

        for (; node; node = node->next)
        {
            static_cast<FieldObject23CEA0*>(node->value)->unkad = value;
        }
    }

    if (list_mask & 8)
    {
        FieldListNode* node = unk38.head->next;
        u8 value = flag;

        for (; node; node = node->next)
        {
            static_cast<LibWidget*>(node->value)->visible = value;
        }
    }

    if (list_mask & 0x10)
    {
        FieldListNode* node = unk44.head->next;
        u8 value = flag;

        for (; node; node = node->next)
        {
            static_cast<LibWidget*>(node->value)->visible = value;
        }
    }

    if (list_mask & 0x20)
    {
        FieldListNode* node = unk8c.head->next;
        u8 value = flag;

        for (; node; node = node->next)
        {
            static_cast<LibWidget*>(node->value)->visible = value;
        }
    }

    if (list_mask & 0x40)
    {
        FieldListNode* node = unk5c.head->next;
        u8 value = flag;

        for (; node; node = node->next)
        {
            static_cast<LibWidget*>(node->value)->visible = value;
        }
    }
}

/**
 * @brief Queue a constructed container.
 * @param container Container to queue.
 * @return Zero for a null container, otherwise one.
 */
static inline u8 queue_container(LibContainer* container)
{
    if (!container)
    {
        return 0;
    }

    lib_queue_display_object(g_field_runtime, container);
    return 1;
}

/** @brief Allocate and queue the container, configure its transform, and associate it with the window. */
s32 FieldClass15AE70::func_slot14(u32 associated, s32 first, s32 second, s32 third, float x, float y, float z)
{
    unk10 = new (0) LibContainer;

    if (queue_container(unk10) == 0 || !associated)
    {
        return 0;
    }

    lib_container_init(unk10, first, x, y, second, z, third);
    func_slot50(associated);
    unka0 = x;
    unka4 = y;
    return 1;
}

/** @brief Allocate and queue the container with default mode words and zero depth. */
s32 FieldClass15AE70::func_slot10(u32 associated, float x, float y, s32 code)
{
    unk10 = new (0) LibContainer;

    if (queue_container(unk10) == 0 || !associated)
    {
        return 0;
    }

    lib_container_init(unk10, code, x, y, 0, 0.0f, 0);
    func_slot50(associated);
    unka0 = x;
    unka4 = y;
    return 1;
}

void FieldClass15AE70::func_slot0c()
{
    void* first = 0;

    while (func_002CF190(&unk74, &first))
    {
        ((LibListObject*)first)->destroy();
    }

    void* second = 0;

    while (func_002CEFA0(&unk80, &second))
    {
        ((LibListObject*)second)->destroy();
    }

    if (unk10)
    {
        static_cast<LibCallbackTransform&>(*unk10).destroy();
    }

    resident_enqueue_object(g_resident_release_queues, this);
}
