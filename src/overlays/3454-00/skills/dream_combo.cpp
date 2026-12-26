#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/dream_combo_object.h"
#include "overlays/3454-00/skills/peppita.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleGeneralAttack;
struct BattleIndexedData;

class BattleDreamComboEffect;

extern float D_3E04C0[];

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
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        action_counter2 = 0;
        action_counter3 = 0;
        release_sequencer(3);

        void* record = &ability_data[find_ability_slot(ability)];
        sequencer = (BattleSequencer*)((int)battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)record, (s32)7)));
        turn_to_actor(target, (float)0.5f);
        BattleDreamComboEffect* new_effect = new (0) BattleDreamComboEffect;
        BattleDreamComboEffect* effect = new_effect;

        if (effect != 0)
        {
            effect->set_actors(target, this);
            s32 index = ability;
            effect->set_attack(2, index);
            effect->unk458[0] = 0;
            effect->model->linked = (LibEntryManager*)model;
            effect->holder = (s32)this;
            effect->position = position;
            effect->rotation = rotation;
            s32 impact_animation = battle_get_indexed_entry((BattleIndexedData*)record, (s32)4);
            effect->impact_model_data = battle_get_indexed_entry((BattleIndexedData*)record, (s32)3);
            effect->impact_animation_data = impact_animation;
            s32 shape_data = battle_get_indexed_entry((BattleIndexedData*)record, (s32)1);
            s32 copy = battle_copy_aligned(shape_data, battle_get_indexed_entry((BattleIndexedData*)record, (s32)2) - shape_data);
            bool has_failed = 1;

            if (copy != 0)
            {
                if (effect->load((void*)(battle_get_indexed_entry((BattleIndexedData*)record, (s32)0)),
                                        battle_get_indexed_entry((BattleIndexedData*)record, (s32)2), copy, 1) &
                    0xFF)
                {
                    s32 slot;
                    BattleEffectManager* manager = g_battle->app->effects;
                    slot = manager->add(effect, 1, 4);

                    if (slot >= 0)
                    {
                        effect->power_rate = from_sixteenths(get_chain_bonus());
                        effect->shape_follows_node = 1;
                        effect->shape_node = (void*)lib_find_named_entry(effect->model, (const char*)D_3E06E0);
                        effect->pool = 4;
                        effect->slot = slot;
                        effect->hit_mode = 2;
                        ability_effect.pool = 4;
                        has_failed = 0;
                        ability_effect.slot = slot;
                        ability_effect.serial = manager->get_serial((s32)4, slot);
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

        ability_effect.object = (BattleEffect*)effect;
        break;
    case 1:
        if (action_counter3 == 0 && check_chain_input((s32)0x1B, (s32)0, -1) != 0)
        {
            action_counter3 = 1;
        }

        get_motion_marker(&part_set, &marker);

        if (action_counter2 < (u8)marker)
        {
            skip_motion_movement(&part_set);
            u8 is_controlled = func_003AC860();
            bool goes_on = 0;

            if (is_controlled != 0)
            {
                if (action_counter3 != 0 && pay_skill_step_fury((s32)0x1B, (s32)0, (s32)1) != 0)
                {
                    goes_on = 1;
                }
            }
            else if ((action_counter3 != 0 || resident_random_fraction() <= 0.35f) && pay_skill_step_fury((s32)0x1B, (s32)0, (s32)1) != 0)
            {
                goes_on = 1;
            }

            if (goes_on)
            {
                next_strike = (u8)(4.99f * resident_random_fraction()) + 1;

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

            battle_set_part_frame(&part_set, D_3E04C0[next_strike]);
            BattleDreamComboEffect* effect2 = (BattleDreamComboEffect*)ability_effect.object;

            if (effect2 != 0)
            {
                bool alive = ability_effect.is_registered();

                if (alive)
                {
                    start_dream_combo_step((BattleDreamComboEffect*)effect2, next_strike, D_3E04C0[next_strike]);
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

/**
 * @brief Update the ability in which Peppita hits in two phases of one motion. The second phase throws the target far away.
 */
void BattlePeppitaActor::func_002BEFF0()
{
    if (g_battle->status->phase >= 6)
    {
        ability_effect.object = 0;
    }

    switch (action_step)
    {
    case 0:
    {
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        BattleSequencer* sequencer = this->sequencer;

        release_sequencer(3);

        BattleIndexedData* record = &ability_data[find_ability_slot(ability)];
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(record, 7));
        BattleAttackSettings settings;
        settings.data = record;
        settings.model_entry = 0;
        settings.animation_entry = 2;
        settings.shape_entry = 1;
        settings.position = &position;
        settings.rotation = &rotation;
        settings.attacker = this;
        settings.target = target;
        settings.attack_kind = 2;
        settings.attack_index = ability;
        settings.hit_interval = 10.0f;
        BattleGeneralAttack* attack = create_attack_from_settings(&settings);

        if (attack != 0)
        {
            attack->power_rate = from_sixteenths(get_chain_bonus());
            attach_child_effect((Battle3B2F80Object*)attack, 0, battle_get_indexed_entry(record, 3),
                                battle_get_indexed_entry(record, 4));
            attack->add_window(4, 46.0f, 105.0f);
            s32 window = attack->add_window(8, 101.0f, 150.0f);
            attack->set_window_knockback_resistance(window, 0x20);
            attack->set_window_down_chance(window, 0xFF);
            attack->set_window_knockback(window, 50.0f, 30.0f);
            attack->set_window_sound(window, 0x177);
            ability_effect.pool = settings.pool;
            ability_effect.slot = settings.slot;
            ability_effect.serial = settings.serial;
        }

        ability_effect.object = attack;
        break;
    }
    case 1:
        if (!(battle_get_part_frame(&part_set) < 105.0f))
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
        if (!(battle_get_part_frame(&part_set) < 150.0f))
        {
            ability_effect.object = 0;
            action_step++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            release_sequencer(3);
        }

        break;
    }
}
