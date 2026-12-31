#ifndef SO3_OVERLAYS_1067_00_FLD_SCENARIO_H
#define SO3_OVERLAYS_1067_00_FLD_SCENARIO_H

#include "types.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/movie_player.h"
#include "overlays/1067-00/script_list_window.h"

class FieldDisplayScript;
class FieldTextureTransition;
struct FieldVec4A;
class LibContainer;

/** Display effects owned by the field object; the first is the screen transition. */
struct FieldDisplayEffects
{
    union
    {
        FieldColorTransition* transition;
        FieldListObject* objects[8];
        FieldColorTransition* transitions[8];
    };
};

/** The field context's script: FieldScript plus the commands that drive the camera, actors, windows and movies. */
class FieldDisplayScript : public FieldScript, public FieldCharacterNames
{
public:
    /** @brief Clear the display effects and attachments, then fill the field command handler tables. */
    FieldDisplayScript();

    virtual ~FieldDisplayScript();

    /** @brief Release the display effects and attachments, then queue the object for release. */
    virtual void release();

    /** @brief Advance the script context unless the field is paused or has no object list. */
    virtual void update();

    /**
     * @brief Report whether the field may run its scripts.
     * @return One when the context has a map and no flag or pending work blocks it.
     */
    virtual s32 can_run_scripts();

    /**
     * @brief Scale script timing by the frame time step.
     * @return Frame time step.
     */
    virtual float current_scale();

#ifdef SO3_FIELD_1070
    /**
     * @brief Load script data as FieldScript::load_script does, then clear the saved player state and the script
     *        label.
     * @param data Script data.
     * @param keep_state Nonzero keeps the instruction index, the delay and the stack.
     */
    virtual void load_script(void* data, s32 keep_state);
#else
    /**
     * @brief Load script data as FieldScript::load_script does, then clear the saved player state and the script
     *        label.
     * @param data Script data.
     * @param fallback_resources Resource data loaded when the script data has none.
     * @param keep_state Nonzero keeps the instruction index, the delay and the stack.
     */
    virtual void load_script(void* data, void* fallback_resources, s32 keep_state);
#endif

    /**
     * @brief Skip a packet aimed at an object kind-2 lookup can't find, and mark packet mode 3, before passing it on.
     * @param offset Display offset.
     * @param packet Packet word: mode in bits 0-7, kind in bits 8-15, object key in bits 16-31.
     */
    virtual void select_packet(u32 offset, u32 packet);

    /**
     * @brief Find where to show a keyed field object's window on screen: project the object and the focus object, then
     *        place the window above or below them and keep it on screen.
     * @param width Window width.
     * @param height Window height.
     * @param x Receives the window's left edge.
     * @param y Receives the window's top edge.
     * @param identifier Field object key.
     */
    virtual void resolve_field_object_display_position(float x, float z, float* first, float* second, s32 identifier);

    /**
     * @brief Pass a mouth shape to a character.
     * @param mouth_shape FieldMouthShapes value.
     * @param identifier Object ID of the character.
     * @param weight Weight from 0 to 1 for a mouth morph.
     */
    virtual void set_object_mouth_shape(u8 mouth_shape, u32 identifier, float weight);

    /**
     * @brief Queue a voice line, played from the keyed object when positional.
     * @param music Music number whose bank holds the voice.
     * @param voice Voice in the bank.
     * @param text_length Length of the text the voice speaks.
     * @param window Message window slot showing the text.
     * @param key Key of the speaking object, or -1.
     * @param positional Whether to play the voice from the keyed object.
     * @return Voice slot.
     */
    virtual s32 queue_voice_line(s32 music, s32 voice, s32 text_length, s32 window, s32 key, u32 positional);

    /**
     * @brief Clear one or all field requests and optionally destroy the message windows.
     * @param index Request slot, or -1 for all slots.
     * @param release Whether to stop the read-ahead voice and destroy the windows.
     */
    virtual void stop_voices(s8 index, u32 release);

    /**
     * @brief Get what the mouth should do for a voice slot.
     * @param index Voice slot, or a negative value for none.
     * @return Code from the playing voice's lip data, zero while the voice waits, or -1 for a free or negative slot.
     */
    virtual s32 get_voice_state(s8 index);

    /**
     * @brief Get a field request's state.
     * @param index Request slot, or a negative value for none.
     * @return The slot's state, or -1 for a negative slot.
     */
    virtual s32 is_voice_playing(s8 index);

    /**
     * @brief Report whether the field context has no state target work left.
     * @return True when nothing is pending.
     */
    virtual bool has_no_pending_field_work();

    /** @brief Reassign the sound banks to the party's characters and rebuild the battle resource requests. */
    virtual void refresh_field_character_state();

    /**
     * @brief Read the text's voice and music cues into the field's sound list, switching to the bank they need.
     * @param slot Resource slot of the text.
     * @param key Key of the text in the slot.
     */
    virtual void pass_voice(s32 slot, u32 key);

    /**
     * @brief Report whether the field context has a display blend node; the window commands then clear the area
     *        behind a new window on interlaced output.
     * @return Nonzero when it has one.
     */
    virtual s32 has_display_blend_node();

    /**
     * @brief Return from a script call; leaving a mode-3 call refreshes the caller's object and the focus.
     * @param count Number of command operand words.
     * @return The base command's result.
     */
    virtual s32 pop_call_frame(u32 count);

    /**
     * @brief Run the sub-command the next script word selects from the display command table.
     * @param count Argument count (unused).
     * @return The command's result, or 1 for a command number past the table.
     */
    virtual s32 run_subcommand(u32 count);

