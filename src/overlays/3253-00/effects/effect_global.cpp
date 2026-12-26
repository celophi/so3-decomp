#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/characters/stack_guard.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3253-00/characters/character_manager.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"

class BattleEnemyActor;
class LibTransform;
struct Battle272C90Object;
struct Battle3AD110Object3;
struct Battle3AD110Object4;
struct Battle3AD110Object5;

/**
 * @brief Report whether an actor's edge is within range, ignoring height.
 * @param self Center of the range.
 * @param actor Actor to test.
 * @param range Distance on the ground.
 * @return One if the actor is in range, zero otherwise.
 */
u8 is_actor_in_range(FieldVec4A* self, BattleActor* actor, float range)
{
    FieldVec4A offset = actor->position;
    offset.x -= self->x;
    offset.z -= self->z;
    float distance = ee_sqrt(offset.x * offset.x + offset.z * offset.z);
    distance -= *(float*)((u8*)actor + 0x520);

    if (distance <= range)
    {
        return 1;
    }

    return 0;
}

struct Battle3ACB90Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x17C];
    float unk698;

    float get_unk698() const
    {
        return unk698;
    }
};

/**
 * @brief Report whether an actor's edge is within range on the ground and in height.
 * @param self Center of the range.
 * @param actor Actor to test.
 * @param range Distance on the ground.
 * @param height_range Largest height difference.
 * @return One if the actor is in range, zero otherwise.
 */
u8 is_actor_in_cylinder(FieldVec4A* self, Battle3ACB90Object2* actor, float range, float height_range)
{
    FieldVec4A offset = actor->unk60;
    offset.x -= self->x;
    offset.z -= self->z;
    float distance = ee_sqrt(offset.x * offset.x + offset.z * offset.z);
    distance -= actor->unk520;

    if (distance <= range)
    {
        float height = actor->unk698;

        if ((!(offset.y < self->y) && offset.y - height <= self->y + height_range) || (!(self->y <= offset.y) && self->y - height_range <= offset.y))
        {
            return 1;
        }
    }

    return 0;
}

struct Battle3ACC50Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x17C];
    float unk698;
};

struct Battle3ACC50Object
{
    float unk00;
    float unk04;

    float get_unk04() const
    {
        return unk04;
    }

    float unk08;
};

/**
 * @brief Test whether a point is within a distance of an actor. The actor counts as an upright cylinder.
 * @param point Point to test.
 * @param actor Actor to test.
 * @param distance Largest distance from the cylinder.
 * @return One when the point is near the actor.
 */
u8 battle_point_near_actor(Battle3ACC50Object* point, Battle3ACC50Object2* actor, float distance)
{
    FieldVec4A offset = actor->unk60;
    offset.x -= point->unk00;
    offset.z -= point->unk08;
    float gap = ee_sqrt(offset.x * offset.x + offset.z * offset.z);
    gap -= actor->unk520;

    if (gap <= distance)
    {
        float height = actor->unk698;

        if ((!(offset.y < point->unk04) && offset.y - height <= point->unk04 + distance) ||
            (!(point->unk04 <= offset.y) && point->unk04 - distance <= offset.y))
        {
            return 1;
        }
    }

    return 0;
}

u8 func_0046F370(void* object0, void* object1, void* object2);

float func_004E7600(void* object0, void* object1);

class Battle3ACD10Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

/**
 * @brief Start a sequence at a transform.
 * @param self Transform the sequence follows, or null.
 * @param data Sequence data.
 * @param owns_transform Nonzero to delete the transform with the sequence.
 * @return The sequencer, or null if it could not start.
 */
