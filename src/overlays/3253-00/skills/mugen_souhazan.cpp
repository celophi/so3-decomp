#include "overlays/3253-00/skills/mugen_souhazan.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_actions.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/skills/albel.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/battle_setup.h"

class BattleGeneralAttack;
struct BattleIndexedData;

extern const AlbelSlashStep D_3E1C70[];

float func_004E7600(void* object0, void* object1);

/**
 * @brief Replace the running sequencer with the one of the next pair of slashes.
 * @param self Actor to work on.
 * @param entry Entry of the skill data that holds the new sequence.
 */
static inline void start_souhazan_section(BattleAlbelActor* self, s32 entry)
{
    if (self->sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 20);
        self->sequencer = 0;
    }

    self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(&self->ability_data[find_ability_slot(self, self->ability)], entry));
}

/**
 * @brief Run Albel's Mugen Souhazan. Two pairs of slashes follow each other for as long as the player chains it.
 * @param self Actor to work on.
 */
void update_albel_mugen_souhazan(BattleAlbelActor* self)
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
        self->action_step = 1;

        if (self->sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
            self->sequencer = 0;
        }

        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(&self->ability_data[find_ability_slot(self, self->ability)], 5));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (107, D_3E4870) BattleDebugText, D_3E4890);
        }

        BattleGeneralAttack* attack = new (111, D_3E4870) BattleGeneralAttack;

        if (attack != 0)
        {
            set_effect_actors(*attack, self->target, self);
            set_effect_attack(*attack, 2, self->ability);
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
                s32 slot = battle_add_effect((Battle243E90Object3*)manager, attack, 1, 2);

                if (slot >= 0)
                {
                    attack->unk290 = 2;
                    attack->unk294 = slot;
                    attack->hit_interval = 12.0f;
                    has_failed = 0;
                    add_attack_window(attack, 4, 63.0f, 73.0f);
                    s32 second_window = add_attack_window(attack, 8, 83.0f, 90.0f);
                    add_attack_window(attack, 16, 109.0f, 116.0f);
                    s32 last_window = add_attack_window(attack, 32, 129.0f, 135.0f);
                    attack->unk460[2 * 0x24 + 0x22] = 0;
                    attack->unk460[3 * 0x24 + 0x22] = 0;
                    set_all_attack_windows_resistance((Battle3C8150Object2*)attack, 0x20);
                    set_attack_window_sound(get_attack_windows(attack), second_window, 0x13C);
                    set_attack_window_knockback(get_attack_windows(attack), second_window, 35.0f, 16.0f);
                    set_attack_window_sound(get_attack_windows(attack), last_window, 0x13C);
                    set_attack_window_knockback(get_attack_windows(attack), last_window, 35.0f, 16.0f);
                    self->skill_effect.pool = 2;
                    self->skill_effect.slot = slot;
                    self->skill_effect.serial = battle_get_effect_serial((Battle243E00Object2*)manager, 2, slot);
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
            battle_show_debug_text(new (174, D_3E4870) BattleDebugText, D_3E48B0);
        }

        break;
    }
    case 1:
    {
        if (self->action_counter2 == 0 && check_chain_input(self, 0x1A, 0, -1) != 0)
        {
            self->action_counter2 = 1;
        }

        s32 marker;

        if (get_motion_marker(&self->part_set, (float*)&marker))
        {
            self->action_step = 6;
            set_motion_hold(&self->part_set, 1);
            start_souhazan_section(self, 6);
        }

        break;
    }
    case 2:
        if (self->action_counter2 == 0 && check_chain_input(self, 0x1A, 0, -1) != 0)
        {
            self->action_counter2 = 1;
        }

        if (is_motion_held(&self->part_set) != 0)
        {
            BattleGeneralAttack* attack = self->skill_effect.object;

            if (attack != 0)
            {
                bool is_loaded = self->skill_effect.is_registered();

                if (!is_loaded)
                {
                    self->skill_effect.object = 0;
                    attack = 0;
                }
            }

            bool has_ended = 1;

            if (g_battle->status->phase < 6 && self->action_counter2 != 0 && pay_skill_step_fury(self, 0x1A, 0, 1) != 0)
            {
                battle_set_part_frame(&self->part_set, 93.0f);

                if (attack != 0)
                {
                    battle_set_part_frame(&attack->part_set, 93.0f);
                    enable_attack_window(attack, 2);
                    enable_attack_window(attack, 3);
                }

                self->action_step = 8;
                self->action_counter2 = 0;
                has_ended = 0;
                start_souhazan_section(self, 7);
            }

            if (has_ended)
            {
                battle_set_part_frame(&self->part_set, 190.0f);

                if (attack != 0)
                {
                    battle_set_part_frame(&attack->part_set, 190.0f);
                }

                self->skill_effect.object = 0;
                self->action_step = 5;
            }

            resume_motion(&self->part_set);
        }

        break;
    case 3:
        if (self->action_counter2 == 0 && check_chain_input(self, 0x1A, 0, -1) != 0)
        {
            self->action_counter2 = 1;
        }

        if (is_motion_held(&self->part_set) != 0)
        {
            BattleGeneralAttack* attack = self->skill_effect.object;

            if (attack != 0)
            {
                bool is_loaded = self->skill_effect.is_registered();

                if (!is_loaded)
                {
                    self->skill_effect.object = 0;
                    attack = 0;
                }
            }

            bool has_ended = 1;

            if (g_battle->status->phase < 6 && self->action_counter2 != 0 && pay_skill_step_fury(self, 0x1A, 0, 1) != 0)
            {
                skip_motion_movement(&self->part_set);
                battle_set_part_frame(&self->part_set, 55.0f);

                if (attack != 0)
                {
                    battle_set_part_frame(&attack->part_set, 55.0f);
                    enable_attack_window(attack, 0);
                    enable_attack_window(attack, 1);
                    FieldVec4A heading;
                    func_004E7600(&self->rotation, &heading);
                    vu0_move_against_xyz(&attack->position, &self->position, &heading, 38.701f);
                    const FieldVec4A* rotation = &self->rotation;
                    attack->rotation = *rotation;
                }

                self->action_step = 6;
                self->action_counter2 = 0;
                has_ended = 0;
                start_souhazan_section(self, 6);
            }

            if (has_ended)
            {
                battle_set_part_frame(&self->part_set, 142.0f);

                if (attack != 0)
                {
                    battle_set_part_frame(&attack->part_set, 190.0f);
                }

                self->skill_effect.object = 0;
                self->action_step = 4;
            }

            resume_motion(&self->part_set);
        }

        break;
    case 4:
        if (is_motion_held(&self->part_set) != 0)
        {
            self->ability_active = 0;
            set_motion_hold(&self->part_set, 0);
            resume_motion(&self->part_set);
            battle_actor_set_state((Battle2A0720Object4*)self, 0);

            if (self->sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    case 5:
        if (battle_part_is_finished(&self->part_set))
        {
            self->ability_active = 0;
            set_motion_hold(&self->part_set, 0);
            resume_motion(&self->part_set);
            battle_actor_set_state((Battle2A0720Object4*)self, 0);

            if (self->sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    case 6:
    case 7:
    case 8:
    case 9:
    {
        const AlbelSlashStep* turn = &D_3E1C70[self->action_step - 6];

        if (!(battle_get_part_frame(&self->part_set) < turn->turn_frame))
        {
            battle_actor_turn_to_actor(self, self->target, turn->turn_rate);
            self->action_step += 4;
        }

        break;
    }
    case 10:
    case 11:
    case 12:
    case 13:
    {
        const AlbelSlashStep* move = &D_3E1C70[self->action_step - 10];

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
            }

            if (self->action_step == 11)
            {
                self->action_step = 2;
            }
            else if (self->action_step == 13)
            {
                self->action_step = 3;
            }
            else
            {
                self->action_step -= 3;
            }
        }

        break;
    }
    }
}
