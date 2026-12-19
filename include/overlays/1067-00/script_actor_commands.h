#ifndef SO3_OVERLAYS_1067_00_SCRIPT_ACTOR_COMMANDS_H
#define SO3_OVERLAYS_1067_00_SCRIPT_ACTOR_COMMANDS_H

#include "types.h"
#include "overlays/1067-00/object_lists.h"

struct FieldActorCommandState;
class FieldScriptAttachment;
class FieldObject;
class FieldActor;
class FieldCharacterActor;
struct FieldLateFlag30;
struct FieldCharacterSlotsView;
struct FieldRecords;
struct FieldArchiveListView;
class FieldSceneResourceLoader;
class FieldSceneResourceRequest;
struct FieldScriptCursorF32;
struct FieldScriptCursorS32;
struct FieldScriptCursorS8;
struct FieldScriptCursorU32;
struct FieldScriptCommandState;
struct FieldScriptVec;
struct FieldVec4A;
struct FieldWordAt210;

/** Four aligned floating-point components; C++ copies them as one 128-bit word. */
typedef FieldVec4A FieldVector2624;

/** Header for the script data block whose word at +8 points to its records. */
typedef struct FieldScriptData
{
    u8 unk00[8];
    u32 unk08;
} FieldScriptData;

struct FieldScriptRecord;