    /**
     * @brief Open the event-skip window when the player may act and event skipping is enabled.
     * @param count Argument count (unused).
     * @return Zero while the player may not act, otherwise one.
     */
    virtual s32 open_event_skip_window(u32 count);

    /**
     * @brief Start a screen transition from the script operands.
     * @param count Argument count; a fifth and sixth argument set the last two transition values.
     * @return Always one.
     */
    virtual s32 start_transition(u32 count);

    /**
     * @brief Script command: wait while a screen transition runs.
     * @param has_index Nonzero when the command has an operand: the effect slot, or -1 for the texture transition.
     * @param count Argument count.
     * @return Zero while the transition runs, otherwise one.
     */
    virtual s32 wait_for_transition(u32 count);

    /**
     * @brief Script command: vibrate the pad.
     * @param count Argument count; a third argument sets the ramp duration.
     * @return Always one.
     */
    virtual s32 vibrate_pad(u32 count);

    /**
     * @brief Script command: place a save point at a position and rotation.
     * @param count Number of operands; an eighth one holds flags, bit 0 setting draw flag 0x1000 on its scene entries.
     * @return Always 1.
     */
    virtual s32 add_save_point(u32 count);

    /**
     * @brief Script command: place a treasure chest, unless a chest of the same model is still waiting to activate.
     * @param count Argument count (unused).
     * @return Zero while the previous chest is waiting, otherwise one.
     */
    virtual s32 add_treasure_chest(u32 count);

    /**
     * @brief Script command: show or hide every save point.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 show_save_points(u32 count);

    /**
     * @brief Script command: stop the menu button opening the field menu (bit 0 of the operand set), or allow it again.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 lock_menu(u32 count);

    /**
     * @brief Set the field time scale from the current script float and reapply the time step.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_time_scale(u32 count);

    /**
     * @brief Set the display blend alpha from the current script float.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_blend_alpha(u32 count);

    /**
     * @brief Script command: open a field menu, and wait a frame.
     * @param count Argument count; a third argument replaces the default fade time of 20.
     * @return Always 1.
     */
    virtual s32 open_menu(u32 count);

    /**
     * @brief Script command: set the context's script map flag from the operand. Nothing in the field reads it; a
     *        retained map keeps it and a fresh map load clears it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_script_map_flag(u32 count);

    /**
     * @brief Script command: start a 50-tick timed field transition without its effect, and wait a frame.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 run_timed_transition(u32 count);

    /**
     * @brief Script command: set the packet the script runs when the timed field transition ends.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 set_transition_packet(u32 count);

    /**
     * @brief Script command: set the player's walk and run scales, leaving either alone unless positive.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_player_move_scales(u32 count);

    /**
     * @brief Script command: set the packet the script runs when the menu button opens the field menu.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_menu_open_packet(u32 count);

    /**
     * @brief Script command: set the packet the script runs once the field menu has closed.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_menu_close_packet(u32 count);

    /**
     * @brief Script command: allow the action prompt (bit 0 of the operand set) or block it.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 enable_action_prompt(u32 count);

    /**
     * @brief Create a cylindrical script shape and append it to the shape list.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 create_cylinder_script_shape(u32 count);

    /**
     * @brief Create a conditional cylindrical shape and append it to the script shape list.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 create_conditional_cylinder_shape(u32 count);

    /**
     * @brief Script command: remove and release the event shapes added with the owner key in the next script word.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 remove_owner_shapes(u32 count);

    /**
     * @brief Create a rectangular script shape and append it to the script shape list.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 create_rect_script_shape(u32 count);

    /**
     * @brief Create a conditional rectangular shape and append it to the script shape list.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 create_conditional_rect_shape(u32 count);

    /**
     * @brief Queue a delay on the selected actor's command list.
     * @param count Argument count (unused).
     * @return One.
     */
    virtual s32 queue_delay(u32 count);

    /**
     * @brief Queue removal of the selected actor and keep it unloaded meanwhile.
     * @param count Argument count (unused).
     * @return One.
     */
    virtual s32 queue_remove_actor(u32 count);

    /**
     * @brief Queue an alpha fade for the selected actor.
     * @param count Argument count (unused).
     * @return One.
     */
    virtual s32 queue_alpha_fade(u32 count);

    /**
     * @brief Queue a wait for the selected actor's alpha fade.
     * @param count Argument count (unused).
     * @return One.
     */
    virtual s32 queue_wait_alpha_fade(u32 count);

    /**
     * @brief Queue a restart of the selected actor's motion track with optional TRACK_UPDATE_ flags and lean scale.
     * @param count Operand count.
     * @return Always one.
     */
    virtual s32 queue_start_track(u32 count);

    /**
     * @brief Queue appending the operand track keys (ten words each) to the selected actor's motion track.
     * @param word_count Number of words to copy.
     * @param count Argument count.
     * @return One.
     */
    virtual s32 queue_append_track_keys(u32 count);

    /**
     * @brief Queue setting the repeat mode of the selected actor's motion track.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 queue_set_track_repeat_mode(u32 count);

    /**
     * @brief Queue a FieldWaitMovementCommand command with the optional operand flags on the selected object.
     * @param count Number of operand words.
     * @return Always one.
     */
    virtual s32 queue_wait_movement(u32 count);

    /**
     * @brief Queue a FieldMovementModeCommand mode command with the parameters its mode uses on the selected object.
     * @param count Number of operand words.
     * @return Always one.
     */
    virtual s32 queue_movement_mode(u32 count);

