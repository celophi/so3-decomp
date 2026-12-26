#ifndef SO3_OVERLAYS_3454_00_CHARACTERS_CHARACTER_STATUS_H
#define SO3_OVERLAYS_3454_00_CHARACTERS_CHARACTER_STATUS_H

#include "types.h"

class BattleActor;
class Battle293600Object2;
class BattleActor;
class BattleActor;
struct Battle293EA0Object;
class BattleActor;
class BattleActor;
class BattleActor;
class BattleActor;

/**
 * @brief End poison.
 * @param self Actor to cure.
 * @param quiet Nonzero to skip the checks and the sound.
 */
void cure_poison(BattleActor* self, s32 quiet);

void poison_actor(BattleActor* self, s32 force);

/**
 * @brief End silence, with a sound if the actor had it.
 * @param self Actor to cure.
 */
void cure_silence(BattleActor* self);

/**
 * @brief Try to silence an actor for some time.
 *
 * It never works in a versus battle.
 *
 * @param self Actor to change.
 * @param force Nonzero to skip the resistance.
 * @param duration_rate Factor for the duration.
 */
void silence_actor(BattleActor* self, s32 force, float duration_rate);

/**
 * @brief End petrification and fade its tint out.
 * @param self Actor to cure.
 */
void cure_petrification(BattleActor* self);

/**
 * @brief Try to petrify an actor.
 * @param self Actor to change.
 * @param force Nonzero to skip the resistance.
 */
void petrify_actor(Battle293600Object2* self, s32 force);

/**
 * @brief End freezing.
 * @param self Actor to thaw.
 * @param shatter Nonzero to break the ice.
 * @param quiet Nonzero to skip the checks and the sound.
 */
void end_freeze(BattleActor* self, s32 shatter, s32 quiet);

/**
 * @brief Try to freeze an actor.
 * @param self Actor to change.
 * @param force Nonzero to skip the resistance.
 */
void freeze_actor(BattleActor* self, s32 force);

void* func_00293EA0(Battle293EA0Object* self);

/**
 * @brief End confusion.
 * @param self Actor to cure.
 * @param quiet Nonzero to skip the checks and the sound.
 */
void cure_confusion(BattleActor* self, s32 quiet);

void confuse_actor(BattleActor* self);

/**
 * @brief End paralysis.
 * @param self Actor to cure.
 * @param quiet Nonzero to skip the checks and the sound.
 */
void cure_paralysis(BattleActor* self, s32 quiet);

void paralyze_actor(BattleActor* self, bool force);

/**
 * @brief End stunning.
 * @param self Actor to change.
 * @param quiet Nonzero to skip the checks and the sound.
 */
void end_stun(BattleActor* self, s32 quiet);

/**
 * @brief Try to stun an actor.
 * @param self Actor to change.
 * @param force True to skip the resistance.
 * @param scripted True if a script asks for it.
 */
void stun_actor(BattleActor* self, bool force, bool scripted);

#endif
