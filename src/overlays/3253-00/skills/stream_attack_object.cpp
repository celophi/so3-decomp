#include "overlays/3253-00/skills/stream_attack_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/general_flight_object.h"
#include "overlays/3253-00/effects/general_laser_object.h"
#include "overlays/3253-00/effects/inline_methods.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/skills/cannon_shield_object.h"
#include "overlays/3253-00/skills/roger.h"
#include "overlays/3253-00/skills/skill_inlines.h"
#include "overlays/lib/quaternion.h"

/**
 * @brief Show a burst where the shell hits, apply the hit and tell Roger that the shell has landed.
 * @param origin Point the hit comes from.
 * @param contact_point Point of contact.
 * @param actor Actor that was hit.
 */
void BattleStreamAttackShell::hit_actor_with_stream_shell(FieldVec4A* origin, FieldVec4A* contact_point, BattleActor* actor)
{
    BattleBurstEffect* bursts = new (358, g_stream_attack_object_cpp_name) BattleBurstEffect;

    if (bursts != 0)
    {
        FieldVec4A bursts_position;
        clear_vector((LibVector4*)&bursts_position);
        bursts_position.w = 1.0f;
        bursts->position = bursts_position;
        bool has_failed = 1;

        if (bursts->load((void*)battle_get_indexed_entry(record, 8), 0, 0) & 0xFF)
        {
            s32 slot = g_battle->app->effects->add(bursts, 1, 2);

            if (slot >= 0)
            {
                bursts->pool = 2;
                bursts->slot = slot;
                bursts->set_burst_particle_sizes(3.0f, 1.7f);
                has_failed = 0;
                BattleParticleBurst* burst = new (375, g_stream_attack_object_cpp_name) BattleParticleBurst;

                if (burst != 0)
                {
                    burst->unk10 = *contact_point;
                    burst->unk20 = 8.0f;
                    burst->unk2c = 1.0f;
                    burst->unk28 = 1;
                    burst->unk34 = 1;
                    burst->unk38 = 30.0f;
                    burst->unk3c = 25.0f;
                    bursts->add_burst(burst);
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
        battle_show_debug_text(new (392, g_stream_attack_object_cpp_name) BattleDebugText, g_stream_attack_explode_text);
    }

    hit_actor_with_model_flight((Battle3C92E0Object*)this, (s32)origin, contact_point, actor);
    ((BattleRogerActor*)attacker)->has_shell_hit = 1;
}

/**
 * @brief Hit an actor with a strong push to the side, and keep it in the list of actors the shell can follow.
 * @param origin Point the hit comes from.
 * @param contact_point Point of contact.
 * @param actor Actor that was hit.
 */
void BattleStreamAttackEffect::hit_actor_with_stream_attack(FieldVec4A* origin, const FieldVec4A* contact_point, BattleActor* actor)
{
    FieldVec4A hit_position;
    FieldVec4A velocity;
    FieldVec4A zero;
    FieldVec4A sine_cosine;

    hit_position = *contact_point;
    BattleActor* attacker = (BattleActor*)this->attacker;
    attacker->overrides_knockback = 1;
    attacker->overrides_knockback_resistance = 1;
    attacker->overrides_down_chance = 1;
    attacker->overrides_hit_sound = 1;
    attacker->knockback_forward = 55.0f;
    attacker->knockback_up = 95.0f;
    attacker->knockback_resistance = (void*)0x20;
    attacker->down_chance = 0xFF;
    attacker->hit_sound = 0x13F;
    check_attacker(attacker, 319, g_stream_attack_object_cpp_name);
    check_attack_number(attack_kind, 320, g_stream_attack_object_cpp_name);
    check_attack_number(attack_index, 321, g_stream_attack_object_cpp_name);
    battle_apply_attack_hit(attacker, actor, &hit_position, attack_kind, attack_index, origin, 0x100, 0, 0);
    velocity = actor->velocity;
    clear_vector((LibVector4*)&zero);
    float angle = battle_get_angle_between(&zero, &velocity, 0);
    angle -= 1.1868238f;
    lib_compute_sine_cosine_pair_degree9(angle, (LibVector4*)&sine_cosine);
    velocity.x = 18.0f * sine_cosine.z;
    velocity.z = 18.0f * sine_cosine.w;
    actor->velocity = velocity;
    attacker->overrides_knockback = 0;
    attacker->overrides_knockback_resistance = 0;
    attacker->overrides_down_chance = 0;
    attacker->overrides_hit_sound = 0;
    hit_actors[hit_actor_count] = actor;
    hit_actor_count++;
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

    if (has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        return;
    }

    BattleEffect::update();

    if (is_fading)
    {
        return;
    }

    switch (third_step)
    {
    case 0:
        if (!(motion_player.get_frame() < 38.0f))
        {
            hit_actor_count = 0;
            has_shell_target = 0;

            if (g_battle->status->phase < 5)
            {
                if (!get_emitter_position((Battle3B5BE0Object3*)&pool, &origin, 3))
                {
                    origin = position;
                    origin.y -= 70.0f;
                }

                BattleActor* target_actor = (BattleActor*)target;
                BattleActor* attacker = (BattleActor*)this->attacker;
                aim_point = target_actor->position;
                float height = target_actor->height;
                aim_point.y -= 0.65f * height;
                aim_direction = direction;
                turn_direction_by_yaw_pitch(&origin, &aim_point, (FieldVec4A*)&aim_direction, 0.0f, 1.0471976f);
                clear_vector((LibVector4*)&zero);
                float angle = battle_get_angle_between(&zero, &aim_direction, 0) - 0.5235988f;
                float step = 0.2617994f;
                BattleIndexedData* laser_record = record;

                for (s32 i = 0; i < 5; i++)
                {
                    BattleGeneralLaser* laser = new (102, g_stream_attack_object_cpp_name) BattleGeneralLaser;

                    if (laser != 0)
                    {
                        laser->target = target_actor;
                        laser->attacker = attacker;
                        static_cast<BattleEffectOwner&>(*laser).link_owner();
                        set_effect_origin(laser, attack_kind, attack_index);
                        laser->stretches = 1;
                        laser->max_length = 350.0f;
                        laser->inverse_max_length = 0.0028571428f;
                        set_hit_flash((Battle3B4160Object*)&laser->pool, 20, 0);
                        laser->speed = 100.0f;
                        laser->range = 800.0f;
                        laser->ray_radius = 160.0f;
                        laser->step_count = 3;
                        lib_compute_sine_cosine_pair_degree9(angle, (LibVector4*)&sine_cosine);
                        clear_vector((LibVector4*)&laser_direction);
                        laser_direction.x = sine_cosine.z;
                        laser_direction.z = sine_cosine.w;
                        lib_normalize_vector3((float*)&laser_direction);
                        clear_vector((LibVector4*)&laser_angles);
                        lib_direction_angles_xz((LibVector4*)&laser_angles, (const LibVector4*)&laser_direction, 0.0f);
                        lib_quaternion_from_euler((FieldVec4B*)&laser->rotation, (const float*)&laser_angles);
                        vu0_move_along_xyz(&laser_position, &origin, &laser_direction, 80.0f);
                        laser->position = laser_position;
                        bool has_laser_failed = 1;

                        if (laser->load((void*)battle_get_indexed_entry(laser_record, 7), 0, 0) & 0xFF)
                        {
                            s32 laser_slot = g_battle->app->effects->add(laser, 1, 2);

                            if (laser_slot >= 0)
                            {
                                has_laser_failed = 0;
                                laser->pool = 2;
                                laser->slot = laser_slot;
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
                        battle_show_debug_text(new (164, g_stream_attack_object_cpp_name) BattleDebugText, g_stream_attack_laser_text);
                    }

                    angle += step;
                }
            }

            hit_interval = 15.0f;
            hit_mode = 2;
            third_step++;
        }

        break;
    case 1:
        if (!(motion_player.get_frame() < 82.0f))
        {
            third_step++;
        }

        break;
    case 2:
        test_effect_hit((Battle3B5870Object*)&pool, (void*)(s32)&position, 3, 4);

        if (!(motion_player.get_frame() < 89.0f))
        {
            third_step++;
        }

        break;
    case 3:
        if (!(motion_player.get_frame() < 130.0f))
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

            third_step++;
        }

        break;
    case 4:
        if (!(motion_player.get_frame() < 140.0f))
        {
            if (g_battle->status->phase < 5)
            {
                BattleStreamAttackShell* shell = new (224, g_stream_attack_object_cpp_name) BattleStreamAttackShell;

                if (shell != 0)
                {
                    shell->target = target;
                    shell->attacker = this->attacker;
                    static_cast<BattleEffectOwner&>(*shell).link_owner();
                    set_effect_origin(shell, attack_kind, attack_index);

                    if (has_shell_target)
                    {
                        homing.x = 0.11344640f;
                        homing.y = 0.017453292f;
                        homing.w = 0.0f;
                        homing.z = 0.20943952f;
                        shell->set_homing(2, &homing, 12.0f);
                    }
                    else
                    {
                        shell->set_homing(0, 0, 0.0f);
                    }

                    shell->deletes_itself = 1;
                    shell->end_mode = 1;
                    shell->end_limit = 800.0f;
                    LibTransform* node = (LibTransform*)lib_find_named_entry(model, g_dummy_box01_text);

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
                    shell->speed = shell_speed;
                    BattleIndexedData* shell_record = record;
                    s32 shape_source = battle_get_indexed_entry(shell_record, 6);
                    s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(shell_record, 7) - shape_source);
                    bool has_shell_failed = 1;

                    if (shape_data != 0 && shell->load((void*)battle_get_indexed_entry(shell_record, 5), shape_data, 1) & 0xFF)
                    {
                        s32 shell_slot = g_battle->app->effects->add(shell, 1, 2);

                        if (shell_slot >= 0)
                        {
                            has_shell_failed = 0;
                            shell->record = record;
                            shell->hit_line_radius = 15.0f;
                            shell->hits_along_path = 1;
                            shell->hit_mode = 1;
                            shell->pool = 2;
                            shell->slot = shell_slot;
                            shell->hit_override.knockback_forward = 40.0f;
                            shell->hit_override.knockback_up = 20.0f;
                            shell->hit_override_flags |= HIT_OVERRIDES_KNOCKBACK;
                            shell->hit_override.sound = 0x181;
                            shell->hit_override_flags |= HIT_OVERRIDES_SOUND;
                            shell->hit_override.knockback_resistance = 0x20;
                            shell->hit_override_flags |= HIT_OVERRIDES_KNOCKBACK_RESISTANCE;
                            shell->hit_override.down_chance = 0xFF;
                            shell->hit_override_flags |= HIT_OVERRIDES_DOWN_CHANCE;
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
                    battle_show_debug_text(new (290, g_stream_attack_object_cpp_name) BattleDebugText, g_stream_attack_shell_text);
                }
            }

            third_step++;
        }

        break;
    }
}

/**
 * @brief Stop Stream Attack: release its sounds, show the hidden models again and fade the effect out.
 */
void BattleRogerActor::stop_stream_attack()
{
    ability_active = 0;
    BattleSequencer* sequencer = this->sequencer;

    release_sequencer(3);

    for (s32 i = 0; i < 2; i++)
    {
        LibColorModel* model = (LibColorModel*)axe_shapes[i];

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
        BattleGeneralAttack* effect = ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = ability_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->is_fading = 1;
                effect->fade_rate = 0.035714287f;
            }

            ability_effect.object = 0;
            ability_effect.pool = -1;
            ability_effect.slot = -1;
            ability_effect.serial = -1;
        }
    }
    else
    {
        ability_effect.object = 0;
    }
}
