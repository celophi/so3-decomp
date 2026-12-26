#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/characters/character_manager.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/system/battle_setup.h"

/**
 * @brief Copy data into a new block. The copy starts at the first address in the block that is a multiple of 128.
 * @param data Data to copy.
 * @param size Size of the data in bytes.
 * @return The new block, or zero when memory ran out.
 */
static inline s32 copy_aligned(s32 data, s32 size)
{
    s32 copy = (s32) operator new[](size + 0x80, 0);

    if (copy != 0)
    {
        memcpy((void*)((copy + 0x7F) & ~0x7F), (void*)data, size);
    }

    return copy;
}

/** @brief Create an effect, load it and add it to the effect manager. */
BattleEffect* create_effect_from_settings(BattleEffectSettings* settings)
{
    s32 model_data;
    s32 animation_data;
    BattleEffect* effect = new (0) BattleEffect;

    if (effect != 0)
    {
        effect->target = settings->target;
        effect->attacker = settings->attacker;
        static_cast<BattleEffectOwner&>(*effect).link_owner();
        effect->position = *settings->position;
        FieldVec4A* direction = settings->direction;

        if (direction != 0)
        {
            effect->direction = *direction;
            effect->takes_rotation_direction = 0;
        }

        FieldVec4A* rotation = settings->rotation;

        if (rotation != 0)
        {
            effect->rotation = *rotation;
        }

        s32 emitter_count = settings->emitter_count;

        if (emitter_count > 0)
        {
            effect->emitter_count = emitter_count;
        }

        BattleScene* parent = settings->parent;
        s32 pool = 2;

        if (parent != 0)
        {
            pool = 4;
            effect->model->linked = (LibEntryManager*)parent;
        }

        BattleIndexedData* data = settings->data;

        if (data != 0)
        {
            model_data = battle_get_indexed_entry(data, settings->model_entry);
            animation_data = battle_get_indexed_entry(settings->data, settings->animation_entry);
        }
        else
        {
            model_data = settings->model_entry;
            animation_data = settings->animation_entry;
        }

        effect->unk458[0] = settings->loops;
        effect->ends_itself = 1;
        effect->waits_for_particles = 1;
        u8 has_failed = 1;

        if (effect->load((void*)model_data, animation_data, 0, 0) & 0xFF)
        {
            BattleEffectManager* manager = g_battle->app->effects;
            s32 slot = manager->add(effect, 1, pool);

            if (slot >= 0)
            {
                effect->end_mode = 3;
                effect->end_limit = 0;
                effect->pool = pool;
                has_failed = 0;
                effect->slot = slot;
                settings->pool = pool;
                settings->slot = slot;
                settings->serial = manager->get_serial(pool, slot);
            }
        }

        if (has_failed)
        {
            effect->destroy();
            effect = 0;
            FlushCache(0);
        }
    }

    return effect;
}

/** @brief Create a general attack, load it and add it to the effect manager. */
BattleGeneralAttack* create_attack_from_settings(BattleAttackSettings* settings)
{
    // TODO: My guess is that this is the constructor of the attack, inlined. It only matches when it is written out here.
    void* made = operator new(sizeof(BattleGeneralAttack), 0);
    BattleGeneralAttack* attack = (BattleGeneralAttack*)made;

    if (made != 0)
    {
        func_003B3430(attack);
        *(void**)attack = D_170160;
        *(void**)((u8*)&attack->pool + 0x18) = D_170184;
        attack->set_windows_enabled(0);
        attack->window_count = 0;
        attack->window_index = 0;
        attack->has_hit = 0;
        attack->has_hit_target = 0;
        attack->ends_with_animation = 1;
        attack->releases_at_end = 1;
    }

    if (attack != 0)
    {
        attack->target = settings->target;
        attack->attacker = settings->attacker;
        static_cast<BattleEffectOwner&>(*attack).link_owner();
        s32 attack_index = settings->attack_index;
        attack->set_attack(settings->attack_kind, attack_index);
        attack->position = *settings->position;
        FieldVec4A* direction = settings->direction;

        if (direction != 0)
        {
            attack->direction = *direction;
            attack->takes_rotation_direction = 0;
        }

        FieldVec4A* rotation = settings->rotation;

        if (rotation != 0)
        {
            attack->rotation = *rotation;
        }

        s32 emitter_count = settings->emitter_count;

        if (emitter_count > 0)
        {
            attack->emitter_count = emitter_count;
        }

        BattleScene* parent = settings->parent;
        s32 pool = 2;

        if (parent != 0)
        {
            pool = 4;
            attack->model->linked = (LibEntryManager*)parent;
        }

        s32 shape_entry = battle_get_indexed_entry(settings->data, settings->shape_entry);
        s32 shape_data = copy_aligned(shape_entry, battle_get_indexed_entry(settings->data, settings->shape_entry + 1) - shape_entry);
        bool has_failed = true;

        if (shape_data != 0)
        {
            if (attack->load((void*)battle_get_indexed_entry(settings->data, settings->model_entry),
                             battle_get_indexed_entry(settings->data, settings->animation_entry), shape_data, 1) & 0xFF)
            {
                BattleEffectManager* manager = g_battle->app->effects;
                s32 slot = manager->add(attack, 1, pool);

                if (slot >= 0)
                {
                    attack->pool = pool;
                    attack->slot = slot;
                    has_failed = false;
                    attack->hit_interval = settings->hit_interval;
                    settings->pool = pool;
                    settings->slot = slot;
                    settings->serial = manager->get_serial(pool, slot);
                }
            }
        }

        if (has_failed)
        {
            attack->destroy();
            attack = 0;
            FlushCache(0);
        }
    }

    return attack;
}

