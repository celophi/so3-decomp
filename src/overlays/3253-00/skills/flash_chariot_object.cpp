#include "overlays/3253-00/skills/flash_chariot_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/lib/vector.h"

/** @brief Find the node that the fast punches hit from, once the model exists. */
void BattleFlashChariotEffect::on_model_created()
{
    N57Owner600text_002CF600* effect = (N57Owner600text_002CF600*)this;
    ((BattleEffectBody*)this)->BattleEffectBody::on_model_created();
    effect->unk600 = (u32)lib_find_named_entry((const LibEntryManager*)effect->unk50, g_adummy06_text);
}

class Battle2B2050Object;
class BattleActor;

struct BattleMotionPlayer;

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Hit an actor with the current punch. The fast punches land at a random point near the fist, and the last two knock the target away.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 * @param unused Not used.
 * @param unused2 Not used.
 * @param unused3 Not used.
 * @param unused4 Not used.
 */
void BattleFlashChariotEffect::hit_actor_with_flash_chariot(void* origin, const LibVector4* point, void* hit_actor, s32 unused, s32 unused2,
                                  s32 unused3, s32 unused4)
{
    BattleActor* attacker;
    bool has_override;
    Battle2B2050Object* node;
    FieldVec4A position = *(const FieldVec4A*)point;
    u8 window = window_index;
    attacker = (BattleActor*)this->attacker;

    switch (window)
    {
    case 1:
        s32 enabled = 1;
        attacker->overrides_knockback = enabled;
        attacker->overrides_hit_sound = enabled;
        attacker->overrides_knockback_resistance = enabled;
        attacker->overrides_down_chance = enabled;
        has_override = enabled;
        attacker->knockback_forward = 30.0f;
        attacker->knockback_up = 50.0f;
        attacker->hit_sound = 0x135;
        attacker->knockback_resistance = (void*)0x20;
        attacker->down_chance = 0xFF;
        break;
    case 2:
        attacker->overrides_knockback = 1;
        attacker->overrides_hit_sound = 1;
        attacker->overrides_knockback_resistance = 1;
        attacker->overrides_down_chance = 1;
        has_override = 1;
        attacker->knockback_forward = 70.0f;
        attacker->knockback_up = 10.0f;
        attacker->hit_sound = 0x135;
        attacker->knockback_resistance = (void*)0x20;
        attacker->down_chance = 0xFF;
        break;
    default:
        node = fist_node;

        if (node != 0)
        {
            if (node->unk61 == 0)
            {
                node->func_slot60();
            }

            position.x = node->unk9c;
            position.y = node->unkac;
            position.z = node->unkbc;
            position.w = 1.0f;
        }
        else
        {
            position = attacker->position;
            position.x += 100.0f * direction.x;
            position.y -= 0.5f * attacker->height;
            position.z += 100.0f * direction.z;
        }

        position.x += direction.x * battle_random_scaled(50.0f);
        position.y += 50.0f - battle_random_scaled(100.0f);
        position.z += direction.z * battle_random_scaled(50.0f);
        has_override = 0;
        break;
    }

    check_attacker(attacker, 173, g_flash_chariot_object_cpp_name);
    check_attack_number(attack_kind, 174, g_flash_chariot_object_cpp_name);
    check_attack_number(attack_index, 175, g_flash_chariot_object_cpp_name);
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
#pragma pop

/**
 * @brief Update the attack. After the fast punches it starts the next sequence and turns to the target for the last ones.
 */
void BattleFlashChariotEffect::update()
{
    FieldVec4A rotation;
    FieldVec4A direction;
    BattleFlashChariotEffect* self = (BattleFlashChariotEffect*)this;

    if (!has_missing_bits(g_battle->status->pause_flags, self->effect_pause_mask))
    {
        ((BattleGeneralAttack*)self)->BattleGeneralAttack::update();

        if (self->is_fading != 0 || self->is_finished != 0 || g_battle->status->phase >= 6)
        {
            return;
        }

        switch (self->third_step)
        {
        case 0:
            if (!(self->motion_player.get_frame() < 166.0f))
            {
                self->start_effect_sequencer((void*)self->end_sequence, 1);
                self->third_step++;
                return;
            }

            break;
        case 1:
            if (!(self->motion_player.get_frame() < 200.0f))
            {
                ((BattleActor*)self->attacker)->turn_to_actor((BattleActor*)self->target, 0.16666667f);
                self->third_step++;
                return;
            }

            break;
        case 2:
            if (!(self->motion_player.get_frame() < 210.0f))
            {
                rotation = ((BattleActorBody*)self->attacker)->rotation;
                self->rotation = rotation;
                ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&direction);
                self->direction = direction;
                vu0_move_against_xyz((u8*)&self->position, &((BattleActorBody*)self->attacker)->position, &direction, 279.579f);
                self->third_step++;
            }

            break;
        }
    }
}