BattleSequencer* start_transform_sequencer(Battle3ACD10Object2* self, void* data, s32 owns_transform)
{
    if (data == 0)
    {
        if (owns_transform != 0)
        {
            self->func_slot10();
        }

        FlushCache(0);
        return 0;
    }

    BattleSequencer* sequencer = (BattleSequencer*)operator new(0x200, 981, D_3E9FA0);

    if (sequencer != 0)
    {
        sequencer = (BattleSequencer*)construct_battle_sequencer(sequencer);
    }

    if (sequencer != 0)
    {
        set_sequencer_data((Battle2631D0Object2*)sequencer, (Battle2631D0Object3*)data);

        if (self != 0)
        {
            sequencer->transform = (LibTransform*)self;
            sequencer->owns_transform = owns_transform;
        }
        else
        {
            sequencer->transform = 0;
            sequencer->owns_transform = 0;
        }

        if (add_sequencer((Battle262920Object*)g_battle->app->sequencers, sequencer) == 0)
        {
            delete sequencer;

            sequencer = 0;
            FlushCache(0);
        }
    }
    else
    {
        if (owns_transform != 0)
        {
            self->func_slot10();
        }

        FlushCache(0);
    }

    return sequencer;
}

struct Battle3ACE50ObjectBase
{
    u8 unk00[0xC];
    s32 unk0c;
    u8 unk10[0x1E8];
    s8 unk1fc;
    u8 unk1fd[0x3];
};

class Battle3ACE50Object : public Battle3ACE50ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C(s32 value0);
};

/**
 * @brief Start a sequence at an actor.
 * @param self Actor to work on.
 * @param data Sequence data.
 * @return The sequencer, or null if it could not start.
 */
void* start_actor_sequencer(BattleEnemyActor* self, void* data)
{
    if (data == 0)
    {
        return 0;
    }

    Battle3ACE50Object* sequencer = (Battle3ACE50Object*)operator new(0x200, 941, D_3E9FA0);

    if (sequencer != 0)
    {
        sequencer = (Battle3ACE50Object*)construct_battle_sequencer(sequencer);
    }

    if (sequencer != 0)
    {
        set_sequencer_data((Battle2631D0Object2*)sequencer, (Battle2631D0Object3*)data);

        if (self != 0)
        {
            sequencer->unk0c = (s32)self->sound_emitter;
            sequencer->unk1fc = 0;
        }
        else
        {
            sequencer->unk0c = 0;
            sequencer->unk1fc = 0;
        }

        if (add_sequencer((Battle262920Object*)g_battle->app->sequencers, (BattleSequencer*)sequencer) == 0)
        {
            if (sequencer != 0)
            {
                sequencer->func_slot0C(1);
            }

            sequencer = 0;
            FlushCache(0);
        }
    }

    return sequencer;
}

/**
 * @brief Create a sequencer for an actor and add it to the sequencer manager.
 * @param actor Actor the commands work on.
 * @param data Sequence data. Null creates nothing.
 * @return The sequencer, or null when there is no data or no free slot.
 */
BattleSequencer* battle_start_sequencer(void* actor, void* data)
{
    if (data == 0)
    {
        return 0;
    }

    BattleSequencer* sequencer = (BattleSequencer*)operator new(0x200, 910, D_3E9FA0);

    if (sequencer != 0)
    {
        sequencer = (BattleSequencer*)construct_battle_sequencer(sequencer);
    }

    if (sequencer != 0)
    {
        set_sequencer_data((Battle2631D0Object2*)sequencer, (Battle2631D0Object3*)data);
        sequencer->actor = (s32)actor;

        if (add_sequencer((Battle262920Object*)g_battle->app->sequencers, sequencer) == 0)
        {
            delete sequencer;

            sequencer = 0;
            FlushCache(0);
        }
    }

    return sequencer;
}

/**
 * @brief Copy data into a new block. The copy starts at the first address in the block that is a multiple of 128.
 * @param data Data to copy.
 * @param size Size of the data in bytes.
 * @return The new block, or zero when memory ran out.
 */
s32 battle_copy_aligned(s32 data, s32 size)
{
    s32 copy = (s32) operator new[](size + 0x80, 826, D_3E9FA0);

    if (copy != 0)
    {
        memcpy((void*)((copy + 0x7F) & ~0x7F), (void*)data, size);
    }

    return copy;
}

struct Battle3AD110Object2
{
    Battle3AD110Object3* unk00;
    Battle3AD110Object4* unk04;
    Battle3AD110Object5* unk08;
    s32 unk0c;
    float unk10;
    float unk14;
    float unk18;
    u8 unk1c;
};

struct Battle3AD110Object4
{
    FieldVec4A unk00;
};

