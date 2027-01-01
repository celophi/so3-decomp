#ifndef SO3_OVERLAYS_3454_00_EFFECTS_CHANGE_CLUT_OBJECT_H
#define SO3_OVERLAYS_3454_00_EFFECTS_CHANGE_CLUT_OBJECT_H

#include "types.h"
#include "overlays/lib/model.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_data.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/system/Init.h"
#include "overlays/3454-00/battle_sprites.h"

struct Battle3AF290Object;

/** Battle object with vtable D_16F1D0 in main data. */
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

    s32 texture;
    s32 unk224;
    u8 pad228[0x8];
};

/**
 * @brief Get the texture that holds the images of the common effects.
 * @return The texture.
 */
static inline s32 get_effect_texture()
{
    return g_battle->app->effect_textures->model->texture;
}

/**
 * @brief Find an image in the texture of the common effects.
 * @param image Number of the image.
 * @return Where the image is in the texture, and its palette.
 */
static inline BattleImageRegion* find_effect_image(s32 image)
{
    BattleIndexedData archive;
    BattleImageTable images;
    set_indexed_data(&archive, (BattleIndexedDataBlock*)g_battle->status->common_file);
    func_00456D60(&images, (void*)battle_get_indexed_entry(&archive, ARCHIVE_EFFECT_IMAGES));
    return &images.regions[image];
}

/** Model with its own textures, one image per record, with vtable D_16F350 in main data. */
class BattleReplacedTextureModel : public LibModel
{
public:
    BattleReplacedTextureModel()
    {
        unk798_0 = 1;
        images[0] = 0;
        images[1] = 0;
        images[2] = 0;
        images[3] = 0;
    }

    virtual ~BattleReplacedTextureModel();

    virtual void set_default_draw_bucket();

    virtual s32 place_texture(void* image, s16 index, void** palette);

    virtual s32 replace_texture(void* image, s32 index);

    LibImageHeader* images[4];
};

#endif
