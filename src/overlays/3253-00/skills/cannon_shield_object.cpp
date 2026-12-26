#include "overlays/3253-00/skills/cannon_shield_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/effects/general_flight_object.h"
#include "overlays/3253-00/effects/inline_methods.h"
#include "overlays/3253-00/effects/root_particle_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/roger.h"
#include "overlays/3253-00/skills/souffle_dance_object.h"
#include "overlays/3253-00/skills/skill_inlines.h"
#include "overlays/3454-00/battle_random.h"

/**
 * @brief Turn a missile toward a waypoint that is chosen again at a fixed interval. Far from the target the waypoint lies up to 300 units ahead with a random
 * offset, close to it the waypoint is the target.
 * @param self Missile.
 * @param position Position of the missile.
 * @param target_position Position of the target.
 * @param direction Direction of the flight, which is turned.
 */
void update_cannon_missile_homing(BattleCannonShieldMissile* self, const FieldVec4A* position, const FieldVec4A* target_position, FieldVec4A* direction)
{
    FieldVec4A turning;
    FieldVec4A to_target;
    FieldVec4A next_waypoint;
    FieldVec4A goal;
    turning = get_skill_flight(self)->turning;
    float time_left = self->waypoint_timer - g_frame_ticks;
    self->waypoint_timer = time_left;

    if (time_left <= 0.0f)
    {
        self->waypoint_timer = turning.w;

        if (vector_distance((void*)position, target_position) <= 450.0f)
        {
            self->waypoint = *target_position;
        }
        else
        {
            vu0_subtract_xyz(&to_target, target_position, (void*)position);
            func_004EA000(&to_target);
            vu0_scale_and_add_vf2_xyz(&next_waypoint, &to_target, 300.0f);
            next_waypoint.x += 120.0f - 240.0f * battle_random_fraction();

            if (!(next_waypoint.y <= -120.0f))
            {
                next_waypoint.y -= 50.0f + 120.0f * battle_random_fraction();
            }
            else
            {
                next_waypoint.y += 60.0f - 150.0f * battle_random_fraction();
            }

            next_waypoint.z += 120.0f - 240.0f * battle_random_fraction();
            self->waypoint = next_waypoint;
        }
    }

    goal = self->waypoint;
    turn_direction_toward((void*)position, &goal, (Battle3ADD30Object*)direction, turning.x * g_frame_ticks, 0);
    turning.x += turning.y * g_frame_ticks;

    if (!(turning.y < 0.0f))
    {
        float turn_rate = turning.x;
        turning.x = ee_min(turn_rate, turning.z);
    }
    else
    {
        float turn_rate = turning.x;
        turning.x = ee_max(turn_rate, turning.z);
    }

    get_skill_flight(self)->turning = turning;
}

/**
 * @brief Fade out the cannon and stop firing.
 * @param self Cannon effect.
 */
void fade_out_cannon_shield(BattleCannonShieldEffect* self)
{
    fade_out_effect((Battle3B24E0Object6*)self);
    self->state = 5;
}

struct Battle3C8A10Object6;
struct Battle3CA3C0Object;
struct Battle3CA3C0Object3;

extern u8 D_3E2EC0[];
extern u8 D_3E2EC8[];
extern u8 D_3E2ED0[];
extern u8 D_3E2ED8[];
extern u8 D_3E2EE0[];
extern u8 D_3E2EE8[];

/**
 * @brief Fire one missile from a node of the cannon. A lobbed missile goes up and comes down at a random place near the cannon, the others look for the target.
 * @param self Cannon effect.
 * @param node_name Name of the node the missile starts at.
 * @param is_lobbed 1 for a lobbed missile.
 * @return The missile, or null if it could not be made.
 */
