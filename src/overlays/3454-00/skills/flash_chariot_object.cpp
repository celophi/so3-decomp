#include "overlays/3454-00/skills/flash_chariot_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/effects/base_polygon_object.h"

/** @brief Find the node that the fast punches hit from, once the model exists. */
void BattleFlashChariotEffect::on_model_created()
{
    N57Owner600text_002CF600* effect = (N57Owner600text_002CF600*)this;
    ((BattleEffectBody*)this)->BattleEffectBody::on_model_created();
    effect->unk600 = func_473390(effect->unk50, D_3E0B60);
}

class Battle2B2050Object;
class BattleActor;

struct BattlePartSet;

struct Battle2DC520Object3;

float func_004CCBE0(void* object0, void* object1);

struct Battle2DC520Object2
{
    FieldVec4A unk00;
};

struct Battle2DC520Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4D1];
    union
    {
    u8 unk541;
    BattleFlagBits unk541_bits;
    };
    union
    {
    u8 unk542;
    BattleFlagBits unk542_bits;
    };
    u8 unk543[0x79];
    s32 unk5bc;
    u8 unk5c0[0x4];
    s32 unk5c4;
    s32 unk5c8;
    u8 unk5cc[0xCC];
    float unk698;
    u8 unk69c[0x98];
    float unk734;
    float unk738;
};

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
void hit_actor_with_flash_chariot(BattleFlashChariotEffect* self, void* origin, Battle2DC520Object2* point, void* hit_actor, s32 unused, s32 unused2,
                                  s32 unused3, s32 unused4)
{
    Battle2DC520Object3* attacker;
    bool has_override;
    Battle2B2050Object* node;
    FieldVec4A position = point->unk00;
    u8 window = self->window_index;
    attacker = (Battle2DC520Object3*)self->unk338;

    switch (window)
    {
    case 1:
        s32 enabled = 1;
        attacker->unk541_bits.touches_ground = enabled;
        attacker->unk541_bits.ignores_gravity = enabled;
        attacker->unk542_bits.overrides_silent_hit = enabled;
        attacker->unk542_bits.silent_hit = enabled;
        has_override = enabled;
        attacker->unk734 = 30.0f;
        attacker->unk738 = 50.0f;
        attacker->unk5bc = 0x167;
        attacker->unk5c4 = 0x20;
        attacker->unk5c8 = 0xFF;
        break;
    case 2:
        attacker->unk541_bits.touches_ground = 1;
        attacker->unk541_bits.ignores_gravity = 1;
        attacker->unk542_bits.overrides_silent_hit = 1;
        attacker->unk542_bits.silent_hit = 1;
        has_override = 1;
        attacker->unk734 = 70.0f;
        attacker->unk738 = 10.0f;
        attacker->unk5bc = 0x167;
        attacker->unk5c4 = 0x20;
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
            position = attacker->unk60;
            position.x += 100.0f * self->direction.x;
            position.y -= 0.5f * attacker->unk698;
            position.z += 100.0f * self->direction.z;
        }

        position.x += self->direction.x * battle_random_scaled(50.0f);
        position.y += 50.0f - battle_random_scaled(100.0f);
        position.z += self->direction.z * battle_random_scaled(50.0f);
        has_override = 0;
        break;
    }

    battle_apply_attack_hit(attacker, hit_actor, &position, self->attack_kind, self->attack_index, origin, (s32)(self->power_rate * self->power), 0, 0);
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
        func_003C83D0((Battle3C83D0Object6*)self);

        if (self->is_fading != 0 || self->is_finished != 0 || g_battle->status->phase >= 6)
        {
            return;
        }

        switch (self->unk36f)
        {
        case 0:
            if (!(battle_get_part_frame((BattlePartSet*)self->part_set.parts) < 166.0f))
            {
                if (g_battle->status->phase == 4)
                {
                    start_effect_sequencer(self, (void*)self->end_sequence, 1);
                }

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
                func_004CCBE0(&rotation, &direction);
                self->direction = direction;
                vu0_move_against_xyz((u8*)&self->position, ((Battle2DC9C0Object2*)self->unk338)->unk60, &direction, 279.579f);
                self->unk36f++;
            }

            break;
        }
    }
}
