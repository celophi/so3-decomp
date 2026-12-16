#ifndef SO3_OVERLAYS_1067_00_WORKSHOP_H
#define SO3_OVERLAYS_1067_00_WORKSHOP_H

#include "types.h"
#include "overlays/1067-00/development_line_target.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Find a target entry by its byte key and return its state.
 * @param object Receiver containing the target entries.
 * @param key Byte key to find.
 * @return The first matching entry state, or zero if no entry matches.
 */
u8 func_002FB510(const FieldStateTargets* object, u8 key);

/**
 * @brief Set every populated target state to two.
 * @param object Receiver containing the target entries.
 */
void func_002FB8A0(FieldStateTargets* object);

/**
 * @brief Create the target's finished items, then release the targets.
 * @param object Category-one development target.
 */
void func_002FAE20(FieldClass15BB30* object);

/**
 * @brief Advance the category-one development target by one step.
 * @param object Category-one development target.
 * @return One when the step produced an item, otherwise zero.
 */
s32 func_002FAEB0(FieldClass15BB30* object);

/**
 * @brief Set up the new-item development target: draw candidate item types from the inventors' recipe lists.
 * @param object New-item development target.
 * @param workshop One-based workshop ID from one through twelve.
 * @param line Line index from zero through two.
 * @param first First inventor ID, or zero.
 * @param second Second inventor ID, or zero.
 * @param third Third inventor ID, or zero.
 * @param skill One-based creation skill, or zero.
 * @return One on success, or zero for an invalid argument or when no recipe applies.
 */
u8 func_002FAF50(FieldClass15BB30* object, u8 workshop, u8 line, u8 first, u8 second, u8 third, u8 skill);

/**
 * @brief Clear the state of every populated target that is not in state three.
 * @param object Receiver containing the target entries.
 */
void func_002FB560(FieldStateTargets* object);

/**
 * @brief Finish every target that is not in state three, crediting each target's amount on success.
 * @param object Receiver containing the target entries.
 * @param succeeded Whether the step succeeded.
 */
void func_002FB5B0(FieldStateTargets* object, bool succeeded);

/**
 * @brief Randomly reduce the targets' remaining amount at 0x68 by up to a fifth of the per-target amount at 0x6C.
 * @param object Receiver containing the target entries.
 */
void func_002FB650(FieldStateTargets* object);

/**
 * @brief Pay the receiver's Fol cost when the saved Fol covers it, otherwise flag the shortage.
 * @param object Receiver containing the cost.
 * @return True when the cost was paid.
 */
bool func_002FB6F0(ItemCreationTargetPrefix* object);

/**
 * @brief Clear every populated target's byte at 0xA, then run the game state update.
 * @param object Receiver containing the target entries.
 */
void func_002FB840(FieldStateTargets* object);

/**
 * @brief Store the receiver's value at 0x70 and derive its Fol cost from it with a random markup.
 * @param object Receiver containing the targets' totals.
 * @param value Value to store.
 */
void func_002FB8E0(FieldStateTargets* object, u32 value);

/**
 * @brief Total the active targets' amounts and store them in the receiver's totals.
 * @param object Receiver containing the target entries.
 */
void func_002FB9B0(FieldStateTargets* object);

/**
 * @brief Reset the targets and set them up for a workshop line and up to three inventors.
 * @param object Targets to set up.
 * @param kind Development kind.
 * @param workshop One-based workshop ID from one through twelve.
 * @param line Line index from zero through two.
 * @param first First inventor ID, or zero.
 * @param second Second inventor ID, or zero.
 * @param third Third inventor ID, or zero.
 * @param skill One-based creation skill from one through nine, or zero.
 * @return One on success, or zero for an invalid argument.
 */
u8 func_002FBA90(ItemCreationTargetPrefix* object, u8 kind, u8 workshop, u8 line, u8 first, u8 second, u8 third, u8 skill);

/**
 * @brief Set up the refinement development target for an item instance.
 * @param object Refinement development target.
 * @param workshop One-based workshop ID from one through twelve.
 * @param line Line index from zero through two.
 * @param first First inventor ID, or zero.
 * @param second Second inventor ID, or zero.
 * @param third Third inventor ID, or zero.
 * @param skill One-based creation skill, or zero.
 * @param identifier One-based allocation identifier of the item to refine.
 * @return One on success, or zero for an invalid argument or an item without a qualifying factor.
 */
u8 func_002FC310(FieldClass15BB50* object, u8 workshop, u8 line, u8 first, u8 second, u8 third, u8 skill, s16 identifier);

/**
 * @brief Apply the refinement target's factor changes to its allocation, then release the targets.
 * @param object Refinement development target.
 */
void func_002FBFE0(FieldClass15BB50* object);

/**
 * @brief Advance the refinement development target by one step.
 * @param object Refinement development target.
 * @return Zero when nothing changed, one for a factor change, two once every planned change is done.
 */
s32 func_002FC120(FieldClass15BB50* object);

/**
 * @brief Apply the upgrade target's factors to its allocation, consume its material, then release the targets.
 * @param object Upgrade development target.
 */
void func_002FC9F0(FieldClass15BB70* object);

/**
 * @brief Set up the combination development target for a base item and a material item.
 * @param object Combination development target.
 * @param workshop One-based workshop ID from one through twelve.
 * @param line Line index from zero through two.
 * @param first First inventor ID, or zero.
 * @param second Second inventor ID, or zero.
 * @param third Third inventor ID, or zero.
 * @param base One-based allocation identifier of the item that receives factors.
 * @param material One-based allocation identifier of the item whose factors are transferred.
 * @return One on success, or zero for an invalid argument or items without usable factors.
 */
u8 func_002FCC50(FieldClass15BB70* object, u8 workshop, u8 line, u8 first, u8 second, u8 third, s16 base, s16 material);

/**
 * @brief Advance the upgrade development target by one step.
 * @param object Upgrade development target.
 * @return One for a completed step, two once every step or factor slot is used.
 */
s32 func_002FCB40(FieldClass15BB70* object);

/**
 * @brief Test whether an item instance has a factor whose record has a nonzero five-bit field at bit 20.
 * @param identifier One-based allocation identifier.
 * @return One when such a factor exists, otherwise zero (also for an invalid or free instance).
 */
u8 func_002FBED0(s16 identifier);

/**
 * @brief Test whether an item instance of category zero has an empty factor slot.
 * @param identifier One-based allocation identifier.
 * @return One when it has an empty factor slot, otherwise zero (also for an invalid or free instance).
 */
u8 func_002FC730(s16 identifier);

/**
 * @brief Test whether an item instance that is a synthesis material has a factor.
 * @param identifier One-based allocation identifier.
 * @return One when it has a factor, otherwise zero (also for an invalid or free instance).
 */
u8 func_002FC880(s16 identifier);
#ifdef __cplusplus
}
#endif

#endif