/**
 * @brief Report whether a player controls the actor.
 * @return True for a player, false for the computer.
 * TODO: My guess is that the other control kind is the computer, because versus battles compare it with that one value only.
 */
bool BattleActor::func_003AC860()
{
    bool controlled;

    if (g_battle->unk2c_bits.is_versus != 0)
    {
        if (controller != 2)
        {
            controlled = true;
        }
        else
        {
            controlled = false;
        }
    }
    else
    {
        controlled = is_player_controlled() != 0;
    }

    return controlled;
}

struct Battle3AC8D0Object
{
    FieldVec4A unk00;
};

struct Battle3AC8D0Object2
{
    u8 unk00[0x10];
};

struct Battle3AC8D0Object3
{
    u8 unk00[0x10];
};

/**
 * @brief Find out on which side of an actor there is more room.
 * @param actor Actor in the middle.
 * @param side_direction Receives the direction of the chosen side, or null.
 * @param angle Angle between the actor's facing and each side.
 * @return One or zero for the chosen side.
 */
s32 choose_open_side(void* actor, void* side_direction, float angle)
{
    FieldVec4A start;
    Battle3AC8D0Object2 facing;
    FieldVec4A right;
    FieldVec4A left;
    FieldVec4A reference;
    FieldVec4A sine_cosine;
    Battle3AC8D0Object3 hit_point;
    s32 side;
    BattleActor* self = (BattleActor*)actor;
    Battle3AC8D0Object* chosen = (Battle3AC8D0Object*)side_direction;
    start = self->position;
    start.y -= 0.25f * self->height;
    ((FieldVec4B*)&self->rotation)->lib_quaternion_inverse_z_direction((FieldVec4A*)&facing);
    clear_vector((LibVector4*)&reference);
    float facing_angle = battle_get_angle_between((FieldVec4A*)((void*)&reference), (FieldVec4A*)((void*)&facing), (s32)0);
    lib_compute_sine_cosine_pair_degree9(facing_angle - angle, (LibVector4*)&sine_cosine);
    clear_vector((LibVector4*)&right);
    right.x = sine_cosine.z;
    right.z = sine_cosine.w;
    lib_normalize_vector3((float*)&right);
    lib_compute_sine_cosine_pair_degree9(facing_angle + angle, (LibVector4*)&sine_cosine);
    clear_vector((LibVector4*)&left);
    left.x = sine_cosine.z;
    left.z = sine_cosine.w;
    lib_normalize_vector3((float*)&left);
    g_ground_test_radius = 5.0f;
    float right_distance = cast_battle_ray(&start, &right, &hit_point, 1, self, 1, 500.0f, 100.0f);
    float left_distance = cast_battle_ray(&start, &left, &hit_point, 1, self, 1, 500.0f, 100.0f);
    *(s32*)&g_ground_test_radius = 0;

    if (right_distance == left_distance)
    {
        if ((battle_random() & 0xFF) < 0x80)
        {
            side = 1;
        }
        else
        {
            side = 0;
        }
    }
    else if (right_distance == -1.0f)
    {
        side = 1;
    }
    else if (left_distance == -1.0f)
    {
        side = 0;
    }
    else if (right_distance > left_distance)
    {
        side = 1;
    }
    else
    {
        side = 0;
    }

    if (chosen != 0)
    {
        if (side == 0)
        {
            chosen->unk00 = left;
        }
        else
        {
            chosen->unk00 = right;
        }
    }

    return side;
}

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
    u8 unk524[0x174];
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
u8 battle_point_near_actor(Battle3ACC50Object* point, BattleActor* actor, float distance)
{
    FieldVec4A offset = actor->position;
    offset.x -= point->unk00;
    offset.z -= point->unk08;
    float gap = ee_sqrt(offset.x * offset.x + offset.z * offset.z);
    gap -= actor->radius;

    if (gap <= distance)
    {
        float height = actor->height;

        if ((!(offset.y < point->unk04) && offset.y - height <= point->unk04 + distance) ||
            (!(point->unk04 <= offset.y) && point->unk04 - distance <= offset.y))
        {
            return 1;
        }
    }

    return 0;
}