    /**
     * @brief Queue starting the script at the operand offset for the selected actor.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 queue_run_script(u32 count);

    /**
     * @brief Queue a move to a position with three integer components on the selected actor.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 queue_set_position(u32 count);

    /**
     * @brief Queue a move speed change on the selected actor; the operand is per hour and is converted to per frame.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 queue_set_move_speed(u32 count);

    /**
     * @brief Queue a FieldTurnCommand turn towards a heading or a direction on the selected object.
     * @param count Number of operand words; two selects the heading form.
     * @return Always one.
     */
    virtual s32 queue_turn(u32 count);

    /**
     * @brief Queue a turn toward the object with a key, with a duration and an optional offset, on the selected actor.
     * @param count Number of operand words.
     * @return Always one.
     */
    virtual s32 queue_face_object(u32 count);

    /**
     * @brief Queue a scale change over a duration on the selected actor.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 queue_scale(u32 count);

    /**
     * @brief Queue an enemy behavior with optional scalars and point list on the selected actor.
     * @param count Number of operand words.
     * @return Always one.
     */
    virtual s32 queue_enemy_behavior(u32 count);

    /**
     * @brief Queue setting or clearing actor features with a mask, a flag and an optional scalar on the selected actor.
     * @param count Number of operand words.
     * @return Always one.
     */
    virtual s32 queue_set_actor_features(u32 count);

    /**
     * @brief Queue a jump on the selected actor: an angle in degrees from the way it faces, a fall speed and a forward
     *        speed.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 queue_jump(u32 count);

    /**
     * @brief Queue a wait for the selected actor to land.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 queue_wait_landing(u32 count);

    /**
     * @brief Queue a talk script change on the selected actor.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 queue_set_talk_script(u32 count);

    /**
     * @brief Queue a touch script change on the selected actor.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 queue_set_touch_script(u32 count);

    /**
     * @brief Queue look-at settings on the selected actor; a zero reach becomes effectively endless.
     * @param count Number of operand words.
     * @return Always one.
     */
    virtual s32 queue_look_at(u32 count);

    /**
     * @brief Queue a motion set change on the selected actor.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 queue_select_motion_set(u32 count);

    /**
     * @brief Queue breaking the selected named actor, or resetting its pose, as the operand flags say.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 queue_break_named_actor(u32 count);

    /**
     * @brief Queue holding the selected rigid body asleep, or letting it go with an optional push.
     * @param count Number of operand words.
     * @return Always one.
     */
    virtual s32 queue_hold_body(u32 count);

    /**
     * @brief Queue an intensity fade on the selected light actor, defaulting the target to its initial intensity.
     * @param count Number of operand words.
     * @return Always one.
     */
    virtual s32 queue_fade_light_intensity(u32 count);

    /**
     * @brief Queue aiming the selected actor's light at an object plus an offset.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 queue_aim_light(u32 count);

    /**
     * @brief Set or clear the mask in the selected actor's footprint flags, as the second operand's bit 0 says.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 set_footprint_flags(u32 count);

    /**
     * @brief Queue two scalars for one of the selected actor's face morphs.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 queue_set_face_morph(u32 count);

    /**
     * @brief Queue a change of the selected actor's eye mode.
     * @param count Number of operand words.
     * @return Always one.
     */
    virtual s32 queue_set_eye_mode(u32 count);

    /**
     * @brief Queue a sound with five operand words and an optional name on the selected actor.
     * @param count Number of operand words.
     * @return Always one.
     */
    virtual s32 queue_play_sound(u32 count);

    /**
     * @brief Queue stopping the sound with an id on the selected actor.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 queue_stop_sound(u32 count);

    /**
     * @brief Queue a volume and voice change of the sound with an id on the selected actor.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 queue_change_sound(u32 count);

    /**
     * @brief Make the selected actor start talking after its queued commands.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 queue_start_talking(u32 count);

    /**
     * @brief Make the selected actor stop talking after its queued commands.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 queue_stop_talking(u32 count);

    /**
     * @brief Queue setting the script the selected named actor runs when it breaks.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 queue_set_break_script(u32 count);

    /**
     * @brief Queue setting the script the selected named actor runs when it wakes up.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 queue_set_wake_script(u32 count);

    /**
     * @brief Queue an attach-to-keyed-object command on the selected object.
     * @param count Number of operand words; without a name the name is cleared.
     * @return Always one.
     */
    virtual s32 queue_attach_actor(u32 count);

    /**
     * @brief Queue a move of the selected actor's gaze: a goal for each eye and a frame count.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 queue_move_gaze(u32 count);

    /**
     * @brief Queue a change of the picture on the selected actor's eye textures.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 queue_set_gaze_cell(u32 count);

    /**
     * @brief Queue putting the selected light actor back to its first values.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 queue_restore_light(u32 count);

    /**
     * @brief Queue giving the selected named actor the operand break flag.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 queue_set_break_flag(u32 count);

    /**
     * @brief Queue setting the eye, mouth and eyelid pictures the mask picks on the selected actor.
     * @param count Number of operand words; the mask defaults to both rows without a second word.
     * @return Always one.
     */
    virtual s32 queue_set_face_parts(u32 count);

    /**
     * @brief Load an alternative model for each operand on the selected character, or release its attached resources
     * when the first operand is -1.
     * @param count Number of operand words.
     * @return Always one.
     */
    virtual s32 load_alternative_models(u32 count);

    /**
     * @brief Move the selected actor to a keyed object's position and heading, optionally syncing their animation
     *        frames.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 snap_to_object(u32 count);

    /**
     * @brief Queue switching the selected actor to an alternative model, or back to its own.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 queue_select_model(u32 count);

    /**
     * @brief Queue a draw-layer change on the selected actor.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 queue_set_draw_layers(u32 count);

    /**
     * @brief Queue a physics start delay on the selected object.
     * @param count Argument count (unused).
     * @return One.
     */
    virtual s32 queue_set_physics_delay(u32 count);

