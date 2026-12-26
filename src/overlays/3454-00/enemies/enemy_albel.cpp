#include "overlays/3454-00/enemies/enemy_albel.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/dash_effect.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/status_effect.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/magic/fire_bolt_object.h"
#include "overlays/3454-00/skills/kuhazan.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleGeneralAttack;
struct BattleIndexedData;
class LibTransform;

class BattleEnemyActor;
struct BattleIndexedDataBlock;
struct BattlePartSet;

class BattleActor;

#include "overlays/3454-00/enemies/enemy_albel.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/change_clut_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/effects/elastic_line_object.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/status_effect.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"

struct Battle290590Object3;
struct BattleEnemyAlbelActor;

/**
 * @brief Remember the actor that was hit last, and whether it was the target.
 * @param hit_actor Actor that was hit.
 */
void BattleEnemyAlbelActor::record_damage_dealt(void* hit_actor, s32, s32, s32, s32, u8)
{
    last_hit_actor = (s32)hit_actor;
    has_hit = 1;

    if ((s32)hit_actor == (s32)target)
    {
        has_hit_target = 1;
    }
}

/** @brief Run skill 5: make an attack with two hit windows and place it again before the second one. */
void BattleEnemyAlbelActor::update_skill_5()
{
    if (g_battle->status->phase >= 6)
    {
        skill_attack.object = 0;
    }

    s32 step = action_step;

    switch (step)
    {
    case 0:
    {
        BattleIndexedData* records = &effect_records;
        action_step = step + 1;
        this->sequencer = (BattleSequencer*)(int)battle_start_sequencer(this, (void*)battle_get_indexed_entry(records, 0x2E));
        BattleAttackSettings settings;
        settings.data = records;
        settings.model_entry = 38;
        settings.animation_entry = 40;
        settings.shape_entry = 39;
        settings.position = &position;
        settings.rotation = &this->rotation;
        settings.attacker = this;
        settings.target = this->target;
        settings.attack_kind = 1;
        settings.attack_index = action;
        settings.hit_interval = 14.0f;
        BattleGeneralAttack* new_attack = create_attack_from_settings(&settings);

        if (new_attack != 0)
        {
            s32 first_window = new_attack->add_window(4, 29.0f, 42.0f);
            s32 second_window = new_attack->add_window(4, 49.0f, 57.0f);
            new_attack->set_window_knockback_resistance(first_window, 0x20);
            new_attack->set_window_knockback_resistance(second_window, 0x20);
            new_attack->set_window_knockback(second_window, 60.0f, 10.0f);
            new_attack->set_window_sound(second_window, (u32)0x16E);
            skill_attack.pool = settings.pool;
            skill_attack.slot = settings.slot;
            skill_attack.serial = settings.serial;
        }

        skill_attack.object = new_attack;
        break;
    }
    case 1:
        if (!(battle_get_part_frame(&part_set) < 49.0f))
        {
            turn_to_actor(this->target, (float)0.050000004f);
            action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame(&part_set) < 52.0f))
        {
            action_step++;
            BattleGeneralAttack* attack = skill_attack.object;

            if (attack != 0)
            {
                bool is_loaded = skill_attack.is_registered();

                if (is_loaded)
                {
                    FieldVec4A place;
                    FieldVec4A direction;
                    ((FieldVec4B*)&this->rotation)->lib_quaternion_inverse_z_direction(&direction);
                    vu0_move_against_xyz(&place, (u8*)&position, &direction, 267.563f);
                    attack->position = place;
                    FieldVec4A* rotation = &this->rotation;
                    attack->rotation = *rotation;
                }

                skill_attack.object = 0;
                return;
            }
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            BattleSequencer* sequencer = this->sequencer;

            release_sequencer(3);
        }

        break;
    }
}

struct Battle36D5D0Object9
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
};

extern Battle36D5D0Object9 D_3E10C0[];

/**
 * @brief Run skill 4: make an attack with four hit windows. Before each pair Albel turns to the target and the attack is placed again.
 */