struct Battle3AD110Object3
{
    FieldVec4A unk00;
};

struct Battle3AD110Object5
{
    FieldVec4A unk00;
};

/**
 * @brief Walk along a ray and store the first hit point and its distance. The distance is minus one when nothing was hit.
 * @param query Ray with start, direction, length and step.
 */
void trace_battle_ray(Battle3AD110Object2* query)
{
    float length;
    float step_length;
    void* ground_shape;
    s32 caster;
    s32 hit_actor;
    float distance;
    FieldVec4A direction;
    FieldVec4A position;
    FieldVec4A end;
    FieldVec4A next_position;
    FieldVec4A hits[2];
    s32 has_hit;
    BattleState* battle = g_battle;
    direction = query->unk04->unk00;
    position = query->unk00->unk00;
    ground_shape = (void*)(s32)battle->app->stage_holder->stage->ground;
    g_shape_test_mask = 1;
    g_second_shape_test_mask = 1;
    length = query->unk10;
    step_length = query->unk14;

    if (query->unk1c == 0)
    {
        vu0_move_along_xyz_vf2(&end, &position, &direction, length);

        if ((bool)!func_0046F370(ground_shape, &position, &end))
        {
            query->unk18 = -1.0f;
            return;
        }
    }

    caster = query->unk0c;
    s32 step_count = (s32)(length / step_length);

    for (s32 i = 0; i < step_count; i++)
    {
        vu0_move_along_xyz_vf2(&next_position, &position, &direction, step_length);

        if (query->unk1c)
        {
            has_hit =
                find_actor_on_segment((Battle272C90Object*)(g_battle->app->characters), (void*)caster, &position, &next_position, &hit_actor, 0, 1, -1) & 0xFF;

            if (has_hit == 0)
            {
                has_hit = func_0046F370(ground_shape, &position, &next_position) & 0xFF;
            }
        }
        else
        {
            has_hit = func_0046F370(ground_shape, &position, &next_position) & 0xFF;
        }

        if (has_hit != 0)
        {
            if (func_004713A0(hits) > 1)
            {
                s32 nearest_hit = find_nearest_point(query->unk00, hits, 2, &distance);
                query->unk08->unk00 = hits[nearest_hit];
                query->unk18 = distance;
                return;
            }

            vu0_load_bounds_vf1_vf2(query->unk00, &hits[0]);
            query->unk08->unk00 = hits[0];
            vu0_sub_xyz_vf2_vf2_vf1_mul_xyz_vf2_vf2_vf2();
            vu0_link_ones_vf25();
            vu0_adday_x_acc_vf2_vf2y_maddz_x_vf2_vf25_vf2z_sqrt_q_vf2x();
            vu0_link_wait_q();
            vu0_addq_x_vf2_vf0_q();
            query->unk18 = vu0_get_vf2();
            return;
        }

        position = next_position;
    }

    query->unk18 = -1.0f;
}

/**
 * @brief Trace a ray with the stack on the scratchpad.
 * @param query Ray with start, direction, length and step.
 */
void trace_battle_ray_on_scratchpad(void* query)
{
    u32 stack;
    u64* guard = (u64*)SCRATCHPAD_STACK_GUARD_ADDRESS;
    u64 mark = SCRATCHPAD_STACK_GUARD;
    set_scratchpad_guard(guard, mark);
    stack = ee_use_scratchpad_stack();
    trace_battle_ray((Battle3AD110Object2*)query);
    ee_restore_stack(stack);
    check_scratchpad_guard(guard, mark, 679, D_3E9FA0, 1000);
}

struct Battle3AD3C0Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    float unk10;
    float unk14;
    float unk18;
    s8 unk1c;
    u8 unk1d[0x3];
};

/**
 * @brief Follow a ray until it hits something.
 * @param self Start of the ray.
 * @param direction Direction of the ray.
 * @param hit_point Receives the position of the hit.
 * @param hits_actors Nonzero to stop at actors too.
 * @param ignored_actor Actor the ray passes through, or null.
 * @param uses_scratchpad Nonzero to allow the fast stack.
 * @param length Longest distance.
 * @param step Distance between two tests.
 * @return Distance to the hit, or minus one if nothing was hit.
 */
