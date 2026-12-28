#ifndef SO3_OVERLAYS_1067_00_SCRIPT_WINDOWS_H
#define SO3_OVERLAYS_1067_00_SCRIPT_WINDOWS_H

#include "types.h"
#include "overlays/lib/message_window.h"
#include "overlays/1067-00/retained_field.h"

class FieldScript;
struct FieldScriptRecord;

/** One choice of a script choice window: the packet and script offset it jumps to, and its text key. */
struct FieldScriptChoice
{
    u32 packet;
    u32 offset;
    u32 text;
};

/** Script link a field window adds after its Lib window base: the owning script and the window's key and flags. */
struct FieldScriptWindow
{
    /** @brief Start with no key and every flag clear. */
    FieldScriptWindow()
    {
        needs_placement = false;
        closed = false;
        cut_requested = false;
        key = -1;
        text_printing = 0;
    }

    FieldScript* script;
    s32 key;
    s32 text_printing;
    u8 needs_placement : 1;
    u8 closed : 1;
    u8 cut_requested : 1;
};

/** Script choice window over LibTextLinesContainer, with vtables D_151B40, D_151B5C and D_151BD0 in main data. */
class FieldScriptChoiceWindow : public LibTextLinesContainer, public FieldScriptWindow
{
public:
    /** @brief Initialize the list window with no owner choice selected. */
    FieldScriptChoiceWindow();

    virtual ~FieldScriptChoiceWindow();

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
    virtual void update_state();

    /**
     * @brief Hand the chosen item to the script once and run its choice, then drop the list from the script.
     * @param result Chosen item number, or zero when cancelled.
     */
    virtual void on_list_closed(s32 result);

    /** @brief Mark the list as closed so a later result is ignored. */
    virtual void mark_closed();

    /**
     * @brief Store a choice, and for a list item also add its text line.
     * @param index Item number, or -1 for the cancel choice.
     * @param slot Resource slot of the text.
     * @param first Packet the choice selects (shifted left by 8 when used).
     * @param second Script offset the choice jumps to, or zero for none.
     * @param text Key of the text in the slot.
     */
    void set_choice(s32 index, s32 slot, u32 first, u32 second, u32 text)
    {
        if (index < 16)
        {
            FieldScriptChoice* choice = index < 0 ? &cancel_choice : &choices[index];
            choice->packet = first;
            choice->offset = second;
            choice->text = text;

            if (index >= 0)
            {
                add_item(slot, text);
                choice_count++;
            }
        }
    }

    FieldScriptChoice cancel_choice;
    FieldScriptChoice choices[16];
    u32 choice_count;
    u8 redrawn : 1;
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

/** Script message window over LibMessageWindow, with vtables D_151C60, D_151C7C and D_151CF0 in main data. */
class FieldScriptMessageWindow : public LibMessageWindow, public FieldScriptWindow
{
public:
    /** @brief Initialize the message window with no script request running. */
    FieldScriptMessageWindow();

    /** @brief Detach the window from its script, end its request and voice, then redraw if nothing else shows. */
    virtual ~FieldScriptMessageWindow();

    /**
     * @brief Place the window next to its script's object once, then build the container packet.
     * @param matrix Packet matrix.
     * @param context Packet context.
     */
    virtual void build_packet(const void* matrix, void* context);

    /** @brief Render the container. */
    virtual void render();

    /** @brief Run the window's states and its voice line. */
    virtual void update_state();

    /**
     * @brief Start the voice line a text code asks for.
     * @param music Music number whose bank holds the voice; negative waits that many frames instead.
     * @param voice Voice number, or -1 for the one after the last; negative waits instead.
     * @param text_length Length of the text the voice speaks.
     */
    virtual void on_voice_code(s16 music, s16 voice, u32 text_length);

    /** @brief Mark the window as closed. */
    virtual void on_text_held();

    /** @brief Mark the window as closed, then destroy it. */
    virtual void on_closed();

    /**
     * @brief Set the first text-code flag.
     * @param value Unused code value.
     */
    virtual void on_event_code(u32 value);