void BattleEnemyAlbelActor::update_skill_4()
{
    if (g_battle->status->phase >= 6)
    {
        skill_attack.object = 0;
    }

    s32 step = action_step;

    switch (step)
    {
    case 0:
    {
        BattleIndexedData* records = &effect_records;
        action_step = step + 1;
        this->sequencer = (BattleSequencer*)(int)battle_start_sequencer(this, (void*)battle_get_indexed_entry(records, (s32)0x2D));
        BattleAttackSettings settings;
        settings.data = records;
        settings.model_entry = 35;
        settings.animation_entry = 37;
        settings.shape_entry = 36;
        settings.position = &position;
        settings.rotation = &rotation;
        settings.parent = model;
        settings.attacker = this;
        settings.target = this->target;
        settings.attack_kind = 1;
        settings.attack_index = action;
        settings.hit_interval = 15.0f;
        BattleGeneralAttack* new_attack = create_attack_from_settings(&settings);

        if (new_attack != 0)
        {
            s32 first_window = new_attack->add_window(4, 52.0f, 58.0f);
            s32 second_window = new_attack->add_window(4, 69.0f, 75.0f);
            s32 third_window = new_attack->add_window(8, 92.0f, 101.0f);
            s32 fourth_window = new_attack->add_window(8, 114.0f, 124.0f);
            new_attack->set_all_windows_resistance((s32)0x20);
            new_attack->set_window_knockback(first_window, (float)60.0f, (float)0.0f);
            new_attack->set_window_knockback(second_window, (float)60.0f, (float)0.0f);
            new_attack->set_window_knockback(third_window, (float)46.0f, (float)20.0f);
            new_attack->set_window_down_chance(third_window, (u32)0xFF);
            new_attack->set_window_knockback(fourth_window, (float)60.0f, (float)25.0f);
            new_attack->set_window_down_chance(fourth_window, (u32)0xFF);
            skill_attack.pool = settings.pool;
            skill_attack.slot = settings.slot;
            skill_attack.serial = settings.serial;
        }

        skill_attack.object = new_attack;
        break;
    }
    case 1:
    case 3:
        Battle36D5D0Object9* turn_timing = &D_3E10C0[action_step >> 1];

        if (!(battle_get_part_frame(&part_set) < turn_timing->unk00))
        {
            turn_to_actor(this->target, turn_timing->unk04);
            action_step++;
        }

        break;
    case 2:
    case 4:
        s32 pair = (action_step - 1) >> 1;
        Battle36D5D0Object9* place_timing = &D_3E10C0[pair];

        if (!(battle_get_part_frame(&part_set) < place_timing->unk08))
        {
            BattleGeneralAttack* attack = skill_attack.object;

            if (attack != 0)
            {
                FieldVec4A direction;
                ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&direction);
                vu0_move_against_xyz((u8*)&attack->position, (u8*)&position, &direction, place_timing->unk0c);
                const FieldVec4A* own_rotation = &rotation;
                attack->rotation = *own_rotation;

                if (pair == 0)
                {
                    attack->hit_interval = 4.0f;
                }
                else
                {
                    attack->hit_interval = 15.0f;
                }
            }

            action_step++;

            if (action_step >= 5)
            {
                skill_attack.object = 0;
                return;
            }
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            BattleSequencer* sequencer = this->sequencer;

            release_sequencer(3);
        }

        break;
    }
}

/** @brief Run skill 3: make a long attack with nine hit windows. */
void BattleEnemyAlbelActor::update_skill_3()
{
    if (g_battle->status->phase >= 6)
    {
        skill_attack.object = 0;
    }

    switch (action_step)
    {
    case 0:
    {
        loop_motion_section(6, 3, 3, 0);
        BattleIndexedData* records = &effect_records;
        action_step++;
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(records, 0x2C));
        BattleAttackSettings settings;
        settings.model_entry = 32;
        settings.data = records;
        settings.animation_entry = 34;
        settings.shape_entry = 33;
        settings.position = &position;
        settings.rotation = &rotation;
        settings.attacker = this;
        settings.target = this->target;
        settings.attack_kind = 1;
        settings.attack_index = action;
        settings.hit_interval = 8.0f;
        BattleGeneralAttack* new_attack = create_attack_from_settings(&settings);

        if (new_attack != 0)
        {
            new_attack->add_window(8, 115.0f, 149.0f);
            new_attack->add_window(0x10, 136.0f, 163.0f);
            new_attack->add_window(8, 163.0f, 192.0f);
            new_attack->add_window(0x10, 176.0f, 207.0f);
            new_attack->add_window(8, 203.0f, 231.0f);
            new_attack->add_window(0x10, 215.0f, 244.0f);
            new_attack->add_window(4, 145.0f, 175.0f);
            new_attack->add_window(4, 185.0f, 220.0f);
            new_attack->add_window(4, 226.0f, 260.0f);
            new_attack->set_all_windows_resistance(0x20);
            skill_attack.pool = settings.pool;
            skill_attack.slot = settings.slot;
            skill_attack.serial = settings.serial;
        }

        skill_attack.object = new_attack;
        break;
    }
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)((s32)this + 0x1F0))) < 93.0f))
        {
            turn_to_actor(this->target, 0.16666667f);
            action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)((s32)this + 0x1F0))) < 105.0f))
        {
            BattleGeneralAttack* attack = skill_attack.object;

            if (attack != 0)
            {
                attack->rotation = rotation;
            }

            action_step++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)((void*)((s32)this + 0x1F0))))
        {
            skill_attack.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            BattleSequencer* sequencer = this->sequencer;

            release_sequencer(3);
        }

        break;
    }
}

