#ifndef SO3_OVERLAYS_3454_00_BATTLE_SPARK_GRID_H
#define SO3_OVERLAYS_3454_00_BATTLE_SPARK_GRID_H

#include "types.h"
#include "ee.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_checks.h"
#include "overlays/3454-00/battle_particle_grid.h"
#include "overlays/lib/light.h"
#include "overlays/lib/quaternion.h"
#include "overlays/3454-00/battle_random.h"
#include "overlays/3454-00/battle_vectors.h"
#include "overlays/3454-00/battle_vu0.h"
#include "overlays/3454-00/battle_vu0_steps.h"
#include "overlays/3454-00/characters/character_damage.h"
#include "overlays/3454-00/battle_tail_line_grid.h"

/**
 * @brief Get how many steps of a length fit into one unit.
 * @param step Length of a step, or zero.
 * @return One divided by the length, or zero.
 */
static inline float get_rate(float step)
{
    if (step != 0.0f)
    {
        return 1.0f / step;
    }

    return 0.0f;
}

/**
 * @brief Return a flag as a byte.
 * @param value The flag.
 * @return Its value.
 */
static inline u8 get_flag(const bool& value)
{
    return value;
}

/** Spark that flies on its own or toward an actor, with vtable D_16E5B0. */
class BattleSparkCell : public BattleParticleCell
{
public:
    BattleSparkCell()
    {
        target = 0;
        tail_line = -1;
        has_trail = 0;
    }

    /** @brief End the tail line that follows the spark. */
    virtual ~BattleSparkCell();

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
     * @brief Get the point that the spark flies to.
     * @return The point itself.
     */
    FieldVec4A& get_target_position()
    {
        return target_position;
    }

    /**
     * @brief Get how fast a spark with a target flies: the speed, its change and its limit.
     * @return The vector itself.
     */
    FieldVec4A& get_homing_speed()
    {
        return velocity;
    }

    /**
     * @brief Get how fast a spark with a target turns: the turn, its change and its limit.
     * @return The vector itself.
     */
    FieldVec4A& get_homing_turn()
    {
        return spin;
    }

    /**
     * @brief Set the actor that the spark flies to.
     * @param actor Actor to fly to, or null to fly to a fixed position.
     */
    void set_target(BattleActor* actor)
    {
        target = actor;
    }

    /**
     * @brief Set the angles at the start and stop the spin.
     * @param angles Angles.
     */
    void set_start_angles(const FieldVec4A& angles)
    {
        start_angles = angles;
        clear_vector((LibVector4*)&spin);
    }

    /**
     * @brief Take the velocity from VF1 and set its change.
     * @param new_acceleration Half of the change per frame.
     */
    void set_motion(const FieldVec4A& new_acceleration)
    {
        vu0_store_grid_frame_vector(&velocity);
        acceleration = new_acceleration;
    }

    /**
     * @brief Set the size.
     * @param new_width Width.
     * @param new_height Height.
     */
    void set_size(float new_width, float new_height)
    {
        width = new_width;
        height = new_height;
    }

    /**
     * @brief Set how the image of the spark turns.
     * @param angle Angle.
     * @param speed Change of the angle per frame.
     */
    void set_sprite_spin(float angle, float speed)
    {
        sprite_angle = angle;
        sprite_spin_speed = speed;
    }

    /**
     * @brief Set what the spark gives when it arrives.
     * @param actor Actor that receives it.
     * @param hp HP to give.
     * @param mp MP to give.
     */
    void set_arrival_gift(BattleActor* actor, s32 hp, s32 mp)
    {
        receiver = actor;
        given_hp = hp;
        given_mp = mp;
    }

    BattleActor* target;
    u8 unk44[0xC];
    FieldVec4A target_position;
    FieldVec4A direction;
    FieldVec4A velocity;
    FieldVec4A acceleration;
    FieldVec4A start_angles;
    FieldVec4A spin;
    float distance;
    float last_step_age;
    float width;
    float height;
    float sprite_angle;
    float sprite_spin_speed;
    s32 tail_line;
    BattleActor* receiver;
    s32 given_hp;
    s32 given_mp;
    u8 has_trail;
    bool spins_x;
    bool spins_y;
    bool spins_z;
    u8 unkdc[0x4];
};

inline BattleSparkCell::~BattleSparkCell()
{
    if (tail_line >= 0)
    {
#ifdef SO3_BATTLE_3253
        ((BattleTailLineGrid*)g_battle->app->tail_lines->grid)->cells[tail_line].fade_out();
#else
        BattleTailLineEmitter* tail_lines = g_battle->app->tail_lines;

        if (tail_lines != 0)
        {
            ((BattleTailLineGrid*)tail_lines->grid)->cells[tail_line].fade_out();
        }
#endif

        tail_line = -1;
    }
}

/** Spark with a frame animation, with vtable D_1703D0. */
class BattleTiledSparkCell : public BattleSparkCell, public FieldGridFrameMotion
{
public:
    enum
    {
        FEATURES = 35
    };

