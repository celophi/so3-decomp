#ifndef SO3_OVERLAYS_3253_00_EFFECTS_CHANGE_CLUT_OBJECT_H
#define SO3_OVERLAYS_3253_00_EFFECTS_CHANGE_CLUT_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

struct Battle3AF3F0Object2;

struct Battle3AF290Object;

/** Battle object with vtable D_168F80 in main data. */
class BattlePolygonObject : public BattleModelEffect
{
public:
    virtual ~BattlePolygonObject();

    virtual u8 load(void* value0, s32 value1, s32 value2);

    /**
     * @brief Load the model that holds the common effect textures. The model itself is kept invisible far below the ground.
     * @param model_data Model file.
     * @param shape_data Shape file, or null.
     * @param binds_shape Passed on to the loader.
     * @return One, or zero when the model could not be loaded.
     */
    s32 load_effect_textures(Battle3AF290Object* model_data, s32 shape_data, s32 binds_shape);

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
