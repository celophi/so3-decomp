#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_root_particle.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/faint_light_object.h"
#include "overlays/3253-00/effects/general_laser_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/skills/maria.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/lib/camera_context.h"
#include "overlays/lib/quaternion.h"

/**
 * @brief Stop Pulse Emission: release its sounds and end the effect.
 */
void BattleMariaActor::stop_pulse_emission()
{
    ability_active = 0;
    release_sequencer(3);

    if (g_battle->status->phase <= 5)
    {
        BattleEffect* effect = ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = ability_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->unk1dd = 1;
            }

            ability_effect.clear();
        }
    }
    else
    {
        ability_effect.object = 0;
    }
}

class Battle2B2050Object;
struct BattleIndexedData;

/**
 * @brief Run Maria's Pulse Emission. Each of its volleys fires more lasers at higher skill levels.
 */
void BattleMariaActor::update_maria_pulse_emission()
{
    float marker;

    switch (action_step)
    {
    case 0:
    {
        stop_maria_skill_effects();
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        motion_player.set_repeat(0);
        action_step++;

        release_sequencer(3);

        BattleIndexedData* data = &ability_data[find_ability_slot(ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(data, 5));

        if (sequencer == 0)
        {
            battle_show_debug_text(new (67, g_pulse_emission_cpp_name) BattleDebugText, g_pulse_emission_sequencer_text);
        }

        BattleRootParticle* particles = new (70, g_pulse_emission_cpp_name) BattleRootParticle;

        if (particles != 0)
        {
            bool has_failed = 1;

            if (particles->load((void*)battle_get_indexed_entry(data, 2), 0, 0) & 0xFF)
            {
                BattleEffectManager* manager = g_battle->app->effects;
                s32 slot = manager->add(particles, 1, 2);

                if (slot >= 0)
                {
                    particles->pool = 2;
                    particles->slot = slot;
                    has_failed = 0;
                    ability_effect.pool = 2;
                    ability_effect.slot = slot;
                    ability_effect.serial = manager->get_serial(2, slot);
                }
            }

            if (has_failed)
            {
                particles->destroy();
                particles = 0;
                FlushCache(0);
            }
        }

        ability_effect.object = (BattleEffect*)particles;

        if (particles == 0)
        {
            battle_show_debug_text(new (93, g_pulse_emission_cpp_name) BattleDebugText, g_pulse_emission_particle_text);
        }

        s32 level = get_ability_level(0x2D);

        if (level < 0)
        {
            level = -level;
        }

        switch (level)
        {
        case 0:
            unk2f20 = 0;
            break;
        case 3:
        case 2:
        case 1:
            unk2f20 = 1;
            break;
        case 7:
        case 6:
        case 5:
        case 4:
            unk2f20 = 2;
            break;
        default:
            unk2f20 = 3;
            break;
        }

        break;
    }
    case 1:
    {
        if (g_battle->status->phase >= 6)
        {
            action_step++;
            return;
        }

        if (action_counter3 != 0)
        {
            action_counter4 += (s32)g_frame_ticks & 0xFF;
        }

        FieldVec4A position;
        FieldVec4A direction;
        bool fires = 0;
        motion_player.get_marker(&marker);

        if ((s32)marker > action_counter2)
        {
            action_counter2++;
            fires = 1;
            Battle2B2050Object* gun_node = (Battle2B2050Object*)control_joint3;
            check_node(gun_node, 146, g_pulse_emission_cpp_name);

            if (gun_node->unk61 == 0)
            {
                gun_node->func_slot60();
            }

            position.x = gun_node->unk9c;
            position.y = gun_node->unkac;
            position.z = gun_node->unkbc;
            position.w = 1.0f;
            is_aiming = 1;
            aim_flags = 0;
            aim_maria_gun();
            vu0_move_along_xyz(&position, &position, &aim_direction, 20.0f);
            unk2ef0 = position;
            unk2f00 = aim_direction;
            direction = aim_direction;
        }
        else if (action_counter4 >= 2)
        {
            action_counter4 = 0;
            fires = 1;
            position = unk2ef0;
            direction = unk2f00;
        }

        if (fires)
        {
            BattleGeneralLaser* shot = create_laser(192, g_pulse_emission_cpp_name);

            if (shot != 0)
            {
                shot->set_actors(target, this);
                shot->set_attack(2, ability);
                shot->speed = 60.0f;
                get_laser_aim(shot)->range = 1500.0f;
                get_laser_aim(shot)->unk4 = 300.0f;
                shot->has_fixed_start = 1;
                set_hit_flash((Battle3B4160Object*)&shot->pool, 20, 0);
                BattleRootParticle* particles = (BattleRootParticle*)ability_effect.object;

                if (particles != 0)
                {
                    bool is_loaded = ability_effect.is_registered();

                    if (is_loaded)
                    {
                        shot->trail = (Battle36FC70Object*)particles;
                        particles->user_count++;
                    }
                    else
                    {
                        ability_effect.object = 0;
                    }
                }

                if (action_counter3 > 0)
                {
                    FieldVec4A zero;
                    clear_vector((LibVector4*)&zero);
                    float yaw = battle_get_angle_between(&zero, &direction, 0);
                    float pitch = battle_get_angle_between(&zero, &direction, 1);
                    yaw += 0.017453292f * (6.0f - 12.0f * battle_random_fraction());
                    Battle2B17D0Object5 sine_cosine;
                    lib_compute_sine_cosine_pair_degree9(yaw, (LibVector4*)&sine_cosine);
                    direction.x = sine_cosine.unk08;
                    direction.z = sine_cosine.unk0c;
                    pitch += 0.017453292f * (6.0f - 12.0f * battle_random_fraction());
                    direction.y = lib_sine_degree9(pitch);
                    lib_normalize_vector3((float*)&direction);
                }

                shot->position = position;
                shot->direction = direction;
                shot->takes_rotation_direction = 0;
                FieldVec4A angles;
                clear_vector((LibVector4*)&angles);
                lib_direction_angles_xz((LibVector4*)&angles, (const LibVector4*)&direction, 0.0f);
                lib_quaternion_from_euler((FieldVec4B*)&shot->rotation, (const float*)&angles);
                BattleIndexedData* data = &ability_data[find_ability_slot(ability)];
                s32 shape_data = battle_get_indexed_entry(data, 1);
                shape_data = battle_copy_aligned(shape_data, battle_get_indexed_entry(data, 2) - shape_data);
                bool has_failed = 1;

                if (shape_data != 0 && shot->load((void*)battle_get_indexed_entry(data, 0), shape_data, 1) & 0xFF)
                {
                    s32 slot = g_battle->app->effects->add(shot, 1, 2);

                    if (slot >= 0)
                    {
                        has_failed = 0;
                        shot->pool = 2;
                        shot->slot = slot;
                    }
                }

                if (has_failed)
                {
                    shot->destroy();
                    shot = 0;
                    FlushCache(0);
                }
            }

            if (shot == 0)
            {
                battle_show_debug_text(new (268, g_pulse_emission_cpp_name) BattleDebugText, g_pulse_emission_object_text);
            }

            if (shot != 0)
            {
                BattleFaintLightModel* glow = new (272, g_pulse_emission_cpp_name) BattleFaintLightModel;

                if (glow != 0)
                {
                    glow->set_translation_vector((const LibVector4*)&position);
                    glow->radius = 100.0f;
                    glow->center_color = 0x80A04000;
                    glow->edge_color = 0;
                    glow->blend_mode = 1;
                    bool is_added = 0;

                    if (glow->owner_slot08())
                    {
                        s32 slot = g_battle->app->effects->add(glow, 0, 2);

                        if (slot >= 0)
                        {
                            glow->pool = 2;
                            glow->slot = slot;
                            is_added = 1;
                            shot->glow = glow;
                            shot->unk274 = get_faint_light_color((u8*)glow, 0x81);
                            shot->unk275 = get_faint_light_color((u8*)glow, 0x82);
                        }
                    }

                    if (!is_added)
                    {
                        glow->destroy();
                        glow = 0;
                        FlushCache(0);
                    }
                }

                if (glow == 0)
                {
                    battle_show_debug_text(new (292, g_pulse_emission_cpp_name) BattleDebugText, g_pulse_emission_faint_light_text);
                }
            }

            FieldVec4A color(0.0f, 48.0f, 255.0f, 128.0f);
            create_muzzle_flash(&color);
            action_counter3++;

            if (action_counter3 >= unk2f20)
            {
                action_counter3 = 0;

                if (action_counter2 >= 4)
                {
                    action_step++;
                }
                else
                {
                    turn_to_actor(target, 0.1f);
                }
            }
        }

        break;
    }
    default:
    {
        BattleRootParticle* particles = (BattleRootParticle*)ability_effect.object;

        if (particles != 0)
        {
            particles->is_finished = 1;
            ability_effect.object = 0;
        }

        if (motion_player.is_finished())
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);

            release_sequencer(3);
        }

        break;
    }
    }
}