    BattleTiledSparkCell()
    {
    }

    virtual ~BattleTiledSparkCell()
    {
    }
};

/** A spark or a point of its trail in the draw buffer. */
struct BattleSparkVertex
{
    FieldVec4A position;
    FieldVec4A color;
    u8 unk20[0x10];
};

/** Particle grid of sparks. The sparks fly on their own or toward a target, and can draw a trail behind them. */
template <class Cell> class BattleSparkGridBase : public BattleParticleGrid<Cell>
{
public:
    BattleSparkGridBase()
    {
        camera_scale = 1.0f;
        track_bounds = 1;
        spins = spins_x = spins_y = spins_z = false;
        has_spin_spread = 0;
        animates_tiles = 0;
    }

    virtual ~BattleSparkGridBase()
    {
    }

    /**
     * @brief Move all sparks on: along a path with a longest distance, gravity and spin, or toward a target.
     *
     * Sparks that fly to an actor give it HP and MP when they arrive. The older points of a trail follow the newest one.
     *
     * @param model Image model that draws the sparks.
     */
    virtual void update(void* model);

    /**
     * @brief Write the sparks and their trails for drawing, and end the sparks that reached the end of their life.
     * @param capacity Most points to write.
     * @param output Receives BattleSparkVertex records.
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
     * @brief Make room for another number of sparks. Every spark gets a full row of trail points.
     * @param rows Spark count.
     * @param columns Points per spark.
     */
    virtual void resize(s32 rows, s32 columns)
    {
#ifdef SO3_BATTLE_3253
        resize_with_full_rows(rows, columns, D_3EA848, 809, 817, 820, 836);
#else
        resize_with_full_rows(rows, columns);
#endif
    }

    /**
     * @brief Pick the spin of a new spark and place all points of its trail.
     * @param index Index of the spark.
     */
    void start_trail(s32 index);

    /**
     * @brief Let all sparks go on from where they are with a new motion.
     * @param speed Speed on the three axes.
     * @param acceleration Change of the speed per second.
     * @param spread Part of the speed that is random, or zero.
     */
    void change_velocity(const FieldVec4A* speed, const FieldVec4A* acceleration, float spread);

    /**
     * @brief Bend the directions of all sparks.
     * @param bend Vector to add to each direction.
     */
    void bend_directions(const FieldVec4A* bend);

    /**
     * @brief Get where a spark is drawn.
     * @param index Index of the spark.
     * @return The position.
     */
    const FieldVec4A* get_spark_position(s32 index);

    /**
     * @brief Get how opaque a spark is.
     * @param index Index of the spark.
     * @return Opacity, 1 for full.
     */
    float get_spark_opacity(s32 index);

    /**
     * @brief Set how the opacity of the sparks changes.
     * @param speed Change per second.
     * @param acceleration Change of the speed per second.
     * @param half One half.
     */
    void set_alpha_motion(float speed, float acceleration, float half)
    {
        alpha_speed = speed;
        half_alpha_acceleration = half * acceleration;
    }

    /**
     * @brief Set how strongly the sparks fall.
     * @param scale Part of the normal gravity.
     */
    void set_gravity(float scale)
    {
        half_gravity = 490.0f * scale;
    }

    /**
     * @brief Set how the opacity and the rotation of the sparks change.
     * @param speed Opacity change per second.
     * @param acceleration Change of the opacity speed per second.
     * @param new_spin_speed Rotation per second on the three axes.
     * @param new_spin_acceleration Change of the rotation speed per second.
     */
    void set_motion(float speed, float acceleration, const FieldVec4A* new_spin_speed, const FieldVec4A* new_spin_acceleration)
    {
        float half = 0.5f;
        set_alpha_motion(speed, acceleration, half);
        set_spin(new_spin_speed, new_spin_acceleration, half);
    }

    /**
     * @brief Set how the points of a trail are spaced.
     * @param kind 1 for a distance, 2 for seconds or 3 for frames.
     * @param step Space between two points in that unit.
     */
    void set_trail(s32 kind, float step)
    {
        trail_kind = kind;
        trail_step = step;
    }

    /**
     * @brief Set how the sparks turn around their start.
     * @param speed Rotation per second on the three axes.
     * @param acceleration Change of the rotation speed per second.
     * @param half One half.
     */
    void set_spin(const FieldVec4A* speed, const FieldVec4A* acceleration, float half)
    {
        spin_speed = *speed;
        vu0_load_vf1(acceleration);
        vu0_set_vf2(half);

        if (speed->x != 0.0f || acceleration->x != 0.0f)
        {
            spins_x = 1;
        }

        if (speed->y != 0.0f || acceleration->y != 0.0f)
        {
            spins_y = 1;
        }

        if (speed->z != 0.0f || acceleration->z != 0.0f)
        {
            spins_z = 1;
        }

        vu0_mulx_xyz_vf1_vf1_vf2x();

        if (spins_x || spins_y || spins_z)
        {
            spins = 1;
        }
        else
        {
            spins = 0;
        }

        vu0_store_grid_frame_vector(&half_spin_acceleration);
    }

    /**
     * @brief Set how much of the rotation speed is random.
     * @param spread Random points on the three axes. Its w tells whether there is one.
     */
    void set_spin_spread(const FieldVec4A* spread)
    {
        spin_spread = *spread;

        if (spread->w != 0.0f)
        {
            has_spin_spread = 1;
        }
        else
        {
            has_spin_spread = 0;
        }
    }

    u8 unk48[0x8];
    FieldVec4A spin_speed;
    FieldVec4A half_spin_acceleration;
    FieldVec4A spin_spread;
    float alpha_speed;
    float half_alpha_acceleration;
    float max_distance;
    float half_gravity;
    float trail_step;
    s32 trail_kind;
    float point_size;
    float camera_scale;
    u8 trail_shrinks;
    u8 trail_fades;
    u8 starts_with_full_trail;
    bool spins;
    bool spins_x;
    bool spins_y;
    bool spins_z;
    bool has_spin_spread;
    u8 animates_tiles;
    u8 scales_with_camera_distance;
    u8 flies_to_target;
};