    /**
     * @brief Queue a light mask change on the selected actor.
     * @param count Argument count (unused).
     * @return One.
     */
    virtual s32 queue_set_light_mask(u32 count);

    /**
     * @brief Queue showing or hiding a named scene entry of the selected actor.
     * @param count Argument count (unused).
     * @return One.
     */
    virtual s32 queue_show_scene_entry(u32 count);

    /**
     * @brief Queue a request to run the selected object's link lists ahead by the script's ticks, with its flags.
     * @param count Argument count (unused).
     * @return One.
     */
    virtual s32 queue_link_fast_forward(u32 count);

    /**
     * @brief Clear the selected actor's second list, then queue one command per five operand words that adds an
     *        animation command to it.
     * @param count Number of operand words.
     * @return Zero while the actor is busy or has no animation list, otherwise one.
     */
    virtual s32 queue_start_animation(u32 count);

    /**
     * @brief Queue starting the selected actor's queued idle commands with the optional options word.
     * @param count Number of operand words.
     * @return Always one.
     */
    virtual s32 queue_start_idle_commands(u32 count);

    /**
     * @brief Queue a wait for the selected actor's idle command list.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 queue_wait_idle_commands(u32 count);

    /**
     * @brief Queue a delay on the selected actor's idle command list.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 queue_idle_delay(u32 count);

    /**
     * @brief Queue a restart of the selected actor's idle command list.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 queue_restart_idle_commands(u32 count);

    /**
     * @brief Create an actor once a previously selected actor is ready.
     * @param count Number of operands supplied.
     * @return Zero while the previous actor is waiting, otherwise one.
     */
    virtual s32 create_actor_after_previous(u32 count);

    /**
     * @brief Create a FieldEnemyActor actor unless its event flag is set or a previously selected actor is waiting.
     * @param count Number of operands supplied; a ninth operand selects the event flag.
     * @return Zero while the previous actor is waiting, otherwise one.
     */
    virtual s32 create_enemy_actor(u32 count);

    /**
     * @brief Create a named actor when the resident timer allows it.
     * @param count Number of script operands.
     * @return One when the actor was queued, zero while waiting.
     */
    virtual s32 create_actor_when_timer_allows(u32 count);

    /**
     * @brief Create a named actor once the resident focus is ready.
     * @param count Argument count (unused).
     * @return Zero while waiting for the focus, otherwise one.
     */
    virtual s32 create_actor_when_focused(u32 count);

    /**
     * @brief Create the actor that drives a named light of the map, once the map is ready.
     * @param count Argument count (unused).
     * @return One when the actor was queued, zero while waiting.
     */
    virtual s32 create_map_light_actor(u32 count);

    /**
     * @brief Create an actor at script coordinates or a matching resident position.
     * @param count Argument count (unused).
     * @return One.
     */
    virtual s32 create_actor_at(u32 count);

    /**
     * @brief Set the selected character's step sound kind.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 set_step_sound_kind(u32 count);

    /**
     * @brief Set the selected character's step sound, or clear it and set its ground kind and sound bank.
     * @param count Number of operand words.
     * @return Always one.
     */
    virtual s32 set_step_sound(u32 count);

    /**
     * @brief Create a light and the actor that drives it from the script operands.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 create_light_actor(u32 count);

    /**
     * @brief Detach the selected object from the object manager and release it.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 remove_selected_object(u32 count);

    /**
     * @brief Wait while the selected actor has command-list activity.
     * @param count Argument count (unused).
     * @return Zero while waiting, otherwise one.
     */
    virtual s32 wait_for_actor(u32 count);

    /**
     * @brief Reset the actor command queue and attached scalar track.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 reset_actor_command_queue(u32 count);

    /**
     * @brief Clear the selected actor's animation key and second command list, then reset its state.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 restart_idle_motion(u32 count);

    /**
     * @brief Queue a callback while resident actors have pending commands.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 wait_for_actor_commands(u32 count);

    /**
     * @brief Create and register the selected resource loader.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 create_resource_loader(u32 count);

    /**
     * @brief Wait until the resource loader with the operand key has finished.
     * @param count Argument count (unused).
     * @return Zero while waiting, otherwise one.
     */
    virtual s32 wait_for_resource_loader(u32 count);

    /**
     * @brief Wait for pending releases, then remove requested resource entries.
     * @param count Operand count.
     * @return Zero while waiting, otherwise one.
     */
    virtual s32 remove_resource_entries(u32 count);

    /**
     * @brief Set how many wagons the selected actor pulls.
     * @param count Argument count (unused).
     * @return One.
     */
    virtual s32 set_actor_wagon_count(u32 count);

    /**
     * @brief Link the objects whose ids are in the operands (up to 24) to the selected named actor, and set whether
     *        they hold it from bit 31 of the first operand.
     * @param count Operand count.
     * @return One.
     */
    virtual s32 set_linked_actors(u32 count);

    /**
     * @brief Set the selected actor's turn duration scale.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 set_turn_duration_scale(u32 count);

    /**
     * @brief Set the height offset of both of the selected actor's foot placements from the script float.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 set_foot_height_offset(u32 count);

    /**
     * @brief Queue having the selected actor open the nearest free door.
     * @param count Number of operand words.
     * @return Always one.
     */
    virtual s32 queue_open_nearest_door(u32 count);

