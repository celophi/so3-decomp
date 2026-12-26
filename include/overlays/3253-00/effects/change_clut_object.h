#ifndef SO3_OVERLAYS_3253_00_EFFECTS_CHANGE_CLUT_OBJECT_H
#define SO3_OVERLAYS_3253_00_EFFECTS_CHANGE_CLUT_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

struct Battle3AF3F0Object2;

/** Battle object with vtable D_168F80 in main data. */
class BattlePolygonObject : public BattleModelEffect
{
public:
    virtual ~BattlePolygonObject();

    virtual u8 load(void* value0, s32 value1, s32 value2);

    s32 unk220;
    s32 unk224;
    u8 pad228[0x8];
};

/**
 * @brief Get the texture shared by the ring and sphere effects.
 * @param object Table that owns the texture.
 * @return The texture.
 */
u32 get_effect_texture(void* object);

void* func_003A9B10(Battle3AF3F0Object2* self);

#endif
