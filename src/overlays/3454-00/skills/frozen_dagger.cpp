#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/skills/frozen_dagger_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"

struct BattleIndexedData;

/** @brief Update the ability that throws four frozen daggers. */
void BattlePeppitaActor::update_frozen_dagger_skill()
{
    switch (action_step)
    {
    case 0:
        release_sequencer(3);

        void* record = &ability_data[find_ability_slot(ability)];
        sequencer = (BattleSequencer*)((s32)battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)record, 0xB)));
        BattleFrozenDaggers* new_effect = new (0) BattleFrozenDaggers;

        if (new_effect != 0)
        {
            s32 slot;
            BattleEffectManager* effects = g_battle->app->effects;
            slot = effects->add(new_effect, 1, 2);

            if (slot >= 0)
            {
                new_effect->unk8c = from_sixteenths(get_chain_bonus());
                new_effect->pool = 2;
                new_effect->slot = slot;
                s32 target = (s32)this->target;
                new_effect->unk28 = this;
                new_effect->unk2c = target;
                new_effect->unk30 = (BattleIndexedData*)((s32)record);
                new_effect->create();
                ability_effect.pool = 2;
                ability_effect.slot = slot;
                ability_effect.serial = effects->get_serial(2, slot);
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

        ability_effect.object = (BattleEffect*)((BattleFrozenDaggers*)new_effect);
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            release_sequencer(3);
        }

        break;
    }
}