    /**
     * @brief Queue a wait while the selected actor is still going through a door.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 queue_wait_door(u32 count);

    /**
     * @brief Queue closing the first door the selected actor drives near it, with an optional close sound.
     * @param count Number of operand words.
     * @return Always one.
     */
    virtual s32 queue_close_nearby_door(u32 count);

    /**
     * @brief Set the screen step as the base command does, and keep it in the field context for a saved field.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_screen_step(u32 count);

    /**
     * @brief Switch the player to its shadow copies (bit 0 set) or shadow models in five seconds.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 schedule_player_shadow_switch(u32 count);

    /**
     * @brief Show or hide every enemy actor, as the operand's bit 0 says.
     * @param count Argument count (unused).
     * @return One.
     */
    virtual s32 set_enemies_visible(u32 count);

    /**
     * @brief Show or hide the models of every enemy actor, as the operand's bit 0 says.
     * @param count Argument count (unused).
     * @return One.
     */
    virtual s32 set_enemy_models_visible(u32 count);

    /**
     * @brief Store the selected object's position and object id in the script's vector result.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 store_selected_position(u32 count);

    /**
     * @brief Queue a switch to the named scene camera; a nonzero byte after the name also places the camera.
     * @param count Operand count supplied by the dispatcher.
     * @return Always one.
     */
    virtual s32 switch_named_camera(u32 count);

    /**
     * @brief Queue a target position for the selected motion; option bit 0 eases toward it instead of jumping.
     * @param count Argument count (unused).
     * @return One.
     */
    virtual s32 queue_camera_position(u32 count);

    /**
     * @brief Queue a new track for the selected motion, copying its keys and optional timing pairs from the script.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 queue_camera_track(u32 count);

    /**
     * @brief Queue a ground distance change on the selected motion's list.
     * @param count Argument count (unused).
     * @return One.
     */
    virtual s32 queue_camera_distance(u32 count);

    /**
     * @brief Queue a change of the camera offset's length.
     * @param count Argument count (unused).
     * @return One.
     */
    virtual s32 queue_camera_offset_length(u32 count);

    /**
     * @brief Queue a zoom change on the selected motion's list.
     * @param count Argument count (unused).
     * @return One.
     */
    virtual s32 queue_camera_zoom(u32 count);

    /**
     * @brief Queue a height change for the selected motion.
     * @param count Argument count (unused).
     * @return One.
     */
    virtual s32 queue_camera_height(u32 count);

    /**
     * @brief Queue a roll change, converted from script degrees.
     * @param count Argument count (unused).
     * @return One.
     */
    virtual s32 queue_camera_roll(u32 count);

    /**
     * @brief Queue a yaw turn, converted from script degrees.
     * @param count Argument count (unused).
     * @return One.
     */
    virtual s32 queue_camera_turn(u32 count);

    /**
     * @brief Queue the start of the selected motion's track, once an event runs.
     * @param count Argument count (unused).
     * @return One.
     */
    virtual s32 queue_start_camera_track(u32 count);

    /**
     * @brief Set the object the focus follows and the camera mode (orbit, free, or behind the object at given offsets).
     * @param count Operand count.
     * @return Always one.
     */
    virtual s32 set_camera_follow_target(u32 count);

    /**
     * @brief Queue a wait until the selected motion stops moving.
     * @param count Argument count (unused).
     * @return One.
     */
    virtual s32 queue_wait_camera_motion(u32 count);

    /**
     * @brief Queue a delay that starts once an event runs.
     * @param count Argument count (unused).
     * @return One.
     */
    virtual s32 queue_camera_delay(u32 count);

    /**
     * @brief Drop the selected motion's queued commands and its track.
     * @param count Argument count (unused).
     * @return One.
     */
    virtual s32 clear_camera_commands(u32 count);

    /**
     * @brief Save the camera view and the focus position, waiting while the default camera is shown.
     * @param count Argument count (unused).
     * @return Zero for the default name, otherwise one.
     */
    virtual s32 save_camera_view(u32 count);

    /**
     * @brief Return the focus and the camera to the saved view.
     * @param count Argument count (unused).
     * @return One.
     */
    virtual s32 restore_camera_view(u32 count);

    /**
     * @brief Wait until the selected motion's command list is done.
     * @param count Argument count (unused).
     * @return Zero while waiting, otherwise one.
     */
    virtual s32 wait_camera_commands(u32 count);

    /**
     * @brief Set the camera motion's script flag from the operand's bit 0; the field code never reads it.
     * @param count Argument count (unused).
     * @return One.
     */
    virtual s32 set_camera_script_flag(u32 count);

    /**
     * @brief Queue a colour fade on the selected actor.
     * @param count Number of operand words; fewer than three starts from the object's colour.
     * @return Always one.
     */
    virtual s32 queue_color_fade(u32 count);

    /**
     * @brief Queue a wait for the selected actor's colour fade.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 queue_wait_color_fade(u32 count);

    /**
     * @brief Set the camera's depth-of-field aperture (an f-number) at once, the active camera's copy clamped to
     *        1..44, or ease it there over a number of frames, 15 unless the second operand gives one.
     * @param count Operand count.
     * @return One.
     */
    virtual s32 set_aperture(u32 count);

    /**
     * @brief Queue a display effect request: the operand's low byte is its level and bit 8 its mode.
     * @param count Argument count (unused).
     * @return One.
     */
    virtual s32 queue_display_effect(u32 count);

    /**
     * @brief Focus the camera at its look-at point (mode 0), at an object (mode 1), or with depth of field (mode 2).
     * @param count Operand count.
     * @return One.
     */
    virtual s32 set_camera_focus_distance(u32 count);

