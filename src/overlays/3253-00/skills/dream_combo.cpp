#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_actions.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/skills/dream_combo_object.h"
#include "overlays/3253-00/skills/peppita.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/skills/skill_inlines.h"
#include "overlays/3454-00/battle_random.h"

class BattleGeneralAttack;
struct BattleIndexedData;

class BattleDreamComboEffect;

extern float D_3E1E70[];

/**
 * @brief Update the ability with random strikes in a row.
 *
 * Each further strike needs the button and fury. The same strike never comes twice in a row.
 *
 */
void BattlePeppitaActor::update_dream_combo_skill()
{
    float marker;
    u8 next_strike;

    switch (action_step)
    {
    case 0:
        ability_active = 1;
        set_motion(find_ability_slot(this->ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        action_counter2 = 0;
        action_counter3 = 0;
        BattleSequencer* sequencer = this->sequencer;

        release_sequencer(3);

        BattleIndexedData* record = &ability_data[find_ability_slot(this->ability)];
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(record, 7));

        if (this->sequencer == 0)
        {
            battle_show_debug_text(new (73, g_dream_combo_cpp_name) BattleDebugText, g_dream_combo_sequencer_text);
        }

        turn_to_actor(target, (float)0.5f);
        BattleDreamComboEffect* effect = new (79, g_dream_combo_cpp_name) BattleDreamComboEffect;

        if (effect != 0)
        {
            effect->set_actors(target, this);
            s32 ability = this->ability;
            effect->set_attack(2, ability);
            effect->unk458[0] = 0;
            effect->model->linked = (LibEntryManager*)model;
            effect->holder = this;
            s32 impact_animation = battle_get_indexed_entry(record, 4);
            effect->impact_model_data = battle_get_indexed_entry(record, 3);
            effect->impact_animation_data = impact_animation;
            s32 shape_data = battle_get_indexed_entry(record, 1);
            s32 copy = battle_copy_aligned(shape_data, battle_get_indexed_entry(record, 2) - shape_data);
            bool has_failed = 1;

            if (copy != 0)
            {
                if (effect->load((void*)battle_get_indexed_entry(record, 0), battle_get_indexed_entry(record, 2), copy, 1) & 0xFF)
                {
                    s32 slot;
                    BattleEffectManager* manager = g_battle->app->effects;
                    slot = manager->add(effect, 1, 4);

                    if (slot >= 0)
                    {
                        effect->pool = 4;
                        effect->slot = slot;
                        effect->hit_mode = 2;
                        ability_effect.pool = 4;
                        has_failed = 0;
                        ability_effect.slot = slot;
                        ability_effect.serial = manager->get_serial(4, slot);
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
            battle_show_debug_text(new (118, g_dream_combo_cpp_name) BattleDebugText, g_dream_combo_object_text);
        }

        ability_effect.object = (BattleGeneralAttack*)effect;
        break;
    case 1:
        if (action_counter3 == 0 && check_chain_input(0x1B, 0, -1) != 0)
        {
            action_counter3 = 1;
        }

        motion_player.get_marker(&marker);

        if (action_counter2 < (u8)marker)
        {
            motion_player.skip_movement();

            if (action_counter3 != 0 && pay_skill_step_fury(0x1B, 0, 1) != 0)
            {
                next_strike = (u8)(battle_random_scaled(4.99f)) + 1;

                if (next_strike == action_counter2)
                {
                    next_strike++;

                    if (next_strike > 5)
                    {
                        next_strike = 1;
                    }
                }

                action_counter2 = next_strike;
                action_counter3 = 0;
            }
            else
            {
                next_strike = 6;
                action_step++;
            }

            motion_player.set_frame(D_3E1E70[next_strike]);
            BattleDreamComboEffect* effect2 = (BattleDreamComboEffect*)ability_effect.object;

            if (effect2 != 0)
            {
                bool alive = g_battle->app->effects->is_loaded(ability_effect.pool, ability_effect.slot,
                                                     ability_effect.serial);

                if (alive)
                {
                    start_dream_combo_step(effect2, next_strike, D_3E1E70[next_strike]);
                }
                else
                {
                    ability_effect.object = 0;
                }
            }

            turn_to_actor(target, (float)0.2f);
        }

        break;
    default:
        if (motion_player.is_finished())
        {
            ability_active = 0;
            ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            release_sequencer(3);
        }

        break;
    }
}

/**
 * @brief Update the ability in which Peppita hits in two phases of one motion. The second phase throws the target far away.
 */
void BattlePeppitaActor::func_002C6FC0()
{
    if (g_battle->status->phase >= 6)
    {
        ability_effect.object = 0;
    }

    switch (action_step)
    {
    case 0:
        ability_active = 1;
        set_motion(find_ability_slot(this->ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        BattleSequencer* sequencer = this->sequencer;

        release_sequencer(3);

        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(&ability_data[find_ability_slot(this->ability)], 7));

        if (this->sequencer == 0)
        {
            battle_show_debug_text(new (67, g_papapa_splash_cpp_name) BattleDebugText, g_papapa_splash_sequencer_text);
        }

        BattleGeneralAttack* attack = new (71, g_papapa_splash_cpp_name) BattleGeneralAttack;

        if (attack != 0)
        {
            attack->set_actors(target, this);
            s32 ability = this->ability;
            attack->set_attack(2, ability);
            FieldVec4A position = this->position;
            attack->position = position;
            FieldVec4A rotation = this->rotation;
            attack->rotation = rotation;
            BattleIndexedData* record = &ability_data[find_ability_slot(this->ability)];
            s32 shape_source = battle_get_indexed_entry(record, 1);
            s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(record, 2) - shape_source);
            bool has_failed = 1;

            if (shape_data != 0)
            {
                if (attack->load((void*)battle_get_indexed_entry(record, 0), battle_get_indexed_entry(record, 2), shape_data, 1) & 0xFF)
                {
                    s32 slot;
                    BattleEffectManager* effects = get_effect_manager();
                    slot = effects->add(attack, 1, 2);

                    if (slot >= 0)
                    {
                        attach_child_effect((Battle3B2F80Object*)attack, 0, battle_get_indexed_entry(record, 3), battle_get_indexed_entry(record, 4));
                        attack->pool = 2;
                        has_failed = 0;
                        attack->slot = slot;
                        attack->hit_interval = 10.0f;
                        attack->add_window(4, 46.0f, 105.0f);
                        s32 window = attack->add_window(8, 101.0f, 150.0f);
                        attack->set_window_knockback_resistance(window, 0x20);
                        attack->set_window_down_chance(window, 0xFF);
                        attack->set_window_knockback(window, 50.0f, 30.0f);
                        attack->set_window_sound(window, 0x145);
                        ability_effect.pool = 2;
                        ability_effect.slot = slot;
                        ability_effect.serial = effects->get_serial(2, slot);
                    }
                }
            }

            if (has_failed)
            {
                attack->destroy();
                attack = 0;
                FlushCache(0);
            }
        }

        ability_effect.object = attack;

        if (attack == 0)
        {
            battle_show_debug_text(new (128, g_papapa_splash_cpp_name) BattleDebugText, g_papapa_splash_effect_text);
        }

        break;
    case 1:
        if (!(motion_player.get_frame() < 105.0f))
        {
            BattleGeneralAttack* effect = (BattleGeneralAttack*)ability_effect.object;

            if (effect != 0)
            {
                bool is_loaded = ability_effect.is_registered();

                if (is_loaded)
                {
                    effect->hit_interval = 5.0f;
                }
                else
                {
                    ability_effect.object = 0;
                }
            }

            action_step++;
        }

        break;
    case 2:
        if (!(motion_player.get_frame() < 150.0f))
        {
            ability_effect.object = 0;
            action_step++;
            return;
        }

        break;
    default:
        if (motion_player.is_finished())
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            release_sequencer(3);
        }

        break;
    }
}
