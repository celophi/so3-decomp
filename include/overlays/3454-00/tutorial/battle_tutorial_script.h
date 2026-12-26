#ifndef SO3_OVERLAYS_3454_00_TUTORIAL_BATTLE_TUTORIAL_SCRIPT_H
#define SO3_OVERLAYS_3454_00_TUTORIAL_BATTLE_TUTORIAL_SCRIPT_H

#include "types.h"

class BattleTutorial;
class BattleTutorial;
class BattleTutorialMarker;

/**
 * @brief Tell the player in the tutorial, for about a second, whether the skill was started by cancelling another action.
 * @param self Tutorial.
 * @param is_cancel Nonzero for a cancelled action, 0 for a skill started without one.
 */
void show_tutorial_action_message(BattleTutorial* self, s32 is_cancel);

#endif
