#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3454-00/battle_magic_manager.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/skills/sophia.h"
#include "overlays/3253-00/system/battle_setup.h"

struct BattleIndexedData;

struct BattleIndexedDataBlock;

/**
 * @brief Run Sophia's cast of Efreet. The spell starts together with the motion.
 */
void BattleSophiaActor::update_sophia_efreet()
{
    BattleIndexedData resource;

    switch (action_step)
    {
    case 0:
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        BattleIndexedData* skill_data = &ability_data[find_ability_slot(ability)];
        void* resource_block = (void*)(s32)skill_data->block;
        set_indexed_data(&resource, (BattleIndexedDataBlock*)resource_block);
        set_indexed_data(&resource, (BattleIndexedDataBlock*)battle_get_indexed_entry(&resource, 0));
        release_sequencer(3);

        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(&resource, 5));

        if (sequencer == 0)
        {
            battle_show_debug_text(new (63, g_ifrit_sword_skill_cpp_name) BattleDebugText, g_ifrit_sword_skill_sequencer_text);
        }

        g_battle->app->magic->start_on_target(ability, this, target, resource_block, 0);
        break;
    default:
        if (motion_player.is_finished())
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            release_sequencer(3);
        }

        break;
    }
}
