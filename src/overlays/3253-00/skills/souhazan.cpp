#include "overlays/3253-00/skills/souhazan.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/skills/albel.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/battle_setup.h"

/**
 * @brief Run Albel's Souhazan: two slashes, turning to the target before the second.
 * @param self Actor to work on.
 */
void update_albel_souhazan(BattleAlbelActor* self)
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
            battle_show_debug_text(new (77, D_3E4908) BattleDebugText, D_3E4920);
        }

        BattleGeneralAttack* attack = new (81, D_3E4908) BattleGeneralAttack;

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
                    attack->hit_interval = 14.0f;
                    has_failed = 0;
                    s32 first_window = add_attack_window(attack, 4, 29.0f, 42.0f);
                    s32 second_window = add_attack_window(attack, 4, 49.0f, 57.0f);
                    set_attack_window_knockback_resistance(get_attack_windows(attack), first_window, 0x20);
                    set_attack_window_knockback_resistance(get_attack_windows(attack), second_window, 0x20);
                    set_attack_window_knockback(get_attack_windows(attack), second_window, 60.0f, 10.0f);
                    set_attack_window_sound(get_attack_windows(attack), second_window, 0x13C);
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
            battle_show_debug_text(new (138, D_3E4908) BattleDebugText, D_3E4940);
        }

        break;
    }
    case 1:
        if (!(battle_get_part_frame(&self->part_set) < 49.0f))
        {
            battle_actor_turn_to_actor(self, self->target, 0.050000004f);
            self->action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame(&self->part_set) < 52.0f))
        {
            self->action_step++;
            BattleGeneralAttack* attack = self->skill_effect.object;

            if (attack != 0)
            {
                bool is_loaded = self->skill_effect.is_registered();

                if (is_loaded)
                {
                    FieldVec4A position;
                    FieldVec4A direction;
                    func_004E7600(&self->rotation, &direction);
                    vu0_move_against_xyz(&position, &self->position, &direction, 267.563f);
                    attack->position = position;
                    const FieldVec4A* rotation = &self->rotation;
                    attack->rotation = *rotation;
                }

                self->skill_effect.object = 0;
            }
        }

        break;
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
