#ifndef SO3_OVERLAYS_3454_00_BATTLE_ELASTIC_LINE_GRID_H
#define SO3_OVERLAYS_3454_00_BATTLE_ELASTIC_LINE_GRID_H

#include "types.h"
#include "ee.h"
#include "overlays/3454-00/battle_checks.h"
#include "overlays/3454-00/battle_particle_grid.h"
#include "overlays/3454-00/battle_vectors.h"
#include "overlays/3454-00/battle_vu0.h"
#include "overlays/3454-00/battle_vu0_steps.h"

/** An end point of a line in the draw buffer. */
struct BattleElasticLinePoint
{
    FieldVec4A position;
    FieldVec4A color;
    FieldVec4A size;
};

/** Settings of an elastic line emitter. The speeds are per second. */
struct BattleElasticLineSettings
{
    FieldVec4A position;
    FieldVec4A start_color;
    FieldVec4A end_color;
    s32 image_file;
    s32 image_index;
    s32 emission_flags;
    float emission_rate;
    float offscreen_emission_rate;
    s32 blend_mode;
    float start_radius;
    float start_speed;
    float end_speed;
    float speed_spread;
    s32 end_mode;
    float end_limit;
    s32 line_flags;
    float start_width;
    float end_width;
    float width_spread;
    float alpha_speed;
    float alpha_acceleration;
    s32 line_count;
    s32 points_per_line;
};

/** How elastic lines are drawn and where they fly. */
enum BattleLineFlags
{
    /** The lines face the camera. */
    BATTLE_LINE_FACES_CAMERA = 0x1,
    /** The lines also fly in depth, not only in the plane. */
    BATTLE_LINE_USES_DEPTH = 0x2,
    /** The lines fly toward the center. */
    BATTLE_LINE_FLIES_INWARD = 0x20,
    /** The lines are spread evenly on a circle. */
    BATTLE_LINE_ON_CIRCLE = 0x100
};

/** What an elastic line is doing. */
enum BattleLineState
{
    BATTLE_LINE_GROWING,
    BATTLE_LINE_CATCHING_UP,
    BATTLE_LINE_WAITING
};

/** Line that grows out of a point and shrinks again, with vtable D_1703C0. */
class BattleElasticLineCell : public BattleParticleCell
{
public:
    BattleElasticLineCell()
    {
    }

    virtual ~BattleElasticLineCell()
    {
    }

    /**
     * @brief Get the line's start.
     * @return Its start.
     */
    const FieldVec4A& get_start() const
    {
        return start;
    }

    /**
     * @brief Get the line's end.
     * @return Its end.
     */
    const FieldVec4A& get_end() const
    {
        return end;
    }

    /**
     * @brief Move the line's start.
     * @param value New start.
     */
    void set_start(const FieldVec4A& value)
    {
        start = value;
    }

    /**
     * @brief Move the line's end.
     * @param value New end.
     */
    void set_end(const FieldVec4A& value)
    {
        end = value;
    }

    /**
     * @brief Set the direction the line grows in.
     * @param new_direction Direction.
     */
    void set_direction(const FieldVec4A& new_direction)
    {
        direction = new_direction;
        state = BATTLE_LINE_GROWING;
    }

    /**
     * @brief Set how fast the two ends move.
     * @param start_value Speed of the start per frame.
     * @param end_value Speed of the end per frame.
     */
    void set_speed(float start_value, float end_value)
    {
        start_speed = start_value;
        end_speed = end_value;
    }

    /**
     * @brief Set how wide the line is.
     * @param start_value Width at the start.
     * @param end_value Width at the end.
     */
    void set_width(float start_value, float end_value)
    {
        start_width = start_value;
        end_width = end_value;
    }

    FieldVec4A direction;
    FieldVec4A start;
    FieldVec4A end;
    float start_speed;
    float end_speed;
    float start_width;
    float end_width;
    u8 state;
    u8 unk81[0xF];
};

/** Elastic line with a frame animation, with vtable D_1703B0. */
class BattleAnimatedElasticLineCell : public BattleElasticLineCell, public FieldGridFrameMotion
{
public:
    enum
    {
        FEATURES = 35
    };

    BattleAnimatedElasticLineCell()
    {
    }

    virtual ~BattleAnimatedElasticLineCell()
    {
    }
};