/** Script command state shared by field callback handlers. */
typedef struct FieldScriptCommandState
{
    /**
     * @brief Store the input system's elapsed seconds as the script result.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    s32 store_elapsed_seconds(u32 count);

    /**
     * @brief Switch the event camera with the next script word when its low nibble is 0 or 1, otherwise store whether
     * the event mode is on as the script result.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    s32 event_camera_command(u32 count);

    /**
     * @brief Store a random value between the next two script words as the script result.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    s32 store_random_value(u32 count);

    /**
     * @brief The base script's event camera switch: only record the event mode.
     * @param flags Bit 0 turns the event mode on.
     */
    void set_event_mode(u32 flags);

    /**
     * @brief Apply two script words to the field-context state.
     * @return One to advance to the following command.
     */
    s32 request_music_command();

    /**
     * @brief Combine a script variable's truth value into the script result.
     *
     * The low halfword of the next script word selects variable 0x2000 plus it; bit 0x40000 negates the value and bits
     * 0x30000 select store, and or or.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    s32 combine_variable_truth(u32 count);

    /**
     * @brief Create the script's movie slot and set it up from the operands: the movie key, the colour it fades in
     * to, the fade time, the frame width and height, the screen position, then the placement translation and rotation.
     * Nothing happens when the slot already exists.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    s32 start_movie_slot(u32 count);

    /**
     * @brief Store the catalog price of the item type in the next script word as the script result.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    s32 store_item_price(u32 count);

    /** @brief Compare the resident resource count with the current script word. */
    s32 wait_for_music_counter();

    s32 store_zero_result(u32 count);

    /**
     * @brief Set script variable 0x2000 plus the next word to the following word.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    s32 set_variable(u32 count);

    /**
     * @brief Store the number of party characters with the first limit type as the script result.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    s32 store_party_size(u32 count);

    /**
     * @brief Store the current script word in the field-context state.
     * @param count Number of command operand words; unused.
     * @return One to advance to the following command.
     */
    s32 set_reverb(u32 count);

    s32 ignore_display_opcode_d9(u32 count);

    /**
     * @brief Release the current field-context attachment.
     * @param count Number of command operand words; unused.
     * @return One to advance to the following command.
     */
    s32 stop_music_command(u32 count);

    s32 ignore_display_opcode_d8(u32 count);

    /**
     * @brief Check the field-context attachment and set the receiver value on failure.
     * @param count Number of command operand words; unused.
     * @return One when the attachment state matches, otherwise zero.
     */
    s32 wait_for_music_load(u32 count);

    /**
     * @brief Apply the current script index to the field-context object.
     * @param count Number of command operand words; unused.
     * @return One to advance to the following command.
     */
    s32 load_music_command(u32 count);

    s32 func_00286620(u32 count);

    /**
     * @brief Consume one script word and invoke the matching node's release handler.
     * @param count Number of command operand words; unused.
     * @return One to advance to the following command.
     */
    s32 release_scene_loader(u32 count);

    /**
     * @brief Wait on the script's movie: a negative operand stores its frame as the result, zero waits for it to end,
     * and a positive operand waits until it reaches that frame unless skipping is flagged.
     * @param count Number of command operand words.
     * @return Zero to run the command again, otherwise one.
     */
    s32 wait_for_movie(u32 count);

    /**
     * @brief Create a scene-resource loader for the script's key and register it with the field's loaders.
     * @param count Number of command operand words; unused.
     * @return One to advance to the following command.
     */
    s32 create_scene_loader(u32 count);

    /**
     * @brief Add the character in the next script word (1 to 10) to the party and set its inventor state to three.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    s32 add_character_to_party(u32 count);

    /**
     * @brief Create the script's FieldChangeMovie once, add it to the update list and give it the next two script words.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    s32 start_movie(u32 count);

    /**
     * @brief Add the next script word (or variable 0 when bit 0 of a second word is set) to the stored Fol and store the
     * sum as the script result.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    s32 add_fol(u32 count);

    /**
     * @brief Read a target level and a duration from the script and start moving the music level.
     * @param count Number of command operand words; unused.
     * @return One to advance to the following command.
     */
    s32 move_music_level(u32 count);

    s32 func_00286880(u32 count);

    s32 ignore_opcode_6c(u32 count);

    s32 func_00286890(u32 count);

    s32 ignore_opcode_0c(u32 count);

    s32 func_002868A0(u32 count);

    s32 ignore_opcode_02(u32 count);

    s32 ignore_opcode_03(u32 count);

    s32 ignore_opcode_04(u32 count);

    /**
     * @brief Read five script words and update the selected field-context entry.
     * @return One to advance to the following command.
     */
    s32 change_sound();

    s32 ignore_opcode_6d(u32 count);

    /**
     * @brief Store whether the character in the next script word is in the party as the script result.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    s32 is_character_in_party(u32 count);

    s32 ignore_opcode_6e(u32 count);

    s32 ignore_opcode_fc(u32 count);

    s32 ignore_opcode_89(u32 count);

    s32 ignore_opcode_8a(u32 count);

    /**
     * @brief Push the current script word, then the next one tagged with bit 30, onto the script stack.
     * @param count Operand count supplied by the dispatcher; unused.
     * @return Always 1.
     */
    s32 push_tagged_pair(u32 count);

    s32 ignore_opcode_8b(u32 count);

    s32 ignore_opcode_8c(u32 count);

    s32 ignore_opcode_8d(u32 count);

    s32 ignore_opcode_8e(u32 count);

    /**
     * @brief Read two script words and apply them to the field context.
     * @return One to advance to the following command.
     */
    s32 stop_sound();

    s32 ignore_opcode_bc(u32 count);

    s32 ignore_opcode_8f(u32 count);

    s32 ignore_opcode_c5(u32 count);

    /**
     * @brief Add a signed amount to a settings grid cell and store the new value as the script result.
     *
     * The next word holds the column in its low byte and the row in the byte above; the word after it holds the amount as
     * a float.
     * @param count Number of command operand words.
     * @return One, or zero when the settings are missing.
     */
    s32 add_relationship_value(u32 count);

    /**
     * @brief Push the current script word and the next one onto the script stack.
     * @param count Operand count supplied by the dispatcher; unused.
     * @return Always 1.
     */
    s32 push_pair(u32 count);

    s32 ignore_opcode_c6(u32 count);

    s32 ignore_opcode_e2(u32 count);

    s32 ignore_opcode_40(u32 count);

    s32 ignore_opcode_3f(u32 count);

    s32 ignore_opcode_3e(u32 count);

    s32 ignore_opcode_3d(u32 count);

    /**
     * @brief Create a sound object from six script words and add it to the field's sound list.
     * @param count Number of command operand words; unused.
     * @return One to advance to the following command.
     */
    s32 create_sound_object(u32 count);

    s32 ignore_opcode_3c(u32 count);

    s32 func_0021CBA0(u32 count);

    s32 ignore_opcode_11(u32 count);

    s32 func_0021CBB0(u32 count);

    s32 ignore_opcode_12(u32 count);

    s32 func_0021CBC0(u32 count);

    s32 ignore_opcode_13(u32 count);

    s32 func_0021CBD0(u32 count);

    s32 ignore_opcode_14(u32 count);

    s32 func_0021CBE0(u32 count);

    s32 ignore_opcode_18(u32 count);

    s32 func_0021CBF0(u32 count);

    s32 ignore_opcode_1a(u32 count);

    s32 func_0021CC00(u32 count);

    s32 ignore_opcode_29(u32 count);

    s32 func_0021CC10(u32 count);

    s32 ignore_opcode_1b(u32 count);

    s32 ignore_opcode_1c(u32 count);

    s32 ignore_opcode_1d(u32 count);

    /**
     * @brief Jump to one of two script targets, chosen by the guard at 0x424, skipping the command's operands.
     * @param count Operand count supplied by the dispatcher.
     * @return Always 0.
     */
    s32 jump_on_guard(u32 count);

    s32 ignore_opcode_1e(u32 count);

    /**
     * @brief Set the state of the inventor in the next script word to two.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    s32 set_inventor_state_two(u32 count);

    s32 ignore_opcode_1f(u32 count);

    /**
     * @brief Create a named sound object from five script words and the name that follows them, and add it to the
     * field's sound list.
     * @param count Number of command operand words; unused.
     * @return One to advance to the following command.
     */
    s32 create_named_sound_object(u32 count);

    s32 ignore_opcode_20(u32 count);

    s32 ignore_opcode_21(u32 count);

    s32 ignore_opcode_22(u32 count);

    /**
     * @brief Store the settings' sealed flag, plus two when widescreen is on, masked by the next word if any, as the script
     * result.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    s32 store_sealed_flag(u32 count);

    s32 ignore_opcode_23(u32 count);

    s32 ignore_opcode_25(u32 count);

    s32 ignore_opcode_2d(u32 count);

    s32 ignore_opcode_36(u32 count);

    s32 ignore_opcode_2e(u32 count);

    /**
     * @brief Jump to a script target, skipping the command's operands.
     * @param count Operand count supplied by the dispatcher.
     * @return Always 0.
     */
    s32 jump(u32 count);

    s32 ignore_opcode_2f(u32 count);

    s32 ignore_opcode_a1(u32 count);

    /**
     * @brief Create a sound object with two vectors from eleven script words and add it to the field's sound list.
     * @param count Number of command operand words; unused.
     * @return One to advance to the following command.
     */
    s32 create_sound_object_with_vectors(u32 count);

    s32 ignore_opcode_a4(u32 count);

    /**
     * @brief Add each script key that isn't set yet to the recent key list.
     * @param count Number of command operand words, one key each.
     * @return Always 1.
     */
    s32 add_recent_keys(u32 count);

    s32 ignore_opcode_a5(u32 count);

    s32 jump_to_instruction(u32 count);

    s32 ignore_opcode_a6(u32 count);

    s32 ignore_opcode_a9(u32 count);

    s32 jump_to_instruction_if_result(u32 count);

    s32 ignore_opcode_aa(u32 count);

    s32 ignore_opcode_ab(u32 count);

    s32 ignore_opcode_ac(u32 count);

    s32 ignore_opcode_af(u32 count);

    s32 ignore_opcode_2b(u32 count);

    s32 ignore_opcode_2c(u32 count);

    s32 ignore_opcode_b1(u32 count);

    s32 ignore_opcode_b2(u32 count);

    s32 wait_frames(u32 count);

    s32 ignore_opcode_b3(u32 count);

    s32 store_one_result(u32 count);

    s32 ignore_opcode_b5(u32 count);

    s32 ignore_opcode_ba(u32 count);

    s32 halt(u32 count);

    s32 ignore_opcode_b6(u32 count);

    s32 ignore_opcode_b8(u32 count);

    s32 clear_second_flags(u32 count);

    s32 ignore_opcode_b9(u32 count);

    s32 ignore_opcode_bf(u32 count);

    s32 ignore_opcode_9e(u32 count);

    s32 set_second_flag(u32 count);

    s32 ignore_opcode_9f(u32 count);

    s32 ignore_opcode_cc(u32 count);

    /**
     * @brief Create a positioned sound object from eight script words and add it to the field's sound list.
     * @param count Number of command operand words; unused.
     * @return One to advance to the following command.
     */
    s32 create_positioned_sound_object(u32 count);

    s32 ignore_opcode_cd(u32 count);

    s32 combine_second_flag_truth(u32 count);

    s32 ignore_opcode_ce(u32 count);

    s32 ignore_opcode_d5(u32 count);

    s32 ignore_opcode_e0(u32 count);

    s32 ignore_opcode_e1(u32 count);

    s32 ignore_opcode_ec(u32 count);

    s32 ignore_opcode_f4(u32 count);

    s32 ignore_opcode_24(u32 count);

    s32 ignore_opcode_30(u32 count);

    s32 ignore_opcode_2a(u32 count);

    s32 ignore_opcode_31(u32 count);

    s32 ignore_opcode_32(u32 count);

    /**
     * @brief Read the camera setup operands: a mode, a three-component vector and one or two angles.
     * @param count Number of operand words; with fewer than six the second angle copies the first.
     * @return Always one.
     */
    s32 read_camera_setup(u32 count);

    /**
     * @brief Queue the script's music track after the playing one, or start the default track when none plays.
     * @param count Number of command operand words; unused.
     * @return One to advance to the following command.
     */
    s32 queue_music_track(u32 count);

    s32 ignore_opcode_10(u32 count);

    s32 ignore_opcode_19(u32 count);

    s32 ignore_opcode_87(u32 count);

    s32 ignore_opcode_a2(u32 count);

    s32 ignore_opcode_a8(u32 count);

    s32 ignore_opcode_bb(u32 count);

    s32 ignore_opcode_ad(u32 count);

    s32 set_battle_options(u32 count);

    s32 ignore_opcode_ae(u32 count);

    s32 ignore_opcode_9b(u32 count);

    /**
     * @brief Flush the sound queue when a track is selected, then remember the selected track.
     * @param count Number of command operand words; unused.
     * @return One to advance to the following command.
     */
    s32 select_music_track(u32 count);

    s32 ignore_opcode_15(u32 count);

    s32 ignore_opcode_16(u32 count);

    s32 ignore_opcode_17(u32 count);

    s32 set_scripted_battle_music(u32 count);

    s32 ignore_opcode_b4(u32 count);

    s32 ignore_opcode_a3(u32 count);

    s32 ignore_opcode_26(u32 count);

    s32 set_battle_music(u32 count);

    /**
     * @brief Read the script's music fade time and start the default track with it.
     * @param count Number of command operand words; unused.
     * @return One to advance to the following command.
     */
    s32 start_default_track(u32 count);

    s32 ignore_opcode_27(u32 count);

    s32 ignore_opcode_28(u32 count);

    s32 ignore_opcode_cf(u32 count);

    s32 ignore_opcode_df(u32 count);

    s32 ignore_opcode_e9(u32 count);

    s32 ignore_opcode_f9(u32 count);

    s32 ignore_opcode_33(u32 count);

    /**
     * @brief Read a music track and a fade time from the script and switch to the track.
     * @param count Number of command operand words; unused.
     * @return One to advance to the following command.
     */
    s32 switch_music(u32 count);

    s32 ignore_opcode_34(u32 count);

    s32 ignore_opcode_35(u32 count);

    s32 ignore_opcode_d1(u32 count);

    s32 ignore_opcode_e3(u32 count);

    s32 ignore_opcode_ed(u32 count);

    s32 ignore_opcode_f6(u32 count);

    s32 ignore_opcode_a7(u32 count);

    s32 ignore_opcode_3b(u32 count);

    s32 ignore_opcode_49(u32 count);

    s32 ignore_opcode_4c(u32 count);

    s32 set_battle_area(u32 count);

    s32 ignore_opcode_50(u32 count);

    s32 ignore_opcode_7e(u32 count);

    s32 ignore_opcode_7f(u32 count);

    s32 ignore_opcode_4f(u32 count);

    s32 ignore_opcode_4e(u32 count);

    s32 ignore_opcode_4d(u32 count);

    s32 ignore_opcode_78(u32 count);

    s32 ignore_opcode_51(u32 count);

    s32 ignore_opcode_52(u32 count);

    s32 ignore_opcode_76(u32 count);

    s32 ignore_opcode_77(u32 count);

    s32 ignore_opcode_79(u32 count);

    s32 ignore_opcode_7a(u32 count);

    s32 ignore_opcode_83(u32 count);

    s32 ignore_opcode_84(u32 count);

    s32 ignore_opcode_37(u32 count);

    s32 ignore_opcode_a0(u32 count);

    s32 ignore_opcode_92(u32 count);

    s32 ignore_opcode_93(u32 count);

    s32 ignore_opcode_94(u32 count);

    s32 ignore_opcode_95(u32 count);

    s32 ignore_opcode_9a(u32 count);

    s32 ignore_opcode_c1(u32 count);

    s32 ignore_opcode_9c(u32 count);

    s32 ignore_opcode_d0(u32 count);

    s32 ignore_opcode_e5(u32 count);

    s32 ignore_opcode_3a(u32 count);

    s32 ignore_opcode_39(u32 count);

    s32 ignore_opcode_5b(u32 count);

    s32 ignore_opcode_05(u32 count);

    s32 ignore_opcode_0a(u32 count);

    s32 ignore_opcode_7b(u32 count);

    s32 ignore_opcode_7c(u32 count);

    s32 ignore_opcode_7d(u32 count);

    s32 ignore_opcode_85(u32 count);

    s32 ignore_opcode_86(u32 count);

    s32 ignore_opcode_88(u32 count);

    s32 ignore_opcode_96(u32 count);

    s32 ignore_opcode_97(u32 count);

    s32 ignore_opcode_bd(u32 count);

    s32 ignore_opcode_9d(u32 count);

    s32 ignore_opcode_c8(u32 count);

    s32 ignore_opcode_c9(u32 count);

    s32 ignore_opcode_ca(u32 count);

    s32 ignore_opcode_d6(u32 count);

    s32 ignore_opcode_e7(u32 count);

    s32 ignore_opcode_e8(u32 count);

    s32 ignore_opcode_ee(u32 count);

    s32 ignore_opcode_ef(u32 count);

    s32 ignore_opcode_f7(u32 count);

    s32 ignore_opcode_f8(u32 count);

    s32 ignore_opcode_fb(u32 count);

    s32 ignore_opcode_38(u32 count);

    s32 ignore_opcode_5f(u32 count);

    s32 ignore_opcode_71(u32 count);

    s32 ignore_opcode_72(u32 count);

    s32 ignore_opcode_73(u32 count);

    s32 ignore_opcode_74(u32 count);

    s32 ignore_opcode_75(u32 count);

    s32 ignore_opcode_60(u32 count);

    s32 ignore_opcode_61(u32 count);

    s32 ignore_opcode_4a(u32 count);

    s32 ignore_opcode_45(u32 count);

    s32 ignore_opcode_47(u32 count);

    s32 ignore_opcode_da(u32 count);

    s32 ignore_opcode_cb(u32 count);

    s32 ignore_opcode_98(u32 count);

    s32 ignore_opcode_c2(u32 count);

    s32 ignore_opcode_c3(u32 count);

    s32 ignore_opcode_c4(u32 count);

    s32 ignore_opcode_c7(u32 count);

    s32 ignore_opcode_d2(u32 count);

    s32 ignore_opcode_d3(u32 count);

    s32 ignore_opcode_d4(u32 count);

    s32 ignore_opcode_d7(u32 count);

    s32 ignore_opcode_dc(u32 count);

    /**
     * @brief Recover or check the party with the next script word's bits and, when a second word follows, its amount.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    s32 recover_party_command(u32 count);

    s32 ignore_opcode_dd(u32 count);

    s32 ignore_opcode_de(u32 count);

    s32 ignore_opcode_ea(u32 count);

    s32 ignore_opcode_eb(u32 count);

    s32 ignore_opcode_f5(u32 count);

    s32 ignore_opcode_5c(u32 count);

    s32 ignore_opcode_5e(u32 count);

    /**
     * @brief Undo save_party: move each saved character back into its party slot, re-equip the party characters
     * without one, restore the settings byte unk21 and revive the party.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    s32 restore_party(u32 count);

    s32 ignore_opcode_d8(u32 count);

    s32 ignore_opcode_d9(u32 count);

    s32 ignore_opcode_e4(u32 count);

    s32 ignore_opcode_fa(u32 count);

    s32 ignore_opcode_db(u32 count);

    /**
     * @brief Once per script, store the party's character IDs in variables 32 to 39 and the settings byte unk21.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    s32 save_party(u32 count);

    /**
     * @brief Move the character in the second script word into the party slot in the first, refreshing the character
     *        state when they swapped.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    s32 swap_party_character(u32 count);

    /**
     * @brief Take the character in the next script word (1 to 10) out of the party and clear its inventor state.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    s32 remove_character_from_party(u32 count);

    /**
     * @brief Pop the operands of the next script word's operator and push its result.
     *
     * Each operand is a value under a flag word: bit 0 marks a float, bit 31 an unsigned integer and bit 30 a value
     * rather than a variable key. Assignment, increment and decrement store to the left operand's variable instead.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    s32 evaluate_operator(u32 count);

    /**
     * @brief Script command: open a rising message window for a text key, taking the field's message hold flag.
     * @param count Number of argument words.
     * @return Zero when the command can't run yet, otherwise one.
     */
    s32 open_rising_message(u32 count);

    /**
     * @brief Add the character to the first free party slot, restoring its stored inventor record when there is one or
     * setting it up fresh otherwise, then refresh the character state if the first three slots changed.
     * @param character_id Character to add.
     */
    void add_to_party(s32 character_id);

    /**
     * @brief Wait while the keyed callback or a matching scene-resource loader is still busy.
     * @param count Number of command operand words; unused.
     * @return Zero while waiting, otherwise one.
     */
    s32 wait_for_loader(u32 count);

    /**
     * @brief Script command: switch the event camera on (bit 0 of the flags) or off. Switching on saves the camera
     * owner's and the field image's state, narrows the camera and resets the player's motion; switching off restores
     * them, drops the depth of field and the player's event state, and restores the display and sound.
     * @param flags Bit 0 switches the camera on; bit 4 skips the mode-one command when switching on.
     */
    void set_event_camera(u32 flags);

    /**
     * @brief Copy the low ten bits of the settings' sealed halfword into the first ten script variables.
     * @return Always 1.
     */
    s32 load_sealed_variables();

    /**
     * @brief Store the first ten script variables as bits of the settings' sealed halfword and reseal the record, when it
     *        passes its checksum.
     * @return Always 1.
     */
    s32 store_sealed_variables();

    /**
     * @brief Script command: equip or take off a character's item, or check which item is equipped.
     *
     * The operands are the character number (zero for everyone when checking), the equipment slot (negative for any slot
     * when checking), the item type (negative to take the slot's item off) and optionally flags; flag bit 0 only checks.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    s32 equip_item(u32 count);

    /**
     * @brief Report whether a party member without a stat limit has an equipped item with factor 0xA1 or 0xA2.
     * @return Always 1.
     */
    s32 has_factor_item_equipped();

    /**
     * @brief Pop a float and two words from the receiver's script stack.
     * @param count Operand count supplied by the dispatcher; unused.
     * @return Always 0.
     */
    s32 pop_call_frame(u32 count);

    /**
     * @brief Store the result of the two-word resident-flag check as the script result.
     * @param count Number of command operand words.
     * @return Always 1.
     */
    s32 check_resident_flag(u32 count);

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
     * @brief Read a resource id, a level and an optional mode word, then pass them to the field's resource handler.
     * @param count Number of operand words; a second word supplies the mode and, with bit 16 set, a signed offset.
     * @return Always one.
     */
    s32 request_resource(u32 count);

    /**
     * @brief Add a FieldFountainEffect effect placed, rotated and set up from the script's float arguments.
     * @return Always 1.
     */
    s32 add_rotated_effect();

    /**
     * @brief Start an encounter: read the battle id, level, formation and flags, roll the ambush flags from which way the
     *        script's owner and the player face each other, then queue the battle and record the owner's group.
     * @param count Number of operand words; a second word supplies the flags and the formation.
     * @return Always zero.
     */
    s32 start_encounter(u32 count);

    /**
     * @brief Restart the field's key-0 grid effect from the script's float arguments.
     * @return Zero, with the wait at 0x14 set to 1, when the effect has no grid, otherwise 1.
     */
    s32 restart_grid_effect();

    /**
     * @brief Script command: add a field light effect (kind 0, 1 or 2) with its parameters, fade timing, position and
     *        orientation to the context's object slots.
     * @return 1.
     */
    s32 add_light_effect();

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
     * @brief Create a light-following actor and its light from the script operands.
     * @return Always one.
     */
    s32 create_light_actor();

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

    /**
     * @brief Script command: start a field update callback at a position, with an optional angle in degrees and extra
     * words, and clear context flag 2 at offset 0xDD.
     * @param count Number of argument words.
     * @return Always 1.
     */
    s32 change_map(u32 count);

    u8 unk00[0x14];
    float delay;
    u8 unk18[0x40C];
    u32 result;
    u32 variables[40];
    unsigned char event_mode : 1;
    unsigned char party_saved : 1;
    unsigned char unk4C8_2 : 6;
    u8 unk4C9[0x7B];
    FieldScriptData* script_data;
    const u32* current;
} FieldScriptCommandState;

