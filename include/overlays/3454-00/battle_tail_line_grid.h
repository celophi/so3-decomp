#ifndef SO3_OVERLAYS_3454_00_BATTLE_TAIL_LINE_GRID_H
#define SO3_OVERLAYS_3454_00_BATTLE_TAIL_LINE_GRID_H

#include "types.h"
#include "overlays/3454-00/battle_emitters.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_particle_grid.h"
#include "overlays/3454-00/battle_tail_line.h"

/** Tail line, with vtable D_16CB48. It owns its source. */
class BattleTailLineCell : public BattleParticleCell, public LibSpriteMotion
{
public:
    enum
    {
        FEATURES = 35
    };

    BattleTailLineCell();

    virtual ~BattleTailLineCell();

    /** @brief Start fully visible, with the age and the turn cleared. */
    void reset()
    {
        clear_vector((LibVector4*)&playback);
        age = 0;
        earlier_age = 0;
        is_fading = 0;
    }

    /**
     * @brief Set what the line follows.
     * @param new_source Source of the line.
     */
    void set_source(BattleTailLineSource* new_source)
    {
        source = new_source;
        point_step = 1.0f / new_source->point_count;
    }

    /** @brief Start to fade the line out. The grid deletes it at the end. */
    void fade_out()
    {
        is_fading = 1;
        fade_time = 0;
    }

    BattleTailLineSource* source;
    float point_step;
    float fade_time;
    u8 is_fading;
    u8 unk7d[0x3];
};

/** Grid of tail lines, with vtable D_16FB80 in main data. */
class BattleTailLineGrid : public BattleAnimatedParticleGrid<BattleTailLineCell>
{
public:
    BattleTailLineGrid()
    {
        track_bounds = 1;
    }

    virtual ~BattleTailLineGrid()
    {
    }

    virtual void begin_pass(LibTransform* model);

    /**
     * @brief Do nothing. The points already have their widths.
     * @param capacity Not used.
     * @param output Not used.
     * @param keep_trail_shape Not used.
     */
    virtual void advance_sprites(s32 capacity, void* output, bool keep_trail_shape)
    {
    }

    virtual s32 fill_batch(s32 capacity, void* output);

    /**
     * @brief Tell that the grid is built again every frame.
     * @return Always true.
     */
    virtual bool rebuilds_every_frame()
    {
        return true;
    }

    /**
     * @brief Tell which features the cells have.
     * @return Feature bits.
     */
    virtual u32 feature_mask()
    {
        return 3;
    }

    virtual void resize(s32 new_cell_count, s32 new_columns);

    void fade_out_line(u32 index);

    void reset_points(s32 index);

#ifndef SO3_BATTLE_3253
    /**
     * @brief Tell whether the last resize had no memory.
     * @return Whether it had none.
     */
    bool is_empty() const
    {
        return !(is_allocated != 0);
    }

    u8 is_allocated;
#endif
};

/** Emitter that draws the tail lines of the battle, with vtable D_16FB60 in main data. */
class BattleTailLineEmitter : public BattleImageModelOwner
{
public:
    BattleTailLineEmitter();

    virtual ~BattleTailLineEmitter();

    virtual s32 create_model(const void* settings);

    /**
     * @brief Do nothing. There are no settings for the tail lines as a whole.
     * @param settings Not used.
     */
    virtual void set_default_settings(void* settings)
    {
    }

    /**
     * @brief Get the model that draws the lines.
     * @return The model.
     */
    BattleTailLineModel* get_model() const
    {
        return (BattleTailLineModel*)model;
    }

    /**
     * @brief Get the lines.
     * @return Grid of the lines.
     */
    BattleTailLineGrid* get_lines() const
    {
        return (BattleTailLineGrid*)grid;
    }
};

#endif
