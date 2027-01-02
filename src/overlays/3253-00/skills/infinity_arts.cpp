#include "overlays/3454-00/battle_flight.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/skills/cliff.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/Init.h"
#include "overlays/lib/vector.h"

/**
 * @brief Stop Infinity Arts early and fade out its attack.
 */
void BattleCliffActor::stop_cliff_infinity_arts()
{
    ability_active = 0;
    release_sequencer(3);

    if (g_battle->status->phase <= 5)
    {
        BattleEffect* effect = (BattleEffect*)skill_effect.object;

        if (effect != 0)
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
        }
    }
    else
    {
        skill_effect.object = 0;
    }
}

struct BattleIndexedData;

/** When Infinity Arts turns Cliff to the target, and when it puts the attack back in front of him. */
struct InfinityArtsMove
{
    float turn_frame;
    float turn_angle;
    float place_frame;
    float distance;
};

extern InfinityArtsMove D_3E1CF0[];

/**
 * @brief Run Cliff's Infinity Arts: ten hits, turning to the target and moving the attack along between them.
 */
void BattleCliffActor::update_cliff_infinity_arts()
{
    s32 step = action_step;

    switch (step)
    {
    case 0:
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;

        release_sequencer(3);

        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(&ability_data[find_ability_slot(ability)], 5));

        if (sequencer == 0)
        {
            battle_show_debug_text(new (82, g_infinity_arts_cpp_name) BattleDebugText, g_infinity_arts_sequencer_text);
        }

        BattleGeneralAttack* effect = new (84, g_infinity_arts_cpp_name) BattleGeneralAttack;

        if (effect != 0)
        {
            effect->set_actors(target, this);
            effect->set_attack(2, ability);
            FieldVec4A position = this->position;
            effect->position = position;
            FieldVec4A rotation = this->rotation;
            effect->rotation = rotation;
            effect->emitter_count = 10;
            BattleIndexedData* data = &ability_data[find_ability_slot(ability)];
            s32 shape_source = battle_get_indexed_entry(data, 1);
            s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(data, 2) - shape_source);
            bool has_failed = 1;

            if (shape_data != 0 && effect->load((void*)battle_get_indexed_entry(data, 0), battle_get_indexed_entry(data, 2), shape_data, 1) & 0xFF)
            {
                BattleEffectManager* manager = g_battle->app->effects;
                s32 slot = manager->add(effect, 1, 2);

                if (slot >= 0)
                {
                    effect->pool = 2;
                    effect->slot = slot;
                    has_failed = 0;
                    effect->shape_follows_node = 1;
                    effect->shape_node = (LibTransform*)lib_find_named_entry(effect->model, g_adummy05_text);
                    effect->hit_interval = 12.0f;
                    effect->add_window(4, 21.0f, 28.0f);
                    s32 second_window = effect->add_window(4, 54.0f, 70.0f);
                    s32 third_window = effect->add_window(4, 94.0f, 100.0f);
                    s32 fourth_window = effect->add_window(4, 114.0f, 118.0f);
                    s32 fifth_window = effect->add_window(4, 131.0f, 134.0f);
                    s32 sixth_window = effect->add_window(4, 158.0f, 162.0f);
                    s32 seventh_window = effect->add_window(4, 175.0f, 180.0f);
                    s32 eighth_window = effect->add_window(4, 204.0f, 213.0f);
                    s32 ninth_window = effect->add_window(4, 234.0f, 242.0f);
                    s32 last_window = effect->add_window(4, 264.0f, 270.0f);
                    effect->set_all_windows_resistance(0x20);
                    effect->set_windows_down_chance(third_window, last_window, 0xFF);
                    effect->set_window_knockback(second_window, 30.0f, 0.0f);
                    effect->set_window_knockback(third_window, 24.0f, 38.0f);
                    effect->set_window_sound(third_window, 0x137);
                    effect->set_window_knockback(fourth_window, 22.0f, 30.0f);
                    effect->set_window_knockback(fifth_window, 26.0f, 32.0f);
                    effect->set_window_knockback(sixth_window, 26.0f, 25.0f);
                    effect->set_window_knockback(seventh_window, 26.0f, 35.0f);
                    effect->set_window_knockback(eighth_window, 35.0f, 45.0f);
                    effect->set_window_sound(eighth_window, 0x137);
                    effect->set_window_knockback(ninth_window, 30.0f, 0.0f);
                    effect->set_window_knockback(last_window, 20.0f, 90.0f);
                    effect->set_window_sound(last_window, 0x137);
                    skill_effect.pool = 2;
                    skill_effect.slot = slot;
                    skill_effect.serial = manager->get_serial(2, slot);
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
            battle_show_debug_text(new (167, g_infinity_arts_cpp_name) BattleDebugText, g_infinity_arts_effect_text);
        }

        break;
    case 1:
    case 3:
    case 5:
    case 7:
    case 9:
    case 11:
    case 13:
    {
        const InfinityArtsMove* move = &D_3E1CF0[step >> 1];

        if (!(motion_player.get_frame() < move->turn_frame))
        {
            turn_to_actor(target, move->turn_angle);
            action_step++;
        }

        break;
    }
    case 2:
    case 4:
    case 6:
    case 8:
    case 10:
    case 12:
    case 14:
    {
        const InfinityArtsMove* move = &D_3E1CF0[(step - 1) >> 1];

        if (!(motion_player.get_frame() < move->place_frame))
        {
            BattleEffect* effect = skill_effect.object;

            if (effect != 0)
            {
                FieldVec4A direction;
                ((FieldVec4B*)&this->rotation)->lib_quaternion_inverse_z_direction(&direction);
                vu0_move_against_xyz(&effect->position, &this->position, &direction, move->distance);
                const FieldVec4A* rotation = &this->rotation;
                effect->rotation = *rotation;
            }

            action_step++;
        }

        break;
    }
    default:
        if (motion_player.is_finished())
        {
            ability_active = 0;
            skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);

            release_sequencer(3);
        }

        break;
    }
}
