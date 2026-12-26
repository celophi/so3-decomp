#ifndef SO3_OVERLAYS_3253_00_EFFECTS_SPHERE_OBJECT_H
#define SO3_OVERLAYS_3253_00_EFFECTS_SPHERE_OBJECT_H

#include "types.h"

struct Battle39B040Object2;
struct Battle39B100Object;

/**
 * @brief Use a part of the texture that the ring and sphere effects share.
 * @param self Effect that draws the texture.
 * @param region Part of the texture.
 * @param texture_setting Setting drawn with the texture, or minus one for the one stored with the part.
 */
void set_shared_texture(Battle39B040Object2* self, s16 region, s32 texture_setting);

/**
 * @brief Set the texture of a ring or sphere effect.
 * @param self Effect that draws the texture.
 * @param texture Texture to draw.
 * @param first_texcoord Texture coordinate of the first corner.
 * @param last_texcoord Texture coordinate of the last corner.
 * @param texture_setting Setting drawn with the texture.
 */
void set_effect_texture(Battle39B100Object* self, s32 texture, s32 first_texcoord, s32 last_texcoord, s8 texture_setting);

#endif
