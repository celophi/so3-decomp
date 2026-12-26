#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/skills/cliff.h"
#include "overlays/3454-00/system/battle_setup.h"

/**
 * @brief Stop Infinity Arts early and fade out its attack.
 */
void BattleCliffActor::stop_cliff_infinity_arts()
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

extern Battle2B2050Object2 D_3E0340[];

/** @brief Run Cliff's Infinity Arts: ten hits, turning to the target and moving the attack along between them. */
void BattleCliffActor::update_cliff_infinity_arts()
{
    u8 step = action_step;

    switch (step)
    {
    case 0:
    {
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        release_sequencer(3);

        BattleIndexedData* skill_data = &ability_data[find_ability_slot(ability)];
        sequencer = (BattleSequencer*)((int)battle_start_sequencer(this, (void*)battle_get_indexed_entry(skill_data, (s32)5)));
        BattleAttackSettings settings;
        settings.data = skill_data;
        settings.model_entry = 0;
        settings.animation_entry = 2;
        settings.shape_entry = 1;
        settings.position = &position;
        settings.rotation = &rotation;
        settings.emitter_count = 10;
        settings.attacker = this;
        settings.target = target;
        settings.attack_kind = 2;
        settings.attack_index = ability;
        settings.hit_interval = 12.0f;
        BattleGeneralAttack* attack = create_attack_from_settings(&settings);

        if (attack != 0)
        {
            attack->power_rate = from_sixteenths(get_chain_bonus());
            attack->shape_follows_node = 1;
            attack->shape_node = (void*)lib_find_named_entry(attack->model, (const char*)D_3E0CE0);
            attack->add_window(4, 21.0f, 28.0f);
            s32 second_window = attack->add_window(4, 54.0f, 70.0f);
            s32 third_window = attack->add_window(4, 94.0f, 100.0f);
            s32 fourth_window = attack->add_window(4, 114.0f, 118.0f);
            s32 fifth_window = attack->add_window(4, 131.0f, 134.0f);
            s32 sixth_window = attack->add_window(4, 158.0f, 162.0f);
            s32 seventh_window = attack->add_window(4, 175.0f, 180.0f);
            s32 eighth_window = attack->add_window(4, 204.0f, 213.0f);
            s32 ninth_window = attack->add_window(4, 234.0f, 242.0f);
            s32 last_window = attack->add_window(4, 264.0f, 270.0f);
            attack->set_all_windows_resistance((s32)0x20);
            attack->set_windows_down_chance(third_window, last_window, 0xFF);
            attack->set_window_knockback(second_window, (float)30.0f, (float)0.0f);
            attack->set_window_knockback(third_window, (float)24.0f, (float)38.0f);
            attack->set_window_sound(third_window, (u32)0x169);
            attack->set_window_knockback(fourth_window, (float)22.0f, (float)30.0f);
            attack->set_window_knockback(fifth_window, (float)26.0f, (float)32.0f);
            attack->set_window_knockback(sixth_window, (float)26.0f, (float)25.0f);
            attack->set_window_knockback(seventh_window, (float)26.0f, (float)35.0f);
            attack->set_window_knockback(eighth_window, (float)35.0f, (float)45.0f);
            attack->set_window_sound(eighth_window, (u32)0x169);
            attack->set_window_knockback(ninth_window, (float)35.0f, (float)12.0f);
            attack->set_window_knockback(last_window, (float)20.0f, (float)90.0f);
            attack->set_window_sound(last_window, (u32)0x169);
            skill_effect.pool = settings.pool;
            skill_effect.slot = settings.slot;
            skill_effect.serial = settings.serial;
        }

        skill_effect.object = attack;
        break;
    }
    case 0xD:
    case 0xB:
    case 9:
    case 7:
    case 5:
    case 3:
    case 1:
        Battle2B7510Object* turn = (Battle2B7510Object*)&D_3E0340[step >> 1];

        if (!(battle_get_part_frame(&part_set) < turn->unk00))
        {
            turn_to_actor(target, turn->unk04);
            action_step++;
        }

        break;
    case 0xE:
    case 0xC:
    case 10:
    case 8:
    case 6:
    case 4:
    case 2:
        Battle2B2050Object2* move = &D_3E0340[(step - 1) >> 1];

        if (!(battle_get_part_frame(&part_set) < move->unk08))
        {
            BattleEffect* running_attack = skill_effect.object;

            if (running_attack != 0)
            {
                FieldVec4A heading;
                ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&heading);
                vu0_move_against_xyz(&running_attack->position, &position, &heading, move->unk0c);
                const FieldVec4A* direction = &rotation;
                running_attack->rotation = *direction;
            }

            action_step++;
            return;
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
