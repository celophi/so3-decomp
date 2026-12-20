#ifndef SO3_OVERLAYS_1067_00_WORKSHOP_H
#define SO3_OVERLAYS_1067_00_WORKSHOP_H

#include "types.h"
#include "overlays/1067-00/development_line_target.h"

/** Development kinds of a workshop line target. */
enum
{
    WORKSHOP_KIND_NEW_ITEM = 1,
    WORKSHOP_KIND_REFINEMENT = 2,
    WORKSHOP_KIND_UPGRADE = 3
};

/** States of an inventor working on a development line. */
enum
{
    WORKSHOP_INVENTOR_IDLE = 0,
    WORKSHOP_INVENTOR_SUCCEEDED = 1,
    WORKSHOP_INVENTOR_FAILED = 2,
    WORKSHOP_INVENTOR_DROPPED = 3
};

/**
 * @brief Get the state of the inventor in a column of the line.
 * @param object Line targets.
 * @param column Inventor column.
 * @return The inventor's state, or zero if no inventor works in that column.
 */
u8 get_inventor_state(const FieldLineTargets* object, u8 column);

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
u8 setup_new_item_target(FieldNewItemTarget* object, u8 workshop, u8 line, u8 first, u8 second, u8 third, u8 skill);

/**
 * @brief Clear the state of every inventor still taking part in the line.
 * @param object Line targets.
 */
void reset_inventor_states(FieldLineTargets* object);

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
u8 setup_refinement_target(FieldRefinementTarget* object, u8 workshop, u8 line, u8 first, u8 second, u8 third, u8 skill, s16 identifier);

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
u8 setup_upgrade_target(FieldUpgradeTarget* object, u8 workshop, u8 line, u8 first, u8 second, u8 third, s16 base, s16 material);

/**
 * @brief Test whether an item instance has a factor that can be refined (one with a nonzero LibFactorRecord::unk14).
 * @param identifier One-based allocation identifier.
 * @return One when such a factor exists, otherwise zero (also for an invalid or free instance).
 */
u8 can_refine_item(s16 identifier);

/**
 * @brief Test whether an item instance of category zero has an empty factor slot.
 * @param identifier One-based allocation identifier.
 * @return One when it has an empty factor slot, otherwise zero (also for an invalid or free instance).
 */
u8 has_empty_factor_slot(s16 identifier);

/**
 * @brief Test whether an item instance that is a synthesis material has a factor.
 * @param identifier One-based allocation identifier.
 * @return One when it has a factor, otherwise zero (also for an invalid or free instance).
 */
u8 is_factor_material(s16 identifier);

#endif
