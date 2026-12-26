#include "overlays/3253-00/skills/piercing_claw.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/skills/roger.h"
#include "overlays/3253-00/skills/star_fall.h"
#include "overlays/3253-00/skills/tri_funnel.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/skills/skill_inlines.h"

/**
 * @brief Stop Piercing Claw: release its sounds and fade the hit effect out.
 * @param self Roger.
 */
void stop_piercing_claw(BattleRogerActor* self)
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
        BattleGeneralAttack* effect = self->ability_effect.object;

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
 * @brief Update Piercing Claw: create an attack that follows Roger and can hit from frame 57 to 115.
 * @param self Roger.
 */
void update_piercing_claw_skill(BattleRogerActor* self)
{
    FieldVec4A start_position;
    FieldVec4A start_rotation;

    switch (self->action_step)
    {
    case 0:
        self->ability_active = 0;
        self->has_placed_object = 0;
        void* old_sequencer = self->sequencer;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->sequencer = 0;
        }

        for (s32 i = 0; i < 10; i++)
        {
            self->mines[i].release(0.035714287f);
        }

        end_tri_funnel(self);
        stop_roger_skill_effects(self);
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        void* current_sequencer = self->sequencer;

        if (current_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, current_sequencer, 3);
            self->sequencer = 0;
        }

        BattleIndexedData* ability_data = &self->ability_data[find_ability_slot(self, self->ability)];
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(ability_data, 5));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (59, (const char*)D_3E2F68) BattleDebugText, D_3E2F80);
        }

        BattleGeneralAttack* attack = new (62, (const char*)D_3E2F68) BattleGeneralAttack;

        if (attack != 0)
        {
            attack->target = self->target;
            attack->attacker = self;
            static_cast<BattleEffectOwner&>(*attack).link_owner();
            s32 ability = self->ability;
            attack->attack_kind = 2;
            attack->attack_index = ability;
            attack->model->linked = (LibEntryManager*)self->model;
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
                    s32 slot = battle_add_effect(effects, attack, 1, 4);

                    if (slot >= 0)
                    {
                        attack->pool = 4;
                        attack->slot = slot;
                        attack->hit_interval = 25.0f;
                        has_failed = 0;
                        add_attack_window((Battle3C8390Object2*)attack, 4, 57.0f, 115.0f);
                        self->ability_effect.pool = 4;
                        self->ability_effect.slot = slot;
                        self->ability_effect.serial = battle_get_effect_serial((Battle243E00Object2*)effects, 4, slot);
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
            battle_show_debug_text(new (111, (const char*)D_3E2F68) BattleDebugText, D_3E2F98);
        }

        self->ability_effect.object = attack;
        break;
    default:
        if (battle_part_is_finished(&self->part_set))
        {
            self->ability_active = 0;
            self->ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* last_sequencer = self->sequencer;

            if (last_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
