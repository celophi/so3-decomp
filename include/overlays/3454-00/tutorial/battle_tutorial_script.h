#ifndef SO3_OVERLAYS_3454_00_TUTORIAL_BATTLE_TUTORIAL_SCRIPT_H
#define SO3_OVERLAYS_3454_00_TUTORIAL_BATTLE_TUTORIAL_SCRIPT_H

#include "types.h"

struct Battle3D9D20Object5;
class BattleTutorial;
class BattleTutorialMarker;

/**
 * @brief Show the marker that points at something on the screen.
 * @param self Tutorial.
 * @param x X on the screen.
 * @param y Y on the screen.
 * @param angle Angle in radians.
 */
void show_tutorial_marker(BattleTutorial* self, float x, float y, float angle);

/**
 * @brief Tell the player in the tutorial, for about a second, whether the skill was started by cancelling another action.
 * @param self Tutorial.
 * @param is_cancel Nonzero for a cancelled action, 0 for a skill started without one.
 */
void show_tutorial_action_message(Battle3D9D20Object5* self, s32 is_cancel);

/**
 * @brief Change what the tutorial waits for and show the matching help text.
 * @param self Tutorial.
 * @param new_state New state, or -1 to only fade the help out.
 */
void set_tutorial_state(BattleTutorial* self, s32 new_state);

/**
 * @brief Show an instruction at the top of the screen, fading over from the one before.
 * @param self Tutorial.
 * @param text_id Text to show.
 */
void show_tutorial_title(BattleTutorial* self, s32 text_id);

/**
 * @brief Build the six triangles of the marker at its current height, with a pulsing brightness.
 * @param self Tutorial marker.
 */
void build_tutorial_marker(BattleTutorialMarker* self);

#endif
