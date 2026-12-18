#ifndef SO3_OVERLAYS_1067_00_SCRIPT_WINDOWS_H
#define SO3_OVERLAYS_1067_00_SCRIPT_WINDOWS_H

#include "types.h"
#include "overlays/lib/message_window.h"
#include "overlays/1067-00/retained_field.h"

class FieldScript;
class ItemCreationClass1746A0;

/**
 * @brief Return whether the current field context has a nonzero word at offset 0x50.
 * @param object Receiver or first argument; unused.
 * @return Nonzero if the context word is nonzero.
 */
s32 func_0020E4C0(void* object);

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

    FieldScript* script;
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
    void move_mouth();

    /** @brief Cut the text short once it has started, the first time the window is asked to. */
    void cut_text_short();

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
class FieldDisplayClearer : public FieldListObject
{
public:
    virtual ~FieldDisplayClearer();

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

/** Script context with an object list, context callbacks and word-count command handlers. */
class FieldScript : public FieldScriptContext, public FieldUpdateList
{
public:
    /** @brief Clear the attachments and command flags, then fill the command handler tables. */
    FieldScript()
    {
        script_data = 0;
        unk550 = 0;

        for (s32 i = 0; i < 16; i++)
        {
            attachments[i] = 0;
        }

        special = 0;
        unk54c = 0;
        unk59c = 0;
        unk59d_0 = false;
        unk59d_1 = false;
        unk59d_2 = false;
        unk59d_3 = false;
        fill_command_tables();
    }

    /** @brief Destroy the object list and inherited script state. */
    virtual ~FieldScript();

    /** @brief Advance the registered script context. */
    virtual void update();

    /**
     * @brief Reset the script to new data: release its resource slot and attachments, take the data and load its
     *        resource slot, and unless kept, clear the script state.
     * @param first_data Script data; its second word is the offset of its resource data, zero for none.
     * @param second_data Fallback resource data.
     * @param mode Nonzero keeps the instruction index, the number and the stack.
     */
    virtual void func_00217AD0(void* first_data, void* second_data, s32 mode);

    /**
     * @brief Select a command and event packet.
     * @param offset Script byte offset.
     * @param packet Packed event value.
     */
    virtual void select_packet(u32 offset, u32 packet);

    /**
     * @brief Resolve display coordinates for a keyed field object.
     * @param width Horizontal extent used for clipping.
     * @param height Vertical extent used for clipping.
     * @param x Receives the horizontal coordinate.
     * @param y Receives the vertical coordinate.
     * @param key Field object key.
     */
    virtual void resolve_field_object_display_position(float width, float height, float* x, float* y, s32 key) = 0;

    /**
     * @brief Forward a scalar value to the keyed field object.
     * @param value Integer value forwarded to the object.
     * @param key Field object key.
     * @param amount Value forwarded to the object.
     */
    virtual void set_field_object_value(u8 value, u32 key, float amount) = 0;

    /**
     * @brief Queue a field request with an optional keyed attachment.
     * @param first First request value.
     * @param second Second request value.
     * @param third Third request value.
     * @param fourth Fourth request value.
     * @param key Optional attachment key, or -1.
     * @param enabled Whether to resolve and attach the keyed object.
     * @return Request slot, or -1 if the request could not be queued.
     */
    virtual s32 queue_field_request(s32 first, s32 second, s32 third, s32 fourth, s32 key, u32 enabled) = 0;

    /**
     * @brief Clear one or all field requests and optionally release their attachments.
     * @param index Request slot, or -1 for all slots.
     * @param release Whether to release attached objects.
     */
    virtual void clear_field_requests(s8 index, u32 release) = 0;

    /**
     * @brief Get the interpolated progress value for a request slot.
     * @param index Request slot.
     * @return Progress value, or -1 for a negative slot.
     */
    virtual s32 get_field_request_progress(s8 index) = 0;

    /**
     * @brief Get the state code for a request slot.
     * @param index Request slot.
     * @return Request state, or -1 for a negative slot.
     */
    virtual s32 get_field_request_state(s8 index) = 0;

    /**
     * @brief Test whether no field work is pending.
     * @return True when no work is pending.
     */
    virtual bool has_no_pending_field_work();

    /** @brief Refresh character state and its attached field display. */
    virtual void refresh_field_character_state() = 0;

    /**
     * @brief Pass a message text's resource slot and key on to the field's voice handling.
     * @param slot Resource slot of the text.
     * @param key Key of the text in the slot.
     */
    virtual void pass_voice(s32 slot, u32 key) = 0;

    virtual s32 func_0020E4C0() = 0;

    virtual s32 func_slot090(u32 count);