template <class Cell> void BattleSparkGridBase<Cell>::update(void* model)
{
    s32 index = 0;
    cursor = index;
    s32 columns = this->columns;
    s32 count = cell_count;
    float fade_step = 1.0f / columns;

    if (flies_to_target == 0)
    {
        float limit = max_distance;
        bool limited;

        if (limit > 0.0f && end_mode != 2)
        {
            limited = true;
        }
        else
        {
            limited = false;
        }

        if (scales_with_camera_distance != 0)
        {
            FieldVec4A eye = *(FieldVec4A*)&((LibImageModel*)g_display_manager->current_display)->translation;
            FieldVec4A center = *(FieldVec4A*)&((LibImageModel*)model)->translation;
            float distance = vector_distance(&center, &eye);
            float scale = 0.00086956524f * distance;
            scale = ee_max(scale, 0.75f);
            camera_scale = scale;
            scale = ee_min(scale, 3.0f);
            limit *= scale;
        }

        s32 kind = trail_kind;
        u8 spins = this->spins;
        float fade = alpha_speed;
        float fade_square = half_alpha_acceleration;
        float gravity = half_gravity;

        if (kind != 1)
        {
            float step;

            if (kind == 3)
            {
                step = trail_step;
            }
            else if (kind == 2)
            {
                step = 60.0f * trail_step;
            }
            else
            {
                step = 0.0f;
            }

            float rate = get_rate(step);

            Cell* cell = &cells[index];

            while (index < count)
            {
                if (live_cells->test(index))
                {
                    cell->is_drawn = 1;
                    BattleTrailPoint* points = &rows[index * columns];

                    if (cell->has_trail != 0)
                    {
                        float time = cell->age;

                        if (time < 0.0f)
                        {
                            index++;
                            cell++;
                            continue;
                        }

                        vu0_load_path_vf1_vf3_vf4_vf5(&cell->position, &cell->direction, &cell->velocity, &cell->acceleration);
                        float last = cell->last_step_age;
                        s32 steps = rate * (time - last);
                        time = last;
                        cell->last_step_age = last + step * steps;
                        float phase = to_seconds(cell->earlier_age);
                        u8 turn_x;
                        u8 turn_y;
                        u8 turn_z;

                        if (spins)
                        {
                            turn_x = get_flag(cell->spins_x);
                            turn_y = get_flag(cell->spins_y);
                            turn_z = get_flag(cell->spins_z);
                            vu0_load_spin_vf8_vf9_vf11(&cell->spin, &half_spin_acceleration, &cell->start_angles);
                        }

                        for (s32 i = 0; i < steps; i++)
                        {
                            time += step;
                            cell->sprite_angle += cell->sprite_spin_speed;
                            float seconds = to_seconds(time);
                            float square = seconds * seconds;
                            vu0_set_vf21_vf22(seconds, square);
                            vu0_battle_step119();
                            float length = ee_sqrt(vu0_get_vf2());

                            if (limited && length > limit)
                            {
                                vu0_set_vf22_b(limit);
                                length = limit;
                                vu0_mulx_xyz_vf6_vf3_vf22x();
                            }

                            vu0_add_xyz_vf2_vf1_vf6();
                            cell->distance = length;
                            FieldVec4A position;
                            vu0_store_decoded_quaternion_second(&position);

                            if (spins)
                            {
                                vu0_set_vf22_b(seconds + phase);
                                vu0_mulx_x_vf20_vf22_vf22x();
                                vu0_link_accumulate_vf11();
                                vu0_maddax_xyz_acc_vf8_vf22x_maddx_xyz_vf10_vf9_vf20x();
                                FieldVec4A angle;
                                vu0_particle_store_angle(&angle);

                                if (turn_x)
                                {
                                    FieldVec4A direction;
                                    lib_compute_sine_cosine_pair_degree9(angle.x, (LibVector4*)&direction);
                                    float length = ee_sqrt(position.y * position.y + position.z * position.z);
                                    position.z = direction.z * length;
                                    position.y = direction.w * length;
                                }

                                if (turn_y)
                                {
                                    FieldVec4A direction;
                                    lib_compute_sine_cosine_pair_degree9(angle.y, (LibVector4*)&direction);
                                    float length = ee_sqrt(position.x * position.x + position.z * position.z);
                                    position.x = direction.z * length;
                                    position.z = direction.w * length;
                                }

                                if (turn_z)
                                {
                                    FieldVec4A direction;
                                    lib_compute_sine_cosine_pair_degree9(angle.z, (LibVector4*)&direction);
                                    float length = ee_sqrt(position.x * position.x + position.y * position.y);
                                    position.y = direction.z * length;
                                    position.x = direction.w * length;
                                }
                            }

                            position.y += square * gravity;
                            FieldVec4A color;

                            if (time >= 0.0f)
                            {
                                color = cell->color;
                            }
                            else
                            {
                                color.x = 255.0f;
                                color.y = 255.0f;
                                color.z = 255.0f;
                                color.w = 255.0f;
                            }

                            float alpha = color.w + (fade * seconds + fade_square * square);
                            alpha = ee_max(alpha, 0.0f);
                            alpha = ee_min(alpha, 255.0f);
                            color.w = alpha;
                            points->get_color() = color;

                            if (trail_fades)
                            {
                                float weight = columns - 1;

                                for (s32 j = columns - 1; j > 0; j--)
                                {
                                    points[j].get_position() = points[j - 1].get_position();
                                    FieldVec4A color = points->color;
                                    color.w *= fade_step * weight;
                                    FieldVec4A* target = &points[columns - j].color;
                                    *target = color;
                                    weight -= 1.0f;
                                }
                            }
                            else
                            {
                                for (s32 j = columns - 1; j > 0; j--)
                                {
                                    points[j].position = points[j - 1].position;
                                    points[j].color = points->color;
                                }
                            }

                            points->position = position;
                        }
                    }
                    else
                    {
                        start_trail(index);
                    }
                }
                else
                {
                    cell->is_drawn = 0;
                }

                index++;
                cell++;
            }
        }
        else
        {
            Cell* cell = &cells[index];

            while (index < count)
            {
                if (live_cells->test(index))
                {
                    cell->is_drawn = 1;
                    BattleTrailPoint* points = &rows[index * columns];

                    if (cell->has_trail != 0)
                    {
                        float time = cell->age;

                        if (time < 0.0f)
                        {
                            index++;
                            cell++;
                            continue;
                        }

                        vu0_load_path_vf1_vf3_vf4_vf5(&cell->position, &cell->direction, &cell->velocity, &cell->acceleration);
                        float seconds = to_seconds(time);
                        float square = seconds * seconds;
                        vu0_set_vf21_vf22(seconds, square);
                        vu0_battle_step119();
                        float length = ee_sqrt(vu0_get_vf2());

                        if (limited && length > limit)
                        {
                            vu0_set_vf22_b(limit);
                            vu0_mulx_xyz_vf6_vf3_vf22x();
                            length = limit;
                        }

                        vu0_add_xyz_vf2_vf1_vf6();
                        cell->distance = length;
                        FieldVec4A position;
                        vu0_store_decoded_quaternion_second(&position);
                        position.y += square * gravity;
                        FieldVec4A color;

                        if (time >= 0.0f)
                        {
                            color = cell->color;
                        }
                        else
                        {
                            color.x = 255.0f;
                            color.y = 255.0f;
                            color.z = 255.0f;
                            color.w = 255.0f;
                        }

                        float alpha = color.w + (fade * seconds + fade_square * square);
                        alpha = ee_max(alpha, 0.0f);
                        alpha = ee_min(alpha, 255.0f);
                        color.w = alpha;
                        points->get_color() = color;
                        points->get_position() = position;
                        FieldVec4A direction;
                        FieldVec4A* out = &direction;
                        const FieldVec4A* from = &position;
                        const FieldVec4A* to = &cell->position;
                        vu0_store_difference_vf2(from, to, out);
                        lib_normalize_vector3((float*)&direction);
                        vu0_load_scaled_vf2(trail_step, &direction);
                        s32 i = 1;
                        const FieldVec4A* source = &points->color;

                        for (; i < columns; i++)
                        {
                            vu0_store_advanced_vf1(&points[i].position);
                            FieldVec4A color = *source;

                            if (trail_fades)
                            {
                                color.w *= fade_step * (columns - i);
                            }

                            BattleTrailPoint* target = &points[i];
                            target->color = color;
                        }
                    }
                    else
                    {
                        start_trail(index);
                    }
                }
                else
                {
                    cell->is_drawn = 0;
                }

                index++;
                cell++;
            }
        }
    }
    else
    {
        s32 kind = trail_kind;
        float step;

        if (kind == 3)
        {
            step = trail_step;
        }
        else if (kind == 2)
        {
            step = 60.0f * trail_step;
        }
        else
        {
            step = 0.0f;
        }

        float rate = get_rate(step);

        float near_distance = alpha_speed;
        float far_distance = half_alpha_acceleration;
        float distance_scale = 1.0f / (far_distance - near_distance);
        Cell* cell = &cells[index];

        while (index < count)
        {
            if (live_cells->test(index))
            {
                cell->is_drawn = 1;
                BattleTrailPoint* points = &rows[index * columns];

                if (cell->has_trail == 0)
                {
                    start_trail(index);
                }

                float time = cell->age;

                if (time < 0.0f)
                {
                    index++;
                    cell++;
                    continue;
                }

                float last = cell->last_step_age;
                s32 steps = rate * (time - last);
                cell->last_step_age = last + step * steps;
                vu0_load_vf1(&cell->direction);
                vu0_particle_load_force(&cell->position);

                if (cell->target != 0)
                {
                    cell->target_position = cell->target->position;
                    cell->target_position.y -= 0.5f * cell->target->get_height();
                }

                FieldVec4A center = cell->get_target_position();
                FieldVec4A speed = cell->get_homing_speed();
                FieldVec4A turn = cell->get_homing_turn();
                float inverse = 1.0f / steps;
                float speed_now = speed.x;
                float speed_step = speed.y * inverse;
                float speed_limit = speed.z;
                vu0_set_vf2(speed_now);
                float turn_now = turn.x;
                float turn_step = turn.y * inverse;
                float turn_limit = turn.z;

                for (s32 i = 0; i < steps; i++)
                {
                    FieldVec4A position;
                    FieldVec4A direction;
                    vu0_store_advanced_vf10(&position);
                    vu0_store_grid_frame_vector(&direction);
                    turn_direction_toward(&position, &center, &direction, turn_now, 0);
                    vu0_load_vf1(&direction);
                    FieldVec4A color = cell->get_color();
                    float distance = vector_distance(&position, &center);

                    if (distance <= near_distance)
                    {
                        color.w = 0.0f;
                        BattleActor* actor = cell->receiver;

                        if (actor != 0 && !actor->is_down() && !is_out_of_battle((const BattleObjectB84*)actor))
                        {
#ifdef SO3_BATTLE_3253
                            if (cell->given_hp < 10000000)
                            {
                                lose_hp(actor, cell->given_hp, 1);
                            }

                            if (cell->given_mp < 10000000)
                            {
                                lose_mp(actor, cell->given_mp, 1);
                            }
#else
                            if (cell->given_hp < 0x989725)
                            {
                                lose_hp(actor, cell->given_hp, 1, 0, 0);
                            }

                            if (cell->given_mp < 0x98973D)
                            {
                                lose_mp(actor, cell->given_mp, 1, 0, 0);
                            }
#endif
                        }
                    }
                    else if (distance < far_distance)
                    {
                        color.w *= distance_scale * (distance - near_distance);
                    }

                    points->color = color;

                    if (trail_fades)
                    {
                        float weight = columns - 1;

                        for (s32 j = columns - 1; j > 0; j--)
                        {
                            points[j].get_position() = points[j - 1].get_position();
                            FieldVec4A color = points->color;
                            color.w *= fade_step * weight;
                            FieldVec4A* target = &points[columns - j].color;
                            *target = color;
                            weight -= 1.0f;
                        }
                    }
                    else
                    {
                        for (s32 j = columns - 1; j > 0; j--)
                        {
                            points[j].position = points[j - 1].position;
                            points[j].color = points->color;
                        }
                    }

                    cell->get_position() = position;
                    points->get_position() = position;
                    turn_now += turn_step;
                    turn_now = ee_min(turn_now, turn_limit);
                    speed_now += speed_step;
                    speed_now = ee_min(speed_now, speed_limit);
                    vu0_set_vf2(speed_now);
                }

                speed.x = speed_now;
                cell->velocity = speed;
                turn.x = turn_now;
                cell->spin = turn;
                vu0_store_grid_frame_vector(&cell->direction);
            }
            else
            {
                cell->is_drawn = 0;
            }

            index++;
            cell++;
        }
    }
}

