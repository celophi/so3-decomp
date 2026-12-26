#include "overlays/3454-00/skills/meteor_swarm_skill.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/magic_manager.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/skills/sophia.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleEffect;
struct BattleIndexedData;

struct BattleIndexedDataBlock;

struct Battle2E86C0Object2
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    BattleSophiaActor* unk20;
    BattleSophiaActor* unk24;
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0xB];
};

/**
 * @brief Run Sophia's cast of Meteor Swarm. Her motion loops until the spell is finished.
 */
void BattleSophiaActor::update_sophia_meteor_swarm()
{
    s32 marker;
    Battle2E86C0Object2 settings;

    switch (action_step)
    {
    case 0:
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        void* sequencer = this->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            this->sequencer = 0;
        }

        void* skill_data = (void*)((s32)this + find_ability_slot(ability) * 8 + 0xDA4);
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, 5));
        settings.unk1c = 0;
        settings.unk18 = 0;
        settings.unk10 = 0;
        settings.unk14 = 0;
        settings.unk00 = (s32)skill_data;
        settings.unk04 = 3;
        settings.unk08 = 4;
        settings.unk0c = (s32)&position;
        settings.unk30 = 0;
        settings.unk14 = (s32)&rotation;
        settings.unk18 = (s32)model;
        settings.unk20 = this;
        settings.unk24 = this;
        s32 effect = (s32)create_effect_from_settings((Battle3AC3F0Object5*)&settings);

        if (effect != 0)
        {
            skill_effect[0].pool = settings.unk2a;
            skill_effect[0].slot = settings.unk28;
            skill_effect[0].serial = settings.unk2c;
        }

        skill_effect[0].object = (BattleEffect*)effect;
        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 458.0f))
        {
            s32 started_slot = start_magic_on_target(g_battle->app->magic, ability, this, (s32)target,
                                                     (void*)*(s32*)((u8*)this + 8 * find_ability_slot(ability) + 0xDA4), 0);

            if (started_slot >= 0)
            {
                action_counter2 = started_slot;
            }
            else
            {
                action_counter2 = 0xFF;
            }

            action_step++;
            skill_effect[0].object = 0;
        }

        break;
    case 2:
        if (get_motion_marker(&part_set, (float*)&marker))
        {
            set_motion_repeat(&part_set, 1);
            action_step++;
            return;
        }

        break;
    case 3:
        void* magic_slot = (void*)action_counter2;

        if ((s32)magic_slot != 0xFF)
        {
            if (is_magic_slot_finished((s32)g_battle->app->magic, magic_slot) != 0)
            {
                release_magic_slot((BattleMagicManager*)g_battle->app->magic, (s32)magic_slot);
                set_motion_repeat(&part_set, 0);
                action_step++;
                return;
            }
        }
        else
        {
            set_motion_repeat(&part_set, 0);
            action_step++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
        }

        break;
    }
}