float cast_battle_ray(void* self, void* direction, void* hit_point, s32 hits_actors, void* ignored_actor, s32 uses_scratchpad, float length, float step)
{
    Battle3AD3C0Object query;
    s32 flags;
    query.unk00 = (s32)self;
    query.unk10 = length;
    query.unk04 = (s32)direction;
    query.unk14 = step;
    query.unk08 = (s32)hit_point;
    query.unk0c = (s32)ignored_actor;
    query.unk1c = hits_actors != 0;

    if (uses_scratchpad != 0 && (flags = g_battle->unk2c, g_battle->unk2c_bits.bit3 == 0))
    {
        g_battle->unk2c_bits.bit3 = 1;
        trace_battle_ray_on_scratchpad(&query);
        g_battle->unk2c_bits.bit3 = 0;
    }
    else
    {
        trace_battle_ray((Battle3AD110Object2*)&query);
    }

    return query.unk18;
}

struct Battle3AD460Object
{
    u8 unk00[0x60];
    u8 unk60[48];
    u8 unk90[1];
};

struct Battle3AD460Object2
{
    u8 unk00[0x60];
    u8 unk60[1];
};

/**
 * @brief Get the angle between where an actor looks and where another object is, seen from above.
 * @param self Actor that looks.
 * @param other Object to look at.
 * @return Angle in radians.
 */
float battle_get_angle_to(Battle3AD460Object* self, Battle3AD460Object2* other)
{
    FieldVec4A facing;
    FieldVec4A direction;
    func_004E7600(self->unk90, &facing);
    vu0_horizontal_difference_xyz(&direction, other->unk60, self->unk60);
    func_004EA000(&direction);
    return func_004CD010(facing.x * direction.x + facing.y * direction.y + facing.z * direction.z);
}

struct Battle3AD4F0Object
{
    float unk00;
};

/**
 * @brief Find the point that is closest to a position.
 * @param self Position to start from.
 * @param points Points to compare.
 * @param count Number of points.
 * @param distance Receives the distance to the point, or null.
 * @return Index of the point.
 */
s32 find_nearest_point(void* self, void* points, s32 count, void* distance)
{
    void* point = points;

    if (count <= 1)
    {
        return 0;
    }

    s32 nearest_index = 0;
    float nearest_distance = 1000000.0f;
    vu0_load_vf30(self);
    s32 index = 0;

    while (index < count)
    {
        vu0_load_vf31(point);
        vu0_sub_xyz_vf31_vf31_vf30();
        point = (u8*)point + 0x10;
        vu0_mul_xyz_vf31_vf31_vf31();
        vu0_link_ones_vf25();
        vu0_adday_x_acc_vf31_vf31y_maddz_x_vf31_vf25_vf31z_sqrt_q_vf31x();
        vu0_link_wait_q();
        vu0_addq_x_vf31_vf0_q();
        float point_distance = vu0_get_vf31();

        if (point_distance < nearest_distance)
        {
            nearest_distance = point_distance;
            nearest_index = index;
        }

        index++;
    }

    if (distance != 0)
    {
        ((Battle3AD4F0Object*)distance)->unk00 = nearest_distance;
    }

    return nearest_index;
}

/**
 * @brief Get the height of the ground below a position.
 * @param self Position to start from.
 * @return Height of the ground, or zero outside the stage.
 */