BattleCannonShieldMissile* create_cannon_missile(BattleCannonShieldEffect* self, void* node_name, u8 is_lobbed)
{
    FieldVec4A position;
    FieldVec4A direction;
    FieldVec4A axis;
    FieldVec4A landing_point;
    FieldVec4A angles;
    FieldVec4A homing;
    FieldVec4A lobbed_homing;
    FieldVec4A speed;

    if (g_battle->status->phase >= 6)
    {
        return 0;
    }

    BattleCannonShieldMissile* missile = new (484, D_3E2E40) BattleCannonShieldMissile;

    if (missile != 0)
    {
        missile->target = self->target;
        missile->unk338 = self->unk338;
        static_cast<BattleEffectOwner&>(*missile).link_owner();
        set_effect_origin(missile, self->attack_kind, self->attack_index);
        LibTransform* node = (LibTransform*)func_4A0B70((u32)self->model, (const char*)node_name);

        if (!node->matrix_ready)
        {
            node->update_transform_matrix();
        }

        position.x = node->transform.m[0][3];
        position.y = node->transform.m[1][3];
        position.z = node->transform.m[2][3];
        position.w = 1.0f;
        missile->position = position;
        clear_vector((LibVector4*)&axis);
        axis.x = 1.0f;
        vu0_dot_matrix_rows((void*)node->get_transform_matrix(), &axis, &direction);
        direction.x += direction.x * battle_random_fraction();
        direction.y -= 0.25f + 0.1f * battle_random_fraction();
        direction.z += direction.z * battle_random_fraction();

        if (is_lobbed == 1)
        {
            direction.y = -2.0f;
            landing_point = position;
            landing_point.x += 350.0f - 700.0f * battle_random_fraction();
            landing_point.z += 350.0f - 700.0f * battle_random_fraction();
            landing_point.y = get_ground_height(&landing_point);
            SkillFlight* flight = get_skill_flight(missile);
            flight->has_landing_point = 1;
            flight->landing_point = landing_point;
            missile->hit_target_flags = 8;
        }

        func_004EA000(&direction);
        missile->direction = direction;
        missile->takes_rotation_direction = 0;
        clear_vector((LibVector4*)&angles);
        func_004E9850(&angles, &direction, 0.0f);
        func_004E8EE0(&missile->rotation, &angles);

        if (is_lobbed == 0)
        {
            homing.x = 0.1308997f;
            homing.y = 0.01134464f;
            homing.z = 0.43633232f;
            homing.w = 10.0f + 5.0f * battle_random_fraction();
            set_skill_flight_homing(missile, 100, &homing, 100.0f);
        }
        else
        {
            lobbed_homing.x = 0.08726646f;
            lobbed_homing.y = 0.008726646f;
            lobbed_homing.z = 0.45378560f;
            lobbed_homing.w = 0.0f;
            set_skill_flight_homing(missile, 2, &lobbed_homing, 100.0f);
        }

        speed.x = 20.0f;
        speed.y = 0.1f;
        speed.z = 35.0f;
        get_skill_flight(missile)->speed = speed;
        s32 shape_data = battle_copy_aligned(self->missile_shape_data, self->missile_shape_size);
        bool has_failed = 1;

        if (shape_data != 0 && missile->load((void*)self->missile_model_data, self->missile_animation_data, shape_data, 1) & 0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, missile, 1, 2);

            if (slot >= 0)
            {
                missile->hit_mode = 1;
                has_failed = 0;
                missile->unk290 = 2;
                missile->unk294 = slot;
                BattleRootParticle* trail = self->trail_particles;
                SkillFlight* flight = get_skill_flight(missile);
                flight->trail = trail;
                flight->trail_kind = 1;
                flight->trail_scale = 1.0f;

                if (trail != 0)
                {
                    trail->user_count++;
                }
            }
        }

        if (has_failed)
        {
            missile->destroy();
            missile = 0;
            FlushCache(0);
        }
    }

    if (missile == 0)
    {
        battle_show_debug_text(new (581, D_3E2E40) BattleDebugText, D_3E2E60);
    }

    return missile;
}

/**
 * @brief Update the cannon: follow its owner, fire three shots and watch the missiles. A missile that ends in the air bursts, one that lands leaves an
 * explosion that can hit.
 */
