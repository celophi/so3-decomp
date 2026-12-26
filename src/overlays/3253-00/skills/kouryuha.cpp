#include "overlays/3253-00/skills/kouryuha.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/skills/albel.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/battle_setup.h"

class BattleGeneralAttack;
struct BattleIndexedData;

/**
 * @brief Run Albel's Kouryuha: one attack with nine hit windows that overlap.
 * @param self Actor to work on.
 */
void update_albel_kouryuha(BattleAlbelActor* self)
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
        loop_motion_section(self, 6, 3, 3, 0);

        if (self->sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
            self->sequencer = 0;
        }

        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(&self->ability_data[find_ability_slot(self, self->ability)], 5));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (74, D_3E4478) BattleDebugText, D_3E4490);
        }

        BattleGeneralAttack* attack = new (78, D_3E4478) BattleGeneralAttack;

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
            void* shape_or_effects = (void*)battle_copy_aligned(shape_source, battle_get_indexed_entry(data, 2) - shape_source);
            bool has_failed = 1;

            if (shape_or_effects != 0 && attack->load((void*)battle_get_indexed_entry(data, 0), battle_get_indexed_entry(data, 2), (s32)shape_or_effects, 1) & 0xFF)
            {
                shape_or_effects = g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)shape_or_effects, attack, 1, 2);

                if (slot >= 0)
                {
                    attack->unk290 = 2;
                    attack->unk294 = slot;
                    attack->hit_interval = 8.0f;
                    has_failed = 0;
                    add_attack_window(attack, 8, 115.0f, 149.0f);
                    add_attack_window(attack, 16, 136.0f, 163.0f);
                    add_attack_window(attack, 8, 163.0f, 192.0f);
                    add_attack_window(attack, 16, 176.0f, 207.0f);
                    add_attack_window(attack, 8, 203.0f, 231.0f);
                    add_attack_window(attack, 16, 215.0f, 244.0f);
                    add_attack_window(attack, 4, 145.0f, 175.0f);
                    add_attack_window(attack, 4, 185.0f, 220.0f);
                    add_attack_window(attack, 4, 226.0f, 260.0f);
                    set_all_attack_windows_resistance((Battle3C8150Object2*)attack, 0x20);
                    self->skill_effect.pool = 2;
                    self->skill_effect.slot = slot;
                    self->skill_effect.serial = battle_get_effect_serial((Battle243E00Object2*)shape_or_effects, 2, slot);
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
            battle_show_debug_text(new (138, D_3E4478) BattleDebugText, D_3E44B0);
        }

        break;
    }
    case 1:
        if (!(battle_get_part_frame(&self->part_set) < 93.0f))
        {
            battle_actor_turn_to_actor(self, self->target, 0.16666667f);
            self->action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame(&self->part_set) < 105.0f))
        {
            BattleGeneralAttack* attack = self->skill_effect.object;

            if (attack != 0)
            {
                attack->rotation = self->rotation;
            }

            self->action_step++;
        }

        break;
    default:
    {
        if (battle_part_is_finished(&self->part_set))
        {
            self->ability_active = 0;
            self->skill_effect.object = 0;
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