/**
 * @brief Turn seconds into a number of frames.
 * @param seconds Time in seconds.
 * @return The number of frames.
 */
static inline float to_frames(float seconds)
{
    return 60.0f * seconds;
}

/** Grid of lines that grow and shrink again. */
template <class Cell> class BattleElasticLineGridBase : public BattleParticleGrid<Cell>
{
public:
    BattleElasticLineGridBase()
    {
        track_bounds = 1;
        line_flags = 0x12;
        clear_vector((LibVector4*)&start_color);
        clear_vector((LibVector4*)&end_color);
        half_alpha_acceleration = 0.0f;
        alpha_speed = 0.0f;
    }

    virtual ~BattleElasticLineGridBase()
    {
    }

    /**
     * @brief Set how the opacity of the lines changes.
     * @param speed Change per second.
     * @param acceleration Change of the speed per second.
     */
    void set_alpha_motion(float speed, float acceleration)
    {
        alpha_speed = speed;
        half_alpha_acceleration = 0.5f * acceleration;
    }

    /**
     * @brief Get the color at the start of a line.
     * @return The color.
     */
    const FieldVec4A& get_start_color() const
    {
        return start_color;
    }

    /**
     * @brief Get the color at the end of a line.
     * @return The color.
     */
    const FieldVec4A& get_end_color() const
    {
        return end_color;
    }

    /**
     * @brief Copy the color at the start of a line.
     * @return The color.
     */
    FieldVec4A copy_start_color() const
    {
        return get_start_color();
    }

    /**
     * @brief Copy the color at the end of a line.
     * @return The color.
     */
    FieldVec4A copy_end_color() const
    {
        return get_end_color();
    }

    /**
     * @brief Begin with the first line again. The lines move while they are written.
     * @param model Not used.
     */
    virtual void update(void* model)
    {
        cursor = 0;
    }

    /**
     * @brief Write the end points of the lines for drawing and move the lines on.
     *
     * The start of a line moves until the line is long or old enough, then its end follows, or the line waits; after that
     * its cell is given back.
     *
     * @param capacity Most points to write.
     * @param output Receives BattleElasticLinePoint records.
     * @return Number of points written.
     */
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

    /**
     * @brief Get the particle size.
     * @return Particle size.
     */
    virtual float get_particle_size()
    {
        return 1.0f;
    }

    /**
     * @brief Make room for another number of lines. Lines have no trail points.
     * @param rows Line count.
     * @param columns Points per line.
     */
    virtual void resize(s32 rows, s32 columns)
    {
#ifdef SO3_BATTLE_3253
        resize_without_rows(rows, columns, D_3EA880, 328, 336, 339);
#else
        resize_without_rows(rows, columns);
#endif
    }

    u8 unk48[0x8];
    FieldVec4A start_color;
    FieldVec4A end_color;
    float alpha_speed;
    float half_alpha_acceleration;
    s32 line_flags;
    float end_age;
};

