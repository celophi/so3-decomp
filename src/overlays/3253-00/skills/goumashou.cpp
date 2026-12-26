#include "overlays/3253-00/skills/goumashou.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/skills/albel.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/battle_setup.h"

struct BattleIndexedData;

extern const AlbelSlashStep D_3E1CD0[];

float func_004E7600(void* object0, void* object1);

/**
 * @brief Run Albel's Goumashou: one attack with four hit windows, turning to the target twice.
 * @param self Actor to work on.
 */
void update_albel_goumashou(BattleAlbelActor* self)
{
    if (g_battle->status->phase >= 6)
    {
        self->skill_effect.object = 0;
    }

    switch (self->action_step)
    {
    case 0:
    {
        prepare_albel_skill(self);
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;

        if (self->sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
            self->sequencer = 0;
        }

        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(&self->ability_data[find_ability_slot(self, self->ability)], 5));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (80, D_3E4430) BattleDebugText, D_3E4440);
        }

        BattleGeneralAttack* attack = new (84, D_3E4430) BattleGeneralAttack;

        if (attack != 0)
        {
            set_effect_actors(*attack, self->target, self);
            set_effect_attack(*attack, 2, self->ability);
            attack->model->linked = self->model;
            FieldVec4A position = self->position;
            attack->position = position;
            FieldVec4A rotation = self->rotation;
            attack->rotation = rotation;
            BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];
            s32 shape_source = battle_get_indexed_entry(data, 1);
            s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(data, 2) - shape_source);
            bool has_failed = 1;

            if (shape_data != 0 && attack->load((void*)battle_get_indexed_entry(data, 0), battle_get_indexed_entry(data, 2), shape_data, 1) & 0xFF)
            {
                void* manager = g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)manager, attack, 1, 4);

                if (slot >= 0)
                {
                    attack->unk290 = 4;
                    attack->unk294 = slot;
                    attack->hit_interval = 15.0f;
                    has_failed = 0;
                    s32 first_window = add_attack_window(attack, 4, 52.0f, 58.0f);
                    s32 second_window = add_attack_window(attack, 4, 69.0f, 75.0f);
                    s32 third_window = add_attack_window(attack, 8, 92.0f, 101.0f);
                    s32 last_window = add_attack_window(attack, 8, 114.0f, 124.0f);
                    set_all_attack_windows_resistance((Battle3C8150Object2*)attack, 0x20);
                    set_attack_window_knockback(get_attack_windows(attack), first_window, 60.0f, 0.0f);
                    set_attack_window_knockback(get_attack_windows(attack), second_window, 60.0f, 0.0f);
                    set_attack_window_knockback(get_attack_windows(attack), third_window, 52.0f, 20.0f);
                    set_attack_window_down_chance(get_attack_windows(attack), third_window, 0xFF);
                    set_attack_window_knockback(get_attack_windows(attack), last_window, 60.0f, 25.0f);
                    set_attack_window_down_chance(get_attack_windows(attack), last_window, 0xFF);
                    self->skill_effect.pool = 4;
                    self->skill_effect.slot = slot;
                    self->skill_effect.serial = battle_get_effect_serial((Battle243E00Object2*)manager, 4, slot);
                }
            }

            if (has_failed)
            {
                attack->destroy();
                attack = 0;
                FlushCache(0);
            }
        }

        self->skill_effect.object = attack;

        if (attack == 0)
        {
            battle_show_debug_text(new (149, D_3E4430) BattleDebugText, D_3E4460);
        }

        break;
    }
    case 1:
    case 3:
    {
        const AlbelSlashStep* turn = &D_3E1CD0[self->action_step >> 1];

        if (!(battle_get_part_frame(&self->part_set) < turn->turn_frame))
        {
            battle_actor_turn_to_actor(self, self->target, turn->turn_rate);
            self->action_step++;
        }

        break;
    }
    case 2:
    case 4:
    {
        s32 index = (self->action_step - 1) >> 1;
        const AlbelSlashStep* move = &D_3E1CD0[index];

        if (!(battle_get_part_frame(&self->part_set) < move->move_frame))
        {
            BattleGeneralAttack* attack = self->skill_effect.object;

            if (attack != 0)
            {
                FieldVec4A heading;
                func_004E7600(&self->rotation, &heading);
                vu0_move_against_xyz(&attack->position, &self->position, &heading, move->distance);
                const FieldVec4A* rotation = &self->rotation;
                attack->rotation = *rotation;

                if (index == 0)
                {
                    attack->hit_interval = 4.0f;
                }
                else
                {
                    attack->hit_interval = 15.0f;
                }
            }

            self->action_step++;

            if (self->action_step >= 5)
            {
                self->skill_effect.object = 0;
            }
        }

        break;
    }
    default:
    {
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
