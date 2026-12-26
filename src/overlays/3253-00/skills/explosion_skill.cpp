#include "overlays/3253-00/skills/explosion_skill.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/magic_manager.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/skills/sophia.h"
#include "overlays/3253-00/system/battle_setup.h"

struct BattleIndexedData;

struct BattleIndexedDataBlock;

/**
 * @brief Run Sophia's cast of Explosion. The spell starts in the middle of the motion.
 */
void BattleSophiaActor::update_sophia_explosion()
{
    switch (action_step)
    {
    case 0:
    {
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        BattleIndexedData* skill_data = &ability_data[find_ability_slot(ability)];
        BattleIndexedData data;
        set_indexed_data((CachedDescriptorF2520*)&data, skill_data->block);
        set_indexed_data((CachedDescriptorF2520*)&data, (BattleIndexedDataBlock*)battle_get_indexed_entry(&data, 0));

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            sequencer = 0;
        }

        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(&data, 3));

        if (sequencer == 0)
        {
            battle_show_debug_text(new (67, D_3E49A0) BattleDebugText, D_3E49C0);
        }

        break;
    }
    case 1:
        if (!(battle_get_part_frame(&part_set) < 110.0f))
        {
            action_step++;
            BattleIndexedData* data = &ability_data[find_ability_slot(ability)];
            start_magic_on_target(g_battle->app->magic, ability, this, (s32)target, data->block, 0);
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);

            if (sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                sequencer = 0;
            }
        }

        break;
    }
}
