#include "overlays/3253-00/skills/acrobat_locus_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/lib/vector.h"

class BattleActor;

/**
 * @brief Hit an actor with the current kick, using the knockback, resistance and sound of that kick.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void BattleAcrobatLocusEffect::hit_actor_with_acrobat_locus(void* origin, const LibVector4* point, void* hit_actor)
{
    FieldVec4A position;
    u8 window;
    BattleActor* attacker;
    bool has_override;
    u8 late_window;
    position = *(const FieldVec4A*)point;
    window = window_index;
    attacker = (BattleActor*)this->attacker;

    switch (window)
    {
    case 0:
        has_override = 1;
        attacker->overrides_knockback = 1;
        attacker->overrides_knockback_resistance = 1;
        attacker->overrides_down_chance = 1;
        attacker->knockback_forward = 50.0f;
        attacker->knockback_up = 0.0f;
        attacker->knockback_resistance = (void*)0x20;
        attacker->down_chance = 0;
        break;
    case 1:
        attacker->overrides_knockback = 1;
        attacker->overrides_hit_sound = 1;
        attacker->overrides_knockback_resistance = 1;
        attacker->knockback_forward = 24.0f;
        attacker->knockback_up = 80.0f;
        attacker->hit_sound = 0x135;
        attacker->knockback_resistance = (void*)0x20;
        has_override = 1;
        break;
    case 5:
    case 4:
    case 3:
    case 2:
        attacker->overrides_knockback = 1;
        attacker->overrides_hit_sound = 1;
        attacker->overrides_knockback_resistance = 1;
        late_window = window_index;

        if (late_window == 4)
        {
            attacker->knockback_forward = 13.0f;
            attacker->knockback_up = 20.0f;
        }
        else if (late_window == 5)
        {
            attacker->knockback_forward = 13.0f;
            attacker->knockback_up = 20.0f;
        }
        else
        {
            attacker->knockback_forward = 20.0f;
            attacker->knockback_up = 20.0f;
        }

        attacker->hit_sound = 0x136;
        has_override = 1;
        attacker->knockback_resistance = (void*)0x20;
        break;
    case 6:
        attacker->overrides_knockback = 1;
        attacker->overrides_hit_sound = 1;
        attacker->overrides_knockback_resistance = 1;
        attacker->knockback_forward = 35.0f;
        attacker->knockback_up = 0.0f;
        attacker->hit_sound = 0x135;
        attacker->knockback_resistance = (void*)0x20;
        has_override = 1;
        break;
    case 7:
        attacker->overrides_knockback = 1;
        attacker->overrides_hit_sound = 1;
        attacker->overrides_knockback_resistance = 1;
        attacker->knockback_forward = 30.0f;
        attacker->knockback_up = 40.0f;
        attacker->hit_sound = 0x135;
        attacker->knockback_resistance = (void*)0x20;
        has_override = 1;
        break;
    default:
        has_override = 0;
        break;
    }

    check_attacker(attacker, 258, g_acrobat_locus_object_cpp_name);
    check_attack_number(attack_kind, 259, g_acrobat_locus_object_cpp_name);
    check_attack_number(attack_index, 260, g_acrobat_locus_object_cpp_name);
    battle_apply_attack_hit(attacker, hit_actor, &position, attack_kind, attack_index, origin, 0x100, 0, 0);
    is_finished = 1;
    has_hit = 1;

    if (has_override)
    {
        attacker->overrides_knockback = 0;
        attacker->overrides_hit_sound = 0;
        attacker->overrides_knockback_resistance = 0;
        attacker->overrides_down_chance = 0;
    }
}

/** @brief Update the attack. It turns the owner to the target twice and moves the attack to match. */
void BattleAcrobatLocusEffect::update()
{
    FieldVec4A first_rotation;
    FieldVec4A first_direction;
    FieldVec4A second_rotation;
    FieldVec4A second_direction;
    FieldVec4A last_position;

    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        BattleGeneralAttack::update();

        switch (third_step)
        {
        case 0:
            if (!(motion_player.get_frame() < 41.0f))
            {
                ((BattleActor*)((BattleActorBody*)attacker))->turn_to_actor((BattleActor*)target,
                                           0.11666667f);
                third_step++;
                return;
            }

            break;
        case 1:
            if (!(motion_player.get_frame() < 48.0f))
            {
                first_rotation = ((BattleActorBody*)attacker)->rotation;
                rotation = first_rotation;
                ((FieldVec4B*)&first_rotation)->lib_quaternion_inverse_z_direction(&first_direction);
                direction = first_direction;
                vu0_move_against_xyz(&position, &((BattleActorBody*)attacker)->position, &first_direction, 187.108f);
                third_step++;
                return;
            }

            break;
        case 2:
            if (!(motion_player.get_frame() < 70.0f))
            {
                ((BattleActor*)((BattleActorBody*)attacker))->turn_to_actor((BattleActor*)target,
                                           0.16666667f);
                third_step++;
                return;
            }

            break;
        case 3:
            if (!(motion_player.get_frame() < 80.0f))
            {
                second_rotation = ((BattleActorBody*)attacker)->rotation;
                rotation = second_rotation;
                ((FieldVec4B*)&second_rotation)->lib_quaternion_inverse_z_direction(&second_direction);
                direction = second_direction;
                vu0_move_against_xyz(&position, &((BattleActorBody*)attacker)->position, &second_direction, 187.771f);
                third_step++;
                return;
            }

            break;
        case 4:
            if (!(motion_player.get_frame() < 160.0f))
            {
                vu0_move_against_xyz(&last_position, &((BattleActorBody*)attacker)->position, &direction, 471.304f);
                last_position.y = get_ground_height(&last_position);
                position = last_position;
                third_step++;
            }

            break;
        }
    }
}