/**
 * @brief Create and register the selected resource loader.
 * @param cursor Script key operand; not advanced.
 * @return Always one.
 */
s32 create_resource_loader(FieldScriptCursorU32* cursor);

/**
 * @brief Create a named actor once the resident focus is ready.
 * @param cursor Script cursor supplying the key, scalar settings, mask and name.
 * @return Zero while waiting for the focus, otherwise one.
 */
s32 create_actor_when_focused(FieldScriptCursorU32* cursor);

/**
 * @brief Create a named actor when the resident timer allows it.
 * @param cursor Script cursor supplying the actor key, name and optional flags.
 * @param count Number of script operands.
 * @return One when the actor was queued, zero while waiting.
 */
s32 create_actor_when_timer_allows(FieldScriptCursorU32* cursor, u32 count);

/**
 * @brief Initialize an actor from script operands and queue it after loading its resources.
 * @param cursor Script cursor supplying actor keys, coordinates, heading and flags.
 * @param actor Actor to initialize.
 * @param count Number of supplied operands.
 * @param previous Previously selected actor; unused.
 * @return One when queued, zero when actor resource loading fails.
 */
s32 init_actor_from_script(FieldScriptCursorU32* cursor, FieldCharacterActor* actor, u32 count, FieldObject* previous);

/**
 * @brief Create an actor once a previously selected actor is ready.
 * @param cursor Script cursor supplying the actor setup operands.
 * @param count Number of operands supplied.
 * @return Zero while the previous actor is waiting, otherwise one.
 */
