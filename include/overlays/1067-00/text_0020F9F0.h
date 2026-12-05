#ifndef SO3_OVERLAYS_1067_00_TEXT_0020F9F0_H
#define SO3_OVERLAYS_1067_00_TEXT_0020F9F0_H

#include "types.h"


#ifdef __cplusplus
#include "overlays/1067-00/text_001DD3C0.h"
#include "overlays/lib/widget_aggregate.h"
#include "overlays/lib/message_window.h"

class FieldClass151D40;

/** One choice of a FieldClass151B40 list. */
struct FieldListChoice151B40
{
    u32 unk00;
    u32 unk04;
    u32 unk08;
};

/** Script link a field window adds after its Lib window base: the owning script and the window's key and flags. */
struct FieldScriptWindow
{
    /** @brief Start with no key and every flag clear. */
    FieldScriptWindow()
    {
        needs_placement = false;
        closed = false;
        unk0c_2 = false;
        key = -1;
        unk08 = 0;
    }

    FieldClass151D40* script;
    s32 key;
    s32 unk08;
    u8 needs_placement : 1;
    u8 closed : 1;
    u8 unk0c_2 : 1;
};

/** Field list window over LibClass174F70, with vtables D_151B40, D_151B5C and D_151BD0 in main data. */
class FieldClass151B40 : public LibClass174F70, public FieldScriptWindow
{
public:
    /** @brief Initialize the list window with no owner choice selected. */
    FieldClass151B40();

    virtual ~FieldClass151B40();

    /**
     * @brief Place the list next to its owner's object once, then build the container packet.
     * @param matrix Packet matrix.
     * @param context Packet context.
     */
    virtual void build_packet(const void* matrix, void* context);

    /** @brief Render the container. */
    virtual void render();

    /**
     * @brief Run the list's states, then once it has closed with state 8, redraw the display when the script shows
     *        nothing else.
     */
    virtual void func_00412C40();

    /**
     * @brief Hand the chosen item to the script once and run its choice, then drop the list from the script.
     * @param result Chosen item number, or zero when cancelled.
     */
    virtual void func_004662A0(s32 result);

    /** @brief Mark the list as closed so a later result is ignored. */
    virtual void mark_closed();

    /**
     * @brief Store a choice, and for a list item also add its text line.
     * @param index Item number, or -1 for the cancel choice.
     * @param slot Resource slot of the text.
     * @param first First choice word.
     * @param second Second choice word.
     * @param text Key of the text in the slot.
     */
    void set_choice(s32 index, s32 slot, u32 first, u32 second, u32 text)
    {
        if (index < 16)
        {
            FieldListChoice151B40* choice = index < 0 ? &cancel_choice : &choices[index];
            choice->unk00 = first;
            choice->unk04 = second;
            choice->unk08 = text;

            if (index >= 0)
            {
                add_item(slot, text);
                unk14ec++;
            }
        }
    }

    FieldListChoice151B40 cancel_choice;
    FieldListChoice151B40 choices[16];
    u32 unk14ec;
    u8 unk14f0_0 : 1;
};

/** Text events a field message window has seen, for its script to wait on. */
struct FieldMessageEvents
{
    u8 event1 : 1;
    u8 event2 : 1;
    u8 page_wait : 1;
    u8 finished : 1;
    u8 custom_delay : 1;
    u8 code_pending : 1;
};

/** Field message window over LibMessageWindow, with vtables D_151C60, D_151C7C and D_151CF0 in main data. */
class FieldClass151C60 : public LibMessageWindow, public FieldScriptWindow
{
public:
    /** @brief Initialize the message window with no script request running. */
    FieldClass151C60();

    /** @brief Detach the window from its script, end its request and voice, then redraw if nothing else shows. */
    virtual ~FieldClass151C60();

    /**
     * @brief Place the window next to its script's object once, then build the container packet.
     * @param matrix Packet matrix.
     * @param context Packet context.
     */
    virtual void build_packet(const void* matrix, void* context);

    /** @brief Render the container. */
    virtual void render();

    /** @brief Run the window's states and its script request. */
    virtual void func_00412C40();

    /**
     * @brief Start the script request a text code asks for.
     * @param first First code value.
     * @param second Second code value.
     * @param third Code word.
     */
    virtual void func_00461980(s16 first, s16 second, u32 third);

    /** @brief Mark the window as closed. */
    virtual void func_00461990();

    /** @brief Mark the window as closed, then destroy it. */
    virtual void func_004619B0();

    /**
     * @brief Set the first text-code flag.
     * @param value Unused code value.
     */
    virtual void func_004619C0(u32 value);

    /**
     * @brief Set the second text-code flag.
     * @param value Unused code value.
     */
    virtual void func_004619D0(u32 value);

    /** @brief Set the third text-code flag. */
    virtual void func_004619E0();

    /**
     * @brief Move the speaker's mouth: follow the voice line's progress while one plays, otherwise flap at random
     *        while text is printing.
     */
    void func_002103D0();

    /** @brief Cut the text short once it has started, the first time the window is asked to. */
    void func_00210770();

    s16 slot;
    float unk1084;
    float mouth_timer;
    float unk108c;
    float text_delay;
    u32 unk1094;
    s16 unk1098;
    s16 unk109a;
    s8 request;
    u16 flags;
    u8 mouth_shape;
    FieldMessageEvents events;
};

/** One-shot field object that clears a display area on its next update, with vtable D_151C00 in main data. */
class FieldClass151C00 : public FieldListObject
{
public:
    virtual ~FieldClass151C00();

    /** @brief Clear the area on the display, then detach and delete this object. */
    virtual void update();

    /**
     * @brief Return the list kind this object goes in.
     * @return Always 13.
     */
    virtual s32 get_default_list_kind();

    s32 x;
    s32 y;
    s32 width;
    s32 height;
};
#endif

#ifdef __cplusplus
extern "C" {
#endif


#ifdef __cplusplus
}
#endif

#endif
