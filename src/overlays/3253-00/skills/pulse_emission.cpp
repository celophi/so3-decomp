#include "overlays/3253-00/skills/pulse_emission.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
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
#include "overlays/3253-00/effects/root_particle_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/maria.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/battle_setup.h"

/**
 * @brief Stop Pulse Emission: release its sounds and end the effect.
 * @param self Maria.
 */
void stop_pulse_emission(BattleMariaActor* self)
{
    self->ability_active = 0;
    void* sequencer = (void*)(s32)self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        BattleEffect* effect = self->ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->ability_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->unk1dd = 1;
            }

            self->ability_effect.clear();
        }
    }
    else
    {
        self->ability_effect.object = 0;
    }
}

class Battle2B2050Object;
struct BattleIndexedData;

/**
 * @brief Run Maria's Pulse Emission. Each of its volleys fires more lasers at higher skill levels.
 * @param self Actor to work on.
 */
void update_maria_pulse_emission(BattleMariaActor* self)
{
    float marker;

    switch (self->action_step)
    {
    case 0:
    {
        stop_maria_skill_effects(self);
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_repeat(&self->part_set, 0);
        self->action_step++;

        if (self->sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
            self->sequencer = 0;
        }

        BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(data, 5));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (67, D_3E3D70) BattleDebugText, D_3E3D90);
        }

        BattleRootParticle* particles = new (70, D_3E3D70) BattleRootParticle;

        if (particles != 0)
        {
            bool has_failed = 1;

            if (particles->load((void*)battle_get_indexed_entry(data, 2), 0, 0) & 0xFF)
            {
                void* manager = g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)manager, particles, 1, 2);

                if (slot >= 0)
                {
                    particles->unk290 = 2;
                    particles->unk294 = slot;
                    has_failed = 0;
                    self->ability_effect.pool = 2;
                    self->ability_effect.slot = slot;
                    self->ability_effect.serial = battle_get_effect_serial((Battle243E00Object2*)manager, 2, slot);
                }
            }

            if (has_failed)
            {
                particles->destroy();
                particles = 0;
                FlushCache(0);
            }
        }

        self->ability_effect.object = (BattleEffect*)particles;

        if (particles == 0)
        {
            battle_show_debug_text(new (93, D_3E3D70) BattleDebugText, D_3E3DB0);
        }

        s32 level = self->get_ability_level(0x2D);

        if (level < 0)
        {
            level = -level;
        }

        switch (level)
        {
        case 0:
            self->unk2f20 = 0;
            break;
        case 3:
        case 2:
        case 1:
            self->unk2f20 = 1;
            break;
        case 7:
        case 6:
        case 5:
        case 4:
            self->unk2f20 = 2;
            break;
        default:
            self->unk2f20 = 3;
            break;
        }

        break;
    }
    case 1:
    {
        if (g_battle->status->phase >= 6)
        {
            self->action_step++;
            return;
        }

        if (self->action_counter3 != 0)
        {
            self->action_counter4 += (s32)g_frame_ticks & 0xFF;
        }

        FieldVec4A position;
        FieldVec4A direction;
        bool fires = 0;
        get_motion_marker(&self->part_set, &marker);

        if ((s32)marker > self->action_counter2)
        {
            self->action_counter2++;
            fires = 1;
            Battle2B2050Object* gun_node = (Battle2B2050Object*)self->control_joint3;
            check_node(gun_node, 146, D_3E3D70);

            if (gun_node->unk61 == 0)
            {
                gun_node->func_slot60();
            }

            position.x = gun_node->unk9c;
            position.y = gun_node->unkac;
            position.z = gun_node->unkbc;
            position.w = 1.0f;
            self->is_aiming = 1;
            self->aim_flags = 0;
            aim_maria_gun(self);
            vu0_move_along_xyz(&position, &position, &self->aim_direction, 20.0f);
            self->unk2ef0 = position;
            self->unk2f00 = self->aim_direction;
            direction = self->aim_direction;
        }
        else if (self->action_counter4 >= 2)
        {
            self->action_counter4 = 0;
            fires = 1;
            position = self->unk2ef0;
            direction = self->unk2f00;
        }

        if (fires)
        {
            BattleGeneralLaser* shot = create_laser(192, D_3E3D70);

            if (shot != 0)
            {
                set_effect_actors(*shot, self->target, self);
                set_effect_attack(*shot, 2, self->ability);
                shot->speed = 60.0f;
                get_laser_aim(shot)->range = 1500.0f;
                get_laser_aim(shot)->unk4 = 300.0f;
                shot->has_fixed_start = 1;
                set_hit_flash((Battle3B4160Object*)&shot->unk290, 20, 0);
                BattleRootParticle* particles = (BattleRootParticle*)self->ability_effect.object;

                if (particles != 0)
                {
                    bool is_loaded = self->ability_effect.is_registered();

                    if (is_loaded)
                    {
                        shot->trail = (Battle36FC70Object*)particles;
                        particles->user_count++;
                    }
                    else
                    {
                        self->ability_effect.object = 0;
                    }
                }

                if (self->action_counter3 > 0)
                {
                    FieldVec4A zero;
                    clear_vector((LibVector4*)&zero);
                    float yaw = battle_get_angle_between(&zero, &direction, 0);
                    float pitch = battle_get_angle_between(&zero, &direction, 1);
                    yaw += 0.017453292f * (6.0f - 12.0f * battle_random_fraction());
                    Battle2B17D0Object5 sine_cosine;
                    func_004E6CF0(yaw, &sine_cosine);
                    direction.x = sine_cosine.unk08;
                    direction.z = sine_cosine.unk0c;
                    pitch += 0.017453292f * (6.0f - 12.0f * battle_random_fraction());
                    direction.y = func_004E70B0(pitch);
                    func_004EA000(&direction);
                }

                shot->position = position;
                shot->direction = direction;
                shot->takes_rotation_direction = 0;
                FieldVec4A angles;
                clear_vector((LibVector4*)&angles);
                func_004E9850(&angles, &direction, 0.0f);
                func_004E8EE0(&shot->rotation, &angles);
                BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];
                s32 shape_data = battle_get_indexed_entry(data, 1);
                shape_data = battle_copy_aligned(shape_data, battle_get_indexed_entry(data, 2) - shape_data);
                bool has_failed = 1;

                if (shape_data != 0 && shot->load((void*)battle_get_indexed_entry(data, 0), shape_data, 1) & 0xFF)
                {
                    s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, shot, 1, 2);

                    if (slot >= 0)
                    {
                        has_failed = 0;
                        shot->unk290 = 2;
                        shot->unk294 = slot;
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
                battle_show_debug_text(new (268, D_3E3D70) BattleDebugText, D_3E3DD0);
            }

            if (shot != 0)
            {
                BattleFaintLightModel* glow = new (272, D_3E3D70) BattleFaintLightModel;

                if (glow != 0)
                {
                    glow->set_translation_vector((const LibVector4*)&position);
                    *(float*)&glow->radius = 100.0f;
                    glow->center_color = 0x80A04000;
                    glow->edge_color = 0;
                    glow->unk938 = 1;
                    bool is_added = 0;

                    if (glow->owner_slot08() != 0)
                    {
                        s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, glow, 0, 2);

                        if (slot >= 0)
                        {
                            glow->unk290 = 2;
                            glow->unk294 = slot;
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
                    battle_show_debug_text(new (292, D_3E3D70) BattleDebugText, D_3E3DF0);
                }
            }

            FieldVec4A color(0.0f, 48.0f, 255.0f, 128.0f);
            create_muzzle_flash(self, &color);
            self->action_counter3++;

            if (self->action_counter3 >= self->unk2f20)
            {
                self->action_counter3 = 0;

                if (self->action_counter2 >= 4)
                {
                    self->action_step++;
                }
                else
                {
                    battle_actor_turn_to_actor(self, self->target, 0.1f);
                }
            }
        }

        break;
    }
    default:
    {
        BattleRootParticle* particles = (BattleRootParticle*)self->ability_effect.object;

        if (particles != 0)
        {
            particles->is_finished = 1;
            self->ability_effect.object = 0;
        }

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
}
