#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/fairy_arts_object.h"
#include "overlays/3454-00/system/battle_setup.h"

struct BattleIndexedData;

class BattleFairyArtsEffect;

/** @brief Update the ability that calls a fairy to attack. */
void BattlePeppitaActor::update_fairy_arts_skill()
{
    switch (action_step)
    {
    case 0:
        ability_active = 1;
        set_motion(find_ability_slot(this->ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        release_sequencer(3);

        this->sequencer = battle_start_sequencer(
            this, (void*)battle_get_indexed_entry((BattleIndexedData*)(&ability_data[find_ability_slot(this->ability)]), 5));
        BattleFairyArtsEffect* new_effect = new (0) BattleFairyArtsEffect;
        BattleFairyArtsEffect* effect = new_effect;

        if (effect != 0)
        {
            effect->set_actors(target, this);
            s32 ability = this->ability;
            effect->set_attack(2, ability);
            FieldVec4A position = this->position;
            effect->position = position;
            FieldVec4A rotation = this->rotation;
            effect->rotation = rotation;
            void* record = &ability_data[find_ability_slot(this->ability)];
            s32 source = battle_get_indexed_entry((BattleIndexedData*)record, 2);
            s32 copy = battle_copy_aligned(source, battle_get_indexed_entry((BattleIndexedData*)record, 3) - source);
            bool has_failed = 1;

            if (copy != 0)
            {
                if (effect->load((void*)battle_get_indexed_entry((BattleIndexedData*)record, 0), battle_get_indexed_entry((BattleIndexedData*)record, 1), copy,
                                        1) &
                    0xFF)
                {
                    s32 slot;
                    BattleEffectManager* manager = g_battle->app->effects;
                    slot = manager->add(effect, 1, 2);

                    if (slot >= 0)
                    {
                        float chain_rate = from_sixteenths(get_chain_bonus());
                        has_failed = 0;
                        effect->power_rate = chain_rate;
                        effect->hit_mode = 2;
                        effect->pool = 2;
                        effect->slot = slot;
                        ability_effect.pool = 2;
                        ability_effect.slot = slot;
                        ability_effect.serial = manager->get_serial(2, slot);
                    }
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        ability_effect.object = effect;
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