    virtual s32 func_slot094(u32 count);

    virtual s32 func_slot098(u32 count);

    virtual s32 func_slot09C(u32 count);

    virtual s32 func_slot0A0(u32 count);

    virtual s32 func_slot0A4(u32 count);

    virtual s32 func_slot0A8(u32 count);

    virtual s32 func_slot0AC(u32 count);

    virtual s32 func_slot0B0(u32 count);

    virtual s32 func_slot0B4(u32 count);

    virtual s32 func_slot0B8(u32 count);

    virtual s32 func_slot0BC(u32 count);

    virtual s32 func_slot0C0(u32 count);

    virtual s32 func_slot0C4(u32 count);

    virtual s32 func_slot0C8(u32 count);

    virtual s32 func_slot0CC(u32 count);

    virtual s32 func_slot0D0(u32 count);

    virtual s32 func_slot0D4(u32 count);

    virtual s32 func_slot0D8(u32 count);

    virtual s32 func_slot0DC(u32 count);

    virtual s32 func_slot0E0(u32 count);

    virtual s32 func_slot0E4(u32 count);

    virtual s32 func_slot0E8(u32 count);

    virtual s32 func_slot0EC(u32 count);

    virtual s32 func_slot0F0(u32 count);

    virtual s32 func_slot0F4(u32 count);

    virtual s32 func_slot0F8(u32 count);

    virtual s32 func_slot0FC(u32 count);

    virtual s32 func_slot100(u32 count);

    virtual s32 func_slot104(u32 count);

    virtual s32 func_slot108(u32 count);

    virtual s32 func_slot10C(u32 count);

    virtual s32 func_slot110(u32 count);

    virtual s32 func_slot114(u32 count);

    virtual s32 func_slot118(u32 count);

    virtual s32 func_slot11C(u32 count);

    virtual s32 func_slot120(u32 count);

    virtual s32 func_slot124(u32 count);

    virtual s32 func_slot128(u32 count);

    virtual s32 func_slot12C(u32 count);

    virtual s32 func_slot130(u32 count);

    virtual s32 func_slot134(u32 count);

    virtual s32 func_slot138(u32 count);

    virtual s32 func_slot13C(u32 count);

    virtual s32 func_slot140(u32 count);

    virtual s32 func_slot144(u32 count);

    virtual s32 func_slot148(u32 count);

    virtual s32 func_slot14C(u32 count);

    virtual s32 func_slot150(u32 count);

    virtual s32 func_slot154(u32 count);

    virtual s32 func_slot158(u32 count);

    virtual s32 func_slot15C(u32 count);

    virtual s32 func_slot160(u32 count);

    virtual s32 func_slot164(u32 count);

    virtual s32 func_slot168(u32 count);

    virtual s32 func_slot16C(u32 count);

    virtual s32 func_slot170(u32 count);

    virtual s32 func_slot174(u32 count);

    virtual s32 func_slot178(u32 count);

    virtual s32 func_slot17C(u32 count);

    virtual s32 func_slot180(u32 count);

    virtual s32 func_slot184(u32 count);

    virtual s32 func_slot188(u32 count);

    virtual s32 func_slot18C(u32 count);

    virtual s32 func_slot190(u32 count);

    virtual s32 func_slot194(u32 count);

    virtual s32 func_slot198(u32 count);

    virtual s32 func_slot19C(u32 count);

    virtual s32 func_slot1A0(u32 count);

    virtual s32 func_slot1A4(u32 count);

    virtual s32 func_slot1A8(u32 count);

    virtual s32 func_slot1AC(u32 count);

    virtual s32 func_slot1B0(u32 count);

    virtual s32 func_slot1B4(u32 count);

    virtual s32 func_slot1B8(u32 count);

    virtual s32 func_slot1BC(u32 count);

    virtual s32 func_slot1C0(u32 count);

    virtual s32 func_slot1C4(u32 count);

    virtual s32 func_slot1C8(u32 count);

    virtual s32 func_slot1CC(u32 count);

    virtual s32 func_slot1D0(u32 count);

    virtual s32 func_slot1D4(u32 count);

    virtual s32 func_slot1D8(u32 count);

    virtual s32 func_slot1DC(u32 count);

    virtual s32 func_slot1E0(u32 count);

    virtual s32 func_slot1E4(u32 count);

    virtual s32 func_slot1E8(u32 count);

    virtual s32 func_slot1EC(u32 count);

    virtual s32 func_slot1F0(u32 count);

    virtual s32 func_slot1F4(u32 count);

    virtual s32 func_slot1F8(u32 count);

    virtual s32 func_slot1FC(u32 count);

    virtual s32 func_slot200(u32 count);