struct Battle36DCC0Object5
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    float unk0c;
};

struct Battle36DCC0Object4
{
    u8 unk00[0x8];
};

/**
 * @brief Create the effect that surrounds Albel during his dash skill.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void BattleEnemyAlbelActor::create_enemy_albel_dash_effect()
{
    Battle36DCC0Object4 resource;
    FieldVec4A position;
    FieldVec4A distance;
    FieldVec4A direction;
    Battle36DCC0Object5 color;
    BattleDashEffect* new_effect = new (0) BattleDashEffect;
    BattleDashEffect* effect = new_effect;

    if (effect != 0)
    {
        effect->set_actors(this, this);
        s32 action = this->action;
        effect->set_attack(1, action);
        effect->rotation = rotation;
        float center_offset = -0.5f * height;
        position = this->position;
        position.y += center_offset;
        distance.x = 30.0f;
        distance.y = 0.0f;
        distance.z = 30.0f;
        distance.w = 0.0f;
        ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&direction);
        effect->direction = direction;
        effect->takes_rotation_direction = 0;
        *(FieldVec4A*)&effect->offset_x = distance;
        effect->has_offset = 1;
        position.x += direction.x * distance.x;
        position.y += distance.y;
        position.z += direction.z * distance.z;
        effect->position = position;
        set_indexed_data((CachedDescriptorF2520*)&resource, (BattleIndexedDataBlock*)g_battle->status->common_file);
        bool has_failed = 1;

        if (effect->load((void*)battle_get_indexed_entry((BattleIndexedData*)&resource, 0xB), battle_get_indexed_entry((BattleIndexedData*)&resource, 0xC), 0,
                                0) &
            0xFF)
        {
            s32 slot;
            BattleEffectManager* effects = g_battle->app->effects;
            slot = effects->add(effect, 1, 2);

            if (slot >= 0)
            {
                color.unk00 = 0x3EB33333;
                color.unk04 = 0x3DE147AE;
                color.unk08 = 0x3F147AE1;
                color.unk0c = 1.0f;
                battle_effect_body_set_color((Battle270810Object6*)effect, (const FieldVec4A*)&color);
                effect->ends_itself = 1;
                effect->waits_for_particles = 1;
                effect->end_mode = 1;
                effect->end_limit = 2.0f;
                effect->pool = 2;
                effect->slot = slot;
                effect->hit_interval = 60.0f;
                has_failed = 0;
                dash_effect.pool = 2;
                dash_effect.slot = slot;
                dash_effect.serial = effects->get_serial(2, slot);
            }
        }

        if (has_failed)
        {
            effect->destroy();
            effect = 0;
            FlushCache(0);
        }
    }

    dash_effect.object = effect;
}

void battle_set_part_frame(BattlePartSet* object, float value);

/** @brief Run skill 2: dash forward inside an effect until something blocks the way or 25 ticks are over. */
void BattleEnemyAlbelActor::update_skill_2()
{
    FieldVec4A velocity;
    FieldVec4A end_velocity;
    FieldVec4A dash_velocity;
    s32 step = action_step;

    switch (step)
    {
    case 0:
        set_motion_hold(&part_set, 1);
        action_step++;
        break;
    case 1:
        if (is_motion_held(&part_set) != 0)
        {
            action_step++;
            action_timer = 0.0f;
            ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&velocity);
            velocity.x *= 50.0f;
            velocity.y = 0.0f;
            velocity.z *= 50.0f;
            velocity.w = 1.0f;
            knock_back_actor((BattleActor*)this, (Battle2928D0Object3*)&velocity, 0, 1);
            create_enemy_albel_dash_effect();
        }

        break;
    case 2:
        func_003BCBE0((Battle3BCBE0Object2*)g_battle->app->dust_bursts, (Battle3BCBE0Object3*)&position, 2, radius);
        action_timer += g_frame_ticks;
        float speed_x = ee_abs(this->velocity.x);
        float speed_z = ee_abs(this->velocity.z);

        if ((speed_x < 20.0f && speed_z < 20.0f && is_on_ground != 0) || is_blocked != 0 || !(action_timer < 25.0f))
        {
            skip_motion_movement(&part_set);
            battle_set_part_frame(&part_set, 23.0f);
            set_motion_hold(&part_set, 0);
            resume_motion(&part_set);
            BattleDashEffect* effect = dash_effect.object;

            if (effect != 0)
            {
                bool is_loaded = dash_effect.is_registered();

                if (is_loaded)
                {
                    effect->is_fading = 1;
                    effect->fade_rate = 0.035714287f;
                    effect->is_stopped = 1;
                }

                dash_effect.clear();
            }

            action_step++;

            if (!(action_timer < 25.0f))
            {
                ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&end_velocity);
                end_velocity.x *= 25.0f;
                end_velocity.y = 0.0f;
                end_velocity.z *= 25.0f;
                end_velocity.w = 1.0f;
                knock_back_actor((BattleActor*)this, (Battle2928D0Object3*)&end_velocity, 0, 1);
                return;
            }
        }
        else
        {
            ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&dash_velocity);
            dash_velocity.x *= 50.0f;
            dash_velocity.y = 0.0f;
            dash_velocity.z *= 50.0f;
            dash_velocity.w = 1.0f;
            knock_back_actor((BattleActor*)this, (Battle2928D0Object3*)&dash_velocity, 0, 1);
            return;
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
        }

        break;
    }
}

