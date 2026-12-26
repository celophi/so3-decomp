#include "overlays/3253-00/skills/touga.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_root_particle.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_flight_object.h"
#include "overlays/3253-00/effects/root_particle_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/nel.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/skills/touga_object.h"
#include "overlays/3253-00/system/battle_setup.h"

float func_001333D0(float value0, float value1);

float func_004E7600(void* object0, void* object1);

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

    if (unk2d4 != 0)
    {
        resident_sound_stop(g_sound, sound, 0);
        (unk2d4)->func_slot10();
        unk2d4 = 0;
    }
}

/**
 * @brief Update Touga: at frame 36 throw three ice daggers in a fan. They share one particle object.
 * @param self Nel.
 */
void update_touga_skill(BattleNelActor* self)
{
    if (g_battle->status->phase >= 6)
    {
        self->ability_effect.object = 0;
    }

    switch (self->action_step)
    {
    case 0:
    {
        stop_nel_skill_effects(self);
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;

        if (self->sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
            self->sequencer = 0;
        }

        BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(data, 7));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (71, D_3E3660) BattleDebugText, D_3E3670);
        }

        BattleEffect* effect = new (74, D_3E3660) BattleEffect;

        if (effect != 0)
        {
            set_effect_actors(*effect, self->target, self);
            effect->model->linked = self->model;
            effect->unk458[0] = 0;
            FieldVec4A position = self->position;
            effect->position = position;
            FieldVec4A rotation = self->rotation;
            effect->rotation = rotation;
            bool has_failed = 1;

            if (effect->load((void*)battle_get_indexed_entry(data, 0), battle_get_indexed_entry(data, 1), 0, 0) & 0xFF)
            {
                void* manager = g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 4);

                if (slot >= 0)
                {
                    has_failed = 0;
                    effect->ends_itself = 1;
                    effect->waits_for_particles = 1;
                    effect->set_range(3, 0);
                    effect->unk290 = 4;
                    effect->unk294 = slot;
                    self->ability_effect.pool = 4;
                    self->ability_effect.slot = slot;
                    self->ability_effect.serial = battle_get_effect_serial((Battle243E00Object2*)manager, 4, slot);
                }
            }

            if (has_failed)
            {
                delete effect;
                effect = 0;
                FlushCache(0);
            }
        }

        self->ability_effect.object = effect;

        if (effect == 0)
        {
            battle_show_debug_text(new (116, D_3E3660) BattleDebugText, D_3E3688);
        }

        break;
    }
    case 1:
        if (!(battle_get_part_frame(&self->part_set) < 36.0f))
        {
            BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];
            BattleRootParticleObject* particles = (BattleRootParticleObject*)operator new(sizeof(BattleRootParticleObject), 129, D_3E3660);

            if (particles != 0)
            {
                particles = (BattleRootParticleObject*)func_00397050((Battle39D770Object2*)particles, 3);
            }

            if (particles != 0)
            {
                bool has_failed = 1;

                if (particles->load((void*)battle_get_indexed_entry(data, 4), 0, 0) & 0xFF)
                {
                    s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, particles, 1, 0);

                    if (slot >= 0)
                    {
                        FieldVec4A light_color(0.6f, 0.9f, 1.0f, 1.0f);
                        particles->light_color = light_color;
                        particles->light_brightness = 0.8f;
                        particles->light_fade_rate = 0.04f;
                        particles->light_radius = 200.0f;
                        particles->unk290 = 0;
                        particles->unk294 = slot;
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
                battle_show_debug_text(new (148, D_3E3660) BattleDebugText, D_3E3698);
            }

            self->ability_effect.object = 0;
            self->action_step++;
            FieldVec4A hand_position;
            FieldVec4A direction;
            func_004E7600(&self->rotation, &direction);
            hand_position = self->position;
            hand_position.x += 50.0f * direction.x;
            hand_position.y -= 0.5f * self->height;
            hand_position.z += 50.0f * direction.z;
            BattleActor* target = self->target;
            FieldVec4A goal = target->position;
            goal.y -= 0.65f * target->height;
            turn_direction_by_yaw_pitch(&hand_position, &goal, (Battle3AE190Object*)&direction, 0.0f, 1.0471976f);
            FieldVec4A zero;
            clear_vector((LibVector4*)&zero);
            float angle = battle_get_angle_between(&zero, &direction, 0) - 0.2617994f;
            FieldVec4A speed(50.0f, -0.5f, 42.0f, 0.0f);
            s32 shape_source = battle_get_indexed_entry(data, 3);
            s32 shape_size = battle_get_indexed_entry(data, 4) - shape_source;
            s32 kunai_count = 0;

            for (s32 i = 0; i < 3; i++)
            {
                BattleTougaKunai* kunai = new (182, D_3E3660) BattleTougaKunai;

                if (kunai != 0)
                {
                    set_effect_actors(*kunai, target, self);
                    set_effect_attack(*kunai, 2, self->ability);
                    get_flight_settings(kunai)->homing_mode = 0;
                    get_flight_settings(kunai)->homing_time = 0;
                    get_flight_settings(kunai)->unk95 = 1;
                    kunai->set_range(1, 800.0f);
                    get_flight_settings(kunai)->speed = speed;
                    kunai->position = hand_position;
                    FieldVec4A sine_cosine;
                    func_004E6CF0(angle, &sine_cosine);
                    FieldVec4A kunai_direction;
                    clear_vector((LibVector4*)&kunai_direction);
                    kunai_direction.x = sine_cosine.z;
                    kunai_direction.z = sine_cosine.w;
                    func_004EA000(&kunai_direction);
                    turn_direction_by_yaw_pitch(&hand_position, &goal, (Battle3AE190Object*)&kunai_direction, 0.0f, 0.5235988f);
                    FieldVec4A angles;
                    clear_vector((LibVector4*)&angles);
                    func_004E9850(&angles, &kunai_direction, 0.0f);
                    func_004E8EE0(&kunai->rotation, &angles);
                    kunai->direction = kunai_direction;
                    kunai->takes_rotation_direction = 0;
                    s32 shape_data = battle_copy_aligned(shape_source, shape_size);
                    bool has_failed = 1;

                    if (shape_data != 0 && kunai->load((void*)battle_get_indexed_entry(data, 2), shape_data, 1) & 0xFF)
                    {
                        s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, kunai, 1, 2);

                        if (slot >= 0)
                        {
                            if (particles != 0)
                            {
                                kunai->particles = particles;
                                kunai->particles->user_count++;
                            }

                            get_flight_settings(kunai)->unk88 = 20.0f;
                            get_flight_settings(kunai)->unk99 = 1;
                            kunai->hit_mode = 1;
                            kunai->unk290 = 2;
                            kunai->unk294 = slot;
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
                    battle_show_debug_text(new (236, D_3E3660) BattleDebugText, D_3E36A8);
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
        if (battle_part_is_finished(&self->part_set))
        {
            self->ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);

            if (self->sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
