#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/skills/nel.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/skills/skill_inlines.h"
#include "overlays/lib/vector.h"

extern u8 D_3E1E40[];

/**
 * @brief Update Kyoumensatsu: create an attack with seven hit windows. Three times Nel turns to the target and the attack is moved to her new position.
 */
void BattleNelActor::update_kyoumensatsu_skill()
{
    FieldVec4A start_position;
    FieldVec4A start_rotation;
    FieldVec4A facing;

    if (g_battle->status->phase >= 6)
    {
        ability_effect.object = 0;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        stop_nel_skill_effects();
        ability_active = 1;
        set_motion(find_ability_slot(this->ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        release_sequencer(3);

        BattleIndexedData* ability_data = &this->ability_data[find_ability_slot(this->ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(ability_data, 5));

        if (sequencer == 0)
        {
            battle_show_debug_text(new (81, g_kyoumensatsu_cpp_name) BattleDebugText, g_kyoumensatsu_sequencer_text);
        }

        BattleGeneralAttack* attack = new (84, g_kyoumensatsu_cpp_name) BattleGeneralAttack;

        if (attack != 0)
        {
            attack->set_actors(target, this);
            s32 ability = this->ability;
            attack->set_attack(2, ability);
            attack->emitter_count = 11;
            attack->model->linked = (LibEntryManager*)model;
            start_position = position;
            attack->position = start_position;
            start_rotation = rotation;
            attack->rotation = start_rotation;
            s32 shape = battle_get_indexed_entry(ability_data, 1);
            shape = battle_copy_aligned(shape, battle_get_indexed_entry(ability_data, 2) - shape);
            bool has_failed = 1;

            if (shape != 0)
            {
                if (attack->load((void*)battle_get_indexed_entry(ability_data, 0), battle_get_indexed_entry(ability_data, 2), shape, 1) & 0xFF)
                {
                    BattleEffectManager* effects = get_effect_manager();
                    s32 slot = effects->add(attack, 1, 4);

                    if (slot >= 0)
                    {
                        attack->pool = 4;
                        has_failed = 0;
                        attack->slot = slot;
                        attack->hit_interval = 15.0f;
                        attack->add_window(4, 33.0f, 41.0f);
                        attack->add_window(4, 50.0f, 58.0f);
                        s32 third_window = attack->add_window(4, 75.0f, 83.0f);
                        s32 fourth_window = attack->add_window(4, 94.0f, 106.0f);
                        s32 fifth_window = attack->add_window(8, 140.0f, 155.0f);
                        s32 sixth_window = attack->add_window(8, 160.0f, 162.0f);
                        s32 seventh_window = attack->add_window(8, 209.0f, 215.0f);
                        attack->set_all_windows_resistance(0x20);
                        attack->set_window_knockback(third_window, 22.0f, 28.0f);
                        attack->set_window_down_chance(third_window, 0xFF);
                        attack->set_window_knockback(fourth_window, 28.0f, 52.0f);
                        attack->set_window_down_chance(fourth_window, 0xFF);
                        attack->set_window_sound(fourth_window, 0x153);
                        attack->set_window_knockback(fifth_window, 6.0f, 20.0f);
                        attack->set_window_down_chance(fifth_window, 0xFF);
                        attack->set_window_sound(fifth_window, 0x154);
                        attack->set_window_knockback(sixth_window, 20.0f, 54.0f);
                        attack->set_window_down_chance(sixth_window, 0xFF);
                        attack->set_window_sound(sixth_window, 0x154);
                        attack->set_window_knockback(seventh_window, 20.0f, 60.0f);
                        attack->set_window_down_chance(seventh_window, 0xFF);
                        attack->set_window_sound(seventh_window, 0x153);
                        ability_effect.pool = 4;
                        ability_effect.slot = slot;
                        ability_effect.serial = effects->get_serial(4, slot);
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

        if (attack == 0)
        {
            battle_show_debug_text(new (159, g_kyoumensatsu_cpp_name) BattleDebugText, g_kyoumensatsu_object_text);
        }

        ability_effect.object = attack;
        break;
    case 5:
    case 3:
    case 1:
        Battle2B2050Object2* turn_entry = (Battle2B2050Object2*)((s32)D_3E1E40 + (step >> 1) * 0x10);

        if (!(motion_player.get_frame() < turn_entry->unk00))
        {
            turn_to_actor(target, turn_entry->unk04);
            action_step++;
        }

        break;
    case 6:
    case 4:
    case 2:
        s32 strike = (step - 1) >> 1;
        Battle2B2050Object2* move_entry = &((Battle2B2050Object2*)D_3E1E40)[strike];

        if (!(motion_player.get_frame() < move_entry->unk08))
        {
            BattleEffect* current_attack = ability_effect.object;

            if (current_attack != 0)
            {
                ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&facing);
                vu0_move_against_xyz(&current_attack->position, &position, &facing, move_entry->unk0c);
                const FieldVec4A* direction = &rotation;
                current_attack->rotation = *direction;

                if (strike == 1)
                {
                    current_attack->hit_interval = 5.0f;
                }
                else if (strike == 2)
                {
                    current_attack->hit_interval = 15.0f;
                }
            }

            action_step++;
            return;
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