template <class Cell> s32 BattleElasticLineGridBase<Cell>::fill_batch(s32 capacity, void* output)
{
    BattleElasticLinePoint* point = (BattleElasticLinePoint*)output;
    bool running = !has_missing_bits(g_battle->status->pause_flags, effect_pause_mask);
    s32 index = this->cursor;
    s32 columns = this->columns;
    s32 rows = this->cell_count;
    float speed = alpha_speed;
    float acceleration = half_alpha_acceleration;
    s32 count = 0;

    while (count < capacity && index < rows)
    {
        if (!live_cells->test(index))
        {
            index++;
            continue;
        }

        Cell* cell = &cells[index];
        float age = cell->age;
        u8 state = cell->state;
        float seconds = to_seconds(age);
        float direction_scale = 1.0f;
        float square = seconds * seconds;
        vu0_particle_load_angle(&cell->direction);
        vu0_set_vf2(direction_scale);
        FieldVec4A end = cell->get_end();

        if (state == BATTLE_LINE_CATCHING_UP && running)
        {
            float end_speed = cell->end_speed;
            vu0_load_vf3(&end);
            vu0_set_vf4(end_speed);
            vu0_mulx_x_vf5_vf4_vf2x_mulaw_xyz_acc_vf3_one_maddx_xyz_vf5_vf10_vf5x();
            vu0_store_vf5(&end);
            cell->set_end(end);
        }

        point->position = end;
        vu0_load_vf1(point);
        FieldVec4A end_color = copy_end_color();
        end_color.w = ee_max(ee_min(end_color.w + (speed * seconds + acceleration * square), 255.0f), 0.0f);
        point->color = end_color;
        vu0_extend_bounds_vf1();
        FieldVec4A end_size;
        clear_vector((LibVector4*)&end_size);
        end_size.x = cell->end_width;
        point->size = end_size;
        point++;
        FieldVec4A start = cell->get_start();

        if (state == BATTLE_LINE_GROWING && running)
        {
            float start_speed = cell->start_speed;
            vu0_load_vf3(&start);
            vu0_set_vf4(start_speed);
            vu0_mulx_x_vf5_vf4_vf2x_mulaw_xyz_acc_vf3_one_maddx_xyz_vf5_vf10_vf5x();
            vu0_store_vf5(&start);
            cell->set_start(start);
        }

        point->position = start;
        vu0_load_vf1(point);
        FieldVec4A start_color = copy_start_color();
        start_color.w = ee_max(ee_min(start_color.w + (speed * seconds + acceleration * square), 255.0f), 0.0f);
        point->color = start_color;
        vu0_extend_bounds_vf1();
        FieldVec4A start_size;
        clear_vector((LibVector4*)&start_size);
        start_size.x = cell->start_width;
        point->size = start_size;
        point++;

        if (state == BATTLE_LINE_GROWING)
        {
            float limit = end_limit;

            switch (end_mode)
            {
            case 2:
                FieldVec4A distance = cell->get_end();
                vu0_load_vf1(&distance);
                vu0_sub_xyz_vf1_vf5_vf1();
                vu0_store_grid_frame_vector(&distance);

                if (ee_sqrt(distance.z * distance.z + (distance.x * distance.x + distance.y * distance.y)) >= limit)
                {
                    float end_speed = cell->end_speed;

                    if (end_speed > 0.0f)
                    {
                        cell->state = BATTLE_LINE_CATCHING_UP;
                    }
                    else
                    {
                        cell->state = BATTLE_LINE_WAITING;
                        end_age = age + ee_abs(to_frames(end_speed));
                    }
                }

                break;
            case 1:
                if (age >= to_frames(limit))
                {
                    float end_speed = cell->end_speed;

                    if (end_speed > 0.0f)
                    {
                        cell->state = BATTLE_LINE_CATCHING_UP;
                    }
                    else
                    {
                        cell->state = BATTLE_LINE_WAITING;
                        end_age = age + ee_abs(to_frames(end_speed));
                    }
                }

                break;
            default:
                cell->state = BATTLE_LINE_WAITING;
                end_age = age + ee_abs(to_frames(cell->end_speed));
                break;
            }
        }
        else if (state == BATTLE_LINE_CATCHING_UP)
        {
            FieldVec4A direction;
            vu0_particle_store_angle(&direction);
            const FieldVec4A* start = &cell->start;
            const FieldVec4A* end = &cell->end;

            if (direction.x == 0.0f || (direction.x > 0.0f && start->x <= end->x) || (direction.x < 0.0f && end->x <= start->x))
            {
                if (direction.y == 0.0f || (direction.y > 0.0f && start->y <= end->y) || (direction.y < 0.0f && end->y <= start->y))
                {
                    if (direction.z == 0.0f || (direction.z > 0.0f && start->z <= end->z) || (direction.z < 0.0f && end->z <= start->z))
                    {
                        live_cells->clear_bit(index);
                    }
                }
            }
        }
        else if (age > end_age)
        {
            live_cells->clear_bit(index);
        }

        if (running)
        {
            cell->age = 1.0f + age;
        }

        index++;
        count += columns;
    }

    this->cursor = index;
    return count;
}

/** Grid of plain elastic lines, with vtable D_16CF00 in main data. */
class BattleElasticLineGrid : public BattleElasticLineGridBase<BattleElasticLineCell>
{
public:
    BattleElasticLineGrid()
    {
    }

    virtual ~BattleElasticLineGrid()
    {
    }
};

/** Grid of elastic lines with a frame animation, with vtable D_16D1A0 in main data. */
class BattleElasticLineAlternateGrid : public BattleElasticLineGridBase<BattleAnimatedElasticLineCell>
{
public:
    BattleElasticLineAlternateGrid()
    {
    }

    virtual ~BattleElasticLineAlternateGrid()
    {
    }
};

#endif