template <class Cell> void BattleSparkGridBase<Cell>::start_trail(s32 index)
{
    s32 columns = this->columns;
    Cell* cell = &cells[index];
    BattleTrailPoint* points = &rows[index * columns];
    BattleTrailPoint* first = points;
    cell->has_trail = 1;
    u8 spins = this->spins;
    bool turn_x;
    bool turn_y;
    bool turn_z;

    if (spins)
    {
        turn_x = spins_x;
        turn_y = spins_y;
        turn_z = spins_z;
        vu0_load_spin_vf7_vf8_vf9(&spin_spread, &spin_speed, &half_spin_acceleration);

        if (has_spin_spread)
        {
            vu0_set_vf22_b(battle_random_fraction());
            vu0_mulaw_xyz_acc_vf8_one_maddx_xyz_vf8_vf7_vf22x();
            FieldVec4A spin;
            vu0_store_vf8(&spin);

            if (spin.x != 0.0f)
            {
                turn_x = true;
            }
            else
            {
                turn_x = false;
            }

            if (spin.y != 0.0f)
            {
                turn_y = true;
            }
            else
            {
                turn_y = false;
            }

            if (spin.z != 0.0f)
            {
                turn_z = true;
            }
            else
            {
                turn_z = false;
            }
        }

        vu0_store_vf8(&cell->spin);
        cell->spins_x = turn_x;
        cell->spins_y = turn_y;
        cell->spins_z = turn_z;
    }

    float step;

    if (trail_kind == 3)
    {
        step = -trail_step;
    }
    else if (trail_kind == 2)
    {
        step = -(60.0f * trail_step);
    }
    else
    {
        step = 0.0f;
    }

    float time = 0.0f;
    vu0_load_path_vf3_vf4_vf5(&cell->direction, &cell->velocity, &cell->acceleration);
    float fade_step = 1.0f / columns;
    float phase;
    float gravity;
    float limit;
    float width = alpha_speed;
    float height = half_alpha_acceleration;
    limit = max_distance;
    gravity = half_gravity;
    phase = to_seconds(cell->earlier_age);
    u8 fades = trail_fades;
    bool limited;

    if (limit > 0.0f && end_mode != 2)
    {
        limited = true;
    }
    else
    {
        limited = false;
    }

    s32 count;

    if (starts_with_full_trail != 0 && trail_kind != 1)
    {
        count = columns;
    }
    else
    {
        count = 1;
    }

    for (s32 i = 0; i < count; i++)
    {
        float seconds = 0.016666668f * time;
        float square = seconds * seconds;
        vu0_set_vf21_vf22(seconds, square);
        vu0_path_offset_vf6(&cell->position);

        if (limited)
        {
            vu0_mul_xyz_vf4_vf6_vf6_addz_y_vf4_vf4_vf4z_addy_x_vf4_vf4_vf4y();

            if (ee_sqrt(vu0_get_vf4()) > limit)
            {
                vu0_set_vf22_b(limit);
                vu0_mulx_xyz_vf6_vf3_vf22x();
            }
        }

        vu0_add_xyz_vf1_vf1_vf6();
        FieldVec4A position;
        vu0_store_grid_frame_vector(&position);

        if (spins)
        {
            vu0_set_vf22_b(seconds + phase);
            vu0_spin_angle_vf10(&cell->start_angles);
            FieldVec4A angle;
            vu0_particle_store_angle(&angle);

            if (turn_x)
            {
                FieldVec4A direction;
                lib_compute_sine_cosine_pair_degree9(angle.x, (LibVector4*)&direction);
                float length = ee_sqrt(position.y * position.y + position.z * position.z);
                position.z = direction.z * length;
                position.y = direction.w * length;
            }

            if (turn_y)
            {
                FieldVec4A direction;
                lib_compute_sine_cosine_pair_degree9(angle.y, (LibVector4*)&direction);
                float length = ee_sqrt(position.x * position.x + position.z * position.z);
                position.x = direction.z * length;
                position.z = direction.w * length;
            }

            if (turn_z)
            {
                FieldVec4A direction;
                lib_compute_sine_cosine_pair_degree9(angle.z, (LibVector4*)&direction);
                float length = ee_sqrt(position.x * position.x + position.y * position.y);
                position.y = direction.z * length;
                position.x = direction.w * length;
            }
        }

        position.y += square * gravity;

        if (i == 0)
        {
            FieldVec4A color;

            if (cell->age >= 0.0f)
            {
                color = cell->color;
            }
            else
            {
                color.x = 255.0f;
                color.y = 255.0f;
                color.z = 255.0f;
                color.w = 255.0f;
            }

            points->color = color;
        }
        else
        {
            points++;
            FieldVec4A color = first->color;

            if (fades)
            {
                color.w *= fade_step * (columns - i);
            }

            points->color = color;
        }

        points->position = position;
        time += step;
    }

    if (starts_with_full_trail == 0)
    {
        FieldVec4A position = points->position;

        if (fades)
        {
            for (s32 i = columns - 1; i > 0; i--)
            {
                points++;
                points->position = position;
                FieldVec4A color = first->color;
                color.w *= fade_step * i;
                points->color = color;
            }
        }
        else
        {
            for (s32 i = columns - 1; i > 0; i--)
            {
                points++;
                points->position = position;
                points->color = first->color;
            }
        }
    }
    else if (trail_kind == 1)
    {
        FieldVec4A* start = &points->position;
        const FieldVec4A* direction = &cell->direction;
        vu0_begin_walk_vf1_vf2(trail_step, direction, start);
        s32 i = 1;
        const FieldVec4A* source = &first->color;

        for (; i < columns; i++)
        {
            points++;
            vu0_walk_back_vf1_vf2(&points->position);
            FieldVec4A color = *source;

            if (fades)
            {
                color.w *= fade_step * (columns - i);
            }

            points->color = color;
        }
    }
}