float get_ground_height(void* self)
{
    LibHeightGridTransform* object = g_battle->app->stage_holder->stage->height_grid;
    LibMatrix44Value world_to_local;
    LibVector4 local;
    LibVector4 translation;
    LibVector4 scales;

    if (!object->matrix_ready)
    {
        object->update_transform_matrix();
    }

    func_004CEFD0((void*)object->get_transform_matrix(), &world_to_local);
    LibHeightGrid* grid = object->grid;
    float min_x = grid->min_x;
    float min_z = grid->min_z;
    float max_x = grid->max_x;
    float max_z = grid->max_z;
    vu0_dot_matrix_rows(&world_to_local, self, &local);

    if (local.x < min_x || !(local.x < max_x) || local.z < min_z || !(local.z < max_z))
    {
        return 0.0f;
    }

    float cell_width = grid->cell_width;
    float cell_depth = grid->cell_depth;
    s32 column = (local.x - min_x) / cell_width;
    s32 row = (local.z - min_z) / cell_depth;
    s32 left = min_x + (float)(column * grid->cell_width);
    s32 top = min_z + (float)(row * grid->cell_depth);
    // TODO: Neither offset inside the cell is read.
    float offset_x = local.x - left;
    float offset_z = local.z - top;
    const float* row0 = object->transform.m[0];
    const float* row1 = object->transform.m[1];
    const float* row2 = object->transform.m[2];
    translation.x = row0[3];
    translation.y = row1[3];
    translation.z = row2[3];
    translation.w = 1.0f;
    vu0_start_microprogram_7f0_rows(&object->transform);
    vu0_wait_microprogram();
    vu0_read_vf6(&scales);
    s16* heights = object->grid->heights;
    s16 height = heights[column + row * grid->stride];

    if ((s16)height == LIB_HEIGHT_GRID_HOLE)
    {
        return translation.y;
    }

    float base = translation.y;
    float scale = scales.y;
    float level = height;
    level *= scale;
    return base + level;
}

/**
 * @brief Move a list of points to the height of the ground.
 * @param self Not used.
 * @param points Points to move.
 * @param count Number of points.
 * @param mode Zero to replace the height, one to add the ground to it, two to subtract the ground from it.
 */
void set_points_on_ground(void* self, LibVector4* points, s32 count, u8 mode)
{
    LibHeightGridTransform* object = g_battle->app->stage_holder->stage->height_grid;
    LibMatrix44Value world_to_local;
    LibVector4 translation;
    LibVector4 scales;

    if (!object->matrix_ready)
    {
        object->update_transform_matrix();
    }

    func_004CEFD0((void*)object->get_transform_matrix(), &world_to_local);
    const float* row0 = object->transform.m[0];
    const float* row1 = object->transform.m[1];
    const float* row2 = object->transform.m[2];
    translation.x = row0[3];
    translation.y = row1[3];
    translation.z = row2[3];
    translation.w = 1.0f;
    vu0_start_microprogram_7f0_rows(&object->transform);
    vu0_wait_microprogram();
    vu0_read_vf6(&scales);

    LibHeightGrid* grid = object->grid;
    s16* heights = object->grid->heights;
    float min_x = grid->min_x;
    float min_z = grid->min_z;
    float max_x = grid->max_x;
    float max_z = grid->max_z;
    s32 left = min_x;
    s32 top = min_z;
    s32 cell_width = grid->cell_width;
    s32 cell_depth = grid->cell_depth;
    s32 stride = grid->stride;
    float width = cell_width;
    float depth = cell_depth;
    float inverse_width = 1.0f / width;
    float inverse_depth = 1.0f / depth;
    float inverse_area = inverse_width * inverse_depth;
    LibMatrix44Value* rows = &world_to_local;
    vu0_particle_load_force(self);
    vu0_particle_load_color(rows);
    vu0_load_vf7_vf8_vf9_at_10(rows);

    for (s32 i = 0; i < count; i++)
    {
        LibVector4 local;
        LibVector4* target;
        s16 near_left;
        s32 row;
        s32 cell;
        s16 near_right;
        s32 other;
        s16 far_left;
        s32 column;
        float height;
        s16 far_right;
        target = &local;
        vu0_load_vf1(points);
        vu0_add_xz_vf1_vf1_vf10();
        vu0_set_vf31_one();
        vu0_battle_step97();
        vu0_store_vf5(target);

        if (min_x <= local.x && local.x < max_x && min_z <= local.z && local.z < max_z)
        {
            column = inverse_width * (local.x - min_x);
            row = inverse_depth * (local.z - min_z);
            cell = left + column * cell_width;
            other = top + row * cell_depth;
            column += row * stride;
            near_left = heights[column];
            column++;
            float offset_x = local.x - (float)cell;
            near_right = heights[column];
            column += stride;
            far_right = heights[column];
            column--;
            far_left = heights[column];
            float offset_z = local.z - (float)other;

            if (near_left == LIB_HEIGHT_GRID_HOLE)
            {
                if (near_right < LIB_HEIGHT_GRID_HOLE)
                {
                    near_left = near_right;
                }
                else if (far_left < LIB_HEIGHT_GRID_HOLE)
                {
                    near_left = far_left;
                }
            }

            if (near_right == LIB_HEIGHT_GRID_HOLE)
            {
                if (near_left < LIB_HEIGHT_GRID_HOLE)
                {
                    near_right = near_left;
                }
                else if (far_right < LIB_HEIGHT_GRID_HOLE)
                {
                    near_right = far_right;
                }
            }

            if (far_left == LIB_HEIGHT_GRID_HOLE)
            {
                if (near_left < LIB_HEIGHT_GRID_HOLE)
                {
                    far_left = near_left;
                }
                else if (far_right < LIB_HEIGHT_GRID_HOLE)
                {
                    far_left = far_right;
                }
            }

            if (far_right == LIB_HEIGHT_GRID_HOLE)
            {
                if (near_right < LIB_HEIGHT_GRID_HOLE)
                {
                    far_right = near_right;
                }
                else if (far_left < LIB_HEIGHT_GRID_HOLE)
                {
                    far_right = far_left;
                }
            }

            s32 near_pair = near_left << 16 | near_right;
            s32 far_pair = far_left << 16 | far_right;

            if (near_pair != 0x7FFF7FFF && far_pair != 0x7FFF7FFF)
            {
                float near_left_height = near_left;
                float near_right_height = near_right;
                float far_left_height = far_left;
                float far_right_height = far_right;
                float rest_x = width - offset_x;
                float rest_z = depth - offset_z;
                float total = inverse_area * (near_left_height * (rest_x * rest_z) + near_right_height * (offset_x * rest_z) +
                                              far_left_height * (rest_x * offset_z) + far_right_height * (offset_x * offset_z));
                height = translation.y + total * scales.y;
            }
            else
            {
                height = translation.y;
            }
        }
        else
        {
            height = 0.0f;
        }

        switch (mode)
        {
        case 0:
            points->y = height;
            break;
        case 1:
            points->y += height;
            break;
        case 2:
            points->y -= height;
            break;
        }

        points++;
    }
}