s32 create_actor_after_previous(FieldScriptCursorU32* cursor, u32 count);

/**
 * @brief Queue a restart of the selected actor's motion track with an optional setting byte and scalar.
 * @param cursor Script operands.
 * @param count Operand count.
 * @return Always one.
 */
s32 queue_start_track(FieldScriptCursorU32* cursor, u32 count);

/**
 * @brief Reset the actor command queue and attached scalar track.
 * @param cursor Script receiver selecting the actor.
 * @return Always one.
 */
s32 reset_actor_command_queue(FieldScriptCursorU32* cursor);

/**
 * @brief Queue a callback while resident actors have pending commands.
 * @param cursor Script cursor supplying the callback scalar and receiving the wait value.
 * @return Always one.
 */
s32 wait_for_actor_commands(FieldScriptCursorU32* cursor);

/**
 * @brief Clear the actor command queue and mark its state flag when required.
 * @param actor Actor command state.
 */
void clear_actor_command_queue(FieldActorCommandState* actor);

/**
 * @brief Show or hide the models of every enemy actor, as the operand's bit 0 says.
 * @param cursor Script flag operand.
 * @return One.
 */
s32 set_enemy_models_visible(FieldScriptCursorU32* cursor);

/**
 * @brief Queue the selected channel with a script value and flags.
 * @param cursor Script operands and channel selection.
 * @return One.
 */
