#include "overlays/3454-00/skills/kouryuha.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/skills/albel.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleGeneralAttack;
struct BattleIndexedData;

struct BattlePartSet;

struct Battle2E29B0Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    BattleAlbelActor* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

/**
 * @brief Run Albel's Kouryuha: one attack with nine hit windows that overlap.
 */
void BattleAlbelActor::update_albel_kouryuha()
{
    Battle2E29B0Object3 settings;

    if (g_battle->status->phase >= 6)
    {
        skill_effect.object = 0;
    }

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

        s32 aura_wall = this->aura_wall;

        if (aura_wall != 0)
        {
            bool is_loaded =
                battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, aura_wall_pool, aura_wall_slot, aura_wall_serial);

            if (is_loaded)
            {
                battle_set_part_frame((BattlePartSet*)((void*)(aura_wall + 0x1F0)), 300.0f);
            }

            this->aura_wall = 0;
            aura_wall_pool = -1;
            aura_wall_slot = -1;
            aura_wall_serial = -1;
        }

        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        loop_motion_section(6, 3, 3, 0);
        void* running_sequencer = sequencer;

        if (running_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, running_sequencer, 3);
            sequencer = 0;
        }

        void* skill_data = &ability_data[find_ability_slot(ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, 5));
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        settings.unk00 = (s32)skill_data;
        settings.unk04 = 0;
        settings.unk08 = 2;
        settings.unk0c = 1;
        settings.unk10 = (s32)&position;
        settings.unk18 = (s32)&rotation;
        settings.unk24 = this;
        settings.unk28 = (s32)target;
        settings.unk2c = 2;
        settings.unk30 = ability;
        settings.unk34 = 8.0f;
        BattleGeneralAttack* attack = (BattleGeneralAttack*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            attack->power_rate = from_sixteenths(get_chain_bonus());
            add_attack_window((Battle3C8390Object2*)attack, 8, 115.0f, 149.0f);
            add_attack_window((Battle3C8390Object2*)attack, 0x10, 136.0f, 163.0f);
            add_attack_window((Battle3C8390Object2*)attack, 8, 163.0f, 192.0f);
            add_attack_window((Battle3C8390Object2*)attack, 0x10, 176.0f, 207.0f);
            add_attack_window((Battle3C8390Object2*)attack, 8, 203.0f, 231.0f);
            add_attack_window((Battle3C8390Object2*)attack, 0x10, 215.0f, 244.0f);
            add_attack_window((Battle3C8390Object2*)attack, 4, 145.0f, 175.0f);
            add_attack_window((Battle3C8390Object2*)attack, 4, 185.0f, 220.0f);
            add_attack_window((Battle3C8390Object2*)attack, 4, 226.0f, 260.0f);
            set_all_attack_windows_resistance(attack, 0x20);
            skill_effect.pool = settings.unk3a;
            skill_effect.slot = settings.unk38;
            skill_effect.serial = settings.unk3c;
        }

        skill_effect.object = attack;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 93.0f))
        {
            turn_to_actor(target, 0.16666667f);
            action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 105.0f))
        {
            BattleGeneralAttack* running_attack = skill_effect.object;

            if (running_attack != 0)
            {
                running_attack->rotation = rotation;
            }

            action_step++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            ability_active = 0;
            skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            void* finished_sequencer = sequencer;

            if (finished_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, finished_sequencer, 3);
                sequencer = 0;
            }
        }

        break;
    }
}
