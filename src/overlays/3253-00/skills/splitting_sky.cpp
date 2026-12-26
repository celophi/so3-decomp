#include "overlays/3253-00/skills/splitting_sky.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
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
#include "overlays/3253-00/skills/nel.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/skills/skill_inlines.h"

/**
 * @brief Stop Splitting Sky: release its sounds, and fade the hit effect out.
 * @param self Nel.
 */
void stop_splitting_sky(BattleNelActor* self)
{
    self->ability_active = 0;
    void* sequencer = self->sequencer;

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
                effect->is_fading = 1;
                effect->fade_rate = 0.035714287f;
            }

            self->ability_effect.object = 0;
            self->ability_effect.pool = -1;
            self->ability_effect.slot = -1;
            self->ability_effect.serial = -1;
        }
    }
    else
    {
        self->ability_effect.object = 0;
    }
}

/**
 * @brief Update Splitting Sky. The hitting part of the motion repeats as long as the button is pressed again in time and the fury can be paid.
 * @param self Nel.
 */
void update_splitting_sky_skill(BattleNelActor* self)
{
    s32 marker;
    FieldVec4A start_position;
    FieldVec4A start_rotation;

    if (g_battle->status->phase >= 6)
    {
        set_motion_repeat(&self->part_set, 0);
        self->action_step = 100;
        self->ability_effect.object = 0;
    }

    switch (self->action_step)
    {
    case 0:
        stop_nel_skill_effects(self);
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        BattleSequencer* old_sequencer = self->sequencer;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->sequencer = 0;
        }

        BattleIndexedData* ability_data = &self->ability_data[find_ability_slot(self, self->ability)];
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(ability_data, 5));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (69, D_3E3290) BattleDebugText, D_3E32B0);
        }

        BattleGeneralAttack* attack = new (72, D_3E3290) BattleGeneralAttack;

        if (attack != 0)
        {
            attack->target = self->target;
            attack->unk338 = self;
            static_cast<BattleEffectOwner&>(*attack).link_owner();
            s32 ability = self->ability;
            attack->attack_kind = 2;
            attack->attack_index = ability;
            attack->follows_owner_position = 1;
            attack->follows_owner_rotation = 1;
            start_position = self->position;
            attack->position = start_position;
            start_rotation = self->rotation;
            attack->rotation = start_rotation;
            s32 shape = battle_get_indexed_entry(ability_data, 2);
            shape = battle_copy_aligned(shape, battle_get_indexed_entry(ability_data, 3) - shape);
            bool has_failed = 1;

            if (shape != 0)
            {
                if (attack->load((void*)battle_get_indexed_entry(ability_data, 0), battle_get_indexed_entry(ability_data, 1), shape, 1) & 0xFF)
                {
                    Battle243E90Object3* effects = get_effect_manager();
                    s32 slot = battle_add_effect(effects, attack, 1, 2);

                    if (slot >= 0)
                    {
                        attack->unk290 = 2;
                        attack->unk294 = slot;
                        attack->hit_interval = 25.0f;
                        has_failed = 0;
                        add_attack_window((Battle3C8390Object2*)attack, 4, 175.0f, 213.0f);
                        self->ability_effect.pool = 2;
                        self->ability_effect.slot = slot;
                        self->ability_effect.serial = battle_get_effect_serial((Battle243E00Object2*)effects, 2, slot);
                    }
                }
            }

            if (has_failed)
            {
                attack->destroy();
                attack = 0;
                FlushCache(0);
            }
        }

        if (attack == 0)
        {
            battle_show_debug_text(new (120, D_3E3290) BattleDebugText, D_3E32D0);
        }

        self->ability_effect.object = attack;
        break;
    case 1:
        if (get_motion_marker(&self->part_set, (float*)&marker))
        {
            self->action_step++;
            self->unk2f40 = 0.0f;
            set_motion_repeat(&self->part_set, 1);
            BattleGeneralAttack* looping_attack = (BattleGeneralAttack*)self->ability_effect.object;

            if (looping_attack != 0)
            {
                bool is_loaded = self->ability_effect.is_registered();

                if (is_loaded)
                {
                    set_motion_repeat(&looping_attack->part_set, 1);
                    return;
                }

                self->ability_effect.object = 0;
            }
        }

        break;
    case 2:
        if (self->action_counter2 == 0 && check_chain_input(self, 0x1A, 0, -100) != 0)
        {
            self->action_counter2 = 1;
        }

        float loop_time = self->unk2f40 + g_frame_ticks;
        self->unk2f40 = loop_time;

        if (!(loop_time < 4.0f))
        {
            self->unk2f40 = 0.0f;

            if (self->action_counter2 != 0 && pay_skill_step_fury(self, 0x1A, 0, 1) != 0)
            {
                self->action_counter2 = 0;
                return;
            }

            self->action_step++;
            set_motion_repeat(&self->part_set, 0);
            BattleGeneralAttack* ending_attack = (BattleGeneralAttack*)self->ability_effect.object;

            if (ending_attack != 0)
            {
                bool is_still_loaded = self->ability_effect.is_registered();

                if (is_still_loaded)
                {
                    set_motion_repeat(&ending_attack->part_set, 0);
                }

                self->ability_effect.object = 0;
            }

            BattleSequencer* looping_sequencer = self->sequencer;

            if (looping_sequencer != 0)
            {
                looping_sequencer->signal7 = 1;
                return;
            }
        }

        break;
    default:
        if (battle_part_is_finished(&self->part_set))
        {
            self->ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            BattleSequencer* last_sequencer = self->sequencer;

            if (last_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
