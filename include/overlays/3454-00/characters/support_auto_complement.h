#ifndef SO3_OVERLAYS_3454_00_CHARACTERS_SUPPORT_AUTO_COMPLEMENT_H
#define SO3_OVERLAYS_3454_00_CHARACTERS_SUPPORT_AUTO_COMPLEMENT_H

#include "types.h"

class BattleBodyPart;

s32 construct_motion_blend(void* blend, void* animation, float duration, void* resource);

/**
 * @brief Return a section of a motion.
 * @param self Motion to read.
 * @param index Section number.
 * @return Section, or 0 if there is none.
 */
s32 get_motion_section(BattleBodyPart* self, s32 index);

#endif