    /**
     * @brief Set the camera's lean mode; turning leaning off eases the roll back to zero.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 set_camera_lean(u32 count);

    /**
     * @brief Start or stop the camera's random sway.
     * @param count Argument count (unused).
     * @return One.
     */
    virtual s32 set_camera_sway(u32 count);

    /**
     * @brief Queue a near fog change.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 queue_near_fog(u32 count);

    /**
     * @brief Queue a zoom along a curve whose points stay in the script.
     * @param count Operand count.
     * @return Always one.
     */
    virtual s32 queue_zoom_curve(u32 count);

    /**
     * @brief Skip this command, as the base script does.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 ignore_opcode_d0(u32 count);

    /**
     * @brief Set context bounds and optionally select a named entry.
     * @param count Number of command operands.
     * @return Always one.
     */
    virtual s32 set_camera_depth_range(u32 count);

    /**
     * @brief Script command: start a field update callback at a position, with an optional angle in degrees and extra
     * words, and clear context flag 2 at offset 0xDD.
     * @param count Number of argument words.
     * @return Always 1.
     */
    virtual s32 change_map(u32 count);

    /**
     * @brief Script command: tint the map toward a colour over a duration, reusing the script's tint if it has one.
     * @param count Argument count (unused).
     * @return 1.
     */
    virtual s32 tint_map(u32 count);

    /**
     * @brief Script command: during an event, start loading a map's resources.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 queue_event_map_load(u32 count);

    /**
     * @brief Start a camera shake from the script's arguments: strength and duration, then optionally the ramp duration
     *        and a raw float speed (zero and one when left out).
     * @param count Number of arguments.
     * @return One.
     */
    virtual s32 shake_camera(u32 count);

    /**
     * @brief Stop the script's camera shake, if it has one.
     * @param count Argument count (unused).
     * @return One.
     */
    virtual s32 stop_camera_shake(u32 count);

    /**
     * @brief Script command: add a shape to the current map unless it has one with the key, waiting until the map is
     * ready.
     * @param count Argument count (unused).
     * @return 1 once handled, or 0 to retry next frame.
     */
    virtual s32 add_map_shape(u32 count);

    /**
     * @brief Script command: remove a shape from the current map.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 remove_map_shape(u32 count);

    /**
     * @brief Script command: set or clear a flag of the current map's shapes.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_map_shape_flag(u32 count);

    /**
     * @brief Script command: start one of the current map's animations.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 play_map_animation(u32 count);

    /**
     * @brief Script command: wait while one of the current map's animations plays.
     * @param count Argument count (unused).
     * @return Zero while the animation plays, otherwise one.
     */
    virtual s32 wait_for_map_animation(u32 count);

    /**
     * @brief Script command: show a script text as the map window's caption.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_map_caption(u32 count);

    /**
     * @brief Script command: move the map's light scale to a target over a duration.
     * @param count Number of arguments; with one, the target is the map's base light scale.
     * @return 1.
     */
    virtual s32 fade_light_scale(u32 count);

    /**
     * @brief Script command: set the map's step ground kind and step sound bank, leaving either alone when negative.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_step_sounds(u32 count);

    /**
     * @brief Script command: add map flags to the current map object and apply the newly set ones.
     *
     * Bit 3 rebuilds the field's model entries, bit 4 those of every listed actor that wants it, bit 6 goes to the
     * context's FieldItemPanel, bit 8 turns on the model lights, bit 11 sets the clear colour from the model, and
     * bits 24 and 25 move the sound listener.
     * @param count Argument count (unused).
     * @return 1, or 0 with the wait cleared when there is no current field.
     */
    virtual s32 add_map_flags(u32 count);

    /**
     * @brief Script command: show or hide the current map scene's kind-1 entries (see
     *        FieldSceneEntryVisibility::update).
     * @param count Number of arguments; the distance defaults to 1000.
     * @return 1.
     */
    virtual s32 set_scene_entry_visibility(u32 count);

    /**
     * @brief Script command: open the named door of the current map object, waiting until the object is ready.
     * @param count Number of argument words.
     * @return 1 once started, or 0 to retry next frame.
     */
    virtual s32 open_named_door(u32 count);

    /**
     * @brief Script command: close the named door of the current map object, waiting until the object is ready.
     * @param count Number of argument words.
     * @return 1 once started, or 0 to retry next frame.
     */
    virtual s32 close_named_door(u32 count);

    /**
     * @brief Script command: set up the renderer's glow pass (flags bit 0) or its blur pass.
     * @param count Argument count (unused).
     * @return 1.
     */
    virtual s32 set_screen_pass_command(u32 count);

    /**
     * @brief Script command: add a force field (directional, radial or cylinder) with its parameters, fade timing,
     *        position and orientation to the context's object slots.
     * @param count Argument count (unused).
     * @return 1.
     */
    virtual s32 add_force_field(u32 count);

    /**
     * @brief Script command: create an occluder node from the script's id, placement and size, and add it to the
     * context's occluder list.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 add_occluder(u32 count);

    /**
     * @brief Script command: remove every occluder with the given id.
     * @param count Argument count (unused).
     * @return Always one.
     */
    virtual s32 remove_occluders(u32 count);

    /**
     * @brief Create a delayed capsule shape from the script floats and add it to the update list.
     * @param count Argument count; an eleventh argument is the owner id.
     * @return Always 1.
     */
    virtual s32 add_capsule_shape(u32 count);

    /**
     * @brief Create a delayed box shape from the script floats and add it to the update list.
     * @param count Argument count; an eleventh argument is the owner id.
     * @return Always 1.
     */
    virtual s32 add_box_shape(u32 count);

