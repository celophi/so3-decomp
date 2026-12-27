#ifndef SO3_OVERLAYS_3454_00_BATTLE_THUNDER_GRID_H
#define SO3_OVERLAYS_3454_00_BATTLE_THUNDER_GRID_H

#include "types.h"
#include "overlays/3454-00/battle_particle_grid.h"

/** Settings that a thunder emitter creates its model and its particle grid from. */
struct BattleThunderSettings
{
    FieldVec4A position;
    FieldVec4A end_offset;
    FieldVec4A direction;
    FieldVec4A end_position;
    FieldVec4A color;
    s32 image_file;
    s32 image_index;
    s32 emission_flags;
    float emission_rate;
    s32 blend_mode;
    float start_radius;
    float length;
    float growth_speed;
    float growth_speed_spread;
    float alpha_speed;
    float alpha_acceleration;
    float color_spread;
    float tip_alpha;
    float start_alpha;
    s32 strand_count;
    float width;
    float width_spread;
    float smallest_offset;
    float largest_offset;
    float jitter_interval;
    float jitter_interval_spread;
    s32 segment_count;
    s32 cell_count;
    u8 aims_at_end;
    u8 unkad[0x3];
};

/** Segment of a thunder strand, with vtable D_16DCC8. The segments of a strand are linked. */
class BattleThunderCell : public BattleParticleCell, public LibSpriteMotion
{
public:
    enum
    {
        FEATURES = 35
    };

    BattleThunderCell();

    virtual ~BattleThunderCell();

    void choose_offset();

    /**
     * @brief Get the opacity at the start of the strand.
     * @return Opacity.
     */
    float get_start_alpha() const
    {
        return start_alpha;
    }

    /**
     * @brief Get the opacity at the tip of the strand.
     * @return Opacity, 128 for as much as at the start.
     */
    float get_tip_alpha() const
    {
        return tip_alpha;
    }

    /**
     * @brief Set the opacity along the strand.
     * @param tip Opacity at the tip.
     * @param start Opacity at the start.
     */
    void set_alpha_range(float tip, float start)
    {
        tip_alpha = tip;
        start_alpha = start;
    }

    /**
     * @brief Set how far the end of the segment may jump to the side.
     * @param smallest Smallest offset.
     * @param largest Largest offset, zero for a straight strand.
     */
    void set_offset_range(float smallest, float largest)
    {
        smallest_offset = smallest;
        largest_offset = largest;
    }

    /**
     * @brief Set the place of the segment in its strand.
     * @param new_number Place, from one.
     */
    void set_number(s32 new_number)
    {
        number = new_number;
    }

    /** @brief Put the end of the segment on the line of the strand. */
    void clear_offset()
    {
        clear_vector((LibVector4*)&offset);
        clear_vector((LibVector4*)&offset_change);
    }

    BattleThunderCell* previous;
    BattleThunderCell* next;
    u8 unk78[0x8];
    FieldVec4A direction;
    FieldVec4A end_position;
    FieldVec4A offset;
    FieldVec4A offset_change;
    float end_alpha;
    float jitter_timer;
    float tip_alpha;
    float start_alpha;
    float length;
    float smallest_offset;
    float largest_offset;
    float growth_speed;
    float jitter_interval;
    float width;
    s16 number;
    u8 is_finished;
    u8 unkeb[0x5];
};

/** Grid of thunder strands, with vtable D_16E160 in main data. */
class BattleThunderGrid : public BattleAnimatedParticleGrid<BattleThunderCell>
{
public:
    BattleThunderGrid()
    {
        track_bounds = 1;
#ifndef SO3_BATTLE_3253
        longest_reach = 0;
#endif
    }

    virtual ~BattleThunderGrid()
    {
    }

    virtual void begin_pass(LibTransform* model);

    virtual void after_rebuild();

    virtual void advance_sprites(s32 capacity, void* output, bool keep_trail_shape);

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

    /**
     * @brief Set how the opacity of the strands changes.
     * @param speed Change per second.
     * @param acceleration Change of the speed per second.
     */
    void set_alpha_motion(float speed, float acceleration)
    {
        alpha_speed = speed;
        half_alpha_acceleration = 0.5f * acceleration;
    }

    float alpha_speed;
    float half_alpha_acceleration;
    float longest_reach;
};

#endif
