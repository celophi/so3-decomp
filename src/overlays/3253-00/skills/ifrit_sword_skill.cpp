#include "overlays/3253-00/skills/ifrit_sword_skill.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/magic_manager.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/skills/sophia.h"
#include "overlays/3253-00/system/battle_setup.h"

struct BattleIndexedData;

struct BattleIndexedDataBlock;

struct Battle2E8CB0Object3
{
    u8 unk00[0x8];
};

/**
 * @brief Run Sophia's cast of Efreet. The spell starts together with the motion.
 */
void BattleSophiaActor::update_sophia_efreet()
{
    Battle2E8CB0Object3 resource;

    switch (action_step)
    {
    case 0:
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        BattleIndexedData* skill_data = &ability_data[find_ability_slot(ability)];
        void* resource_block = (void*)(s32)skill_data->block;
        set_indexed_data((CachedDescriptorF2520*)&resource, (BattleIndexedDataBlock*)resource_block);
        set_indexed_data((CachedDescriptorF2520*)&resource, (BattleIndexedDataBlock*)battle_get_indexed_entry((BattleIndexedData*)&resource, 0));
        void* old_sequencer = sequencer;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            sequencer = 0;
        }

        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)&resource, 5));

        if (sequencer == 0)
        {
            battle_show_debug_text(new (63, D_3E49E0) BattleDebugText, D_3E4A00);
        }

        start_magic_on_target(g_battle->app->magic, ability, this, (s32)target, resource_block, 0);
        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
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
