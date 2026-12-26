#include "overlays/3454-00/skills/frozen_dagger.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/skills/frozen_dagger_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"

struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

/**
 * @brief Update the ability that throws four frozen daggers.
 * @param self Peppita.
 */
void update_frozen_dagger_skill(BattlePeppitaActor* self)
{
    switch (self->action_step)
    {
    case 0:
        void* item = (void*)(s32)self->sequencer;

        if (item != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, item, 3);
            self->sequencer = 0;
        }

        void* record = &self->ability_data[((BattlePlayerActor*)self)->find_ability_slot(self->ability)];
        self->sequencer = (BattleSequencer*)((s32)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)record, 0xB)));
        BattleFrozenDaggers* new_effect = new (0) BattleFrozenDaggers;

        if (new_effect != 0)
        {
            item = g_battle->app->effects;
            s32 slot = battle_add_effect((Battle243E90Object3*)item, new_effect, 1, 2);

            if (slot >= 0)
            {
                new_effect->unk8c = from_sixteenths(self->get_chain_bonus());
                new_effect->pool = 2;
                new_effect->slot = slot;
                s32 target = (s32)self->target;
                new_effect->unk28 = (BattlePeppitaActor*)self;
                new_effect->unk2c = target;
                new_effect->unk30 = (BattleIndexedData*)((s32)record);
                new_effect->create();
                self->ability_effect.pool = 2;
                self->ability_effect.slot = slot;
                self->ability_effect.serial = battle_get_effect_serial((Battle243E00Object2*)item, 2, slot);
            }
            else
            {
                if (new_effect != 0)
                {
                    new_effect->destroy();
                    new_effect = 0;
                }

                FlushCache(0);
            }
        }

        self->ability_effect.object = (BattleEffect*)((BattleFrozenDaggers*)new_effect);
        self->ability_active = 1;
        self->set_motion(((BattlePlayerActor*)self)->find_ability_slot(self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)&self->part_set))
        {
            self->ability_active = 0;
            self->ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* sequencer = (void*)(s32)self->sequencer;

            if (sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
