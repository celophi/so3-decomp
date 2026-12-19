#ifndef SO3_OVERLAYS_1067_00_SCRIPT_OBJECT_H
#define SO3_OVERLAYS_1067_00_SCRIPT_OBJECT_H

#include "types.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/movie_player.h"
#include "overlays/1067-00/script_list_window.h"

class FieldDisplayScript;
struct FieldVec4A;
class LibContainer;
class LibListObject;

/**
 * @brief Return the current frame time step.
 * @param object Unused receiver.
 * @return Frame time step.
 */
float func_0020E4B0(void* object);

/**
 * @brief Return the fixed value 1.
 * @param object Receiver or first argument; unused.
 * @return Always 1.
 */
s32 func_0020E4E0(void* object);

/**
 * @brief Return the fixed value 1.
 * @param object Receiver or first argument; unused.
 * @return Always 1.
 */
s32 func_0020E4F0(void* object);

/** Display effects owned by the field object; the first is the screen transition. */
struct FieldDisplayEffects
{
    union
    {
        FieldScreenTransition* transition;
        FieldListObject* objects[8];
        FieldColorTransition* transitions[8];
    };
};

/** Partial field script object exposing context callbacks and character-name lookup. */
class FieldDisplayScript : public FieldScript, public FieldCharacterNames
{
public:
    FieldDisplayScript();

    virtual ~FieldDisplayScript();

    virtual void resolve_field_object_display_position(float x, float z, float* first, float* second, s32 identifier);

    virtual void send_object_face_event(u8 event, u32 identifier, float value);

    virtual s32 queue_voice_line(s32 music, s32 voice, s32 text_length, s32 window, s32 key, u32 positional);

    virtual void stop_voices(s8 index, u32 release);

    virtual s32 get_voice_state(s8 index);

    virtual s32 is_voice_playing(s8 index);

    virtual bool has_no_pending_field_work();

    virtual void refresh_field_character_state();

    virtual void pass_voice(s32 slot, u32 key);

    virtual s32 has_display_blend_node();

    /**
     * @brief Run the current script command through the command table.
     * @param count Argument count (unused).
     * @return The command's result, or 1 for a command number past the table.
     */
    virtual s32 func_slot0A0(u32 count);

    virtual char* get_character_name(s32 index);

    /**
     * @brief Report whether the field may run its scripts.
     * @return One when the context has a map and no flag or pending work blocks it.
     */
    virtual s32 can_run_scripts();

    /** @brief Advance the script context unless the field is paused or has no object list. */
    virtual void update();

    /** @brief Release the display effects and attachments, then queue the object for release. */
    virtual void release();

    /**
     * @brief Skip a packet aimed at an object kind-2 lookup can't find, and mark packet mode 3, before passing it on.
     * @param offset Display offset.
     * @param packet Packet word: mode in bits 0-7, kind in bits 8-15, object key in bits 16-31.
     */
    virtual void select_packet(u32 offset, u32 packet);

    /**
     * @brief Fill the static field script command handler tables.
     */
    void fill_command_tables();

    /**
     * @brief Open the event-skip window when the player may act and event skipping is enabled.
     * @return Zero while the player may not act, otherwise one.
     */
    s32 open_event_skip_window();

    /**
     * @brief Start a screen transition from the script operands.
     * @param count Argument count; a fifth and sixth argument set the last two transition values.
     * @return Always one.
     */
    s32 start_transition(u32 count);

    /**
     * @brief Return from a script call; leaving a mode-3 call refreshes the caller's object and the focus.
     * @param count Number of command operand words.
     * @return The base command's result.
     */
    u8 return_from_call(u32 count);

    s32 show_script_label();

    FieldDisplayEffects effects;
    FieldListObject* texture_transition;
    LibContainer* label;
    LibListObject* movie;
    FieldMovieSlot* movie_slot;
    FieldEventSkipPrompt* event_skip_prompt;
    s32 unk5d8;
    u8 unk5dc[4];
    FieldVec4A return_position;
    FieldVec4A return_rotation;
    float return_camera_heading;
    u8 rising_message_open : 1;
    u8 unk604_1_7 : 7;
    u8 unk605[0xB];
};

#endif
