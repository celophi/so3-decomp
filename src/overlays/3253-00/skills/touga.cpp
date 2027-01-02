#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_root_particle.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_flight_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/skills/nel.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/skills/touga_object.h"
#include "overlays/3253-00/system/Init.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/vector.h"

float func_001333D0(float value0, float value1);

/** @brief Release the shared ice particles and stop the sound. */
BattleTougaKunai::~BattleTougaKunai()
{
    BattleRootParticleObject* shared_particles = particles;

    if (shared_particles != 0)
    {
        shared_particles->user_count--;

        if (shared_particles->user_count <= 0)
        {
            shared_particles->is_finished = 1;
        }

        particles = 0;
    }

    if (sound_emitter != 0)
    {
        resident_sound_stop(g_sound, sound, 0);
        (sound_emitter)->destroy();
        sound_emitter = 0;
    }
}

/**
 * @brief Update Touga: at frame 36 throw three ice daggers in a fan. They share one particle object.
 */
void BattleNelActor::update_touga_skill()
{
    if (g_battle->status->phase >= 6)
    {
        ability_effect.object = 0;
    }

    switch (action_step)
    {
    case 0:
    {
        stop_nel_skill_effects();
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;

        release_sequencer(3);

        BattleIndexedData* data = &ability_data[find_ability_slot(ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(data, 7));

        if (sequencer == 0)
        {
            battle_show_debug_text(new (71, g_touga_cpp_name) BattleDebugText, g_touga_sequencer_text);
        }

        BattleEffect* effect = new (74, g_touga_cpp_name) BattleEffect;

        if (effect != 0)
        {
            effect->set_actors(this->target, this);
            effect->model->linked = model;
            effect->loops_motion = 0;
            FieldVec4A position = this->position;
            effect->position = position;
            FieldVec4A rotation = this->rotation;
            effect->rotation = rotation;
            bool has_failed = 1;

            if (effect->load((void*)battle_get_indexed_entry(data, 0), battle_get_indexed_entry(data, 1), 0, 0) & 0xFF)
            {
                BattleEffectManager* manager = g_battle->app->effects;
                s32 slot = manager->add(effect, 1, 4);

                if (slot >= 0)
                {
                    has_failed = 0;
                    effect->ends_itself = 1;
                    effect->waits_for_particles = 1;
                    effect->set_range(3, 0);
                    effect->pool = 4;
                    effect->slot = slot;
                    ability_effect.pool = 4;
                    ability_effect.slot = slot;
                    ability_effect.serial = manager->get_serial(4, slot);
                }
            }

            if (has_failed)
            {
                delete effect;
                effect = 0;
                FlushCache(0);
            }
        }

        ability_effect.object = effect;

        if (effect == 0)
        {
            battle_show_debug_text(new (116, g_touga_cpp_name) BattleDebugText, g_touga_object_text);
        }

        break;
    }
    case 1:
        if (!(motion_player.get_frame() < 36.0f))
        {
            BattleIndexedData* data = &ability_data[find_ability_slot(ability)];
            BattleRootParticleObject* particles = new (129, g_touga_cpp_name) BattleRootParticleObject(3);

            if (particles != 0)
            {
                bool has_failed = 1;

                if (particles->load((void*)battle_get_indexed_entry(data, 4), 0, 0) & 0xFF)
                {
                    s32 slot = g_battle->app->effects->add(particles, 1, 0);

                    if (slot >= 0)
                    {
                        FieldVec4A light_color(0.6f, 0.9f, 1.0f, 1.0f);
                        particles->light_color = light_color;
                        particles->light_brightness = 0.8f;
                        particles->light_fade_rate = 0.04f;
                        particles->light_radius = 200.0f;
                        particles->pool = 0;
                        particles->slot = slot;
                        has_failed = 0;
                    }
                }

                if (has_failed)
                {
                    particles->destroy();
                    particles = 0;
                    FlushCache(0);
                }
            }

            if (particles == 0)
            {
                battle_show_debug_text(new (148, g_touga_cpp_name) BattleDebugText, g_touga_ice_hit_text);
            }

            ability_effect.object = 0;
            action_step++;
            FieldVec4A hand_position;
            FieldVec4A direction;
            ((FieldVec4B*)&this->rotation)->lib_quaternion_inverse_z_direction(&direction);
            hand_position = this->position;
            hand_position.x += 50.0f * direction.x;
            hand_position.y -= 0.5f * height;
            hand_position.z += 50.0f * direction.z;
            BattleActor* target = this->target;
            FieldVec4A goal = target->position;
            goal.y -= 0.65f * target->height;
            turn_direction_by_yaw_pitch(&hand_position, &goal, &direction, 0.0f, 1.0471976f);
            FieldVec4A zero;
            clear_vector((LibVector4*)&zero);
            float angle = battle_get_angle_between(&zero, &direction, 0) - 0.2617994f;
            FieldVec4A speed(50.0f, -0.5f, 42.0f, 0.0f);
            s32 shape_source = battle_get_indexed_entry(data, 3);
            s32 shape_size = battle_get_indexed_entry(data, 4) - shape_source;
            s32 kunai_count = 0;

            for (s32 i = 0; i < 3; i++)
            {
                BattleTougaKunai* kunai = new (182, g_touga_cpp_name) BattleTougaKunai;

                if (kunai != 0)
                {
                    kunai->set_actors(target, this);
                    kunai->set_attack(2, ability);
                    kunai->homing_mode = 0;
                    kunai->homing_duration = 0;
                    kunai->deletes_itself = 1;
                    kunai->set_range(1, 800.0f);
                    kunai->speed = speed;
                    kunai->position = hand_position;
                    FieldVec4A sine_cosine;
                    lib_compute_sine_cosine_pair_degree9(angle, (LibVector4*)&sine_cosine);
                    FieldVec4A kunai_direction;
                    clear_vector((LibVector4*)&kunai_direction);
                    kunai_direction.x = sine_cosine.z;
                    kunai_direction.z = sine_cosine.w;
                    lib_normalize_vector3((float*)&kunai_direction);
                    turn_direction_by_yaw_pitch(&hand_position, &goal, &kunai_direction, 0.0f, 0.5235988f);
                    FieldVec4A angles;
                    clear_vector((LibVector4*)&angles);
                    lib_direction_angles_xz((LibVector4*)&angles, (const LibVector4*)&kunai_direction, 0.0f);
                    lib_quaternion_from_euler((FieldVec4B*)&kunai->rotation, (const float*)&angles);
                    kunai->direction = kunai_direction;
                    kunai->takes_rotation_direction = 0;
                    s32 shape_data = battle_copy_aligned(shape_source, shape_size);
                    bool has_failed = 1;

                    if (shape_data != 0 && kunai->load((void*)battle_get_indexed_entry(data, 2), shape_data, 1) & 0xFF)
                    {
                        s32 slot = g_battle->app->effects->add(kunai, 1, 2);

                        if (slot >= 0)
                        {
                            if (particles != 0)
                            {
                                kunai->particles = particles;
                                kunai->particles->user_count++;
                            }

                            kunai->hit_line_radius = 20.0f;
                            kunai->hits_along_path = 1;
                            kunai->hit_mode = HIT_FIRST;
                            kunai->pool = 2;
                            kunai->slot = slot;
                            has_failed = 0;
                            kunai_count++;
                        }
                    }

                    if (has_failed)
                    {
                        kunai->destroy();
                        kunai = 0;
                        FlushCache(0);
                    }
                }

                if (kunai == 0)
                {
                    battle_show_debug_text(new (236, g_touga_cpp_name) BattleDebugText, g_touga_kunai_text);
                }

                angle += 0.2617994f;
            }

            if (kunai_count == 0 && particles != 0)
            {
                particles->is_finished = 1;
            }
        }

        break;
    default:
        if (motion_player.is_finished())
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);

            release_sequencer(3);
        }

        break;
    }
}