void BattleCannonShieldEffect::update()
{
    FieldVec4A origin;
    FieldVec4A burst_position;
    FieldVec4A explosion_position;
    FieldVec4A last_position;

    if (has_missing_bits(g_battle->status->pause_flags, unk2a4) || g_battle->status->phase >= 9)
    {
        return;
    }

    BattleEffect::update();
    update_effect_shape_lines((BattleEffectOwner*)&unk290);
    position = caster->position;
    rotation = caster->rotation;

    switch (state)
    {
    case 0:
        s32 level = ((BattleRogerActor*)unk338)->get_ability_level(0x5D);

        if (level < 0)
        {
            level = -level;
        }

        u8 missile_level;

        switch (level)
        {
        case 0:
            missile_level = 0;
            break;
        case 3:
        case 2:
        case 1:
            missile_level = 0;
            break;
        case 7:
        case 6:
        case 5:
        case 4:
            missile_level = 1;
            break;
        default:
            missile_level = 2;
            break;
        }

        unk36f = missile_level;
        state = 1;
        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 71.0f))
        {
            state = 1;
            BattleClass170350* bursts = new (160, D_3E2E40) BattleClass170350;

            if (bursts != 0)
            {
                clear_vector((LibVector4*)&origin);
                origin.w = 1.0f;
                bursts->position = origin;
                bool has_failed = 1;

                if (bursts->load((void*)burst_data, 0, 0) & 0xFF)
                {
                    s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, bursts, 1, 2);

                    if (slot >= 0)
                    {
                        bursts->unk290 = 2;
                        bursts->unk294 = slot;
                        set_burst_particle_sizes(bursts, 3.0f, 1.7f);
                        has_failed = 0;
                    }
                }

                if (has_failed)
                {
                    bursts->destroy();
                    bursts = 0;
                    FlushCache(0);
                }
            }

            burst_effect = bursts;

            if (bursts == 0)
            {
                battle_show_debug_text(new (184, D_3E2E40) BattleDebugText, D_3E2E80);
            }

            BattleRootParticle* trail = new (189, D_3E2E40) BattleRootParticle;

            if (trail != 0)
            {
                bool has_trail_failed = 1;

                if (trail->load((void*)trail_data, 0, 0) & 0xFF)
                {
                    s32 trail_slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, trail, 1, 2);

                    if (trail_slot >= 0)
                    {
                        has_trail_failed = 0;
                        trail->unk290 = 2;
                        trail->unk294 = trail_slot;
                    }
                }

                if (has_trail_failed)
                {
                    trail->destroy();
                    trail = 0;
                    FlushCache(0);
                }
            }

            trail_particles = trail;

            if (trail == 0)
            {
                battle_show_debug_text(new (207, D_3E2E40) BattleDebugText, D_3E2EA0);
            }

            missiles[0] = create_cannon_missile(this, (void*)D_3E2B38, 0);

            if (unk36f > 0)
            {
                missiles[1] = create_cannon_missile(this, D_3E2EC0, 1);

                if (unk36f >= 2)
                {
                    missiles[2] = create_cannon_missile(this, D_3E2EC8, 0);
                }
            }

            state = 2;
        }

        break;
    case 2:
        if (!(battle_get_part_frame(&part_set) < 94.0f))
        {
            missiles[3] = create_cannon_missile(this, D_3E2EC0, 0);

            if (unk36f > 0)
            {
                missiles[4] = create_cannon_missile(this, D_3E2ED0, 1);

                if (unk36f >= 2)
                {
                    missiles[5] = create_cannon_missile(this, D_3E2ED8, 0);
                }
            }

            state = 3;
        }

        break;
    case 3:
        if (!(battle_get_part_frame(&part_set) < 112.0f))
        {
            missiles[6] = create_cannon_missile(this, D_3E2ED0, 0);

            if (unk36f > 0)
            {
                missiles[7] = create_cannon_missile(this, D_3E2EC8, 1);

                if (unk36f >= 2)
                {
                    missiles[8] = create_cannon_missile(this, D_3E2EE0, 0);
                }
            }

            state = 4;

            if (trail_particles != 0)
            {
                trail_particles->is_finished = 1;
                trail_particles = 0;
            }
        }

        break;
    default:
        if (unk36d == 0 && battle_part_is_finished(&part_set))
        {
            LibTransform* shield_node = (LibTransform*)func_4A0B70((u32)model, (const char*)D_3E2EE8);
            shield_node->parent_transform = (LibTransform*)sound_emitter;
            advances_motion = 0;
            stop_effect_emitters(&unk290);
            unk36d = 1;
        }

        if (unk36d != 0 && unk36e != 0 && !has_live_particles((Battle3B5CC0Object7*)&unk290))
        {
            static_cast<BattleEffectOwner&>(*this).release();
        }

        break;
    }

    if (unk36e == 0)
    {
        if (g_battle->status->phase <= 5)
        {
            bool are_missiles_done = 1;
            BattleCannonShieldMissile** child = missiles;

            for (s32 i = 0; i < 9; i++, child++)
            {
                BattleCannonShieldMissile* missile = *child;

                if (missile != 0)
                {
                    if (missile->is_finished == 0)
                    {
                        are_missiles_done = 0;
                    }
                    else if (missile->has_hit_ground == 0)
                    {
                        if (burst_effect != 0 && state <= 4)
                        {
                            BattleClass15FA70* burst = new (294, D_3E2E40) BattleClass15FA70;

                            if (burst != 0)
                            {
                                burst_position = get_skill_flight(missile)->end_position;
                                burst->unk10 = burst_position;
                                burst->unk20 = 8.0f;
                                burst->unk2c = 1.0f;
                                burst->unk28 = 1;
                                burst->unk34 = 1;
                                burst->unk38 = 30.0f;
                                burst->unk3c = 25.0f;
                                add_burst((Battle3CA3C0Object3*)burst_effect, (Battle3CA3C0Object*)burst);
                            }

                            s32 sound_slot = find_free_sound_slot((Battle3B5A00Object*)&unk290);

                            if (sound_slot >= 0)
                            {
                                set_effect_sound(*this, sound_slot, play_sound_at_emitter(sound_emitter, 0x181, 0x7F));
                            }
                        }

                        static_cast<BattleEffectOwner&>(*missile).release();
                        *child = 0;
                    }
                    else
                    {
                        BattleGeneralAttack* explosion = new (349, D_3E2E40) BattleGeneralAttack;

                        if (explosion != 0)
                        {
                            explosion->target = target;
                            explosion->unk338 = unk338;
                            static_cast<BattleEffectOwner&>(*explosion).link_owner();
                            set_effect_origin(explosion, attack_kind, attack_index);
                            explosion_position = get_skill_flight(missile)->end_position;
                            explosion->position = explosion_position;
                            s32 shape_data = battle_copy_aligned(explosion_shape_data, explosion_shape_size);
                            bool has_explosion_failed = 1;

                            if (shape_data != 0 && explosion->load((void*)explosion_model_data, explosion_animation_data, shape_data, 1) & 0xFF)
                            {
                                s32 explosion_slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, explosion, 1, 2);

                                if (explosion_slot >= 0)
                                {
                                    explosion->hit_mode = 2;
                                    explosion->unk290 = 2;
                                    explosion->unk294 = explosion_slot;
                                    has_explosion_failed = 0;
                                    explosion->power = 0x40;
                                    explosion->hit_interval = 16.0f;
                                    add_attack_window((Battle3C8390Object2*)explosion, 4, 1.0f, 32.0f);

                                    if (allocate_sound_slots((Battle3B5AC0Object2*)&explosion->unk290, 1) != 0)
                                    {
                                        s32 sound = play_sound_at_emitter(explosion->sound_emitter, 382, 0x7F);
                                        set_effect_sound(*explosion, 0, sound);
                                    }
                                }
                            }

                            if (has_explosion_failed)
                            {
                                explosion->destroy();
                                explosion = 0;
                                FlushCache(0);
                            }
                        }

                        if (explosion == 0)
                        {
                            battle_show_debug_text(new (388, D_3E2E40) BattleDebugText, D_3E2E80);
                        }

                        static_cast<BattleEffectOwner&>(*missile).release();
                        *child = 0;
                    }
                }
            }

            if (are_missiles_done && state >= 4)
            {
                unk36e = 1;

                if (burst_effect != 0)
                {
                    burst_effect->is_finished = 1;
                    burst_effect = 0;
                }
            }
        }
        else
        {
            BattleCannonShieldMissile** child = missiles;

            for (s32 i = 0; i < 9; i++, child++)
            {
                BattleCannonShieldMissile* flying_missile = *child;

                if (flying_missile != 0)
                {
                    if (burst_effect != 0)
                    {
                        BattleClass15FA70* last_burst = new (411, D_3E2E40) BattleClass15FA70;

                        if (last_burst != 0)
                        {
                            last_position = flying_missile->position;
                            last_burst->unk10 = last_position;
                            last_burst->unk20 = 8.0f;
                            last_burst->unk2c = 1.0f;
                            last_burst->unk28 = 1;
                            last_burst->unk34 = 1;
                            last_burst->unk38 = 30.0f;
                            last_burst->unk3c = 25.0f;
                            add_burst((Battle3CA3C0Object3*)burst_effect, (Battle3CA3C0Object*)last_burst);
                        }
                    }

                    finish_flight((Battle3C8A10Object6*)flying_missile);
                    static_cast<BattleEffectOwner&>(*flying_missile).release();
                    *child = 0;
                }
            }

            unk36e = 1;

            if (trail_particles != 0)
            {
                trail_particles->is_finished = 1;
                trail_particles = 0;
            }

            if (burst_effect != 0)
            {
                burst_effect->is_finished = 1;
                burst_effect = 0;
            }
        }
    }
}

/** @brief Destroy the object. */
BattleCannonShieldEffect::~BattleCannonShieldEffect()
{
}

/**
 * @brief Stop Cannon Shield: release the sounds and skip the shots that are left.
 * @param self Roger.
 */
void stop_cannon_shield(BattleRogerActor* self)
{
    self->ability_active = 0;
    void* sequencer = self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        BattleCannonShieldEffect* effect = (BattleCannonShieldEffect*)self->ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->ability_effect.is_registered();

            if (is_loaded != 0)
            {
                battle_set_part_frame(&effect->part_set, 120.0f);
                effect->state = 4;
                BattleRootParticle* trail = effect->trail_particles;

                if (trail != 0)
                {
                    trail->is_finished = 1;
                    effect->trail_particles = 0;
                }

                BattleClass170350* bursts = effect->burst_effect;

                if (bursts != 0)
                {
                    bursts->is_finished = 1;
                    effect->burst_effect = 0;
                }
            }

            self->ability_effect.object = 0;
            self->ability_effect.pool = -1;
            self->ability_effect.slot = -1;
            self->ability_effect.serial = -1;
        }
    }
    else
    {
        self->ability_effect.object = 0;
    }
}
