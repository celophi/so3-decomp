#include "overlays/3253-00/skills/acrobat_locus_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/skills/skill_checks.h"

class BattleActor;

struct Battle2DBCD0Object2;

float func_004E7600(void* object0, void* object1);

/**
 * @brief Hit an actor with the current kick, using the knockback, resistance and sound of that kick.
 * @param self Effect to work on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void hit_actor_with_acrobat_locus(BattleAcrobatLocusEffect* self, void* origin, const LibVector4* point, void* hit_actor)
{
    FieldVec4A position;
    u8 window;
    BattleActor* attacker;
    bool has_override;
    u8 late_window;
    position = *(const FieldVec4A*)point;
    window = self->window_index;
    attacker = (BattleActor*)self->attacker;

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
        late_window = self->window_index;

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

    check_attacker(attacker, 258, D_3E3E90);
    check_attack_number(self->attack_kind, 259, D_3E3E90);
    check_attack_number(self->attack_index, 260, D_3E3E90);
    battle_apply_attack_hit(attacker, hit_actor, &position, self->attack_kind, self->attack_index, origin, 0x100, 0, 0);
    self->is_finished = 1;
    self->has_hit = 1;

    if (has_override)
    {
        attacker->overrides_knockback = 0;
        attacker->overrides_hit_sound = 0;
        attacker->overrides_knockback_resistance = 0;
        attacker->overrides_down_chance = 0;
    }
}

struct Battle2DBCD0Object2
{
    u8 unk00[0x60];
    u8 unk60[48];
    FieldVec4A unk90;
};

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
        func_003C38B0((Battle3C83D0Object6*)this);

        switch (third_step)
        {
        case 0:
            if (!(battle_get_part_frame(&part_set) < 41.0f))
            {
                battle_actor_turn_to_actor((BattleActor*)(Battle2DBCD0Object2*)attacker, (BattleActor*)target,
                                           0.11666667f);
                third_step++;
                return;
            }

            break;
        case 1:
            if (!(battle_get_part_frame(&part_set) < 48.0f))
            {
                first_rotation = ((Battle2DBCD0Object2*)attacker)->unk90;
                rotation = first_rotation;
                func_004E7600(&first_rotation, &first_direction);
                direction = first_direction;
                vu0_move_against_xyz(&position, ((Battle2DBCD0Object2*)attacker)->unk60, &first_direction, 187.108f);
                third_step++;
                return;
            }

            break;
        case 2:
            if (!(battle_get_part_frame(&part_set) < 70.0f))
            {
                battle_actor_turn_to_actor((BattleActor*)(Battle2DBCD0Object2*)attacker, (BattleActor*)target,
                                           0.16666667f);
                third_step++;
                return;
            }

            break;
        case 3:
            if (!(battle_get_part_frame(&part_set) < 80.0f))
            {
                second_rotation = ((Battle2DBCD0Object2*)attacker)->unk90;
                rotation = second_rotation;
                func_004E7600(&second_rotation, &second_direction);
                direction = second_direction;
                vu0_move_against_xyz(&position, ((Battle2DBCD0Object2*)attacker)->unk60, &second_direction, 187.771f);
                third_step++;
                return;
            }

            break;
        case 4:
            if (!(battle_get_part_frame(&part_set) < 160.0f))
            {
                vu0_move_against_xyz(&last_position, ((Battle2DBCD0Object2*)attacker)->unk60, &direction, 471.304f);
                last_position.y = get_ground_height(&last_position);
                position = last_position;
                third_step++;
            }

            break;
        }
    }
}
