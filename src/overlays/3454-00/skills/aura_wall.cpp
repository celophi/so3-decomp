#include "overlays/3454-00/skills/aura_wall.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/skills/albel.h"
#include "overlays/3454-00/system/battle_setup.h"

/**
 * @brief Run Albel's Aura Wall. The wall stays after the motion is over, and a new battle skill ends it.
 */
void BattleAlbelActor::update_albel_aura_wall()
{
    Battle2E29B0Object3 settings;
    BattleGeneralAttack* old_wall;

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

        old_wall = (BattleGeneralAttack*)aura_wall;

        if (old_wall != 0)
        {
            bool is_loaded =
                battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, aura_wall_pool, aura_wall_slot, aura_wall_serial);

            if (is_loaded)
            {
                battle_set_part_frame((BattlePartSet*)old_wall->part_set.parts, 300.0f);
            }

            aura_wall = 0;
            aura_wall_pool = -1;
            aura_wall_slot = -1;
            aura_wall_serial = -1;
        }

        ability_active = 1;
        has_placed_object = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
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
        settings.unk08 = 1;
        settings.unk0c = 2;
        settings.unk10 = (s32)&position;
        settings.unk18 = (s32)&rotation;
        settings.unk24 = this;
        settings.unk28 = (s32)target;
        settings.unk2c = 2;
        settings.unk30 = ability;
        settings.unk34 = 10.0f;
        BattleGeneralAttack* wall = (BattleGeneralAttack*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (wall != 0)
        {
            wall->power_rate = from_sixteenths(get_chain_bonus());
            add_attack_window((Battle3C8390Object2*)wall, 4, 30.0f, 300.0f);
            aura_wall_pool = settings.unk3a;
            aura_wall_slot = settings.unk38;
            aura_wall_serial = settings.unk3c;
        }

        aura_wall = (s32)wall;
        action_step++;
        break;
    case 1:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            action_step++;
        }

        break;
    }
}