    /**
     * @brief Move every delayed field shape with the given owner id to the next three script floats.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 move_shapes_by_owner(u32 count);

    /**
     * @brief Script command: remove every delayed field shape with the given owner id.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 remove_shapes_by_owner(u32 count);

    /**
     * @brief Script command: have the link system split each step into one substep per frame tick, or not.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 set_physics_substeps(u32 count);

    /**
     * @brief Start an encounter: read the battle id, level, formation and flags, roll the ambush flags from which way
     *        the
     *        script's owner and the player face each other, then queue the battle and record the owner's group.
     * @param count Number of operand words; a second word supplies the flags and the formation.
     * @return Always zero.
     */
    virtual s32 start_encounter(u32 count);

    /**
     * @brief Set the battle area that encounters use when the script passes no level.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    virtual s32 set_battle_area(u32 count);

    /**
     * @brief Read a resource id, a level and an optional mode word, then pass them to the field's resource handler.
     * @param count Number of operand words; a second word supplies the mode and, with bit 16 set, a signed offset.
     * @return Always one.
     */
    virtual s32 preload_battle(u32 count);

    /**
     * @brief Set the field's battle music from the next word.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    virtual s32 set_battle_music(u32 count);

    /**
     * @brief Set the music that plays after the scripted battle from the next word.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    virtual s32 set_after_battle_music(u32 count);

    /**
     * @brief Set or clear the battle option bits in the next word, as the following word's bit 0 says.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    virtual s32 set_battle_options(u32 count);

    /**
     * @brief Set the map to go to after the scripted battle, and where the player and camera are there.
     * @param count Number of operand words; without a sixth one the player faces the same way as the camera.
     * @return Always one.
     */
    virtual s32 set_after_battle_place(u32 count);

    /**
     * @brief Combine a temporary flag's truth value into the script result, like combine_variable_truth for key 0x5000
     *        plus the low halfword.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    virtual s32 combine_temporary_flag_truth(u32 count);

    /**
     * @brief Set temporary flag 0x5000 plus the next word to the following word.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    virtual s32 set_temporary_flag(u32 count);

    /**
     * @brief Clear every temporary flag (script keys 0x5000 and up).
     * @param count Number of command operand words.
     * @return Always 1.
     */
    virtual s32 clear_temporary_flags(u32 count);

    /**
     * @brief Run the base message-window command unless message windows are blocked.
     * @param count Number of command operand words.
     * @return 1 while blocked, otherwise the base command's result.
     */
    virtual s32 show_message(u32 count);

    /**
     * @brief Replace the script's fade label with a new one showing a text of the script's text slot.
     * @param object Script; the next two words are the style (corner bits, then the frame color) and the text key.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 show_script_label(u32 count);

    /**
     * @brief Script command: open the shop menu for the shop the operand names, and wait a frame.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 open_shop_menu(u32 count);

    /**
     * @brief Script command: open the item creation menu.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 open_item_creation_menu(u32 count);

    /**
     * @brief Script command: switch the event camera on (bit 0 of the flags) or off. Switching on saves the camera
     * owner's and the field image's state, narrows the camera and resets the player's motion; switching off restores
     * them, drops the depth of field and the player's event state, and restores the display and sound.
     * @param flags Bit 0 switches the camera on; bit 4 skips the mode-one command when switching on.
     */
    virtual void set_event_camera(u32 flags);

    /**
     * @brief Read a music track and a fade time from the script and switch to the track.
     * @param count Number of command operand words; unused.
     * @return One to advance to the following command.
     */
    virtual s32 switch_music(u32 count);

    /**
     * @brief Read the script's music fade time and start the default track with it.
     * @param count Number of command operand words; unused.
     * @return One to advance to the following command.
     */
    virtual s32 start_default_track(u32 count);

    /**
     * @brief Flush the sound queue when a track is selected, then remember the selected track.
     * @param count Number of command operand words; unused.
     * @return One to advance to the following command.
     */
    virtual s32 select_music_track(u32 count);

    /**
     * @brief Bring the waiting music track back with a fade-in, or fade the playing one out when none waits.
     * @param count Number of command operand words; unused.
     * @return One to advance to the following command.
     */
    virtual s32 queue_music_track(u32 count);

    /**
     * @brief Create a positioned sound object from eight script words and add it to the field's sound list.
     * @param count Number of command operand words; unused.
     * @return One to advance to the following command.
     */
    virtual s32 create_positioned_sound_object(u32 count);

    /**
     * @brief Create a sound object with two vectors from eleven script words and add it to the field's sound list.
     * @param count Number of command operand words; unused.
     * @return One to advance to the following command.
     */
    virtual s32 create_sound_object_with_vectors(u32 count);

    /**
     * @brief Create a named sound object from five script words and the name that follows them, and add it to the
     * field's sound list.
     * @param count Number of command operand words; unused.
     * @return One to advance to the following command.
     */
    virtual s32 create_named_sound_object(u32 count);

    /**
     * @brief Create a sound object from six script words and add it to the field's sound list.
     * @param count Number of command operand words; unused.
     * @return One to advance to the following command.
     */
    virtual s32 create_sound_object(u32 count);

    /**
     * @brief Read two script words and apply them to the field context.
     * @param count Argument count (unused).
     * @return One to advance to the following command.
     */
    virtual s32 stop_sound(u32 count);

    /**
     * @brief Read five script words and update the selected field-context entry.
     * @param count Argument count (unused).
     * @return One to advance to the following command.
     */
    virtual s32 change_sound(u32 count);