/** @brief Run skill 1: turn to the target and fire a shot from the hand with an effect. */
void BattleEnemyAlbelActor::update_skill_1()
{
    float marker;
    FieldVec4A start;
    FieldVec4A rotation;
    u8 step = action_step;

    switch (step)
    {
    case 0:
        action_step = step + 1;
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)(&effect_records), 0x29));
        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 40.0f))
        {
            turn_to_actor(this->target, 0.1f);
            action_step++;
        }

        break;
    case 2:
        get_motion_marker(&part_set, &marker);

        if (!(marker < 1.0f))
        {
            LibTransform* node = (LibTransform*)control_joint2;

            if (node->matrix_ready == 0)
            {
                node->update_transform_matrix();
            }

            BattleIndexedData* records = &effect_records;
            start.x = node->transform.m[0][3];
            start.y = node->transform.m[1][3];
            start.z = node->transform.m[2][3];
            start.w = 1.0f;
            rotation = this->rotation;
            BattleEffectSettings settings;
            settings.model_entry = 30;
            settings.animation_entry = 31;
            settings.position = &start;
            settings.data = records;
            settings.rotation = &rotation;
            settings.attacker = this;
            settings.target = this;
            BattleEffect* effect = create_effect_from_settings(&settings);

            if (effect != 0)
            {
                ((BattleGeneralAttack*)effect)->start_effect_sequencer((void*)battle_get_indexed_entry(records, 0x2A), 0);
            }

            s32 copied_shape_data;
            s32 shape_data;
            bool has_failed;
            BattleKuhazanEffect* shot;
            shot = new (0) BattleKuhazanEffect;

            if (shot != 0)
            {
                shot->set_actors(this->target, this);
                s32 action = this->action;
                shot->set_attack(1, action);
                shot->position = start;
                FieldVec4A direction;
                ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&direction);
                turn_direction_by_yaw_pitch(&start, (void*)((s32)this->target + 0x60), (FieldVec4A*)&direction, 0.05235988f, 0.0f);
                shot->direction = direction;
                shot->takes_rotation_direction = 0;
                FieldVec4A angles;
                clear_vector((LibVector4*)&angles);
                lib_direction_angles_xz((LibVector4*)&angles, (const LibVector4*)&direction, 0.0f);
                lib_quaternion_from_euler((FieldVec4B*)&shot->rotation, (float*)&angles);
                shape_data = battle_get_indexed_entry(records, 0x1D);
                copied_shape_data = battle_copy_aligned(shape_data, battle_get_indexed_entry(records, 30) - shape_data);
                has_failed = 1;

                if (copied_shape_data != 0 && shot->load((void*)battle_get_indexed_entry(records, 0x1C), copied_shape_data, 1) & 0xFF)
                {
                    s32 slot = g_battle->app->effects->add(shot, 1, 2);

                    if (slot >= 0)
                    {
                        ((BattleFireBoltEffect*)shot)->start_model_effect_sequencer((void*)battle_get_indexed_entry(records, 0x2B), 0);
                        has_failed = 0;
                        shot->pool = 2;
                        shot->slot = slot;
                    }
                }

                if (has_failed)
                {
                    shot->destroy();
                    FlushCache(0);
                }
            }

            action_step++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            BattleSequencer* sequencer = this->sequencer;

            release_sequencer(3);
        }

        break;
    }
}

