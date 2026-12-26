#ifndef SO3_OVERLAYS_3454_00_EFFECTS_SPHERE_OBJECT_H
#define SO3_OVERLAYS_3454_00_EFFECTS_SPHERE_OBJECT_H

#include "types.h"

struct Battle39B040Object2;
class BattleBufferedModel;

/**
 * @brief Use a part of the texture that the ring and sphere effects share.
 * @param self Effect that draws the texture.
 * @param region Part of the texture.
 * @param texture_setting Setting drawn with the texture, or minus one for the one stored with the part.
 */
void set_shared_texture(Battle39B040Object2* self, s16 region, s32 texture_setting);

#endif