template <class Cell> void BattleSparkGridBase<Cell>::change_velocity(const FieldVec4A* speed, const FieldVec4A* acceleration, float spread)
{
    s32 is_random = spread != 0.0f;
    s32 index = 0;

    while (index < cell_count)
    {
        if (live_cells->test(index))
        {
            Cell* cell = &cells[index];
            vu0_load_point_scale_direction(&cell->position, &cell->direction, cell->distance);
            vu0_mulaw_xyz_acc_vf1_one_maddx_xyz_vf1_vf2_vf3x();
            vu0_store_grid_frame_vector(&cell->position);
            vu0_load_vf1(speed);

            if (is_random != 0)
            {
                float x = battle_random_fraction();
                float y = battle_random_fraction();
                float z = battle_random_fraction();
                vu0_set_vf3_vf4_vf5_vf2(x, y, z, spread);
                vu0_battle_step68();
            }

            vu0_store_grid_frame_vector(&cell->velocity);
            cell->acceleration = *acceleration;
            cell->distance = 0.0f;
            cell->last_step_age = 0.0f;
            cell->earlier_age = cell->age;
            cell->age = 0.0f;
        }

        index++;
    }
}

template <class Cell> void BattleSparkGridBase<Cell>::bend_directions(const FieldVec4A* bend)
{
    FieldVec4A squares;
    vu0_load_vf2(bend);
    s32 index = 0;

    while (index < cell_count)
    {
        if (live_cells->test(index))
        {
            Cell* cell = &cells[index];
            FieldVec4A* square_output = &squares;
            vu0_load_vf1(&cell->direction);
            vu0_move_cell();
            vu0_mul_xyz_vf3_vf1_vf1();
            vu0_particle_store_spin_offset(square_output);
            vu0_set_vf3(ee_rsqrt(1.0f, squares.z + (squares.x + squares.y)));
            vu0_mulx_xyz_vf1_vf1_vf3x();
            vu0_store_grid_frame_vector(&cell->direction);
        }

        index++;
    }
}

