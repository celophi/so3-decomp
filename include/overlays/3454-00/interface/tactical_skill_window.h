#ifndef SO3_OVERLAYS_3454_00_INTERFACE_TACTICAL_SKILL_WINDOW_H
#define SO3_OVERLAYS_3454_00_INTERFACE_TACTICAL_SKILL_WINDOW_H

#include "types.h"

struct Battle22A9D0Object5;
struct Battle22AC90Object5;
struct Battle22AE30Object2;
class BattleTacticalSkillWindow;
/**
 * @brief Fill the right side of the tactical skill window: the learned auras, or whether to preserve HP or MP.
 * @param self Tactical skill window.
 */
void fill_skill_options(Battle22A9D0Object5* self);

/**
 * @brief Fill the left side of the tactical skill window with the skills the member has. Skills that are off are
 *        gray.
 * @param self Tactical skill window.
 */
void fill_tactical_skills(Battle22AC90Object5* self);

/**
 * @brief Show or hide the left side of the tactical skill window.
 * @param self Tactical skill window.
 * @param is_shown One to show it.
 */
void set_tactical_skills_shown(Battle22AE30Object2* self, s8 is_shown);

/**
 * @brief Set the tactical skill window up with the skills on the left and the options on the right, all hidden.
 * @param self Tactical skill window.
 * @param windows Menu windows that own it.
 * @return One on success, else zero.
 */
s32 init_tactical_window(BattleTacticalSkillWindow* self, void* windows);

#endif