class LibTransform;

class BattleEnemyActor;

struct Battle272C90Object;
struct Battle3AD110Object3;
struct Battle3AD110Object4;
struct Battle3AD110Object5;

/**
 * @brief Start a sequence at a transform.
 * @param self Transform the sequence follows, or null.
 * @param data Sequence data.
 * @param owns_transform Nonzero to delete the transform with the sequence.
 * @return The sequencer, or null if it could not start.
 */
BattleSequencer* start_transform_sequencer(LibTransform* self, void* data, s32 owns_transform)
{
    if (data == 0)
    {
        if (owns_transform != 0)
        {
            self->destroy();
        }

        FlushCache(0);
        return 0;
    }

    BattleSequencer* sequencer = new (0) BattleSequencer;

    if (sequencer != 0)
    {
        sequencer->set_sequence((BattleSequence*)data);

        if (self != 0)
        {
            sequencer->transform = self;
            sequencer->owns_transform = owns_transform;
        }
        else
        {
            sequencer->transform = 0;
            sequencer->owns_transform = 0;
        }

        if (g_battle->app->sequencers->add(sequencer) == 0)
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
            self->destroy();
        }

        FlushCache(0);
    }

    return sequencer;
}

/**
 * @brief Start a sequence at an actor.
 * @param data Sequence data.
 * @return The sequencer, or null if it could not start.
 */
