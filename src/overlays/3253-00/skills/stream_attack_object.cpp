#include "overlays/3253-00/skills/stream_attack_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/general_flight_object.h"
#include "overlays/3253-00/effects/general_laser_object.h"
#include "overlays/3253-00/effects/inline_methods.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/cannon_shield_object.h"
#include "overlays/3253-00/skills/roger.h"
#include "overlays/3253-00/skills/skill_inlines.h"

/**
 * @brief Show a burst where the shell hits, apply the hit and tell Roger that the shell has landed.
 * @param self Shell.
 * @param origin Point the hit comes from.
 * @param contact_point Point of contact.
 * @param actor Actor that was hit.
 */
void hit_actor_with_stream_shell(BattleStreamAttackShell* self, FieldVec4A* origin, FieldVec4A* contact_point, BattleActor* actor)
{
    BattleClass170350* bursts = new (358, D_3E2FB0) BattleClass170350;

    if (bursts != 0)
    {
        FieldVec4A bursts_position;
        clear_vector((LibVector4*)&bursts_position);
        bursts_position.w = 1.0f;
        bursts->position = bursts_position;
        bool has_failed = 1;

        if (bursts->load((void*)battle_get_indexed_entry(self->record, 8), 0, 0) & 0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, bursts, 1, 2);

            if (slot >= 0)
            {
                bursts->unk290 = 2;
                bursts->unk294 = slot;
                set_burst_particle_sizes(bursts, 3.0f, 1.7f);
                has_failed = 0;
                BattleClass15FA70* burst = new (375, D_3E2FB0) BattleClass15FA70;

                if (burst != 0)
                {
                    burst->unk10 = *contact_point;
                    burst->unk20 = 8.0f;
                    burst->unk2c = 1.0f;
                    burst->unk28 = 1;
                    burst->unk34 = 1;
                    burst->unk38 = 30.0f;
                    burst->unk3c = 25.0f;
                    add_burst((Battle3CA3C0Object3*)bursts, (Battle3CA3C0Object*)burst);
                }

                bursts->is_finished = 1;
            }
        }

        if (has_failed)
        {
            bursts->destroy();
            bursts = 0;
            FlushCache(0);
        }
    }

    if (bursts == 0)
    {
        battle_show_debug_text(new (392, D_3E2FB0) BattleDebugText, D_3E2FD0);
    }

    hit_actor_with_model_flight((Battle3C92E0Object*)self, (s32)origin, (Battle3C92E0Object2*)contact_point, actor);
    ((BattleRogerActor*)self->unk338)->has_shell_hit = 1;
}

/**
 * @brief Hit an actor with a strong push to the side, and keep it in the list of actors the shell can follow.
 * @param self Attack effect.
 * @param origin Point the hit comes from.
 * @param contact_point Point of contact.
 * @param actor Actor that was hit.
 */
void hit_actor_with_stream_attack(BattleStreamAttackEffect* self, FieldVec4A* origin, const FieldVec4A* contact_point, BattleActor* actor)
{
    FieldVec4A hit_position;
    FieldVec4A velocity;
    FieldVec4A zero;
    FieldVec4A sine_cosine;

    hit_position = *contact_point;
    BattleActor* attacker = (BattleActor*)self->unk338;
    attacker->unk541_bits.touches_ground = 1;
    attacker->unk542_bits.overrides_silent_hit = 1;
    attacker->unk542_bits.silent_hit = 1;
    attacker->unk541_bits.ignores_gravity = 1;
    attacker->knockback_forward = 55.0f;
    attacker->knockback_up = 95.0f;
    attacker->knockback_resistance = (void*)0x20;
    attacker->unk5c8 = 0xFF;
    attacker->hit_sound = 0x13F;
    check_attacker(attacker, 319, D_3E2FB0);
    check_attack_number(self->attack_kind, 320, D_3E2FB0);
    check_attack_number(self->attack_index, 321, D_3E2FB0);
    battle_apply_attack_hit(attacker, actor, &hit_position, self->attack_kind, self->attack_index, origin, 0x100, 0, 0);
    velocity = actor->velocity;
    clear_vector((LibVector4*)&zero);
    float angle = battle_get_angle_between(&zero, &velocity, 0);
    angle -= 1.1868238f;
    func_004E6CF0(angle, &sine_cosine);
    velocity.x = 18.0f * sine_cosine.z;
    velocity.z = 18.0f * sine_cosine.w;
    actor->velocity = velocity;
    attacker->unk541_bits.touches_ground = 0;
    attacker->unk542_bits.overrides_silent_hit = 0;
    attacker->unk542_bits.silent_hit = 0;
    attacker->unk541_bits.ignores_gravity = 0;
    self->hit_actors[self->hit_actor_count] = actor;
    self->hit_actor_count++;
}

