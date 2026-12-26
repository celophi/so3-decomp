#ifndef SO3_OVERLAYS_3454_00_INTERFACE_TACTICAL_SKILL_WINDOW_H
#define SO3_OVERLAYS_3454_00_INTERFACE_TACTICAL_SKILL_WINDOW_H

#include "types.h"

class BattleTacticalSkillWindow;

/**
 * @brief Fill the right side of the tactical skill window: the learned auras, or whether to preserve HP or MP.
 * @param self Tactical skill window.
 */
void fill_skill_options(BattleTacticalSkillWindow* self);

/**
 * @brief Fill the left side of the tactical skill window with the skills the member has. Skills that are off are
 *        gray.
 * @param self Tactical skill window.
 */
void fill_tactical_skills(BattleTacticalSkillWindow* self);

/**
 * @brief Show or hide the left side of the tactical skill window.
 * @param self Tactical skill window.
 * @param is_shown One to show it.
 */
void set_tactical_skills_shown(BattleTacticalSkillWindow* self, u8 is_shown);

#endif