BattleSequencer* BattleEnemyActor::start_actor_sequencer(void* data)
{
    if (data == 0)
    {
        return 0;
    }

    BattleSequencer* sequencer = new (0) BattleSequencer;

    if (sequencer != 0)
    {
        sequencer->set_sequence((BattleSequence*)data);

        if (this != 0)
        {
            sequencer->transform = sound_emitter;
            sequencer->owns_transform = 0;
        }
        else
        {
            sequencer->transform = 0;
            sequencer->owns_transform = 0;
        }

        if (g_battle->app->sequencers->add(sequencer) == 0)
        {
            delete sequencer;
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

    BattleSequencer* sequencer = new (0) BattleSequencer;

    if (sequencer != 0)
    {
        sequencer->set_sequence((BattleSequence*)data);
        sequencer->actor = (BattleActor*)actor;

        if (g_battle->app->sequencers->add(sequencer) == 0)
        {
            delete sequencer;
            sequencer = 0;
            FlushCache(0);
        }
    }

    return sequencer;
}

/**
 * @brief Report whether an emitter still shows particles.
 * @param emitter Emitter to test, or null.
 * @return One if a particle is alive, zero otherwise.
 */
s32 has_emitter_particles(LibParticleEmitter* emitter)
{
    if (emitter != 0)
    {
        LibImageModel* particles = emitter->source;

        if (particles != 0)
        {
            LibGridBitset* live_cells = particles->reference->get_live_cells();

            if (live_cells != 0)
            {
                s32 count = live_cells->words;
                u64* bits = live_cells->bits;

                for (s32 index = 0; index < count; index++, bits++)
                {
                    if (*bits != 0)
                    {
                        return 1;
                    }
                }
            }
        }
    }

    return 0;
}

/**
 * @brief Copy data into a new block. The copy starts at the first address in the block that is a multiple of 128.
 * @param data Data to copy.
 * @param size Size of the data in bytes.
 * @return The new block, or zero when memory ran out.
 */
s32 battle_copy_aligned(s32 data, s32 size)
{
    return copy_aligned(data, size);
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
    step_length = query->unk14;
    length = query->unk10;

    if (step_length == 0.0f)
    {
        step_length = 100.0f;
    }

    if (query->unk1c == 0)
    {
        vu0_move_along_xyz_vf2(&end, &position, &direction, length);

        if ((bool)!collision_hits_segment(ground_shape, &position, &end))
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
                has_hit = collision_hits_segment(ground_shape, &position, &next_position);
            }
        }
        else
        {
            has_hit = collision_hits_segment(ground_shape, &position, &next_position);
        }

        if (has_hit != 0)
        {
            if (shape_hit_contact_points((LibVector4*)hits) > 1)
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
    u32 stack = ee_use_scratchpad_stack();
    trace_battle_ray((Battle3AD110Object2*)query);
    ee_restore_stack(stack);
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

    if (uses_scratchpad != 0 && (flags = g_battle->unk2c, g_battle->unk2c_bits.is_scratchpad_in_use == 0))
    {
        g_battle->unk2c_bits.is_scratchpad_in_use = 1;
        trace_battle_ray_on_scratchpad(&query);
        g_battle->unk2c_bits.is_scratchpad_in_use = 0;
    }
    else
    {
        trace_battle_ray((Battle3AD110Object2*)&query);
    }

    return query.unk18;
}

/**
 * @brief Get the angle between where an actor looks and where another object is, seen from above.
 * @param self Actor that looks.
 * @param other Object to look at.
 * @return Angle in radians.
 */
float battle_get_angle_to(BattleEffectBody* self, BattleActor* other)
{
    FieldVec4A facing;
    FieldVec4A direction;
    ((FieldVec4B*)&self->rotation)->lib_quaternion_inverse_z_direction(&facing);
    vu0_horizontal_difference_xyz(&direction, &other->position, &self->position);
    lib_normalize_vector3((float*)&direction);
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

struct BattleIndexedData;

extern u8 D_16F230[];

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
void turn_direction_toward(const void* self, const void* goal, FieldVec4A* direction, float max_angle, s32 always_turns)
{
    FieldVec4A old_direction;
    FieldVec4A goal_direction;
    Battle3ADD30Object2 sine_cosine;
    FieldVec4A axis;
    FieldVec4A side;
    float angle;
    vu0_particle_load_radius_acceleration(goal);
    vu0_particle_load_angle_velocity(self);
    old_direction = *direction;
    vu0_store_difference_vf12_vf13(&goal_direction);
    lib_normalize_vector3((float*)&goal_direction);

    if (always_turns == 0)
    {
        angle = func_004CD010(old_direction.x * goal_direction.x + old_direction.y * goal_direction.y + old_direction.z * goal_direction.z);

        if (angle == 0.0f)
        {
            return;
        }

        angle = -ee_min(angle, max_angle);
    }
    else
    {
        angle = -max_angle;
    }

    lib_compute_sine_cosine_pair_degree9(angle, (LibVector4*)&sine_cosine);
    vu0_cross_xyz_unit_w(&axis, &old_direction, &goal_direction);
    vu0_cross_xyz_unit_w(&side, &old_direction, &axis);
    vu0_turn_about_axis_vf12(&side, &old_direction, &axis, axis.z * old_direction.z + (axis.x * old_direction.x + axis.y * old_direction.y));
    vu0_store_vf12(direction);
    lib_normalize_vector3((float*)direction);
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

    float angle = func_00141938(rise / run);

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
float turn_pitch_toward(const void* start, const void* goal, const void* direction, float max_angle)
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

    return lib_sine_degree9(pitch);
}

/**
 * @brief Turn a direction around the up axis toward a goal. It takes the shorter way.
 * @param start Where the direction starts.
 * @param goal Point to turn to.
 * @param direction Direction to turn.
 * @param max_angle Largest turn in radians.
 */
void turn_yaw_toward(const void* start, const void* goal, FieldVec4A* direction, float max_angle)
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

    lib_compute_sine_cosine_pair_degree9(yaw, (LibVector4*)&sine_and_cosine);
    direction->x = sine_and_cosine.z;
    direction->z = sine_and_cosine.w;
}

/**
 * @brief Turn a direction toward a goal with separate limits for sideways and up.
 * @param self Position to start from.
 * @param goal Position to turn to.
 * @param direction Direction to change.
 * @param yaw_step Largest sideways turn.
 * @param pitch_step Largest turn up or down.
 */
void turn_direction_by_yaw_pitch(void* self, void* goal, FieldVec4A* direction, float yaw_step, float pitch_step)
{
    FieldVec4A new_direction = (*direction);
    turn_yaw_toward(self, goal, &new_direction, yaw_step);
    new_direction.y = turn_pitch_toward(self, goal, direction, pitch_step);
    lib_normalize_vector3((float*)&new_direction);
    (*direction) = new_direction;
}