/**
 * @brief Update the attack effect: fire five lasers in a fan, test the blow, and last shoot a shell after an actor the blow has hit.
 */
void BattleStreamAttackEffect::update()
{
    FieldVec4A origin;
    FieldVec4A aim_point;
    FieldVec4A aim_direction;
    FieldVec4A zero;
    FieldVec4A sine_cosine;
    FieldVec4A laser_direction;
    FieldVec4A laser_angles;
    FieldVec4A laser_position;
    FieldVec4A homing;
    FieldVec4A shell_position;
    FieldVec4A shell_direction;
    FieldVec4A axis;
    FieldVec4A shell_speed;

    if (has_missing_bits(g_battle->status->pause_flags, unk2a4))
    {
        return;
    }

    BattleEffect::update();

    if (is_fading)
    {
        return;
    }

    switch (unk36f)
    {
    case 0:
        if (!(battle_get_part_frame(&part_set) < 38.0f))
        {
            hit_actor_count = 0;
            has_shell_target = 0;

            if (g_battle->status->phase < 5)
            {
                if (!get_emitter_position((Battle3B5BE0Object3*)&unk290, &origin, 3))
                {
                    origin = position;
                    origin.y -= 70.0f;
                }

                BattleActor* target_actor = (BattleActor*)target;
                BattleActor* attacker = (BattleActor*)unk338;
                aim_point = target_actor->position;
                float height = target_actor->height;
                aim_point.y -= 0.65f * height;
                aim_direction = direction;
                turn_direction_by_yaw_pitch(&origin, &aim_point, (Battle3AE190Object*)&aim_direction, 0.0f, 1.0471976f);
                clear_vector((LibVector4*)&zero);
                float angle = battle_get_angle_between(&zero, &aim_direction, 0) - 0.5235988f;
                float step = 0.2617994f;
                BattleIndexedData* laser_record = record;

                for (s32 i = 0; i < 5; i++)
                {
                    BattleGeneralLaser* laser = new (102, D_3E2FB0) BattleGeneralLaser;

                    if (laser != 0)
                    {
                        laser->target = target_actor;
                        laser->unk338 = attacker;
                        static_cast<BattleEffectOwner&>(*laser).link_owner();
                        set_effect_origin(laser, attack_kind, attack_index);
                        laser->stretches = 1;
                        laser->max_length = 350.0f;
                        laser->inverse_max_length = 0.0028571428f;
                        set_hit_flash((Battle3B4160Object*)&laser->unk290, 20, 0);
                        laser->speed = 100.0f;
                        laser->range = 800.0f;
                        laser->ray_radius = 160.0f;
                        laser->step_count = 3;
                        func_004E6CF0(angle, &sine_cosine);
                        clear_vector((LibVector4*)&laser_direction);
                        laser_direction.x = sine_cosine.z;
                        laser_direction.z = sine_cosine.w;
                        func_004EA000(&laser_direction);
                        clear_vector((LibVector4*)&laser_angles);
                        func_004E9850(&laser_angles, &laser_direction, 0.0f);
                        func_004E8EE0(&laser->rotation, &laser_angles);
                        vu0_move_along_xyz(&laser_position, &origin, &laser_direction, 80.0f);
                        laser->position = laser_position;
                        bool has_laser_failed = 1;

                        if (laser->load((void*)battle_get_indexed_entry(laser_record, 7), 0, 0) & 0xFF)
                        {
                            s32 laser_slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, laser, 1, 2);

                            if (laser_slot >= 0)
                            {
                                has_laser_failed = 0;
                                laser->unk290 = 2;
                                laser->unk294 = laser_slot;
                            }
                        }

                        if (has_laser_failed)
                        {
                            laser->destroy();
                            laser = 0;
                            FlushCache(0);
                        }
                    }

                    if (laser == 0)
                    {
                        battle_show_debug_text(new (164, D_3E2FB0) BattleDebugText, D_3E2FF0);
                    }

                    angle += step;
                }
            }

            hit_interval = 15.0f;
            hit_mode = 2;
            unk36f++;
        }

        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 82.0f))
        {
            unk36f++;
        }

        break;
    case 2:
        test_effect_hit((Battle3B5870Object*)&unk290, (void*)(s32)&position, 3, 4);

        if (!(battle_get_part_frame(&part_set) < 89.0f))
        {
            unk36f++;
        }

        break;
    case 3:
        if (!(battle_get_part_frame(&part_set) < 130.0f))
        {
            bool was_target_hit = 0;

            for (s32 i = 0; i < hit_actor_count; i++)
            {
                if (hit_actors[i] == target)
                {
                    was_target_hit = 1;
                    has_shell_target = 1;
                    break;
                }
            }

            if (!was_target_hit && hit_actor_count > 0)
            {
                target = hit_actors[0];
                has_shell_target = 1;
            }

            unk36f++;
        }

        break;
    case 4:
        if (!(battle_get_part_frame(&part_set) < 140.0f))
        {
            if (g_battle->status->phase < 5)
            {
                BattleStreamAttackShell* shell = new (224, D_3E2FB0) BattleStreamAttackShell;

                if (shell != 0)
                {
                    shell->target = target;
                    shell->unk338 = unk338;
                    static_cast<BattleEffectOwner&>(*shell).link_owner();
                    set_effect_origin(shell, attack_kind, attack_index);

                    if (has_shell_target)
                    {
                        homing.x = 0.11344640f;
                        homing.y = 0.017453292f;
                        homing.w = 0.0f;
                        homing.z = 0.20943952f;
                        set_skill_flight_homing(shell, 2, &homing, 12.0f);
                    }
                    else
                    {
                        set_skill_flight_homing(shell, 0, 0, 0.0f);
                    }

                    get_skill_flight(shell)->unk95 = 1;
                    shell->unk298 = 1;
                    shell->unk29c = 800.0f;
                    LibTransform* node = (LibTransform*)func_4A0B70((u32)model, D_3E28B8);

                    if (!node->matrix_ready)
                    {
                        node->update_transform_matrix();
                    }

                    shell_position.x = node->transform.m[0][3];
                    shell_position.y = node->transform.m[1][3];
                    shell_position.z = node->transform.m[2][3];
                    shell_position.w = 1.0f;
                    shell->position = shell_position;
                    clear_vector((LibVector4*)&axis);
                    axis.y = -1.0f;
                    vu0_dot_matrix_rows((void*)node->get_transform_matrix(), &axis, &shell_direction);
                    shell->direction = shell_direction;
                    shell->takes_rotation_direction = 0;
                    set_vector((LibVector4*)&shell_speed, 55.0f, 0.0f, 55.0f, 0.0f);
                    *(FieldVec4A*)shell->unk460 = shell_speed;
                    BattleIndexedData* shell_record = record;
                    s32 shape_source = battle_get_indexed_entry(shell_record, 6);
                    s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(shell_record, 7) - shape_source);
                    bool has_shell_failed = 1;

                    if (shape_data != 0 && shell->load((void*)battle_get_indexed_entry(shell_record, 5), shape_data, 1) & 0xFF)
                    {
                        s32 shell_slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, shell, 1, 2);

                        if (shell_slot >= 0)
                        {
                            has_shell_failed = 0;
                            shell->record = record;
                            get_skill_flight(shell)->unk88 = 15.0f;
                            get_skill_flight(shell)->unk99 = 1;
                            shell->hit_mode = 1;
                            shell->unk290 = 2;
                            shell->unk294 = shell_slot;
                            SkillHitSettings* hit = get_hit_settings(shell);
                            hit->knockback_forward = 40.0f;
                            hit->knockback_up = 20.0f;
                            shell->hit_override_flags |= 1;
                            hit->sound = 0x181;
                            shell->hit_override_flags |= 2;
                            hit->unk10 = 0x20;
                            shell->hit_override_flags |= 8;
                            hit->unk14 = 0xFF;
                            shell->hit_override_flags |= 0x10;
                            shell->power = 0x200;
                        }
                    }

                    if (has_shell_failed)
                    {
                        shell->destroy();
                        shell = 0;
                        FlushCache(0);
                    }
                }

                if (shell == 0)
                {
                    battle_show_debug_text(new (290, D_3E2FB0) BattleDebugText, D_3E3010);
                }
            }

            unk36f++;
        }

        break;
    }
}

/**
 * @brief Stop Stream Attack: release its sounds, show the hidden models again and fade the effect out.
 * @param self Roger.
 */
void stop_stream_attack(BattleRogerActor* self)
{
    self->ability_active = 0;
    void* sequencer = self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    for (s32 i = 0; i < 2; i++)
    {
        LibColorModel* model = (LibColorModel*)self->axe_shapes[i];

        if (model != 0)
        {
            model->set_blend_mode(0);
            LibVector4* modulation = &model->color_modulation;
            FieldVec4A color = *(FieldVec4A*)modulation;
            color.w = 128.0f;
            *(FieldVec4A*)modulation = color;
            vu0_multiply_xyzw(&model->combined_color_factor, &model->base_color_factor, modulation);
        }
    }

    if (g_battle->status->phase <= 5)
    {
        BattleGeneralAttack* effect = self->ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->ability_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->is_fading = 1;
                effect->fade_rate = 0.035714287f;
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
