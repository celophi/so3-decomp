#include "overlays/3454-00/skills/explosion_skill.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/magic_manager.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/skills/sophia.h"
#include "overlays/3454-00/system/battle_setup.h"

struct BattleIndexedData;

struct BattleIndexedDataBlock;

struct Battle2E8B00Object
{
    BattleIndexedDataBlock* unk00;
};

struct Battle2E8B00Object3
{
    u8 unk00[0x8];
};

/**
 * @brief Run Sophia's cast of Explosion. The spell starts in the middle of the motion.
 */
void BattleSophiaActor::update_sophia_explosion()
{
    Battle2E8B00Object3 resource;

    switch (action_step)
    {
    case 0:
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        Battle2E8B00Object* skill_data = (Battle2E8B00Object*)((s32)this + find_ability_slot(ability) * 8 + 0xDA4);
        set_indexed_data((CachedDescriptorF2520*)&resource, skill_data->unk00);
        set_indexed_data((CachedDescriptorF2520*)&resource, (BattleIndexedDataBlock*)battle_get_indexed_entry((BattleIndexedData*)&resource, 0));
        void* old_sequencer = (void*)(s32)sequencer;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            sequencer = 0;
        }

        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)&resource, 3));
        return;
    case 1:
        if (battle_get_part_frame(&part_set) < 110.0f)
        {
            return;
        }

        action_step++;
        start_magic_on_target(g_battle->app->magic, ability, this, (s32)target,
                              (void*)*(s32*)((u8*)this + 8 * find_ability_slot(ability) + 0xDA4), 0);
        return;
    default:
        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            void* finished_sequencer = (void*)(s32)sequencer;

            if (finished_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, finished_sequencer, 3);
                sequencer = 0;
            }
        }

        break;
    }
}