    /**
     * @brief Skip this command, as the base script does.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 ignore_opcode_c2(u32 count);

    /**
     * @brief Skip this command, as the base script does.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 ignore_opcode_c3(u32 count);

    /**
     * @brief Skip this command, as the base script does.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 ignore_opcode_c4(u32 count);

    /**
     * @brief Read a target level and a duration from the script and start moving the music level.
     * @param count Number of command operand words; unused.
     * @return One to advance to the following command.
     */
    virtual s32 move_music_level(u32 count);

    /**
     * @brief Start loading the sound bank with the operand key.
     * @param count Number of command operand words; unused.
     * @return One to advance to the following command.
     */
    virtual s32 load_sound_bank(u32 count);

    /**
     * @brief Wait until the sound bank with the operand key has loaded.
     * @param count Number of command operand words; unused.
     * @return Zero while waiting, otherwise one.
     */
    virtual s32 wait_for_sound_bank(u32 count);

    /**
     * @brief Release the sound bank with the key in the next word.
     * @param count Number of command operand words; unused.
     * @return One to advance to the following command.
     */
    virtual s32 release_sound_bank(u32 count);

    /**
     * @brief Skip this command, as the base script does.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 ignore_opcode_d7(u32 count);

    /**
     * @brief Apply the current script index to the field-context object.
     * @param count Number of command operand words; unused.
     * @return One to advance to the following command.
     */
    virtual s32 load_music_command(u32 count);

    /**
     * @brief Check the field-context attachment and set the receiver value on failure.
     * @param count Number of command operand words; unused.
     * @return One when the attachment state matches, otherwise zero.
     */
    virtual s32 wait_for_music_load(u32 count);

    /**
     * @brief Release the current field-context attachment.
     * @param count Number of command operand words; unused.
     * @return One to advance to the following command.
     */
    virtual s32 stop_music_command(u32 count);

    /**
     * @brief Store the current script word in the field-context state.
     * @param count Number of command operand words; unused.
     * @return One to advance to the following command.
     */
    virtual s32 set_reverb(u32 count);

    /** @brief Wait while music plays and its position is below the next word. */
    virtual s32 wait_for_music_position(u32 count);

    /**
     * @brief Apply two script words to the field-context state.
     * @param count Argument count (unused).
     * @return One to advance to the following command.
     */
    virtual s32 request_music_command(u32 count);

    /**
     * @brief Create the script's FieldChangeMovie once, add it to the update list and give it the next two script
     *        words.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    virtual s32 start_movie(u32 count);

    /**
     * @brief Wait on the script's movie: a negative operand stores its frame as the result, zero waits for it to end,
     * and a positive operand waits until it reaches that frame unless skipping is flagged.
     * @param count Number of command operand words.
     * @return Zero to run the command again, otherwise one.
     */
    virtual s32 wait_for_movie(u32 count);

    /**
     * @brief Skip this command, as the base script does.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 ignore_opcode_d8(u32 count);

    /**
     * @brief Skip this command, as the base script does.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 ignore_opcode_d9(u32 count);

    /**
     * @brief Create the script's movie slot and set it up from the operands: the movie key, the colour it fades in
     * to, the fade time, the frame width and height, the screen position, then the placement translation and rotation.
     * Nothing happens when the slot already exists.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    virtual s32 start_movie_slot(u32 count);

    /**
     * @brief Check the flag like the base command, then open a rising message window for a text key, taking the field's
     *        message hold flag.
     * @param count Number of argument words.
     * @return Zero when the command can't run yet, otherwise one.
     */
    virtual s32 check_resident_flag(u32 count);

    /**
     * @brief Wait a frame while a rising message window is open.
     * @param count Argument count (unused).
     * @return Zero while the window is open, otherwise one.
     */
    virtual s32 wait_for_rising_message(u32 count);

    /**
     * @brief Open the tactics menu without a fade.
     * @param count Argument count (unused).
     * @return Always 1.
     */
    virtual s32 open_tactics_menu(u32 count);

    /**
     * @brief Get a stored character name from the resident save section.
     * @param index One-based character slot.
     * @return The slot's fixed-width name.
     */
    virtual char* get_character_name(s32 index);

    /**
     * @brief Fill the static field script command handler tables.
     */
    void fill_command_tables();

    /**
     * @brief Initialize an actor from script operands and queue it after loading its resources.
     * @param actor Actor to initialize.
     * @param count Number of supplied operands.
     * @param previous Previously selected actor; unused.
     * @return One when queued, zero when actor resource loading fails.
     */
    s32 init_actor_from_script(FieldCharacterActor* actor, u32 count, FieldObject* previous);

    FieldDisplayEffects effects;
    FieldTextureTransition* texture_transition;
    LibContainer* label;
    FieldChangeMovie* movie;
    FieldMovieSlot* movie_slot;
    FieldEventSkipPrompt* event_skip_prompt;
    s32 event_call_flags;
#ifndef SO3_FIELD_1070
    u8 unk5dc[4];
#endif
    FieldVec4A return_position;
    FieldVec4A return_rotation;
    float return_camera_heading;
    u8 rising_message_open : 1;
#ifdef SO3_FIELD_1070
    u8 debug_screen_opened : 1;
    u8 debug_screen_closed : 1;
    u8 unk5f4_3_7 : 5;
#else
    u8 unk604_1_7 : 7;
#endif
    u8 unk605[0xB];
};

/**
 * @brief Test whether the field context's state target has work pending.
 * @return Nonzero while work is pending.
 */
static inline u8 field_work_pending()
{
    return g_field_context_ref->context->is_disc_notice_shown();
}

#endif