struct Battle3ADD30Object
{
    FieldVec4A unk00;
};

struct Battle3ADD30Object2
{
    u8 unk00[0x10];
};

/**
 * @brief Turn a direction toward a goal.
 * @param self Position to start from.
 * @param goal Position to turn to.
 * @param direction Direction to change.
 * @param max_angle Largest turn.
 * @param always_turns Nonzero to turn by the full angle even past the goal.
 */
void turn_direction_toward(void* self, void* goal, Battle3ADD30Object* direction, float max_angle, s32 always_turns)
{
    FieldVec4A old_direction;
    FieldVec4A goal_direction;
    Battle3ADD30Object2 sine_cosine;
    FieldVec4A axis;
    FieldVec4A side;
    float angle;
    vu0_particle_load_radius_acceleration(goal);
    vu0_particle_load_angle_velocity(self);
    old_direction = direction->unk00;
    vu0_store_difference_vf12_vf13(&goal_direction);
    func_004EA000(&goal_direction);

    if (always_turns == 0)
    {
        angle = func_004CD010(old_direction.x * goal_direction.x + old_direction.y * goal_direction.y + old_direction.z * goal_direction.z);

        if (angle != 0.0f)
        {
            angle = -ee_min(angle, max_angle);
            goto block_4;
        }
    }
    else
    {
        angle = -max_angle;
    block_4:
        func_004E6CF0(angle, &sine_cosine);
        vu0_cross_xyz_unit_w(&axis, &old_direction, &goal_direction);
        vu0_cross_xyz_unit_w(&side, &old_direction, &axis);
        vu0_turn_about_axis_vf12(&side, &old_direction, &axis, axis.z * old_direction.z + (axis.x * old_direction.x + axis.y * old_direction.y));
        vu0_store_vf12(direction);
        func_004EA000(direction);
    }
}