/**
 * @brief Run the side step that starts attack 6. Albel cannot be hit while it lasts.
 * @return One when it is over, otherwise zero.
 */
s32 BattleEnemyAlbelActor::update_enemy_albel_side_step()
{
    float marker;
    s32 step = action_step;

    switch (step)
    {
    case 0:
        part_index = -1;
        set_motion(side_step_motion, 0.0f, 0, 0);

        if (brief_invincibility_timer < 15.0f)
        {
            brief_invincibility_timer = 15.0f;
            has_dodge_invincibility = 0;
        }

        if (!(0.0625f * record->scaled_fury < 100.0f))
        {
            use_fury(1.0f);
        }

        play_emitter_sound((LibTransform*)sound_emitter, 0x14E, 0x68, 0x5DC);
        action_step++;
    case 1:
        get_motion_marker(&part_set, &marker);

        if (!(marker < 1.0f))
        {
            knock_back_actor((BattleActor*)this, (Battle2928D0Object3*)&dodge_velocity, 0, 1);
            set_fall_motion_speed();
            motion_speed = reaction_motion_speed;
            action_step++;
        }

        break;
    case 2:
        float speed_x = ee_abs(velocity.x);
        float speed_z = ee_abs(velocity.z);

        if (speed_x <= 1.0f && speed_z <= 1.0f && (is_on_ground != 0 || is_blocked != 0))
        {
            motion_speed = 1.0f;
            action_step++;
        }

        break;
    case 3:
        return 1;
    }

    return 0;
}

struct Battle36E800Object2
{
    u8 unk00[0x8];
    float unk08;
    float unk0c;
};

struct Battle36E800Object3
{
    u8 unk00[0x8];
    float unk08;
    float unk0c;
};

void battle_set_part_frame(BattlePartSet* object, float value);

/**
 * @brief Run attack 7: rush at the target in up to eight zigzag moves until it is hit.
 * @return One when it is over, otherwise zero.
 */
