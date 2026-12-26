#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_SUPPORT_AUTO_COMPLEMENT_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_SUPPORT_AUTO_COMPLEMENT_H

#include "types.h"

class BattleBodyPart;

/**
 * @brief Return a section of a motion.
 * @param self Motion to read.
 * @param index Section number.
 * @return Section, or 0 if there is none.
 */
s32 get_motion_section(BattleBodyPart* self, s32 index);

#endif