/**
 * @brief Get the angle of the line from one point to another.
 * @param start First point.
 * @param end Second point.
 * @param is_vertical 1 for the angle above the ground, 0 for the angle around the up axis.
 * @return Angle in radians.
 */
float battle_get_angle_between(FieldVec4A* start, FieldVec4A* end, u8 is_vertical)
{
    float run = end->x - start->x;
    float rise = end->z - start->z;

    if (is_vertical == 1)
    {
        run = ee_sqrt_in_place(run * run + rise * rise);
        rise = end->y - start->y;
    }

    if (run == 0.0f)
    {
        run = 0.0001f;
    }

    float angle = func_00132768(rise / run);

    if (0.0f < run)
    {
        if (is_vertical == 0 && angle < 0.0f)
        {
            angle += 6.2831855f;
        }
    }
    else
    {
        angle += 3.1415927f;
    }

    return angle;
}

/**
 * @brief Turn the pitch of a direction toward a goal.
 * @param start Where the direction starts.
 * @param goal Point to turn to.
 * @param direction Current direction.
 * @param max_angle Largest turn in radians.
 * @return Sine of the new pitch, which is the height of the direction.
 */
float turn_pitch_toward(void* start, void* goal, void* direction, float max_angle)
{
    FieldVec4A origin;
    clear_vector((LibVector4*)&origin);
    float pitch = battle_get_angle_between(&origin, (FieldVec4A*)direction, 1);
    float goal_pitch = battle_get_angle_between((FieldVec4A*)start, (FieldVec4A*)goal, 1);

    if (!(goal_pitch <= pitch))
    {
        pitch += max_angle;
        pitch = ee_min(pitch, goal_pitch);
    }
    else
    {
        pitch -= max_angle;
        pitch = ee_max(pitch, goal_pitch);
    }

    return func_004E70B0(pitch);
}

/**
 * @brief Turn a direction around the up axis toward a goal. It takes the shorter way.
 * @param start Where the direction starts.
 * @param goal Point to turn to.
 * @param direction Direction to turn.
 * @param max_angle Largest turn in radians.
 */
void turn_yaw_toward(void* start, void* goal, FieldVec4A* direction, float max_angle)
{
    FieldVec4A origin;
    FieldVec4A sine_and_cosine;
    clear_vector((LibVector4*)&origin);
    float yaw = battle_get_angle_between(&origin, direction, 0);
    float goal_yaw = battle_get_angle_between((FieldVec4A*)start, (FieldVec4A*)goal, 0);

    if (!(goal_yaw <= yaw))
    {
        if (goal_yaw - yaw < 3.1415927f)
        {
            yaw += max_angle;
            yaw = ee_min(yaw, goal_yaw);
        }
        else
        {
            yaw -= max_angle;
            yaw = ee_max(yaw, goal_yaw - 6.2831855f);
        }
    }
    else if (yaw - goal_yaw < 3.1415927f)
    {
        yaw -= max_angle;
        yaw = ee_max(yaw, goal_yaw);
    }
    else
    {
        yaw += max_angle;
        goal_yaw += 6.2831855f;
        yaw = ee_min(yaw, goal_yaw);
    }

    func_004E6CF0(yaw, &sine_and_cosine);
    direction->x = sine_and_cosine.z;
    direction->z = sine_and_cosine.w;
}

struct Battle3AE190Object
{
    FieldVec4A unk00;
};

/**
 * @brief Turn a direction toward a goal with separate limits for sideways and up.
 * @param self Position to start from.
 * @param goal Position to turn to.
 * @param direction Direction to change.
 * @param yaw_step Largest sideways turn.
 * @param pitch_step Largest turn up or down.
 */
void turn_direction_by_yaw_pitch(void* self, void* goal, Battle3AE190Object* direction, float yaw_step, float pitch_step)
{
    FieldVec4A new_direction = direction->unk00;
    turn_yaw_toward(self, goal, &new_direction, yaw_step);
    new_direction.y = turn_pitch_toward(self, goal, direction, pitch_step);
    func_004EA000(&new_direction);
    direction->unk00 = new_direction;
}