    virtual s32 func_slot204(u32 count);

    virtual s32 func_slot208(u32 count);

    virtual s32 func_slot20C(u32 count);

    virtual s32 func_slot210(u32 count);

    virtual s32 func_slot214(u32 count);

    virtual s32 func_slot218(u32 count);

    virtual s32 func_slot21C(u32 count);

    virtual s32 func_slot220(u32 count);

    virtual s32 func_slot224(u32 count);

    virtual s32 func_slot228(u32 count);

    virtual s32 func_slot22C(u32 count);

    virtual s32 func_slot230(u32 count);

    virtual s32 func_slot234(u32 count);

    virtual s32 func_slot238(u32 count);

    virtual s32 func_slot23C(u32 count);

    virtual s32 func_slot240(u32 count);

    virtual s32 func_slot244(u32 count);

    virtual s32 func_slot248(u32 count);

    virtual s32 func_slot24C(u32 count);

    virtual s32 func_slot250(u32 count);

    virtual s32 func_slot254(u32 count);

    virtual s32 func_slot258(u32 count);

    virtual s32 func_slot25C(u32 count);

    virtual s32 func_slot260(u32 count);

    virtual s32 func_slot264(u32 count);

    virtual s32 func_slot268(u32 count);

    virtual s32 func_slot26C(u32 count);

    virtual s32 func_slot270(u32 count);

    virtual s32 func_slot274(u32 count);

    virtual s32 func_slot278(u32 count);

    virtual s32 func_slot27C(u32 count);

    virtual s32 func_slot280(u32 count);

    virtual s32 func_slot284(u32 count);

    virtual s32 func_slot288(u32 count);

    virtual s32 func_slot28C(u32 count);

    virtual s32 func_slot290(u32 count);

    virtual s32 func_slot294(u32 count);

    virtual s32 func_slot298(u32 count);

    virtual s32 func_slot29C(u32 count);

    virtual s32 func_slot2A0(u32 count);

    virtual s32 func_slot2A4(u32 count);

    virtual s32 func_slot2A8(u32 count);

    virtual s32 func_slot2AC(u32 count);

    virtual s32 func_slot2B0(u32 count);

    virtual s32 func_slot2B4(u32 count);

    virtual s32 func_slot2B8(u32 count);

    virtual s32 func_slot2BC(u32 count);

    virtual s32 func_slot2C0(u32 count);

    virtual s32 func_slot2C4(u32 count);

    virtual s32 func_slot2C8(u32 count);

    virtual s32 func_slot2CC(u32 count);

    virtual s32 func_slot2D0(u32 count);

    virtual s32 func_slot2D4(u32 count);

    virtual s32 func_slot2D8(u32 count);

    virtual s32 func_slot2DC(u32 count);

    virtual s32 func_slot2E0(u32 count);

    virtual s32 func_slot2E4(u32 count);

    virtual s32 func_slot2E8(u32 count);

    virtual s32 func_slot2EC(u32 count);

    virtual s32 func_slot2F0(u32 count);

    virtual s32 func_slot2F4(u32 count);

    virtual s32 func_slot2F8(u32 count);

    virtual s32 func_slot2FC(u32 count);

    virtual s32 func_slot300(u32 count);

    virtual s32 func_slot304(u32 count);

    virtual s32 func_slot308(u32 count);

    virtual s32 func_slot30C(u32 count);

    virtual s32 func_slot310(u32 count);

    virtual s32 func_slot314(u32 count);

    virtual s32 func_slot318(u32 count);

    virtual s32 func_slot31C(u32 count);

    virtual s32 func_slot320(u32 count);

    virtual s32 func_slot324(u32 count);

    virtual s32 func_slot328(u32 count);

    virtual s32 func_slot32C(u32 count);

    virtual s32 func_slot330(u32 count);

    virtual s32 func_slot334(u32 count);

    virtual s32 func_slot338(u32 count);

    virtual s32 func_slot33C(u32 count);

    virtual s32 func_slot340(u32 count);

    virtual s32 func_slot344(u32 count);

    virtual s32 func_slot348(u32 count);

    virtual s32 func_slot34C(u32 count);

    virtual s32 func_slot350(u32 count);

    virtual s32 func_slot354(u32 count);

    virtual s32 func_slot358(u32 count);

    virtual s32 func_slot35C(u32 count);

    virtual s32 func_slot360(u32 count);

    virtual s32 func_slot364(u32 count);

    virtual s32 func_slot368(u32 count);

    virtual s32 func_slot36C(u32 count);

    virtual s32 func_slot370(u32 count);

    virtual s32 func_slot374(u32 count);

    virtual s32 func_slot378(u32 count);

