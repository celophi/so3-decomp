#ifndef SO3_OVERLAYS_3454_00_BATTLE_LASER_GRID_H
#define SO3_OVERLAYS_3454_00_BATTLE_LASER_GRID_H

#include "types.h"
#include "overlays/3454-00/battle_particle_grid.h"

/** Units of the time between two points of a laser trail. */
enum BattleLaserStepUnit
{
    LASER_STEP_SECONDS = 1,
    LASER_STEP_FRAMES = 2
};

/** Settings that a laser emitter creates its model and its particle grid from. */
struct BattleLaserSettings
{
    FieldVec4A position;
    FieldVec4A direction;
    FieldVec4A color;
    s32 image_file;
    s32 image_index;
    s32 emission_flags;
    float emission_rate;
    float offscreen_emission_rate;
    s32 blend_mode;
    float start_radius;
    s32 end_mode;
    float end_limit;
    float spread;
    float speed;
    float acceleration;
    float alpha_speed;
    float alpha_acceleration;
    float width;
    s32 step_unit;
    float step_time;
    float max_distance;
    float turn_time;
    float turn_speed;
    s32 trail_count;
    s32 points_per_trail;
    u8 unk88[0x8];
};

/** Head of a laser trail, with vtable D_16D478. */
class BattleLaserCell : public BattleParticleCell, public FieldGridFrameMotion
{
public:
    enum
    {
        FEATURES = 35
    };

    BattleLaserCell();

    virtual ~BattleLaserCell();

    /**
     * @brief Get the position.
     * @return The position itself.
     */
    FieldVec4A& get_position()
    {
        return position;
    }

    /**
     * @brief Get the color.
     * @return The color itself.
     */
    FieldVec4A& get_color()
    {
        return color;
    }

    /**
     * @brief Get the place the trail turns to.
     * @return The place itself.
     */
    FieldVec4A& get_goal()
    {
        return goal;
    }

    /**
     * @brief Set how fast the trail moves.
     * @param new_speed Speed.
     * @param new_acceleration Change of the speed per frame.
     */
    void set_speed(float new_speed, float new_acceleration)
    {
        speed = new_speed;
        acceleration = new_acceleration;
    }

    FieldVec4A direction;
    FieldVec4A start_position;
    FieldVec4A goal;
    float speed;
    float acceleration;
    float distance;
    float last_step_age;
    u8 turns_to_goal;
    u8 has_started;
    u8 unkb2[0xE];
};

/** Grid of laser trails that turn toward a goal, with vtable D_16EB30 in main data. */
class BattleLaserGrid : public BattleAnimatedParticleGrid<BattleLaserCell>
{
public:
    BattleLaserGrid()
    {
        track_bounds = 1;
    }

    virtual ~BattleLaserGrid()
    {
    }

    virtual void update(void* model);

    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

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

    void start_trail(s32 index);

    /**
     * @brief Set how the opacity of the trails changes.
     * @param speed Change per second.
     * @param acceleration Change of the speed per second.
     */
    void set_alpha_motion(float speed, float acceleration)
    {
        alpha_speed = speed;
        half_alpha_acceleration = 0.5f * acceleration;
    }

    /**
     * @brief Set the time between two points of a trail.
     * @param unit A BattleLaserStepUnit.
     * @param time Time in that unit.
     */
    void set_step(s32 unit, float time)
    {
        step_unit = unit;
        step_time = time;
    }

    /**
     * @brief Get the time between two points of a trail.
     * @return Number of frames, or 0 without a unit.
     */
    float get_step_frames() const
    {
        if (step_unit == LASER_STEP_FRAMES)
        {
            return step_time;
        }

        if (step_unit == LASER_STEP_SECONDS)
        {
            return 60.0f * step_time;
        }

        return 0.0f;
    }

    float alpha_speed;
    float half_alpha_acceleration;
    float max_distance;
    float step_time;
    s32 step_unit;
    float width;
    float turn_time;
    float turn_speed;
};

#endif