/** Grid of sparks that are drawn as plain points, with vtable D_16D6B0 in main data. */
class BattleSparkGrid : public BattleSparkGridBase<BattleSparkCell>
{
public:
    BattleSparkGrid()
    {
    }

    virtual ~BattleSparkGrid()
    {
    }
};

template <class Cell> const FieldVec4A* BattleSparkGridBase<Cell>::get_spark_position(s32 index)
{
    Cell* cell = &cells[index];

    if (flies_to_target == 0 && cell->has_trail != 0)
    {
        return &rows[index * this->columns].position;
    }

    return &cell->position;
}

template <class Cell> float BattleSparkGridBase<Cell>::get_spark_opacity(s32 index)
{
    Cell* cell = &cells[index];

    if (cell->has_trail != 0)
    {
        BattleTrailPoint* first_point = &rows[index * this->columns];
        return 0.0078125f * first_point->color.w;
    }

    return 0.0078125f * cell->color.w;
}

template <class Cell> s32 BattleSparkGridBase<Cell>::fill_batch(s32 capacity, void* output)
{
    BattleSparkVertex* out = (BattleSparkVertex*)output;
    s32 index = this->cursor;
    s32 length = this->columns;
    s32 count = this->cell_count;
    BattleGridBitset* live_cells = (BattleGridBitset*)get_live_cells();
    bool running = !has_missing_bits(g_battle->status->pause_flags, effect_pause_mask);
    bool single = length == 1;
    float limit = end_limit;
    s32 mode = end_mode;
    s32 used = 0;
    Cell* cell = &cells[index];

    while (used < capacity && index < count)
    {
        if (cell->is_drawn != 0)
        {
            s32 first = index * length;
            BattleTrailPoint* source = rows;
            source += first;

            for (s32 i = 0; i < length; i++)
            {
                FieldVec4A* position = &source->position;
                vu0_load_vf1(position);
                FieldVec4A* color = &source->color;
                source++;
                out->position = *position;
                out->color = *color;
                out++;
                vu0_extend_bounds_vf1();
            }

            float age = cell->age;
            bool finished = false;

            switch (mode)
            {
            case 1:
                if (!(age < 60.0f * limit))
                {
                    finished = true;
                }

                break;
            case 0:
                source = &rows[first];

                if (source->color.w <= limit)
                {
                    finished = true;
                }

                break;
            case 2:
                if (!(cell->distance < limit))
                {
                    finished = true;
                }

                break;
            default:
                finished = true;
                break;
            }

            if (finished)
            {
                live_cells->clear_bit(index);

                if (cell->tail_line >= 0)
                {
#ifdef SO3_BATTLE_3253
                    ((BattleTailLineGrid*)g_battle->app->tail_lines->grid)->cells[cell->tail_line].fade_out();
#else
                    if (g_battle->app->tail_lines != 0)
                    {
                        ((BattleTailLineGrid*)g_battle->app->tail_lines->grid)->cells[cell->tail_line].fade_out();
                    }
#endif

                    cell->tail_line = -1;
                }
            }

            if (running)
            {
                if (single)
                {
                    cell->age = age + g_frame_ticks;
                }
                else
                {
                    cell->age = 1.0f + age;
                }
            }

            used += length;
        }

        index++;
        cell++;
    }

    this->cursor = index;
    return used;
}

