#ifndef SO3_OVERLAYS_3454_00_EFFECTS_GUTSGUARDOBJECT_H
#define SO3_OVERLAYS_3454_00_EFFECTS_GUTSGUARDOBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class BattleReplacedTextureModel;
class BattleRootParticle;
struct LibImageHeader;

/** One cell of the guard sphere: whether it is lit and how far it has faded. */
struct BattleGuardCell
{
    enum Step
    {
        STEP_FLASH,
        STEP_BRIGHTEN,
        STEP_HOLD,
        STEP_COOL,
        STEP_DIM,
        STEP_FADE_OUT
    };

    float time;
    u8 is_lit;
    u8 step;
    u8 is_breaking;
    u8 unk07;
};

/** Sphere of six-sided cells around an actor, with vtable D_16ED20 in main data. It has three equal sectors around the vertical axis. */
class BattleGutsGuardModel : public BattleModelEffect
{
public:
    enum
    {
        SECTOR_COUNT = 3,
        CELL_COUNT = 32
    };

    BattleGutsGuardModel();

    virtual ~BattleGutsGuardModel();

    virtual void update();

    virtual u8 load(void* model_data, s32 shape_data, s32 owns_shape_data);

    /**
     * @brief Light one cell, and make the fragments when the first cell of a breaking guard lights.
     * @param sector Sector of the cell.
     * @param cell Number of the cell in its sector.
     * @param is_breaking Nonzero when the guard breaks.
     */
    void light_cell(u8 sector, u8 cell, u8 is_breaking);

    /**
     * @brief Throw two fragments from a cell.
     * @param sector Sector of the cell.
     * @param cell Number of the cell in its sector.
     * @param center Middle of the sphere.
     */
    void throw_fragments(s32 sector, s32 cell, const FieldVec4A* center);

    /**
     * @brief Create the particles for the fragments of a breaking guard, as large as the sphere.
     * @return The particles, or null.
     */
    BattleRootParticle* create_fragments();

    /**
     * @brief Give the sphere its own copy of the palettes, all black, with texture IDs that differ for each actor.
     * @param model_data Model file with the palettes.
     */
    void create_palettes(void* model_data);

    BattleReplacedTextureModel* cell_model;
    u8* palette_memory;
    LibImageHeader* palettes[SECTOR_COUNT];
    u32* palette_colors[SECTOR_COUNT];
    BattleGuardCell cells[SECTOR_COUNT][CELL_COUNT];
    BattleGutsGuardScene scene;
    BattleRootParticle* fragments;
    float radius;
    u8 is_shown;
    u8 unk5f9[0x7];
};

#endif
