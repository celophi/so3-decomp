#include "overlays/3454-00/skills/mirage_aerial_raid.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/aerial_raid.h"
#include "overlays/3454-00/skills/mirage.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleAerialRaidEffect;

/**
 * @brief Stop Aerial Raid early and fade out its attack.
 */
void BattleMirageActor::stop_mirage_aerial_raid()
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

struct Battle2EE2E0Object4
{
    u8 unk00[0x6];
    u16 unk06;
};

/** @brief Run Mirage's Aerial Raid. Chaining the skill chooses the other ending. An actor that no player controls takes one by chance. */
void BattleMirageActor::update_aerial_raid()
{
    s32 marker;
    FieldVec4A position;
    FieldVec4A rotation;
    Battle2EE2E0Object4* hit_data;
    u8 phase;

    switch (action_step)
    {
    case 0:
        ability_active = 1;
        set_motion(find_ability_slot((s32)this->ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step = 1;
        BattleSequencer* old_sequencer = sequencer;

        if (old_sequencer != 0)
        {
            g_battle->app->sequencers->schedule_release(old_sequencer, 3);
            sequencer = 0;
        }

        sequencer = battle_start_sequencer(
            this, (void*)battle_get_indexed_entry(&ability_data[find_ability_slot((s32)this->ability)],
                                                  (s32)5));
        BattleAerialRaidEffect* new_effect = new (0) BattleAerialRaidEffect;
        BattleAerialRaidEffect* effect = new_effect;

        if (effect != 0)
        {
            effect->set_actors((void*)target, this);
            s32 ability = this->ability;
            effect->set_attack(2, ability);
            effect->emitter_count = 6;
            effect->position = position = this->position;
            effect->rotation = rotation = this->rotation;
            BattleIndexedData* skill_data = &this->ability_data[find_ability_slot((s32)this->ability)];
            s32 shape_start = battle_get_indexed_entry(skill_data, (s32)1);
            s32 shape_data = battle_copy_aligned(shape_start, battle_get_indexed_entry(skill_data, (s32)2) - shape_start);
            bool has_failed = 1;

            if (shape_data != 0)
            {
                u8 is_model_loaded = effect->load((void*)battle_get_indexed_entry(skill_data, (s32)0),
                                                         battle_get_indexed_entry(skill_data, (s32)2), shape_data, 1);

                if (is_model_loaded)
                {
                    s32 slot;
                    BattleEffectManager* effects = g_battle->app->effects;
                    slot = effects->add(effect, 1, 2);

                    if (slot >= 0)
                    {
                        effect->power_rate = from_sixteenths(get_chain_bonus());
                        effect->pool = 2;
                        effect->slot = slot;
                        effect->shape_follows_node = 1;
                        has_failed = 0;
                        effect->shape_node = (void*)lib_find_named_entry((const LibEntryManager*)effect->model, g_adummy05_text);
                        effect->hit_interval = 50.0f;
                        effect->add_window(4, 69.0f, 77.0f);
                        effect->add_window(4, 183.0f, 202.0f);
                        effect->set_windows_enabled(0);
                        skill_effect.pool = 2;
                        skill_effect.slot = slot;
                        skill_effect.serial = effects->get_serial((s32)2, slot);
                    }
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
                FlushCache(0);
            }
        }

        skill_effect.object = effect;
        break;
    case 1:
        if (action_counter2 == 0 && check_chain_input((s32)0x16, (s32)0, -1) != 0)
        {
            action_counter2 = 1;
        }

        if (!motion_player.get_marker((float*)&marker))
        {
            return;
        }

        BattleSequencer* running_sequencer = sequencer;

        if (running_sequencer != 0)
        {
            g_battle->app->sequencers->schedule_release(running_sequencer, 3);
            sequencer = 0;
        }

        s32 is_controlled = func_003AC860() & 0xFF;
        BattleActionData* attack_data = action_data[22];

        if ((is_controlled != 0 && action_counter2 == 0) || (is_controlled == 0 && (resident_next_random_word() & 0xFF) <= 0xBF))
        {
            action_step = 2;
            motion_player.set_hold((u8)1);
            hit_data = (Battle2EE2E0Object4*)((s32)attack_data + 0x20);
            phase = 10;
            resident_sound_play_at(g_sound, 0x210, sound_emitter, 0, 0, 0x7F, 0);
        }
        else
        {
            action_step = 4;
            motion_player.set_frame((float)155.0f);
            hit_data = (Battle2EE2E0Object4*)((s32)attack_data + 40);
            phase = 20;
        }

        BattleAerialRaidEffect* running_effect = (BattleAerialRaidEffect*)skill_effect.object;

        if (running_effect != 0)
        {
            bool is_loaded = g_battle->app->effects->is_loaded((s32)skill_effect.pool, (s32)skill_effect.slot, skill_effect.serial);

            if (is_loaded)
            {
                running_effect->power = hit_data->unk06;
                ((BattleAerialRaidEffect*)running_effect)->start_aerial_raid_ending(phase, 200.09f);
                return;
            }

            skill_effect.object = 0;
            return;
        }

        break;
    case 2:
        if (!(motion_player.get_frame() < 76.0f))
        {
            resident_sound_play_at(g_sound, 0x1B7, sound_emitter, 0, 0, 100, 0);
            action_step = 3;
            return;
        }

        break;
    case 3:
        if (motion_player.is_held() != 0)
        {
            ability_active = 0;
            skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            BattleSequencer* finished_sequencer = sequencer;

            if (finished_sequencer != 0)
            {
                g_battle->app->sequencers->schedule_release(finished_sequencer, 3);
                sequencer = 0;
                return;
            }
        }

        break;
    case 4:
        if (!(motion_player.get_frame() < 175.0f))
        {
            resident_sound_play_at(g_sound, 440, sound_emitter, 0, 0, 0x7F, 0);
            action_step = 5;
            return;
        }

        break;
    default:
        if (motion_player.is_finished())
        {
            ability_active = 0;
            skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            BattleSequencer* ended_sequencer = sequencer;

            if (ended_sequencer != 0)
            {
                g_battle->app->sequencers->schedule_release(ended_sequencer, 3);
                sequencer = 0;
            }
        }

        break;
    }
}
