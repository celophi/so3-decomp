#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_CHARACTER_VOICE_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_CHARACTER_VOICE_H

#include "types.h"

class BattleActor;
class BattleEnemyActor;
class BattlePlayerActor;

/**
 * @brief Play a voice sound of an actor that is up, if voices are on.
 * @param self Speaker.
 * @param sound Sound number.
 * @return Sound handle, or -1.
 */
s32 battle_enemy_play_voice(BattleEnemyActor* self, s32 sound);

/**
 * @brief Play a voice from loaded data for an actor in the battle, even a defeated one.
 * @param self Speaker.
 * @param data Voice data.
 * @return Sound handle, or -1.
 */
s32 play_dying_voice(BattleActor* self, s32 data);

/**
 * @brief Play a voice from loaded data for an actor that can speak.
 * @param self Speaker.
 * @param data Voice data.
 * @return Sound handle, or -1.
 */
s32 play_battle_end_voice(BattleActor* self, s32 data);

/**
 * @brief Play the voice of a character that escapes.
 * @param self Speaker.
 */
void play_escape_voice(BattleActor* self);

/**
 * @brief Play a line of the queue at the end of the battle.
 * @param self Speaker; it must be able to speak and still be in the battle.
 * @param data Voice data.
 * @return Sound handle, or -1.
 */
s32 play_end_queue_line(BattleActor* self, void* data);

/**
 * @brief Play a line of the queue at the start of the battle.
 * @param self Speaker; it must be able to speak.
 * @param data Voice data.
 * @return Sound handle, or -1.
 */
s32 play_start_queue_line(BattleActor* self, void* data);

/**
 * @brief Play one of a character's four voices for an action that lures the enemies.
 * @param self Speaker.
 */
void func_002B21C0(BattlePlayerActor* self);

/**
 * @brief Play what one character says to another.
 * @param self Speaker.
 * @param listener Character spoken to.
 */
void play_line_to_actor(BattleActor* self, BattleActor* listener);

/**
 * @brief Play the voice an actor's voice set has for an event.
 * @param self Speaker.
 * @param event Event number.
 * @param allows_character_lines Nonzero to let the lines of its character be used as well.
 */
void play_voice_set_line(BattleActor* self, s32 event, s32 allows_character_lines);

/**
 * @brief Let a character say its line about a friend who was defeated, if it has one.
 * @param self Speaker.
 * @param defeated Defeated character.
 * @return 1 if a voice was played, otherwise 0.
 */
s32 play_defeat_reply_voice(BattleActor* self, BattleActor* defeated);

/**
 * @brief Let a character react to a defeated friend with a line that fits everyone.
 * @param self Speaker.
 */
void play_general_reply_voice(BattleActor* self);

/**
 * @brief Play the voice of a defeated actor, and let its friends react.
 * @param self Defeated actor.
 * @param dry_run Nonzero to only look the voice up.
 * @return Sound handle, or -1.
 */
s32 play_defeat_voice(BattleEnemyActor* self, s32 dry_run);

/**
 * @brief Play a voice from loaded data for a caster that is up.
 * @param self Speaker.
 * @param data Voice data.
 * @return Sound handle, or -1.
 */
s32 play_cast_voice(BattleActor* self, s32 data);

/**
 * @brief Play the voice of an actor that takes damage.
 * @param self Actor that was hit.
 * @param damage HP damage.
 */
void play_damage_voice(BattleActor* self, s32 damage);

/**
 * @brief Play the voice of an actor that attacks.
 * @param self Attacker.
 * @param strength Strength of the attack.
 */
void play_attack_voice(BattleActor* self, s32 strength);

#endif