u8 BattleEnemyAlbelActor::update_enemy_albel_zigzag_attack()
{
    FieldVec4A old_position;
    FieldVec4A to_target;
    FieldVec4A forward;
    Battle36E800Object2 turned_direction;
    FieldVec4A direction;
    FieldVec4A angles;
    FieldVec4A old_position2;
    FieldVec4A to_target2;
    FieldVec4A forward2;
    Battle36E800Object3 turned_direction2;
    FieldVec4A direction2;
    FieldVec4A angles2;

    switch (action_step)
    {
    case 0:
        action_counter2 = 0;

        if (choose_open_side(this, 0, 0.7853982f) == 0)
        {
            battle_set_part_frame(&part_set, 0.0f);
            action_step = 1;
        }
        else
        {
            battle_set_part_frame(&part_set, 24.0f);
            action_step = 2;
        }

        has_hit_target = 0;
        set_motion_hold(&part_set, 1);
        break;
    case 1:
        if (is_motion_held(&part_set) != 0)
        {
            old_position = position;
            float distance = vector_distance(&old_position, &unk2fe0);
            u32 one = 1;
            s32 stops = one & 0xFF;
            skip_motion_movement(&part_set);
            resume_motion(&part_set);

            if (has_hit_target == 0 && !(distance <= 170.0f) && action_counter2 <= 7 && battle_get_angle_to((BattleEffectBody*)this, target) <= 1.5707964f)
            {
                stops = 0;
                battle_set_part_frame(&part_set, 72.0f);
                action_step = 2;
                action_counter2++;
                vu0_subtract_xyz(&to_target, (void*)((s32)target + 0x60), &position);
                clear_vector((LibVector4*)&forward);
                float angle = battle_get_angle_between(&forward, &to_target, 0);
                angle += 0.43633232f;
                lib_compute_sine_cosine_pair_degree9(angle, (LibVector4*)&turned_direction);
                clear_vector((LibVector4*)&direction);
                direction.x = turned_direction.unk08;
                direction.z = turned_direction.unk0c;
                lib_normalize_vector3((float*)&direction);
                clear_vector((LibVector4*)&angles);
                lib_direction_angles_xz((LibVector4*)&angles, (const LibVector4*)&direction, 0.0f);
                turn_to(&direction, 0.1f);
            }

            if (stops != 0)
            {
                set_motion_hold(&part_set, 0);
                battle_set_part_frame(&part_set, 147.0f);
                action_step = 100;
            }

            unk2fe0 = position;
        }

        break;
    case 2:
        if (is_motion_held(&part_set) != 0)
        {
            const FieldVec4A* own_position = &position;
            old_position2 = *own_position;
            float distance2 = vector_distance(&old_position2, &unk2fe0);
            u32 one = 1;
            s32 stops2 = one & 0xFF;
            skip_motion_movement(&part_set);
            resume_motion(&part_set);

            if (has_hit_target == 0 && !(distance2 <= 200.0f) && action_counter2 <= 7 && battle_get_angle_to((BattleEffectBody*)this, target) <= 1.4835298f)
            {
                stops2 = 0;
                battle_set_part_frame(&part_set, 46.0f);
                action_step = 1;
                action_counter2++;
                vu0_subtract_xyz(&to_target2, (void*)((s32)target + 0x60), &position);
                clear_vector((LibVector4*)&forward2);
                float angle2 = battle_get_angle_between(&forward2, &to_target2, 0);
                angle2 -= 0.5235988f;
                lib_compute_sine_cosine_pair_degree9(angle2, (LibVector4*)&turned_direction2);
                clear_vector((LibVector4*)&direction2);
                direction2.x = turned_direction2.unk08;
                direction2.z = turned_direction2.unk0c;
                lib_normalize_vector3((float*)&direction2);
                clear_vector((LibVector4*)&angles2);
                lib_direction_angles_xz((LibVector4*)&angles2, (const LibVector4*)&direction2, 0.0f);
                turn_to(&direction2, 0.1f);
            }

            if (stops2 != 0)
            {
                battle_set_part_frame(&part_set, 98.0f);
                action_step = 3;
            }

            unk2fe0 = position;
        }

        break;
    case 3:
        if (is_motion_held(&part_set) != 0)
        {
            start_next_state();
            return 1;
        }

        break;
    }

    return 0;
}

/**
 * @brief Run attack 6: if the target attacks him, Albel steps to its side and strikes at once.
 * @return One while the side step runs, otherwise zero.
 */
u8 BattleEnemyAlbelActor::update_enemy_albel_counter_attack()
{
    FieldVec4A step;

    switch (action_counter4)
    {
    case 0:
        s32 target_state = ((BattleActor*)target)->state;

        if ((target_state == 5 || target_state == 10) &&
            battle_get_angle_to((BattleEffectBody*)(BattleActor*)target, (BattleActor*)this) <= 0.43633232f)
        {
            if (choose_open_side(this, &step, 0.7853982f) == 0)
            {
                side_step_motion = 0xD;
                action_counter4 = 100;
            }
            else
            {
                side_step_motion = 0xE;
                action_counter4 = 100;
            }

            float speed = 0.6f * ((BattleActor*)target)->get_radius();
            speed = ee_max(speed, 20.0f);
            speed = ee_min(speed, 30.0f);
            step.x *= speed;
            step.y = -8.5f;
            step.z *= speed;
            dodge_velocity = step;

            if (brief_invincibility_timer < 60.0f)
            {
                brief_invincibility_timer = 60.0f;
                has_dodge_invincibility = 0;
            }

            func_002709E0(0, 0);
            return 1;
        }

        action_counter4++;
        break;
    case 100:
        if (update_enemy_albel_side_step() != 0)
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 5);
            action = 0;
            part_index = -1;
            set_motion(40, 0.0f, 0, 0);
            ((BattleActor*)this)->turn_to_actor((BattleActor*)(Battle2A23E0Object2*)(BattleActor*)target, 0.1f);
            action_step = 0;
            action_counter2 = 0;
            action_counter3 = 0;
            action_counter4 = 0;
        }

        return 1;
    }

    return 0;
}

