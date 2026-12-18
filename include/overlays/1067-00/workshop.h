#ifndef SO3_OVERLAYS_1067_00_WORKSHOP_H
#define SO3_OVERLAYS_1067_00_WORKSHOP_H

#include "types.h"
#include "overlays/1067-00/development_line_target.h"

/**
 * @brief Find a target entry by its byte key and return its state.
 * @param object Receiver containing the target entries.
 * @param key Byte key to find.
 * @return The first matching entry state, or zero if no entry matches.
 */
u8 func_002FB510(const FieldStateTargets* object, u8 key);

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
u8 func_002FAF50(FieldNewItemTarget* object, u8 workshop, u8 line, u8 first, u8 second, u8 third, u8 skill);

/**
 * @brief Clear the state of every populated target that is not in state three.
 * @param object Receiver containing the target entries.
 */
void func_002FB560(FieldStateTargets* object);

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
u8 func_002FC310(FieldRefinementTarget* object, u8 workshop, u8 line, u8 first, u8 second, u8 third, u8 skill, s16 identifier);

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
u8 func_002FCC50(FieldUpgradeTarget* object, u8 workshop, u8 line, u8 first, u8 second, u8 third, s16 base, s16 material);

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

#endif
