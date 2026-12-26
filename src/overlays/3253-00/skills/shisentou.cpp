#include "overlays/3253-00/skills/shisentou.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_sequencer.h"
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

/**
 * @brief Stop the hits and the emitters of the shock wave. It is released once its particles are gone.
 */
void BattleShisentouEffect::fade_out_shisentou()
{
    if (fade_timer == 0.0f)
    {
        is_ending = 1;
        stop_effect_emitters(&pool);
        advances_motion = 0;
    }

    fade_timer += g_frame_ticks;
}

/** @brief Find the node the hits are tested at. */
void BattleShisentouEffect::on_model_created()
{
    hit_node = (LibTransform*)func_4A0B70((u32)model, D_3E3390);
}

/** @brief Update the shock wave: it can hit from tick 39 to 69, and is released after its last particle. */
void BattleShisentouEffect::update()
{
    FieldVec4A hit_position;
    u8 pause_mask = effect_pause_mask;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, pause_mask) || status->phase >= 9)
    {
        return;
    }

    BattleEffect::update();
    ((BattleEffectOwner*)(&pool))->update_effect_shape_lines();

    if (!battle_part_is_finished(&part_set) && is_ending == 0)
    {
        float time = timer;

        if (39.0f <= time && time <= 69.0f && ((BattleActor*)this->target)->owner != 0)
        {
            LibTransform* node = this->hit_node;

            if (node != 0)
            {
                if (!node->matrix_ready)
                {
                    node->update_transform_matrix();
                }

                LibTransform* hit_node = this->hit_node;
                hit_position.x = hit_node->transform.m[0][3];
                hit_position.y = hit_node->transform.m[1][3];
                hit_position.z = hit_node->transform.m[2][3];
                hit_position.w = 1.0f;
            }
            else
            {
                hit_position = position;
            }

            test_effect_hit((Battle3B5870Object*)&pool, &hit_position, 0xF, 4);
        }

        time += g_frame_ticks;
        timer = time;
        return;
    }

    if (!((BattleEffectOwner*)(&pool))->has_live_particles())
    {
        is_finished = 1;
        static_cast<BattleEffectOwner&>(*this).release();
    }
}

/** @brief Destroy the object. */
BattleShisentouEffect::~BattleShisentouEffect()
{
}

/**
 * @brief Stop Shisentou: release its sounds and end the shock wave.
 */
void BattleNelActor::stop_shisentou()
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
        BattleShisentouEffect* effect = (BattleShisentouEffect*)ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = ability_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->is_ending = 1;
                stop_effect_emitters(&effect->pool);
                effect->advances_motion = 0;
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
 * @brief Update Shisentou: create the shock wave at Nel's place and wait for the end of the motion.
 */
void BattleNelActor::update_shisentou_skill()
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
            battle_show_debug_text(new (57, D_3E33A0) BattleDebugText, D_3E33B0);
        }

        BattleShisentouEffect* effect = new (60, D_3E33A0) BattleShisentouEffect;

        if (effect != 0)
        {
            effect->target = target;
            effect->attacker = this;
            static_cast<BattleEffectOwner&>(*effect).link_owner();
            s32 ability = this->ability;
            effect->attack_kind = 2;
            effect->attack_index = ability;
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
                        effect->hit_mode = 2;
                        effect->pool = 2;
                        effect->slot = effect_slot;
                        has_failed = 0;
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
            battle_show_debug_text(new (104, D_3E33A0) BattleDebugText, D_3E33D0);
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