s32 queue_entry_fast_forward(FieldScriptCursorU32* cursor);

/**
 * @brief Show or hide every enemy actor, as the operand's bit 0 says.
 * @param cursor Script flag operand.
 * @return One.
 */
s32 set_enemies_visible(FieldScriptCursorU32* cursor);

/**
 * @brief Queue enabling or disabling a named scene entry of the selected actor.
 * @param cursor Script operands and selection.
 * @return One.
 */
s32 queue_enable_scene_entry(FieldScriptCursorU32* cursor);

/**
 * @brief Wait while the selected actor has command-list activity.
 * @param cursor Actor selection and wait state.
 * @return Zero while waiting, otherwise one.
 */
s32 wait_for_actor(FieldScriptCursorU32* cursor);

/**
 * @brief Queue a wait for the selected actor's alpha fade.
 * @param cursor Actor selection.
 * @return One.
 */
s32 queue_wait_alpha_fade(FieldScriptCursorU32* cursor);

/**
 * @brief Queue an alpha fade for the selected actor.
 * @param cursor Script operands and actor selection.
 * @return One.
 */
s32 queue_alpha_fade(FieldScriptCursorU32* cursor);

/**
 * @brief Queue a light mask change on the selected actor.
 * @param cursor Script operand and object selection.
 * @return One.
 */