void battle_set_part_frame(BattlePartSet* object, float value);

/**
 * @brief Run attack 1: strike, and strike again if the first one hit and the fury is enough.
 * @return One when it is over, otherwise zero.
 */
u8 BattleEnemyAlbelActor::update_enemy_albel_double_attack()
{
    float cost;

    switch (action_step)
    {
    case 0:
    {
        BattleAttackSettings settings;
        settings.data = &effect_records;
        settings.model_entry = 25;
        settings.animation_entry = 27;
        settings.shape_entry = 26;
        settings.position = &position;
        settings.rotation = &rotation;
        settings.attacker = this;
        settings.target = target;
        settings.attack_kind = 1;
        settings.attack_index = action;
        settings.hit_interval = 30.0f;
        BattleGeneralAttack* new_attack = create_attack_from_settings(&settings);

        if (new_attack != 0)
        {
            new_attack->shape_follows_node = 1;
            new_attack->shape_node = (void*)(s32)lib_find_named_entry((LibEntryManager*)new_attack->model, (char*)D_3E3E90);
            s32 window = new_attack->add_window(4, 24.0f, 48.0f);
            new_attack->set_window_sound(window, 0x187);
            new_attack->silence_window(window);
            this->attack.pool = settings.pool;
            this->attack.slot = settings.slot;
            this->attack.serial = settings.serial;
        }

        this->attack.object = new_attack;
        set_motion_hold(&part_set, 1);
        action_step++;
        break;
    }
    case 1:
        if (is_motion_held(&part_set) != 0)
        {
            BattleGeneralAttack* attack = this->attack.object;
            this->attack.object = 0;

            if (attack != 0 && attack->has_hit != 0 && can_pay_attack_fury((Battle290590Object3*)this, 1, 1, &cost, 1.0f) != 0)
            {
                use_fury(cost);
                set_motion_hold(&part_set, 0);
                resume_motion(&part_set);
                skip_motion_movement(&part_set);
                battle_set_part_frame(&part_set, 63.0f);
                action_step++;
                FieldVec4A velocity;
                ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&velocity);
                velocity.x *= 10.0f;
                velocity.y = -5.0f;
                velocity.z *= 10.0f;
                knock_back_actor((BattleActor*)this, (Battle2928D0Object3*)&velocity, 0, 1);
                return 1;
            }

            start_next_state();
            return 1;
        }

        break;
    }

    return 0;
}

void battle_set_part_frame(BattlePartSet* object, float value);

/**
 * @brief Run attack 0: go on with one strike after another as long as they hit. The chance to go on falls with each strike.
 * @return One when it is over, otherwise zero.
 */
u8 BattleEnemyAlbelActor::update_enemy_albel_repeat_attack()
{
    s32 marker;
    float cost;
    float chance;

    switch (action_step)
    {
    case 0:
        if (get_motion_marker(&part_set, (float*)&marker))
        {
            has_hit = 0;
            has_hit_target = 0;
            set_motion_hold(&part_set, 1);
            this->repeat_count = 0;
            action_step++;
        }

        break;
    case 1:
    case 2:
        if (is_motion_held(&part_set) != 0)
        {
            resume_motion(&part_set);
            skip_motion_movement(&part_set);
            bool stops = 1;

            if (has_hit != 0)
            {
                if (has_hit_target == 0)
                {
                    target = (BattleActor*)last_hit_actor;
                }

                this->repeat_count++;
                u8 repeat_count = this->repeat_count;

                if (repeat_count < 6)
                {
                    chance = 1.0f - 0.035f * repeat_count;
                }
                else
                {
                    chance = 0.5f - 0.025f * repeat_count;
                }

                if (resident_random_fraction() <= chance && can_pay_attack_fury((Battle290590Object3*)this, 0, 1, &cost, 1.0f) != 0)
                {
                    use_fury(cost);
                    has_hit = 0;
                    has_hit_target = 0;
                    turn_to_actor(target, 0.1f);

                    if (action_step == 1)
                    {
                        battle_set_part_frame(&part_set, 34.0f);
                        action_step = 2;
                    }
                    else
                    {
                        battle_set_part_frame(&part_set, 9.0f);
                        action_step = 1;
                    }

                    for (s32 i = 0; i < 11; i++)
                    {
                        hit_timers[i] = 0.0f;
                    }

                    stops = 0;
                }
            }

            if (stops)
            {
                if (action_step == 1)
                {
                    battle_set_part_frame(&part_set, 106.0f);
                    action_step = 4;
                }
                else
                {
                    battle_set_part_frame(&part_set, 61.0f);
                    action_step = 3;
                }
            }
        }

        break;
    case 3:
        if (is_motion_held(&part_set) != 0)
        {
            start_next_state();
            return 1;
        }

        break;
    }

    return 0;
}

