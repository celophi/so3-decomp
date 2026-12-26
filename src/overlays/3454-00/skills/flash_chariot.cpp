#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/cliff.h"
#include "overlays/3454-00/skills/flash_chariot_object.h"
#include "overlays/3454-00/system/battle_setup.h"

/**
 * @brief Stop Flash Chariot early and fade out its attack.
 */
void BattleCliffActor::stop_cliff_flash_chariot()
{
    ability_active = 0;
    release_sequencer(3);

    if (g_battle->status->phase <= 5)
    {
        BattleEffect* effect = skill_effect.object;

        if (effect != 0)
        {
            bool is_loaded = skill_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->is_fading = 1;
                effect->fade_rate = 0.035714287f;
            }

            skill_effect.clear();
        }
    }
    else
    {
        skill_effect.object = 0;
    }
}

struct BattleIndexedData;

class BattleFlashChariotEffect;

/** @brief Run Cliff's Flash Chariot: one attack with a long window of fast punches and two single ones. */
void BattleCliffActor::update_cliff_flash_chariot()
{
    FieldVec4A position;
    FieldVec4A rotation;

    switch (action_step)
    {
    case 0:
        ability_active = 1;
        set_motion(find_ability_slot(this->ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        release_sequencer(3);

        void* skill_data = &ability_data[find_ability_slot(this->ability)];
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, 5));
        BattleFlashChariotEffect* new_effect = new (0) BattleFlashChariotEffect;
        BattleFlashChariotEffect* effect = new_effect;

        if (effect != 0)
        {
            effect->set_actors((void*)target, this);
            s32 ability = this->ability;
            effect->set_attack(2, ability);
            effect->model->linked = model;
            effect->emitter_count = 6;
            effect->position = position = this->position;
            effect->rotation = rotation = this->rotation;
            effect->end_sequence = battle_get_indexed_entry((BattleIndexedData*)skill_data, 6);
            s32 shape_start = battle_get_indexed_entry((BattleIndexedData*)skill_data, 2);
            s32 shape_data = battle_copy_aligned(shape_start, battle_get_indexed_entry((BattleIndexedData*)skill_data, 3) - shape_start);
            bool has_failed = 1;

            if (shape_data != 0)
            {
                if (effect->load((void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, 0),
                                        battle_get_indexed_entry((BattleIndexedData*)skill_data, 1), shape_data, 1) &
                    0xFF)
                {
                    s32 slot;
                    BattleEffectManager* effects = g_battle->app->effects;
                    slot = effects->add(effect, 1, 4);

                    if (slot >= 0)
                    {
                        effect->power_rate = from_sixteenths(get_chain_bonus());
                        effect->pool = 4;
                        effect->slot = slot;
                        effect->shape_follows_node = 1;
                        has_failed = 0;
                        effect->shape_node = (void*)lib_find_named_entry(effect->model, (const char*)D_3E0B60);
                        effect->hit_interval = 8.0f;
                        effect->add_window(4, 18.0f, 165.0f);
                        effect->add_window(4, 184.0f, 190.0f);
                        effect->add_window(4, 225.0f, 230.0f);
                        skill_effect.pool = 4;
                        skill_effect.slot = slot;
                        skill_effect.serial = effects->get_serial(4, slot);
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

        skill_effect.object = effect;
        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 166.0f))
        {
            BattleSequencer* sequencer = this->sequencer;

            if (sequencer != 0)
            {
                sequencer->signals[7] = 1;
            }

            action_step++;
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            release_sequencer(3);
        }

        break;
    }
}