s32 queue_set_light_mask(FieldScriptCursorU32* cursor);

/**
 * @brief Queue removal of the selected actor and keep it unloaded meanwhile.
 * @param cursor Actor selection.
 * @return One.
 */
s32 queue_remove_actor(FieldScriptCursorU32* cursor);

/**
 * @brief Queue a delay on the selected actor's command list.
 * @param cursor Actor selection and timer operand.
 * @return One.
 */
s32 queue_delay(FieldScriptCursorU32* cursor);

/**
 * @brief Create an actor at script coordinates or a matching resident position.
 * @param cursor Script operands.
 * @return One.
 */
s32 create_actor_at(FieldScriptCursorU32* cursor);

/**
 * @brief Create a named actor when the resident timer allows it.
 * @param cursor Script key and name.
 * @return One when created, otherwise zero.
 */
s32 create_named_actor_when_timer_allows(FieldScriptCursorU32* cursor);

/**
 * @brief Queue a script float on the selected object.
 * @param cursor Script operand and object selection.
 * @return One.
 */
s32 queue_script_float(FieldScriptCursorU32* cursor);

/**
 * @brief Fill the selected actor resource slots.
 * @param cursor Script keys.
 * @param count Operand count.
 * @return One.
 */
s32 fill_actor_resource_slots(FieldScriptCursorU32* cursor, u32 count);

/**
 * @brief Wait for pending releases, then remove requested resource entries.
 * @param cursor Script keys.
 * @param count Operand count.
 * @return Zero while waiting, otherwise one.
 */
s32 remove_resource_entries(FieldScriptCursorU32* cursor, u32 count);

/**
 * @brief Queue appending the operand track keys (ten words each) to the selected actor's motion track.
 * @param cursor Script operands and selection.
 * @param word_count Number of words to copy.
 * @return One.
 */
s32 queue_append_track_keys(FieldScriptCursorU32* cursor, s32 word_count);

/**
 * @brief Store the script float in both of the selected actor's foot placements.
 * @param cursor Script operands.
 * @return Always one.
 */
s32 set_foot_value(FieldScriptCursorF32* cursor);

/**
 * @brief Detach the selected object from the object manager and release it.
 * @param cursor Script cursor selecting the object.
 * @return Always one.
 */
s32 remove_selected_object(void* cursor);

/**
 * @brief Set the selected actor's turn duration scale.
 * @param cursor Script operands.
 * @return Always one.
 */
s32 set_turn_duration_scale(FieldScriptCursorF32* cursor);

/**
 * @brief Reset request slots, counts, and the completion callback.
 * Existing buffer addresses are cleared without freeing their storage.
 * @param state Loader view containing the allocated slots and their capacity.
 */
void field_reset_scene_resource_requests(FieldRecords* state);

/**
 * @brief Return the fixed value one.
 * @param object Receiver of the call.
 * @return One.
 */
s32 ignore_script_command(void* object);

