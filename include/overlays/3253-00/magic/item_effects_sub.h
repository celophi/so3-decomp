#ifndef SO3_OVERLAYS_3253_00_MAGIC_ITEM_EFFECTS_SUB_H
#define SO3_OVERLAYS_3253_00_MAGIC_ITEM_EFFECTS_SUB_H

#include "types.h"

struct Battle374BB0Object;
class Battle374C70Object4;
struct Battle375600Object;
struct Battle375980Object;
struct Battle376050Object7;
class BattleActor;
class BattleItemEffectPlayer;

void* func_00367F50(Battle374BB0Object* self, s16 flags);

/**
 * @brief Call the hit slot of an item blast for every actor inside its cylinder. The side filter can leave out one of the two sides.
 * @param area Center, radius, height and side filter of the blast.
 */
void hit_actors_in_item_range(Battle374C70Object4* area);

/**
 * @brief Change the HP and MP of an actor by an item and show the result.
 * @param origin Position of the effect. It is not used.
 * @param target Actor to change.
 * @param hp_change HP to add, or negative for damage.
 * @param mp_change MP to add, or negative for damage.
 * @param push Direction and strength of the push, or null.
 * @param reaction How the actor reacts to damage.
 * @param source Actor that used the item, or null.
 */
void apply_item_change(s32 origin, BattleActor* target, s32 hp_change, s32 mp_change, void* push, s32 reaction, void* source);

void start_item_blast_on_all(BattleItemEffectPlayer* self, s32 kind, s32 hp_damage, s32 mp_damage);

void* func_00368930(Battle375600Object* self, s16 flags);

void start_item_blast_on_enemies(BattleItemEffectPlayer* self, s32 kind, s32 hp_damage, s32 mp_damage);

void* func_00368CB0(Battle375980Object* self, s16 flags);

void start_item_status_blast(BattleItemEffectPlayer* self, s32 kind);

/**
 * @brief Throw a battle sphere from above the actor in the direction it faces. The right stick gives the ball its spin.
 * @param player Item effect player.
 * @param thrower Actor that throws.
 * @param unused Not used.
 * TODO: My guess is that the value from the right stick is a spin; it is only passed on to the ball.
 */
void throw_item_ball(BattleItemEffectPlayer* player, BattleActor* thrower, s32 unused);

/**
 * @brief Put the state of the item on an actor. The kind of the effect picks one of two states.
 * @param self Item effect to work on.
 * @param target Actor that was hit.
 * TODO: My guess is that the two states are freezing and stunning.
 */
void func_00369280(Battle376050Object7* self, void* target);

#endif