/** @brief Run a normal attack. Each of the five actions has steps of its own. */
void BattleEnemyAlbelActor::update_attack()
{
    s32 marker;
    FieldVec4A velocity;

    switch (action)
    {
    case 0:
        if (update_enemy_albel_repeat_attack() != 0)
        {
            return;
        }

        break;
    case 1:
        if (update_enemy_albel_double_attack() != 0)
        {
            return;
        }

        break;
    case 6:
        if (update_enemy_albel_counter_attack() != 0)
        {
            return;
        }

        break;
    case 7:
        if (update_enemy_albel_zigzag_attack() != 0)
        {
            return;
        }

        break;
    case 8:
        switch (action_step)
        {
        case 0:
            if (get_motion_marker((BattlePartSet*)((void*)((s32)this + 0x1F0)), (float*)&marker))
            {
                action_step++;
                ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&velocity);
                velocity.x *= 16.0f;
                velocity.y = -22.0f;
                velocity.z *= 16.0f;
                velocity.w = 1.0f;
                knock_back_actor((BattleActor*)this, (Battle2928D0Object3*)&velocity, 0, 1);
            }

            break;
        }

        break;
    }

    this->BattleEnemyActor::update_attack();
}

/**
 * @brief Handle a state change: end the sequence, the dash effect and the attacks. A skill that is interrupted loses its attack.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleEnemyAlbelActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleSequencer* sequencer = this->sequencer;

    release_sequencer(3);

    BattleDashEffect* dash_effect = this->dash_effect.object;

    if (dash_effect != 0)
    {
        bool is_loaded = this->dash_effect.is_registered();

        if (is_loaded)
        {
            dash_effect->is_fading = 1;
            dash_effect->fade_rate = 0.035714287f;
            dash_effect->is_stopped = 1;
        }

        this->dash_effect.clear();
    }

    u8 action = this->action;
    s32 state_code = new_state;

    if (action >= 0x12 && (state_code == 6 || state_code == 7 || state_code == 0x10))
    {
        switch (action)
        {
        case 20:
        case 0x15:
        case 0x16:
            if (g_battle->status->phase <= 5)
            {
                BattleGeneralAttack* attack = skill_attack.object;

                if (attack != 0)
                {
                    bool is_attack_loaded = skill_attack.is_registered();

                    if (is_attack_loaded)
                    {
                        attack->is_fading = 1;
                        attack->fade_rate = 0.035714287f;
                    }

                    skill_attack.clear();
                }
            }
            else
            {
                skill_attack.object = 0;
            }

            break;
        }

        release_sequencer(3);
    }

    if (previous_state == 5)
    {
        BattleGeneralAttack* second_attack = this->attack.object;

        if (second_attack != 0)
        {
            bool is_second_attack_loaded = this->attack.is_registered();

            if (is_second_attack_loaded)
            {
                second_attack->is_fading = 1;
                second_attack->fade_rate = 0.035714287f;
            }

            this->attack.clear();
        }
    }

    reset_enemy_plan_on_state_change(new_state, previous_state);
}

/** @brief Create the actor with empty references to its attacks and effects. */
BattleEnemyAlbelActor::BattleEnemyAlbelActor()
{
    skill_attack.object = 0;
    skill_attack.slot = -1;
    skill_attack.pool = -1;
    skill_attack.serial = -1;
    unk2f9c.object = 0;
    unk2f9c.slot = -1;
    unk2f9c.pool = -1;
    unk2f9c.serial = -1;
    unk2fa8.object = 0;
    unk2fa8.slot = -1;
    unk2fa8.pool = -1;
    unk2fa8.serial = -1;
    unk2fb4.reset();
}
