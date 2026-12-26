#include "overlays/3253-00/skills/fugasumi.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/nel.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/skills/skill_inlines.h"

/** @brief Update the poison cloud: it can hit from tick 56 to 140, and is released after its last particle. */
void BattleFugasumiEffect::update()
{
    u8 pause_mask = effect_pause_mask;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, pause_mask) || status->phase >= 9)
    {
        return;
    }

    BattleEffect::update();
    ((BattleEffectOwner*)(&pool))->update_effect_shape_lines();
    u8 step = state;
    float time = timer;

    switch (step)
    {
    case 0:
        if (!(time < 56.0f))
        {
            hit_interval = 30.0f;
            state = 1;
        }

        break;
    case 1:
        if (((BattleActor*)this->target)->owner != 0)
        {
            FieldVec4A center = position;
            test_effect_hit((Battle3B5870Object*)&pool, &center, 0xF, 4);
        }

        if (!(time < 140.0f))
        {
            state = 2;
        }

        break;
    case 2:
        if (battle_part_is_finished(&part_set))
        {
            state = 3;
        }

        break;
    case 3:
        if (!((BattleEffectOwner*)(&pool))->has_live_particles())
        {
            static_cast<BattleEffectOwner&>(*this).release();
        }

        break;
    }

    time += g_frame_ticks;
    timer = time;
}

/** @brief Destroy the object. */
BattleFugasumiEffect::~BattleFugasumiEffect()
{
}

/**
 * @brief Stop Fugasumi: release its sounds and end the cloud if it can still hit.
 */
void BattleNelActor::stop_fugasumi()
{
    ability_active = 0;
    void* sequencer = this->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        this->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        BattleFugasumiEffect* effect = (BattleFugasumiEffect*)ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = ability_effect.is_registered();

            if (is_loaded && effect->state <= 1)
            {
                effect->advances_motion = 0;
                stop_effect_emitters(&effect->pool);
                effect->state = 3;
            }

            ability_effect.object = 0;
            ability_effect.pool = -1;
            ability_effect.slot = -1;
            ability_effect.serial = -1;
        }
    }
    else
    {
        ability_effect.object = 0;
    }
}

/**
 * @brief Update Fugasumi: create the cloud at Nel's place and wait for the end of the motion.
 */
void BattleNelActor::update_fugasumi_skill()
{
    FieldVec4A start_position;
    FieldVec4A start_rotation;

    switch (action_step)
    {
    case 0:
        stop_nel_skill_effects();
        ability_active = 1;
        set_motion(find_ability_slot(this->ability) * 8 + 0xB8, 0.0f, 0, 0);
        void* old_sequencer = sequencer;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            sequencer = 0;
        }

        BattleIndexedData* ability_data = &this->ability_data[find_ability_slot(this->ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(ability_data, 5));

        if (sequencer == 0)
        {
            battle_show_debug_text(new (57, D_3E34C8) BattleDebugText, D_3E34E0);
        }

        BattleFugasumiEffect* effect = new (60, D_3E34C8) BattleFugasumiEffect;

        if (effect != 0)
        {
            effect->target = target;
            effect->attacker = this;
            static_cast<BattleEffectOwner&>(*effect).link_owner();
            s32 ability = this->ability;
            effect->attack_kind = 2;
            effect->attack_index = ability;
            effect->unk458[0] = 0;
            start_position = position;
            effect->position = start_position;
            start_rotation = *(FieldVec4A*)&sound_emitter->orientation;
            effect->rotation = start_rotation;
            s32 shape_source = battle_get_indexed_entry(ability_data, 2);
            s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(ability_data, 3) - shape_source);
            bool has_failed = 1;

            if (shape_data != 0)
            {
                if (effect->load((void*)battle_get_indexed_entry(ability_data, 0), battle_get_indexed_entry(ability_data, 1), shape_data, 1) & 0xFF)
                {
                    Battle243E90Object3* effects = get_effect_manager();
                    s32 effect_slot = battle_add_effect(effects, effect, 1, 2);

                    if (effect_slot >= 0)
                    {
                        has_failed = 0;
                        effect->hit_mode = 2;
                        effect->pool = 2;
                        effect->slot = effect_slot;
                        ability_effect.pool = 2;
                        ability_effect.slot = effect_slot;
                        ability_effect.serial = battle_get_effect_serial((Battle243E00Object2*)effects, 2, effect_slot);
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

        if (effect == 0)
        {
            battle_show_debug_text(new (105, D_3E34C8) BattleDebugText, D_3E3500);
        }

        ability_effect.object = effect;
        action_step++;
        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            void* last_sequencer = sequencer;

            if (last_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 3);
                sequencer = 0;
            }
        }

        break;
    }
}