/**
 * @brief Copy the current script operand to the shared word and field context.
 * @param cursor Current script operand cursor.
 * @param count Operand count supplied by the script dispatcher; unused.
 * @return Always 1.
 */
s32 func_001F2EB0(FieldScriptCursorU32* cursor, u32 count);

/**
 * @brief Pass the signed byte operand to the receiver.
 * @param cursor Operand cursor.
 * @return One.
 */
s32 set_actor_dangling_slots(FieldScriptCursorS8* cursor);

/**
 * @brief Load an alternative model for each operand on the selected character, or release its attached resources
 * when the first operand is -1.
 * @param cursor Script operands.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 load_alternative_models(FieldScriptCursorS32* cursor, u32 count);

/**
 * @brief Set the selected character's step sound kind.
 * @param cursor Script operands.
 * @return Always one.
 */
s32 set_step_sound_kind(FieldScriptCursorS32* cursor);

/**
 * @brief Set or clear the mask in the selected actor's tint flags, as the second operand's bit 0 says.
 * @param cursor Script operands.
 * @return Always one.
 */
s32 set_tint_flags(FieldScriptCursorU32* cursor);

/**
 * @brief Store the selected object's position and object id in the script's vector result.
 * @param cursor Script state receiving the vector.
 * @return Always one.
 */
s32 store_selected_position(FieldScriptVec* cursor);

/**
 * @brief Copy a receiver word and run the copy helper.
 * @param destination Destination receiver.
 * @param source Source receiver.
 */
void copy_look_at_transform_state(FieldWordAt210* destination, const FieldWordAt210* source);

/**
 * @brief Find the subobject at offset 0x1D0.
 * @param object Containing object.
 * @return Subobject address.
 */
void* transform_offset_translation(void* object);

/**
 * @brief Find the subobject at offset 0x1E0.
 * @param object Containing object.
 * @return Subobject address.
 */
void* transform_offset_rotation(void* object);

/**
 * @brief Find the subobject at offset 0x1F0.
 * @param object Containing object.
 * @return Subobject address.
 */
void* transform_offset_scale(void* object);

/**
 * @brief Load the selected character and animation resources.
 * @param object Resource list to process.
 * @param character_key Key of character resources to process.
 * @param animation_key Key of animation resources to process.
 * @param mode Select synchronous loading when nonzero.
 * @return One when loading succeeds and the resident state permits it, otherwise zero.
 */
u8 load_character_resources(FieldArchiveListView* object, s32 character_key, s32 animation_key, u8 mode);

/**
 * @brief Destroy every listed object whose resource kind, resource key and key all match.
 * @param object Resource list to walk.
 * @param kind Resource kind to match.
 * @param resource_key Resource key to match.
 * @param key Key to match.
 */
void destroy_matching_listed(FieldArchiveListView* object, u32 kind, u32 resource_key, u32 key);

/**
 * @brief Set the actor's rotation, aim its facing along the rotated z axis, and optionally interpolate the turn.
 * @param object Actor to update.
 * @param vector New rotation.
 * @param duration Interpolation duration; zero updates immediately.
 */
void set_rotation_and_facing(void* object, const FieldVector2624* vector, float duration);

/**
 * @brief Update the actor heading, optionally interpolating it.
 * @param actor Actor whose orientation to update.
 * @param heading Heading in radians.
 * @param duration Interpolation duration; zero updates immediately.
 */
void update_heading(struct FieldActor* actor, float heading, float duration);

/**
 * @brief Release the actor's attached resources.
 * @param actor Actor to update.
 */
void release_attached_resources(FieldCharacterActor* actor);

/**
 * @brief Load one of the actor's alternative models from its 'CHAR' resource and add its node to the actor's list.
 * @param actor Actor to update.
 * @param key Resource key.
 */
void load_alternative_model(FieldCharacterActor* actor, u32 key);

/**
 * @brief Clamp a signed byte to 4, store it, and set the adjacent active bit.
 * @param object Receiver holding the byte and flag.
 * @param value Signed byte to store.
 */
void set_dangling_slot_count(FieldCharacterSlotsView* object, s8 value);

/**
 * @brief Create and register the field's singleton effect objects that don't exist yet.
 * @return Always one.
 */
s32 create_singleton_effects(void);

/** Common scene-resource loader with request slots and a completion callback. */
class FieldSceneResourceLoader : public FieldResourceLoadTask, public FieldCallback
{
public:
    /** @brief Initialize the common resource-loader state. */
    FieldSceneResourceLoader()
    {
        unk2c = 0x80;
        request_capacity = 0;
        unk28 = 0x34BC0;
        requests = 0;
        callback_ready = 0;
        unk30_0 = 0;
        reset_requests();
    }

    /**
     * @brief Test whether the request callback is ready.
     * @return True when ready.
     */
    bool request_ready() const
    {
        return callback_ready;
    }

    /** @brief Destroy the common resource-loader state. */
    virtual ~FieldSceneResourceLoader();

    /**
     * @brief Advance reads or handle cancellation.
     * @param cancel_request One requests cancellation; zero advances reads.
     */
    virtual void update_requests(s32 cancel_request);

    /**
     * @brief Poll cancellation and release request buffers once reads finish.
     * @return One if a buffer was present before cleanup, two if a buffer remains pending, otherwise zero.
     */
    virtual s32 poll_request_release();

    /**
     * @brief Cancel pending reads or queue the loader for removal, according to its state.
     * @return One after queuing the loader for removal, otherwise zero.
     */
    virtual s32 request_removal();

    /** @brief Start a read for the current request when it has a buffer. */
    virtual void start_current_read();

