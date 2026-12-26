#include "overlays/3253-00/skills/pluto_horn.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/general_laser_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/maria.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/battle_setup.h"

class Battle2B2050Object;
struct BattleIndexedData;

/**
 * @brief Update Pluto Horn: aim, then fire 5, 7 or 10 lasers by the level of the ability. All but the first are scattered.
 * @param self Maria.
 */
void update_pluto_horn_skill(BattleMariaActor* self)
{
    s32 marker;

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

        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(&self->ability_data[find_ability_slot(self, self->ability)], 4));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (74, D_3E3CF8) BattleDebugText, D_3E3D10);
        }

        s32 level = self->get_ability_level(0x2A);

        if (level < 0)
        {
            level = -level;
        }

        switch (level)
        {
        case 0:
            self->action_counter3 = 0;
            break;
        case 3:
        case 2:
        case 1:
            self->action_counter3 = 5;
            break;
        case 7:
        case 6:
        case 5:
        case 4:
            self->action_counter3 = 7;
            break;
        default:
            self->action_counter3 = 10;
            break;
        }

        break;
    }
    case 1:
        if (!(battle_get_part_frame(&self->part_set) < 8.0f))
        {
            self->action_step++;
            self->is_aiming = 1;
            self->aim_flags = 1;
        }

        break;
    case 2:
        if (g_battle->status->phase >= 6)
        {
            self->action_step++;
            return;
        }

        self->is_aiming = 1;
        self->aim_flags = 1;

        if (get_motion_marker(&self->part_set, (float*)&marker))
        {
            self->action_step++;
            Battle2B2050Object* gun_node = (Battle2B2050Object*)self->control_joint3;
            check_node(gun_node, 133, D_3E3CF8);

            if (gun_node->unk61 == 0)
            {
                gun_node->func_slot60();
            }

            FieldVec4A gun_position;
            gun_position.x = gun_node->unk9c;
            gun_position.y = gun_node->unkac;
            gun_position.z = gun_node->unkbc;
            gun_position.w = 1.0f;
            FieldVec4A aim_direction = self->aim_direction;
            play_emitter_sound(self->sound_emitter, 0x130, 0x7F, 0);
            BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];
            FieldVec4A zero;
            clear_vector((LibVector4*)&zero);
            float yaw = battle_get_angle_between(&zero, &aim_direction, 0);
            float pitch = battle_get_angle_between(&zero, &aim_direction, 1);
            s32 laser_count = self->action_counter3;

            for (s32 i = 0; i < laser_count; i++)
            {
                BattleGeneralLaser* laser = create_laser(161, D_3E3CF8);

                if (laser != 0)
                {
                    set_effect_actors(*laser, self->target, self);
                    set_effect_attack(*laser, 2, self->ability);
                    laser->stretches = 1;
                    laser->max_length = 800.0f;
                    laser->inverse_max_length = 1.0f / 800.0f;
                    get_laser_aim(laser)->unk4 = 400.0f;
                    set_hit_flash((Battle3B4160Object*)&laser->unk290, 0x11, 0);
                    laser->step_count = 3;
                    get_laser_aim(laser)->range = 2000.0f;
                    float speed = 150.0f;
                    speed += 10.0f - 20.0f * battle_random_fraction();
                    laser->speed = speed;
                    FieldVec4A direction;

                    if (i != 0)
                    {
                        direction = aim_direction;
                        Battle2B17D0Object5 sine_cosine;
                        func_004E6CF0(yaw + 0.017453292f * (24.0f - 48.0f * battle_random_fraction()), &sine_cosine);
                        direction.x = sine_cosine.unk08;
                        direction.z = sine_cosine.unk0c;
                        direction.y = func_004E70B0(pitch + 0.017453292f * (12.0f - 24.0f * battle_random_fraction()));
                        func_004EA000(&direction);
                    }
                    else
                    {
                        direction = aim_direction;
                    }

                    laser->direction = direction;
                    laser->takes_rotation_direction = 0;
                    FieldVec4A angles;
                    clear_vector((LibVector4*)&angles);
                    func_004E9850(&angles, &direction, 0.0f);
                    func_004E8EE0(&laser->rotation, &angles);
                    FieldVec4A laser_position;
                    vu0_move_along_xyz(&laser_position, &gun_position, &direction, 60.0f);
                    laser->position = laser_position;
                    bool has_failed = 1;

                    if (laser->load((void*)battle_get_indexed_entry(data, 0), 0, 0) & 0xFF)
                    {
                        s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, laser, 1, 2);

                        if (slot >= 0)
                        {
                            has_failed = 0;
                            laser->unk290 = 2;
                            laser->unk294 = slot;
                        }
                    }

                    if (has_failed)
                    {
                        laser->destroy();
                        laser = 0;
                        FlushCache(0);
                    }
                }

                if (laser == 0)
                {
                    battle_show_debug_text(new (251, D_3E3CF8) BattleDebugText, D_3E3D30);
                }
            }

            FieldVec4A color(255.0f, 0.0f, 0.0f, 128.0f);
            create_muzzle_flash(self, &color);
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
