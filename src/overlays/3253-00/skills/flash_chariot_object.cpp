#include "overlays/3253-00/skills/flash_chariot_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/skills/skill_checks.h"

/** @brief Find the node that the fast punches hit from, once the model exists. */
void BattleFlashChariotEffect::on_model_created()
{
    N57Owner600text_002CF600* effect = (N57Owner600text_002CF600*)this;
    ((BattleEffectBody*)this)->BattleEffectBody::on_model_created();
    effect->unk600 = func_4A0B70(effect->unk50, D_3E3600);
}

class Battle2B2050Object;
class BattleActor;

struct BattlePartSet;

float func_004E7600(void* object0, void* object1);

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Hit an actor with the current punch. The fast punches land at a random point near the fist, and the last two knock the target away.
 * @param self Effect to work on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 * @param unused Not used.
 * @param unused2 Not used.
 * @param unused3 Not used.
 * @param unused4 Not used.
 */
void hit_actor_with_flash_chariot(BattleFlashChariotEffect* self, void* origin, const LibVector4* point, void* hit_actor, s32 unused, s32 unused2,
                                  s32 unused3, s32 unused4)
{
    BattleActor* attacker;
    bool has_override;
    Battle2B2050Object* node;
    FieldVec4A position = *(const FieldVec4A*)point;
    u8 window = self->window_index;
    attacker = (BattleActor*)self->unk338;

    switch (window)
    {
    case 1:
        s32 enabled = 1;
        attacker->unk541_bits.touches_ground = enabled;
        attacker->unk541_bits.ignores_gravity = enabled;
        attacker->unk542_bits.overrides_silent_hit = enabled;
        attacker->unk542_bits.silent_hit = enabled;
        has_override = enabled;
        attacker->knockback_forward = 30.0f;
        attacker->knockback_up = 50.0f;
        attacker->hit_sound = 0x135;
        attacker->knockback_resistance = (void*)0x20;
        attacker->unk5c8 = 0xFF;
        break;
    case 2:
        attacker->unk541_bits.touches_ground = 1;
        attacker->unk541_bits.ignores_gravity = 1;
        attacker->unk542_bits.overrides_silent_hit = 1;
        attacker->unk542_bits.silent_hit = 1;
        has_override = 1;
        attacker->knockback_forward = 70.0f;
        attacker->knockback_up = 10.0f;
        attacker->hit_sound = 0x135;
        attacker->knockback_resistance = (void*)0x20;
        attacker->unk5c8 = 0xFF;
        break;
    default:
        node = self->fist_node;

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
            position.x += 100.0f * self->direction.x;
            position.y -= 0.5f * attacker->height;
            position.z += 100.0f * self->direction.z;
        }

        position.x += self->direction.x * battle_random_scaled(50.0f);
        position.y += 50.0f - battle_random_scaled(100.0f);
        position.z += self->direction.z * battle_random_scaled(50.0f);
        has_override = 0;
        break;
    }

    check_attacker(attacker, 173, D_3E3F30);
    check_attack_number(self->attack_kind, 174, D_3E3F30);
    check_attack_number(self->attack_index, 175, D_3E3F30);
    battle_apply_attack_hit(attacker, hit_actor, &position, self->attack_kind, self->attack_index, origin, 0x100, 0, 0);
    self->is_finished = 1;
    self->has_hit = 1;

    if (has_override)
    {
        attacker->unk541_bits.touches_ground = 0;
        attacker->unk541_bits.ignores_gravity = 0;
        attacker->unk542_bits.overrides_silent_hit = 0;
        attacker->unk542_bits.silent_hit = 0;
    }
}
#pragma pop

struct Battle2DC9C0Object2
{
    u8 unk00[0x60];
    u8 unk60[48];
    FieldVec4A unk90;
};

/**
 * @brief Update the attack. After the fast punches it starts the next sequence and turns to the target for the last ones.
 */
void BattleFlashChariotEffect::update()
{
    FieldVec4A rotation;
    FieldVec4A direction;
    BattleFlashChariotEffect* self = (BattleFlashChariotEffect*)this;

    if (!has_missing_bits(g_battle->status->pause_flags, self->unk2a4))
    {
        func_003C38B0((Battle3C83D0Object6*)self);

        if (self->is_fading != 0 || self->is_finished != 0 || g_battle->status->phase >= 6)
        {
            return;
        }

        switch (self->unk36f)
        {
        case 0:
            if (!(battle_get_part_frame((BattlePartSet*)self->part_set.parts) < 166.0f))
            {
                start_effect_sequencer(self, (void*)self->end_sequence, 1);
                self->unk36f++;
                return;
            }

            break;
        case 1:
            if (!(battle_get_part_frame((BattlePartSet*)self->part_set.parts) < 200.0f))
            {
                battle_actor_turn_to_actor((BattleActor*)self->unk338, (BattleActor*)self->target, 0.16666667f);
                self->unk36f++;
                return;
            }

            break;
        case 2:
            if (!(battle_get_part_frame((BattlePartSet*)self->part_set.parts) < 210.0f))
            {
                rotation = ((Battle2DC9C0Object2*)self->unk338)->unk90;
                self->rotation = rotation;
                func_004E7600(&rotation, &direction);
                self->direction = direction;
                vu0_move_against_xyz((u8*)&self->position, ((Battle2DC9C0Object2*)self->unk338)->unk60, &direction, 279.579f);
                self->unk36f++;
            }

            break;
        }
    }
}