    /**
     * @brief Set the second text-code flag.
     * @param value Unused code value.
     */
    virtual void on_event_wait_code(u32 value);

    /** @brief Set the third text-code flag. */
    virtual void on_page_wait();

    /**
     * @brief Move the speaker's mouth: follow the voice line's progress while one plays, otherwise flap at random
     *        while text is printing.
     */
    void move_mouth();

    /** @brief Cut the text short once it has started, the first time the window is asked to. */
    void cut_text_short();

    s16 slot;
    float mouth_amount;
    float mouth_timer;
    float wait_timer;
    float text_delay;
    // The older Field build (1070-00) queues no text, music or voice here.
#ifndef SO3_FIELD_1070
    u32 pending_text_length;
    s16 pending_music;
    s16 pending_voice;
#endif
    s8 voice_slot;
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
        resource_slot = 0;

        for (s32 i = 0; i < 16; i++)
        {
            windows[i] = 0;
        }

        choice_window = 0;
#ifndef SO3_FIELD_1070
        fallback_resources = 0;
#endif
        unk59c = 0;
        halted = false;
        locked_messages = false;
#ifndef SO3_FIELD_1070
        invention_info_open = false;
        use_fallback_resources = false;
#endif
        fill_command_tables();
    }

    /** @brief Destroy the object list and inherited script state. */
    virtual ~FieldScript();

    /** @brief Advance the registered script context. */
    virtual void update();

#ifdef SO3_FIELD_1070
    /**
     * @brief Reset the script to new data: release its resource slot and windows, take the data and load its
     *        resource slot, and unless kept, clear the script state.
     * @param data Script data; its second word is the offset of its resource data, zero for none.
     * @param keep_state Nonzero keeps the instruction index, the delay and the stack.
     */
    virtual void load_script(void* data, s32 keep_state);
#else
    /**
     * @brief Reset the script to new data: release its resource slot and windows, take the data and load its
     *        resource slot, and unless kept, clear the script state.
     * @param data Script data; its second word is the offset of its resource data, zero for none.
     * @param fallback_resources Resource data loaded when the script data has none.
     * @param keep_state Nonzero keeps the instruction index, the delay and the stack.
     */
    virtual void load_script(void* data, void* fallback_resources, s32 keep_state);
#endif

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
    virtual void send_object_face_event(u8 value, u32 key, float amount) = 0;

    /**
     * @brief Queue a voice line, played from the keyed object when positional.
     * @param music Music number whose bank holds the voice.
     * @param voice Voice in the bank.
     * @param text_length Length of the text the voice speaks.
     * @param window Message window slot showing the text.
     * @param key Key of the speaking object, or -1.
     * @param positional Whether to play the voice from the keyed object.
     * @return Voice slot, or -1 if the voice could not be queued.
     */
    virtual s32 queue_voice_line(s32 music, s32 voice, s32 text_length, s32 window, s32 key, u32 positional) = 0;

    /**
     * @brief Clear one or all field requests and optionally release their attachments.
     * @param index Request slot, or -1 for all slots.
     * @param release Whether to release attached objects.
     */
    virtual void stop_voices(s8 index, u32 release) = 0;

    /**
     * @brief Get the interpolated progress value for a request slot.
     * @param index Request slot.
     * @return Progress value, or -1 for a negative slot.
     */
    virtual s32 get_voice_state(s8 index) = 0;

    /**
     * @brief Get the state code for a request slot.
     * @param index Request slot.
     * @return Request state, or -1 for a negative slot.
     */
    virtual s32 is_voice_playing(s8 index) = 0;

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

    virtual s32 has_display_blend_node() = 0;

    virtual s32 halt(u32 count);

    virtual s32 wait_frames(u32 count);

    /**
     * @brief Pop a float and two words from the receiver's script stack.
     * @param count Operand count supplied by the dispatcher; unused.
     * @return Always 0.
     */
    virtual s32 pop_call_frame(u32 count);

