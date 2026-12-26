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
 */
void BattleRogerActor::stop_piercing_claw()
{
    ability_active = 0;
    void* sequencer = this->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        this->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        BattleGeneralAttack* effect = ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = ability_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->is_fading = 1;
                effect->fade_rate = 0.035714287f;
            }

            ability_effect.object = 0;
            ability_effect.pool = -1;
            ability_effect.slot = -1;
            ability_effect.serial = -1;
        }
    }
    else
    {
        ability_effect.object = 0;
    }
}

/**
 * @brief Update Piercing Claw: create an attack that follows Roger and can hit from frame 57 to 115.
 */
void BattleRogerActor::update_piercing_claw_skill()
{
    FieldVec4A start_position;
    FieldVec4A start_rotation;

    switch (action_step)
    {
    case 0:
        ability_active = 0;
        has_placed_object = 0;
        void* old_sequencer = sequencer;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            sequencer = 0;
        }

        for (s32 i = 0; i < 10; i++)
        {
            mines[i].release(0.035714287f);
        }

        end_tri_funnel();
        stop_roger_skill_effects();
        ability_active = 1;
        set_motion(find_ability_slot(this->ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        void* current_sequencer = sequencer;

        if (current_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, current_sequencer, 3);
            sequencer = 0;
        }

        BattleIndexedData* ability_data = &this->ability_data[find_ability_slot(this->ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(ability_data, 5));

        if (sequencer == 0)
        {
            battle_show_debug_text(new (59, (const char*)D_3E2F68) BattleDebugText, D_3E2F80);
        }

        BattleGeneralAttack* attack = new (62, (const char*)D_3E2F68) BattleGeneralAttack;

        if (attack != 0)
        {
            attack->target = target;
            attack->attacker = this;
            static_cast<BattleEffectOwner&>(*attack).link_owner();
            s32 ability = this->ability;
            attack->attack_kind = 2;
            attack->attack_index = ability;
            attack->model->linked = (LibEntryManager*)model;
            attack->follows_owner_position = 1;
            attack->follows_owner_rotation = 1;
            start_position = position;
            attack->position = start_position;
            start_rotation = rotation;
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
                        ability_effect.pool = 4;
                        ability_effect.slot = slot;
                        ability_effect.serial = battle_get_effect_serial((Battle243E00Object2*)effects, 4, slot);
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

        ability_effect.object = attack;
        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            void* last_sequencer = sequencer;

            if (last_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 3);
                sequencer = 0;
            }
        }

        break;
    }
}