    /** @brief Consume completion, skip available requests, and select the next request. */
    virtual void advance_requests();

    /**
     * @brief Reset request slots, counts, and the completion callback.
     * Existing buffer addresses are cleared without freeing their storage.
     */
    virtual void reset_requests();

    /** @brief Release resources in every allocated request slot. */
    virtual void release_requests();

    /**
     * @brief Mark the pending request ready.
     * @param arg Unused callback argument.
     */
    virtual void on_notify(void* arg);

    /**
     * @brief Start the request for the current record when its buffer address is nonzero.
     */
    void func_00291E60();

    /**
     * @brief Advance the current request and skip marked records after it finishes.
     */
    void func_00291FD0();

    /**
     * @brief Release the request records, run the base destructors and free the loader when asked.
     * @param flags Positive to free the storage.
     * @return The loader.
     */
    FieldSceneResourceLoader* func_00292170(s16 flags);

    /**
     * @brief Advance record requests or handle a requested cancellation.
     * @param cancel_request One requests cancellation; zero advances reads.
     */
    void func_00292260(s32 cancel_request);

    /**
     * @brief Finish or cancel pending records.
     * @return One if a buffer was present before cleanup, two if a buffer remains pending, otherwise zero.
     */
    s32 func_00292770();

    /**
     * @brief Cancel pending reads or queue the loader for removal.
     *
     * State 1 cancels reads for records that do not borrow their buffers and
     * enters state 7. States 9 and 10 also enter state 7. That state waits for
     * update_requests to finish the reads and queue removal; other states
     * queue the object immediately through release.
     * @return One after queuing the loader for removal, otherwise zero.
     */
    s32 func_00292A20();

    /**
     * @brief Start the request for the current record when its buffer address is nonzero.
     */
    void func_0025E960();

    /**
     * @brief Find the first record of a kind whose buffer address is nonzero.
     * @param kind Record kind to find.
     * @return The record, or null when none qualifies.
     */
    FieldSceneResourceRequest* find_first_record_of_kind(u8 kind);

    /**
     * @brief Finish or cancel pending records.
     * @return One if a buffer was present before cleanup, two if a buffer remains pending, otherwise zero.
     */
    s32 func_0025F2F0();

    /**
     * @brief Advance record requests or handle a requested cancellation.
     * @param cancel_request One requests cancellation; zero advances reads.
     */
    void func_0025F5A0(s32 cancel_request);

    /**
     * @brief Advance the current request and skip marked records after it finishes.
     */
    void func_0025FAB0();

    FieldSceneResourceRequest* requests;
    FieldCallback* completion_callback;
    s32 request_capacity;
    s32 unk28;
    u8 unk2c;
    u8 request_count;
    u8 current_request;
    u8 keep_buffer;
    u8 unk30_0 : 1;
    u8 callback_ready : 1;
    u8 unk30_2_7 : 6;
};

/** Partial queue object with the native 1507A0 virtual interface. */
class FieldScriptAttachment : public FieldListObject
{
public:
    /** @brief Clear the queue state word. */
    FieldScriptAttachment()
    {
        key = 0;
    }

    /**
     * @brief Allocate through the Lib heap.
     * @param size Required storage.
     * @return Allocated storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    virtual ~FieldScriptAttachment()
    {
    }

    /** @brief Add this object to the resident queue. */
    virtual void release();

    u8 unk14[4];
    u32 key;
};

/** Partial queue object whose callback examines resident entries. */
class FieldWaitActorCommandsTask : public FieldScriptAttachment
{
public:
    virtual ~FieldWaitActorCommandsTask();

    /** @brief Unlink and add this object to the resident queue. */
    virtual void release();

    /** @brief Process the resident entries. */
    virtual void update();

    float unk1c;
};

/** Small callback object storing three byte flags and a word. */
class FieldDisplayEffectRequest : public FieldListObject
{
public:
    /**
     * @brief Allocate from the Lib heap.
     * @param size Allocation size.
     * @return Allocated storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    virtual ~FieldDisplayEffectRequest();

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    /** @brief Unlink and release the object. */
    virtual void release();

    /** @brief Invoke the packed-field callback and release this object. */
    virtual void update();

    u8 unk14[4];
    u8 enabled;
    u8 unk19;
    u8 unk1a;
    s32 level;
};

/** Partial objects used by field helpers. */
typedef struct FieldWordAt210 { u8 pad[0x210]; u32 value; } FieldWordAt210;

/** Loader view with the request-callback ready flag at bit 1 of offset 0x30. */
struct FieldLateFlag30
{
    /**
     * @brief Flush the cache once and mark the request callback ready.
     */
    void func_00292BE0();

    /**
     * @brief Flush the cache once and mark the request callback ready.
     */
    void field_mark_scene_resource_ready();

    /**
     * @brief Flush the cache once and mark the request callback ready.
     */
    void func_0025ED80();

    /**
     * @brief Flush the cache once and mark the request callback ready.
     */
    void func_0025F1F0();

    char unused[0x30];
    unsigned char unk30_0 : 1;
    unsigned char unk30_1 : 1;
};

/**
 * @brief Wrap a value into one period, keeping its sign.
 * @param value Value to wrap.
 * @param period Period length.
 * @return The value less its whole periods.
 */
static inline float field_wrap(float value, float period)
{
    s32 turns = value / period;
    return value - turns * period;
}

struct FieldScriptCursorF32 { u8 pad[0x548]; float* current; };
struct FieldScriptCursorS32 { u8 pad[0x548]; s32* current; };

#endif
