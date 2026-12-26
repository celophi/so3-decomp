#include "overlays/3253-00/skills/current_knuckle.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/skills/cliff.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/battle_setup.h"

struct BattleIndexedData;

float func_004E7600(void* object0, void* object1);

/**
 * @brief Stop Current Knuckle early. The attack only fades if its last punch has not come yet.
 */
void BattleCliffActor::stop_cliff_current_knuckle()
{
    ability_active = 0;
    void* sequencer = (void*)(s32)this->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        this->sequencer = 0;
    }

    BattleEffect* effect = (BattleEffect*)skill_effect.object;

    if (effect != 0)
    {
        if (battle_get_part_frame(&part_set) < 77.0f)
        {
            bool is_loaded = skill_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->is_fading = 1;
                effect->fade_rate = 0.035714287f;
            }

            skill_effect.object = 0;
            skill_effect.pool = -1;
            skill_effect.slot = -1;
            skill_effect.serial = -1;
            return;
        }

        skill_effect.object = 0;
    }
}

/**
 * @brief Run Cliff's Current Knuckle: three punches, turning to the target before the second and the third.
 */
void BattleCliffActor::update_cliff_current_knuckle()
{
    switch (action_step)
    {
    case 0:
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        skill_effect.object = 0;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            sequencer = 0;
        }

        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(&ability_data[find_ability_slot(ability)], 5));

        if (sequencer == 0)
        {
            battle_show_debug_text(new (74, D_3E3F50) BattleDebugText, D_3E3F70);
        }

        break;
    case 1:
    {
        action_step++;
        BattleGeneralAttack* effect = new (81, D_3E3F50) BattleGeneralAttack;

        if (effect != 0)
        {
            set_effect_actors(*effect, target, this);
            set_effect_attack(*effect, 2, ability);
            FieldVec4A position = this->position;
            effect->position = position;
            FieldVec4A rotation = this->rotation;
            effect->rotation = rotation;
            effect->emitter_count = 7;
            effect->model->linked = model;
            BattleIndexedData* data = &ability_data[find_ability_slot(ability)];
            s32 shape_source = battle_get_indexed_entry(data, 2);
            s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(data, 3) - shape_source);
            bool has_failed = 1;

            if (shape_data != 0 && effect->load((void*)battle_get_indexed_entry(data, 0), battle_get_indexed_entry(data, 1), shape_data, 1) & 0xFF)
            {
                void* manager = g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 4);

                if (slot >= 0)
                {
                    effect->pool = 4;
                    effect->slot = slot;
                    has_failed = 0;
                    effect->shape_follows_node = 1;
                    effect->shape_node = lib_find_named_entry(effect->model, D_3E3E58);
                    effect->hit_interval = 15.0f;
                    s32 first_window = add_attack_window(effect, 4, 19.0f, 30.0f);
                    s32 second_window = add_attack_window(effect, 4, 44.0f, 52.0f);
                    s32 last_window = add_attack_window(effect, 4, 77.0f, 85.0f);
                    set_attack_window_knockback_resistance(get_attack_windows(effect), first_window, 0x20);
                    set_attack_window_knockback_resistance(get_attack_windows(effect), second_window, 0x20);
                    set_attack_window_knockback(get_attack_windows(effect), last_window, 60.0f, 25.0f);
                    set_attack_window_knockback_resistance(get_attack_windows(effect), last_window, 0x20);
                    set_attack_window_down_chance(get_attack_windows(effect), last_window, 0xFF);
                    skill_effect.pool = 4;
                    skill_effect.slot = slot;
                    skill_effect.serial = battle_get_effect_serial((Battle243E00Object2*)manager, 4, slot);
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

        if (effect == 0)
        {
            battle_show_debug_text(new (143, D_3E3F50) BattleDebugText, D_3E3F90);
        }

        break;
    }
    case 2:
        if (!(battle_get_part_frame(&part_set) < 33.0f))
        {
            turn_to_actor(target, 0.050000004f);
            action_step++;
        }

        break;
    case 3:
        if (!(battle_get_part_frame(&part_set) < 36.0f))
        {
            action_step++;
            BattleEffect* effect = skill_effect.object;

            if (effect != 0)
            {
                bool is_loaded = skill_effect.is_registered();

                if (is_loaded)
                {
                    FieldVec4A position;
                    FieldVec4A direction;
                    func_004E7600(&this->rotation, &direction);
                    vu0_move_against_xyz(&position, &this->position, &direction, 360.277f);
                    const FieldVec4A* rotation = &this->rotation;
                    effect->position = position;
                    effect->rotation = *rotation;
                }
                else
                {
                    skill_effect.object = 0;
                }
            }
        }

        break;
    case 4:
        if (!(battle_get_part_frame(&part_set) < 68.0f))
        {
            turn_to_actor(target, 0.083333336f);
            action_step++;
        }

        break;
    case 5:
        if (!(battle_get_part_frame(&part_set) < 73.0f))
        {
            action_step++;
            BattleEffect* effect = skill_effect.object;

            if (effect != 0)
            {
                bool is_loaded = skill_effect.is_registered();

                if (is_loaded)
                {
                    FieldVec4A position;
                    FieldVec4A direction;
                    func_004E7600(&this->rotation, &direction);
                    vu0_move_against_xyz(&position, &this->position, &direction, 442.233f);
                    const FieldVec4A* rotation = &this->rotation;
                    effect->position = position;
                    effect->rotation = *rotation;
                }
                else
                {
                    skill_effect.object = 0;
                }
            }
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);

            if (sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                sequencer = 0;
            }
        }

        break;
    }
}
