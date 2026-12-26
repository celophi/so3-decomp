#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_ANIMATION_KERNEL_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_ANIMATION_KERNEL_H

#include "types.h"

struct Battle2AF950Object3;
struct Battle2AFB00Object10;
struct Battle2AFB00Object11;
struct Battle2AFB00Object12;
struct Battle2B0020Object2;
struct Battle2B0140Object3;
class BattleBodyPart;

/**
 * @brief Let a motion animate a model.
 * @param self Motion to bind; a transition that is still running ends.
 * @param model Model to animate.
 * @return Nonzero if the motion was bound.
 */
u8 bind_motion_model(Battle2B0020Object2* self, void* model);

/**
 * @brief Read the start and end times of a motion's sections from its section track.
 * @param self Motion to set up.
 */
void load_motion_sections(Battle2AF950Object3* self);

/**
 * @brief Put a motion back to its start.
 * @param self Motion to reset.
 * @param is_blending Nonzero to leave the pose to the blend.
 */
void reset_battle_motion(BattleBodyPart* self, s32 is_blending);

/**
 * @brief Advance a motion by one frame and read how it moves the actor.
 *
 * Sections can stop or repeat. A looping motion wraps to its start, any other one is marked as finished at its end.
 *
 * @param self Motion to update.
 * @param movement_out Receives the movement, or null.
 * @param turn_out Receives the rotation, or null.
 * @param speed Speed factor.
 */
void update_battle_motion(Battle2AFB00Object10* self, Battle2AFB00Object11* movement_out, Battle2AFB00Object12* turn_out, float speed);

void* destroy_motion(Battle2B0020Object2* self, s16 flags);

void* construct_motion(Battle2B0140Object3* self);

#endif
