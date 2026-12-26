#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/battle_magic_manager.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/skills/sophia.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleEffect;
struct BattleIndexedData;

/**
 * @brief Run Sophia's cast of Meteor Swarm. Her motion loops until the spell is finished.
 */
void BattleSophiaActor::update_sophia_meteor_swarm()
{
    s32 marker;

    switch (action_step)
    {
    case 0:
    {
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        BattleSequencer* sequencer = this->sequencer;

        release_sequencer(3);

        BattleIndexedData* skill_data = &ability_data[find_ability_slot(ability)];
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(skill_data, 5));
        BattleEffectSettings settings;
        settings.data = skill_data;
        settings.model_entry = 3;
        settings.animation_entry = 4;
        settings.position = &position;
        settings.rotation = &rotation;
        settings.parent = model;
        settings.attacker = this;
        settings.target = this;
        BattleEffect* effect = create_effect_from_settings(&settings);

        if (effect != 0)
        {
            skill_effect[0].pool = settings.pool;
            skill_effect[0].slot = settings.slot;
            skill_effect[0].serial = settings.serial;
        }

        skill_effect[0].object = (BattleEffect*)effect;
        break;
    }
    case 1:
        if (!(battle_get_part_frame(&part_set) < 458.0f))
        {
            s32 started_slot = g_battle->app->magic->start_on_target(ability, this, target,
                                                     (void*)*(s32*)((u8*)this + 8 * find_ability_slot(ability) + 0xDA4), 0);

            if (started_slot >= 0)
            {
                action_counter2 = started_slot;
            }
            else
            {
                action_counter2 = 0xFF;
            }

            action_step++;
            skill_effect[0].object = 0;
        }

        break;
    case 2:
        if (get_motion_marker(&part_set, (float*)&marker))
        {
            set_motion_repeat(&part_set, 1);
            action_step++;
            return;
        }

        break;
    case 3:
        s32 magic_slot = action_counter2;

        if (magic_slot != 0xFF)
        {
            if (g_battle->app->magic->is_slot_finished(magic_slot) != 0)
            {
                g_battle->app->magic->release_slot(magic_slot);
                set_motion_repeat(&part_set, 0);
                action_step++;
                return;
            }
        }
        else
        {
            set_motion_repeat(&part_set, 0);
            action_step++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
        }

        break;
    }
}
