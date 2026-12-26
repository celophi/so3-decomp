#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/nel.h"
#include "overlays/3454-00/skills/touga_object.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/battle_root_particle.h"

class BattleActor;
struct BattleIndexedData;

float func_001423C0(float value0, float value1);

/** @brief Release the shared ice particles and stop the sound. */
BattleTougaKunai::~BattleTougaKunai()
{
    BattleRootParticleObject* target = particles;

    if (target != 0)
    {
        target->user_count--;

        if (target->user_count <= 0)
        {
            target->is_finished = 1;
        }

        particles = 0;
    }

    if (sound_emitter != 0)
    {
        resident_sound_stop(g_sound, sound, 0);
        sound_emitter->destroy();
        sound_emitter = 0;
    }
}

/** @brief Update Touga: at frame 36 throw three ice daggers in a fan. They share one particle object. */
void BattleNelActor::update_touga_skill()
{
    BattleRootParticleObject* particles;
    s32 index;
    float angle;
    bool has_particles_failed;
    s32 shape_data;
    s32 effect_slot;
    BattleTougaKunai* kunai;
    s32 shape_source;
    void* flight_data;
    s32 particles_slot;
    bool has_failed;
    s32 shape_size;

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
        set_motion(find_ability_slot(this->ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        release_sequencer(3);

        BattleIndexedData* ability_data = &this->ability_data[find_ability_slot(this->ability)];
        sequencer = (BattleSequencer*)((s32)battle_start_sequencer(this, (void*)battle_get_indexed_entry(ability_data, (s32)7)));
        BattleEffectSettings settings;
        settings.data = ability_data;
        settings.animation_entry = 1;
        settings.position = &position;
        settings.model_entry = 0;
        settings.rotation = &rotation;
        settings.parent = model;
        settings.attacker = this;
        settings.target = target;
        BattleEffect* start_effect = create_effect_from_settings(&settings);

        if (start_effect != 0)
        {
            ability_effect.pool = settings.pool;
            ability_effect.slot = settings.slot;
            ability_effect.serial = settings.serial;
        }

        ability_effect.object = (BattleEffect*)start_effect;
        break;
    }
    case 1:
        if (!(battle_get_part_frame(&part_set) < 36.0f))
        {
            flight_data = &this->ability_data[find_ability_slot(this->ability)];
            particles = new (0) BattleRootParticleObject(3);

            if (particles != 0)
            {
                has_particles_failed = 1;

                if (particles->load((void*)(battle_get_indexed_entry((BattleIndexedData*)flight_data, (s32)4)), 0, 0) & 0xFF)
                {
                    particles_slot = g_battle->app->effects->add(particles, (s32)1, (s32)0);

                    if (particles_slot >= 0)
                    {
                        FieldVec4A particle_color;
                        particle_color.x = 0.6f;
                        particle_color.y = 0.9f;
                        particle_color.z = 1.0f;
                        particle_color.w = 1.0f;
                        has_particles_failed = 0;
                        particles->light_color = particle_color;
                        particles->light_brightness = 0.8f;
                        particles->light_fade_rate = 0.04f;
                        particles->light_radius = 200.0f;
                        particles->pool = 0;
                        particles->slot = particles_slot;
                    }
                }

                if (has_particles_failed)
                {
                    particles->destroy();
                    particles = 0;
                    FlushCache(0);
                }
            }

            ability_effect.object = 0;
            action_step++;
            FieldVec4A hand_position;
            FieldVec4A direction;
            ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&direction);
            hand_position = position;
            hand_position.x += 50.0f * direction.x;
            hand_position.y -= 0.5f * height;
            hand_position.z += 50.0f * direction.z;
            BattleActor* target_actor = target;
            FieldVec4A goal;
            goal = target_actor->position;
            goal.y -= 0.65f * target_actor->height;
            turn_direction_by_yaw_pitch(&hand_position, &goal, (FieldVec4A*)&direction, (float)0.0f, (float)1.0471976f);
            FieldVec4A zero;
            clear_vector((LibVector4*)&zero);
            float yaw = battle_get_angle_between(&zero, &direction, (u8)0);
            angle = yaw - 0.2617994f;
            FieldVec4A speed_settings;
            speed_settings.x = 50.0f;
            speed_settings.y = -0.5f;
            speed_settings.z = 42.0f;
            speed_settings.w = 0.0f;
            shape_source = battle_get_indexed_entry((BattleIndexedData*)flight_data, (s32)3);
            shape_size = battle_get_indexed_entry((BattleIndexedData*)flight_data, (s32)4) - shape_source;
            s32 kunai_count = 0;
            index = 0;

            do
            {
                BattleTougaKunai* made = new (0) BattleTougaKunai;
                kunai = made;

                if (kunai != 0)
                {
                    kunai->set_actors(target_actor, this);
                    s32 ability = this->ability;
                    kunai->set_attack(2, ability);
                    kunai->set_homing(0, 0, 0.0f);
                    kunai->deletes_itself = 1;
                    kunai->end_mode = 1;
                    kunai->end_limit = 800.0f;
                    kunai->speed = speed_settings;
                    kunai->position = hand_position;
                    FieldVec4A sine_cosine;
                    lib_compute_sine_cosine_pair_degree9(angle, (LibVector4*)&sine_cosine);
                    FieldVec4A kunai_direction;
                    clear_vector((LibVector4*)&kunai_direction);
                    kunai_direction.x = sine_cosine.z;
                    kunai_direction.z = sine_cosine.w;
                    lib_normalize_vector3((float*)&kunai_direction);
                    turn_direction_by_yaw_pitch(&hand_position, &goal, (FieldVec4A*)&kunai_direction, (float)0.0f, (float)0.5235988f);
                    FieldVec4A angles;
                    clear_vector((LibVector4*)&angles);
                    lib_direction_angles_xz((LibVector4*)&angles, (const LibVector4*)&kunai_direction, 0.0f);
                    lib_quaternion_from_euler((FieldVec4B*)&kunai->rotation, (const float*)&angles);
                    kunai->direction = kunai_direction;
                    kunai->takes_rotation_direction = 0;
                    shape_data = battle_copy_aligned(shape_source, shape_size);
                    has_failed = 1;

                    if (shape_data != 0 && kunai->load((void*)battle_get_indexed_entry((BattleIndexedData*)flight_data, (s32)2), shape_data, 1) & 0xFF)
                    {
                        effect_slot = g_battle->app->effects->add(kunai, (s32)1, (s32)2);

                        if (effect_slot >= 0)
                        {
                            kunai->power_rate = from_sixteenths(get_chain_bonus());

                            if (particles != 0)
                            {
                                kunai->particles = particles;
                                BattleRootParticleObject* shared_particles = kunai->particles;
                                shared_particles->user_count++;
                            }

                            kunai->hit_line_radius = 20.0f;
                            kunai->hits_along_path = 1;
                            kunai->hit_mode = 1;
                            kunai->pool = 2;
                            has_failed = 0;
                            kunai_count++;
                            kunai->slot = effect_slot;
                        }
                    }

                    if (has_failed)
                    {
                        kunai->destroy();
                        FlushCache(0);
                    }
                }

                angle += 0.2617994f;
                index++;
            } while (index < 3);

            if (kunai_count == 0 && particles != 0)
            {
                particles->is_finished = 1;
            }
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, (u8)0);
            release_sequencer(3);
        }

        break;
    }
}