    /**
     * @brief Jump to a script target, skipping the command's operands.
     * @param count Operand count supplied by the dispatcher.
     * @return Always 0.
     */
    virtual s32 jump(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 run_subcommand(u32 count);

    /**
     * @brief Set script variable 0x2000 plus the next word to the following word.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    virtual s32 set_variable(u32 count);

    /**
     * @brief Combine a script variable's truth value into the script result.
     *
     * The low halfword of the next script word selects variable 0x2000 plus it; bit 0x40000 negates the value and bits
     * 0x30000 select store, and or or.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    virtual s32 combine_variable_truth(u32 count);

    /**
     * @brief Jump to one of two script targets, chosen by the guard at 0x424, skipping the command's operands.
     * @param count Operand count supplied by the dispatcher.
     * @return Always 0.
     */
    virtual s32 jump_on_guard(u32 count);

    /**
     * @brief Push the current script word and the next one onto the script stack.
     * @param count Operand count supplied by the dispatcher; unused.
     * @return Always 1.
     */
    virtual s32 push_pair(u32 count);

    /**
     * @brief Push the current script word, then the next one tagged with bit 30, onto the script stack.
     * @param count Operand count supplied by the dispatcher; unused.
     * @return Always 1.
     */
    virtual s32 push_tagged_pair(u32 count);

    /**
     * @brief Pop the operands of the next script word's operator and push its result.
     *
     * Each operand is a value under a flag word: bit 0 marks a float, bit 31 an unsigned integer and bit 30 a value
     * rather than a variable key. Assignment, increment and decrement store to the left operand's variable instead.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    virtual s32 evaluate_operator(u32 count);

    /**
     * @brief Store a random value between the next two script words as the script result.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    virtual s32 store_random_value(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 open_event_skip_window(u32 count);

    virtual s32 jump_to_instruction_if_result(u32 count);

    virtual s32 jump_to_instruction(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 start_transition(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 wait_for_transition(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 vibrate_pad(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 add_save_point(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 add_treasure_chest(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 show_save_points(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 lock_menu(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_time_scale(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_blend_alpha(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 open_menu(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_script_map_flag(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 run_timed_transition(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_transition_packet(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_player_move_scales(u32 count);

    virtual s32 ignore_opcode_91(u32 count);

    /**
     * @brief Store the input system's elapsed seconds as the script result.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    virtual s32 store_elapsed_seconds(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_menu_open_packet(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_menu_close_packet(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 enable_action_prompt(u32 count);

    /**
     * @brief Add each script key that isn't set yet to the recent key list.
     * @param count Number of command operand words, one key each.
     * @return Always 1.
     */
    virtual s32 add_recent_keys(u32 count);

    /**
     * @brief Store the settings' sealed flag, plus two when widescreen is on, masked by the next word if any, as the
     *        script
     * result.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    virtual s32 store_sealed_flag(u32 count);

    /**
     * @brief Sign a contract with the inventor in the next script word.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    virtual s32 sign_inventor(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 create_cylinder_script_shape(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 create_conditional_cylinder_shape(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 remove_owner_shapes(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 create_rect_script_shape(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 create_conditional_rect_shape(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_delay(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_remove_actor(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_alpha_fade(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_wait_alpha_fade(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_start_track(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_append_track_keys(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_set_track_repeat_mode(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_wait_movement(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_movement_mode(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_select_event(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_set_position(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_set_move_speed(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_turn(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_face_object(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_scale(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_enemy_behavior(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_set_actor_features(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_jump(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_wait_landing(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_set_talk_script(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_set_touch_script(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_look_at(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_select_motion_set(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_break_named_actor(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_hold_body(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_fade_light_intensity(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_follow_object(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_footprint_flags(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_set_face_morph(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_set_eye_blend_mode(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_play_sound(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_stop_sound(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_change_sound(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_wait_then_react(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_idle_animation_command(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_set_left_foot(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_set_right_foot(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_attach_actor(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_move_face_coordinates(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_set_face_cell(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_restore_transform(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_set_break_flag(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_packed_bytes(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 load_alternative_models(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 snap_to_object(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_select_model_node(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_set_draw_layers(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_set_physics_delay(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_set_light_mask(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_enable_scene_entry(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_link_fast_forward(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_start_animation(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_start_idle_commands(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_wait_idle_commands(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_idle_delay(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_restart_idle_commands(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 create_actor_after_previous(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 create_enemy_actor(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 create_actor_when_timer_allows(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 create_actor_when_focused(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 create_named_actor_when_timer_allows(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 create_actor_at(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_step_sound_kind(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_step_sound(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 create_light_actor(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 remove_selected_object(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 wait_for_actor(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 reset_actor_command_queue(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 restart_idle_motion(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 wait_for_actor_commands(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 create_resource_loader(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 wait_for_resource_loader(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 remove_resource_entries(u32 count);

    virtual s32 ignore_opcode_b7(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_actor_dangling_slots(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_linked_actors(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_turn_duration_scale(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_foot_height_offset(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_drive_nearest_door(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_wait_door(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_close_nearby_door(u32 count);

    /**
     * @brief Set the screen step: the pixels the camera adds to the screen width when it builds its stepped
     *        projection.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_screen_step(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 schedule_player_shadow_switch(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_enemies_visible(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_enemy_models_visible(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 store_selected_position(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 switch_named_camera(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_camera_position(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_camera_track(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_camera_distance(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_camera_offset_length(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_camera_zoom(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_camera_height(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_camera_roll(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_camera_turn(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_start_camera_track(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_camera_follow_target(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_wait_camera_motion(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_camera_delay(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 clear_camera_commands(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 save_camera_view(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 restore_camera_view(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 wait_camera_commands(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_camera_script_flag(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_color_fade(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_wait_color_fade(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_aperture(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_display_effect(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_camera_range(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_camera_lean(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_camera_sway(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_near_fog(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_zoom_curve(u32 count);

    virtual s32 ignore_opcode_d0(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_camera_depth_range(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 change_map(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 tint_map(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_event_map_load(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 shake_camera(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 stop_camera_shake(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 add_map_shape(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 remove_map_shape(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_map_shape_flag(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 play_map_animation(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 wait_for_map_animation(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_map_caption(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 fade_light_scale(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_step_sounds(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 add_map_flags(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_scene_entry_visibility(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 open_named_door(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 close_named_door(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_screen_pass_command(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 add_force_field(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 add_occluder(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 remove_occluders(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 add_capsule_shape(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 add_box_shape(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 move_shapes_by_owner(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 remove_shapes_by_owner(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_physics_substeps(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 start_encounter(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_battle_area(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 request_resource(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_battle_music(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_scripted_battle_music(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_battle_options(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 read_camera_setup(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 combine_temporary_flag_truth(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_temporary_flag(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 clear_temporary_flags(u32 count);

    virtual s32 show_message(u32 count);

    virtual s32 cut_message_short(u32 count);

    virtual s32 func_slot39C(u32 count);

    virtual s32 wait_message_event(u32 count);

    virtual s32 show_choices(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 show_script_label(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 open_shop_menu(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 open_item_creation_menu(u32 count);

    /**
     * @brief Switch the event camera with the next script word when its low nibble is 0 or 1, otherwise store whether
     * the event mode is on as the script result.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    virtual s32 event_camera_command(u32 count);

    /**
     * @brief The base script's event camera switch: only record the event mode.
     * @param flags Bit 0 turns the event mode on.
     */
    virtual void set_event_camera(u32 flags);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 switch_music(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 start_default_track(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 select_music_track(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_music_track(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 create_positioned_sound_object(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 create_sound_object_with_vectors(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 create_named_sound_object(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 create_sound_object(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 stop_sound(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 change_sound(u32 count);

    virtual s32 ignore_opcode_c2(u32 count);

    virtual s32 ignore_opcode_c3(u32 count);

    virtual s32 ignore_opcode_c4(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 move_music_level(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 create_scene_loader(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 wait_for_loader(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 release_scene_loader(u32 count);

    virtual s32 ignore_opcode_d7(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 load_music_command(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 wait_for_music_load(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 stop_music_command(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_reverb(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 wait_for_music_position(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 request_music_command(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 start_movie(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 wait_for_movie(u32 count);

    virtual s32 ignore_opcode_d8(u32 count);

    virtual s32 ignore_opcode_d9(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 start_movie_slot(u32 count);

    /**
     * @brief Store the result of the two-word resident-flag check as the script result.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    virtual s32 check_resident_flag(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 wait_for_rising_message(u32 count);

    /**
     * @brief Store the catalog price of the item type in the next script word as the script result.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    virtual s32 store_item_price(u32 count);

    virtual s32 store_zero_result(u32 count);

    /**
     * @brief Add the next script word (or variable 0 when bit 0 of a second word is set) to the stored Fol and store
     *        the
     * sum as the script result.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    virtual s32 add_fol(u32 count);

    /**
     * @brief Script command: equip or take off a character's item, or check which item is equipped.
     *
     * The operands are the character number (zero for everyone when checking), the equipment slot (negative for any
     * slot
     * when checking), the item type (negative to take the slot's item off) and optionally flags; flag bit 0 only
     * checks.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    virtual s32 equip_item(u32 count);

    /**
     * @brief Add the character in the next script word (1 to 10) to the party and make them a party member inventor.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    virtual s32 add_character_to_party(u32 count);

    /**
     * @brief Take the character in the next script word (1 to 10) out of the party and of the inventor list.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    virtual s32 remove_character_from_party(u32 count);

    /**
     * @brief Move the character in the second script word into the party slot in the first, refreshing the character
     *        state when they swapped.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    virtual s32 swap_party_character(u32 count);

    /**
     * @brief Once per script, store the party's character IDs in variables 32 to 39 and the settings byte unk21.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    virtual s32 save_party(u32 count);

    /**
     * @brief Undo save_party: move each saved character back into its party slot, re-equip the party characters
     * without one, restore the settings byte unk21 and revive the party.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    virtual s32 restore_party(u32 count);

    /**
     * @brief Recover or check the party with the next script word's bits and, when a second word follows, its amount.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    virtual s32 recover_party_command(u32 count);

    /**
     * @brief Add a signed amount to a settings grid cell and store the new value as the script result.
     *
     * The next word holds the column in its low byte and the row in the byte above; the word after it holds the amount
     * as
     * a float.
     * @param count Number of command operand words.
     * @return One, or zero when the settings are missing.
     */
    virtual s32 add_relationship_value(u32 count);

    /**
     * @brief Store whether the character in the next script word is in the party as the script result.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    virtual s32 is_character_in_party(u32 count);

    virtual s32 store_one_result(u32 count);

    /**
     * @brief Skip this command; the display script runs it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 open_tactics_menu(u32 count);

    /**
     * @brief Store the number of party characters with the first limit type as the script result.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    virtual s32 store_party_size(u32 count);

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
     * @brief Turn drawing of every message window and of the choice window on or off.
     * @param value Nonzero to draw them.
     */
    void set_windows_drawn(u8 value);

    /**
     * @brief Destroy the script's attachments and its special attachment.
     */
    void destroy_attachments();

    /**
     * @brief Add the character to the first free party slot, restoring its stored inventor record when there is one or
     * setting it up fresh otherwise, then refresh the character state if the first three slots changed.
     * @param character_id Character to add.
     */
    void add_to_party(s32 character_id);

    /**
     * @brief Copy the low ten bits of the settings' sealed halfword into the first ten script variables.
     * @return Always 1.
     */
    s32 load_sealed_variables();

    /**
     * @brief Store the first ten script variables as bits of the settings' sealed halfword and reseal the record, when
     *        it
     *        passes its checksum.
     * @return Always 1.
     */
    s32 store_sealed_variables();

    /**
     * @brief Report whether a party member without a stat limit has an equipped item with factor 0xA1 or 0xA2.
     * @return Always 1.
     */
    s32 has_factor_item_equipped();

    /**
     * @brief Change the difficulty for a script, keeping the original in script variable 18 until it's restored.
     * @return Always 1.
     */
    s32 change_difficulty();

    /**
     * @brief Give each party slot the character in its variable, or clear it back to the party member, then refresh the
     *        character state.
     * @return Always 1.
     */
    s32 assign_party_slots();

    /**
     * @brief Add a FieldFountainEffect effect placed, rotated and set up from the script's float arguments.
     * @return Always 1.
     */
    s32 add_rotated_effect();

    /**
     * @brief Store the game's language in the first variable.
     * @return Always 1.
     */
    s32 store_language();

    /**
     * @brief Create a FieldDiscChangeScreen in the renderer's list and wait a frame.
     * @return Always 1.
     */
    s32 add_marker_overlay();

    /**
     * @brief Lock or unlock the script's messages as the first variable says; locked message windows ignore page
     *        presses and text speed changes.
     * @return Always 1.
     */
    s32 set_locked_messages();

    /**
     * @brief Turn the fixed frame step on or off with bit 0 of the first variable.
     * @return Always 1.
     */
    s32 set_fixed_frame_step();

    /**
     * @brief Store the ids of the characters in the first three party slots in the first three variables (-1 for an
     *        empty one) and their number as the script result.
     * @return Always 1.
     */
    s32 store_party_ids();

    /**
     * @brief Create a FieldGlowBurst at the position in the first three variables, facing the next three, and add it
     *        to the update list.
     * @return Always 1.
     */
    s32 add_glow_burst();

    /**
     * @brief Light or unlight the script's owner actor as the first variable says, and have its lights refreshed.
     * @return One, or zero (waiting a frame) while the actor has no scene.
     */
    s32 set_owner_lit();

    /**
     * @brief Create a FieldStreamEffect from the script variables and add it to the context's effect list.
     * @return Always 1.
     */
    s32 add_stream();

    /**
     * @brief Restart the field's key-0 grid effect from the script's float arguments.
     * @return Zero, with the wait at 0x14 set to 1, when the effect has no grid, otherwise 1.
     */
    s32 restart_grid_effect();

    /**
     * @brief Add four grid effects per count in the script's first argument, each starting 30 frames after the last.
     * @return Always 1.
     */
    s32 add_grid_effects();

    /**
     * @brief Swap the party slot's record and equipment with the character's, searching the party first and then the
     * stored inventors.
     * @param slot Party slot to fill.
     * @param character_id Character to move into the slot, 1 to 10.
     * @return 1 when the records were swapped, 0 when the ID is out of range, already in the slot or not found.
     */
    s32 swap_party_slot(s32 slot, s32 character_id);

    /**
     * @brief Clear the status flags of every regular party character that has one, and give it at least 1 HP and 1 MP.
     */
    void revive_party();

    /**
     * @brief Take the character out of the party: reset its stored inventor copies, store it in the first free inventor
     * slot, then, if no active character is left in the first three slots, move character 1 (or the first other active
     * one) into slot 0 and refresh the character state.
     * @param character_id Character to remove.
     */
    void remove_from_party(s32 character_id);

    /**
     * @brief Set, clear and read a game flag, or add or remove items of a type.
     * @param first Flag number with bit 31 set, or item type.
     * @param second Signed change.
     * @return The flag's state, or the type's inventory count (-1 when an item can't be added).
     */
    s32 game_flag_command(u32 first, u32 second);

    /**
     * @brief Find a record in the script resource's sentinel-terminated table.
     * @param key Record key to find, or -1 to return the first record.
     * @return Matching record, or null when the table is absent or the key is missing.
     */
    FieldScriptRecord* find_resource_record(s32 key);

    /**
     * @brief Write a script variable word or packed runtime flag.
     * @param key Storage kind in the top nibble and index in the low 12 bits, or 0xFFFF for the result.
     * @param value Value to write; packed flags use its truth value.
     */
    void write_script_variable(s32 key, u32 value);

    void* script_data;
    const u32* current;
    // The older Field build (1070-00) has no fallback resources.
#ifndef SO3_FIELD_1070
    void* fallback_resources;
#endif
    u32 resource_slot;
    FieldScriptMessageWindow* windows[16];
    FieldScriptChoiceWindow* choice_window;
    u32 previous_instruction_index;
    u8 unk59c;
    u8 halted : 1;
    u8 locked_messages : 1;
    u8 invention_info_open : 1;
    u8 use_fallback_resources : 1;
    u8 unk59d_4_7 : 4;
    u8 unk59e[2];
};

#endif