    virtual s32 func_slot37C(u32 count);

    virtual s32 func_slot380(u32 count);

    virtual s32 func_slot384(u32 count);

    virtual s32 func_slot388(u32 count);

    virtual s32 func_slot38C(u32 count);

    virtual s32 func_slot390(u32 count);

    virtual s32 func_slot394(u32 count);

    virtual s32 func_slot398(u32 count);

    virtual s32 func_slot39C(u32 count);

    virtual s32 func_slot3A0(u32 count);

    virtual s32 func_slot3A4(u32 count);

    virtual s32 func_slot3A8(u32 count);

    virtual s32 func_slot3AC(u32 count);

    virtual s32 func_slot3B0(u32 count);

    virtual s32 func_slot3B4(u32 count);

    virtual s32 func_slot3B8(u32 count);

    virtual s32 func_slot3BC(u32 count);

    virtual s32 func_slot3C0(u32 count);

    virtual s32 func_slot3C4(u32 count);

    virtual s32 func_slot3C8(u32 count);

    virtual s32 func_slot3CC(u32 count);

    virtual s32 func_slot3D0(u32 count);

    virtual s32 func_slot3D4(u32 count);

    virtual s32 func_slot3D8(u32 count);

    virtual s32 func_slot3DC(u32 count);

    virtual s32 func_slot3E0(u32 count);

    virtual s32 func_slot3E4(u32 count);

    virtual s32 func_slot3E8(u32 count);

    virtual s32 func_slot3EC(u32 count);

    virtual s32 func_slot3F0(u32 count);

    virtual s32 func_slot3F4(u32 count);

    virtual s32 func_slot3F8(u32 count);

    virtual s32 func_slot3FC(u32 count);

    virtual s32 func_slot400(u32 count);

    virtual s32 func_slot404(u32 count);

    virtual s32 func_slot408(u32 count);

    virtual s32 func_slot40C(u32 count);

    virtual s32 func_slot410(u32 count);

    virtual s32 func_slot414(u32 count);

    virtual s32 func_slot418(u32 count);

    virtual s32 func_slot41C(u32 count);

    virtual s32 func_slot420(u32 count);

    virtual s32 func_slot424(u32 count);

    virtual s32 func_slot428(u32 count);

    virtual s32 func_slot42C(u32 count);

    virtual s32 func_slot430(u32 count);

    virtual s32 func_slot434(u32 count);

    virtual s32 func_slot438(u32 count);

    virtual s32 func_slot43C(u32 count);

    virtual s32 func_slot440(u32 count);

    virtual s32 func_slot444(u32 count);

    virtual s32 func_slot448(u32 count);

    virtual s32 func_slot44C(u32 count);

    virtual s32 func_slot450(u32 count);

    virtual s32 func_slot454(u32 count);

    virtual s32 func_slot458(u32 count);

    virtual s32 func_slot45C(u32 count);

    virtual s32 func_slot460(u32 count);

    virtual s32 func_slot464(u32 count);

    virtual s32 func_slot468(u32 count);

    virtual s32 func_slot46C(u32 count);

    virtual s32 func_slot470(u32 count);

    /**
     * @brief Give an attached message window a new character delay, unless it keeps its own.
     * @param slot Attachment slot of the window.
     * @param delay Seconds per character.
     */
    void set_window_text_delay(s16 slot, float delay);

    /**
     * @brief Find the next script record of a kind, starting at a byte offset.
     * @param offset Byte offset into the script, rounded down to a word boundary.
     * @param kind Record kind to find.
     * @return The record, or null when an end or kind-6 record comes first.
     */
    const u32* find_next_record(u32 offset, u32 kind);

    /**
     * @brief Fill the static script command handler tables.
     */
    void fill_command_tables();

    /**
     * @brief Script command: find or create the script's key-0x39 object, then start it with the next word and the
     * argument count.
     * @return 1.
     */
    s32 start_key39_object();

    /**
     * @brief Destroy the script's attachments and its special attachment.
     */
    void destroy_attachments();

    /**
     * @brief Run the base message-window command unless message windows are blocked.
     * @param count Number of command operand words.
     * @return 1 while blocked, otherwise the base command's result.
     */
    s32 run_message_window(u32 count);

    void* script_data;
    const u32* current;
    void* unk54c;
    u32 unk550;
    void* attachments[16];
    void* special;
    u32 previous_instruction_index;
    u8 unk59c;
    u8 unk59d_0 : 1;
    u8 unk59d_1 : 1;
    u8 unk59d_2 : 1;
    u8 unk59d_3 : 1;
    u8 unk59d_4_7 : 4;
    u8 unk59e[2];
};

#endif
