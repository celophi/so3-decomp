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
 * @param self Actor to work on.
 */
void update_sophia_explosion(BattleSophiaActor* self)
{
    switch (self->action_step)
    {
    case 0:
    {
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        BattleIndexedData* skill_data = &self->ability_data[find_ability_slot(self, self->ability)];
        BattleIndexedData data;
        set_indexed_data((CachedDescriptorF2520*)&data, skill_data->block);
        set_indexed_data((CachedDescriptorF2520*)&data, (BattleIndexedDataBlock*)battle_get_indexed_entry(&data, 0));

        if (self->sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
            self->sequencer = 0;
        }

        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(&data, 3));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (67, D_3E49A0) BattleDebugText, D_3E49C0);
        }

        break;
    }
    case 1:
        if (!(battle_get_part_frame(&self->part_set) < 110.0f))
        {
            self->action_step++;
            BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];
            start_magic_on_target(g_battle->app->magic, self->ability, self, (s32)self->target, data->block, 0);
        }

        break;
    default:
        if (battle_part_is_finished(&self->part_set))
        {
            self->ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);

            if (self->sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