/** Size of a spark or of a trail point in the draw buffer, with the number of its image tile behind it. */
struct BattleSparkSizeRecord
{
    u8 unk00[0x20];

    union
    {
        FieldVec4A vector;

        struct
        {
            float unk00[3];
            s32 tile;
        } tile_frame;
    };
};

/** Grid of sparks that play a frame animation, with vtable D_16DA30 in main data. */
class BattleAnimatedSparkGrid : public BattleSparkGridBase<BattleTiledSparkCell>
{
public:
    virtual ~BattleAnimatedSparkGrid()
    {
    }

    /**
     * @brief Write the size and the image tile of the next sparks, and advance their tile animation.
     *
     * The points of a trail can get smaller toward its end.
     *
     * @param capacity Number of records that fit.
     * @param output Records to fill.
     * @param uses_point_size Nonzero to write one size for all sparks instead of each spark's own width and height.
     */
    virtual void advance_into_batch(s32 capacity, void* output, s32 uses_point_size)
    {
        BattleSparkSizeRecord* record = (BattleSparkSizeRecord*)output;
        s32 columns;
        s32 tile = 0;
        float saved_seconds = g_frame_seconds;
        bool is_animated = animates_tiles != 0;

        if (is_animated && has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
        {
            g_frame_seconds = 0.0f;
        }

        columns = this->columns;
        s32 index = cursor;
        s32 cell_count = this->cell_count;
        float size_step;

        if (trail_shrinks != 0)
        {
            size_step = 1.0f / columns;
        }
        else
        {
            size_step = 0.0f;
        }

        float size = camera_scale;

        if (uses_point_size != 0)
        {
            size = point_size;
            s32 used_count = 0;
            BattleTiledSparkCell* cell = &cells[index];

            for (; used_count < capacity && index < cell_count; index++, cell++)
            {
                if (cell->is_drawn != 0)
                {
                    if (is_animated)
                    {
                        tile = advance_frame(index);
                    }

                    float scale = 1.0f;

                    for (s32 i = 0; i < columns; i++)
                    {
                        clear_vector((LibVector4*)&record->vector);
                        record->vector.x = size * scale;
                        record->tile_frame.tile = tile;
                        scale -= size_step;
                        record++;
                    }

                    used_count += columns;
                }
            }
        }
        else
        {
            s32 used_count = 0;
            BattleTiledSparkCell* cell = &cells[index];

            for (; used_count < capacity && index < cell_count; index++, cell++)
            {
                if (cell->is_drawn != 0)
                {
                    if (is_animated)
                    {
                        tile = advance_frame(index);
                    }

                    float width = size * cell->width;
                    float height = size * cell->height;
                    float scale = 1.0f;

                    for (s32 i = 0; i < columns; i++)
                    {
                        record->vector.x = cell->sprite_angle;
                        record->vector.y = width * scale;
                        record->vector.z = height * scale;
                        record->tile_frame.tile = tile;
                        scale -= size_step;
                        record++;
                    }

                    used_count += columns;
                }
            }
        }

        g_frame_seconds = saved_seconds;
    }

    /**
     * @brief Give the sparks the frames of their tile animation.
     * @param header Header of the animation.
     * @param records Frames of the animation.
     */
    virtual void bind_grid_frame_resource(FieldGridFrameHeader* header, FieldGridFrameRecord* records)
    {
        frame_header = header;
        frame_records = records;
    }

    /**
     * @brief Take the tile animation away.
     * @param skip_playback Not used.
     */
    virtual void clear_grid_frame_resource(s32 skip_playback)
    {
        frame_header = 0;
        frame_records = 0;
    }

    /**
     * @brief Advance the tile animation of one spark.
     *
     * The animation starts over, runs back and forth, or stops at its last frame.
     *
     * @param index Index of the spark.
     * @return Number of the current frame, or zero without an animation.
     */
    s32 advance_frame(s32 index);

    FieldGridFrameHeader* frame_header;
    FieldGridFrameRecord* frame_records;
    u8 unkb8[0x8];
};

/** Grid of sparks that are drawn as tiles of an image, with vtable D_16D950 in main data. */
class BattleSparkTiledGrid : public BattleAnimatedSparkGrid
{
public:
    virtual ~BattleSparkTiledGrid()
    {
    }
};

/**
 * @brief Work out where the spark is.
 * @return The position.
 */
inline const FieldVec4A* BattleSparkTailSource::get_position()
{
    const LibVector4* origin = &model->translation;
    vu0_add_xyz(&position, origin, grid->get_spark_position(cell_index));
    return &position;
}

/**
 * @brief Get how opaque the spark is.
 * @return Opacity, 1 for full.
 */
inline float BattleSparkTailSource::get_opacity()
{
    return grid->get_spark_opacity(cell_index);
}

#endif
