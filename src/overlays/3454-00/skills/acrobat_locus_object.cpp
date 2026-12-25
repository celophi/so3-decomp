#include "overlays/3454-00/skills/acrobat_locus_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/effects/effect_global.h"

class BattleActor;

struct Battle2DBCD0Object2;

float func_004CCBE0(void* object0, void* object1);

struct Battle2DB8F0Object2
{
    FieldVec4A unk00;
};

struct Battle2DB8F0Object
{
    u8 unk00[0x338];
    Battle2C8C60Object* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x30];
    s32 unk390;
    float unk394;
    u8 unk398[0x5];
    s8 unk39d;
    u8 unk39e[0x257];
    u8 unk5f5;
    s8 unk5f6;
    u8 unk5f7[0x9];
    u8 unk600;
};

/**
 * @brief Hit an actor with the current kick, using the knockback, resistance and sound of that kick.
 * @param self Effect to work on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void hit_actor_with_acrobat_locus(Battle2DB8F0Object* self, void* origin, Battle2DB8F0Object2* point, void* hit_actor)
{
    FieldVec4A position;
    u8 window;
    Battle2C8C60Object* attacker;
    bool has_override;
    float forward;
    s32 sound;
    u8 late_window;
    position = point->unk00;
    window = self->unk5f5;
    attacker = self->unk338;

    switch (window)
    {
    case 0:
        has_override = 1;
        attacker->unk541_bits.touches_ground = 1;
        attacker->unk542_bits.overrides_silent_hit = 1;
        attacker->unk542_bits.silent_hit = 1;
        attacker->unk734 = 50.0f;
        *(s32*)&attacker->unk738 = 0;
        attacker->unk5c4 = 0x20;
        attacker->unk5c8 = 0;
        break;
    case 1:
        attacker->unk541_bits.touches_ground = 1;
        attacker->unk541_bits.ignores_gravity = 1;
        attacker->unk542_bits.overrides_silent_hit = 1;

        if (self->unk600 == 0)
        {
            forward = 24.0f;
            sound = 0x167;
        }
        else
        {
            forward = 35.0f;
            sound = 0x17E;
        }

        attacker->unk734 = forward;
        attacker->unk738 = 82.0f;
        attacker->unk5bc = sound;
        attacker->unk5c4 = 0x20;
        has_override = 1;
        break;
    case 5:
    case 4:
    case 3:
    case 2:
        attacker->unk541_bits.touches_ground = 1;
        attacker->unk541_bits.ignores_gravity = 1;
        attacker->unk542_bits.overrides_silent_hit = 1;
        late_window = self->unk5f5;

        if (late_window == 4)
        {
            attacker->unk734 = 13.0f;
            attacker->unk738 = 24.0f;
        }
        else if (late_window == 5)
        {
            attacker->unk734 = 13.0f;
            attacker->unk738 = 24.0f;
        }
        else
        {
            attacker->unk734 = 20.0f;
            attacker->unk738 = 24.0f;
        }

        has_override = 1;
        attacker->unk5bc = self->unk600 == 0 ? 360 : 0x17F;
        attacker->unk5c4 = 0x20;
        break;
    case 6:
        attacker->unk541_bits.touches_ground = 1;
        attacker->unk541_bits.ignores_gravity = 1;
        attacker->unk542_bits.overrides_silent_hit = 1;
        attacker->unk734 = 35.0f;
        *(s32*)&attacker->unk738 = 0;
        attacker->unk5bc = self->unk600 == 0 ? 0x167 : 0x17E;
        attacker->unk5c4 = 0x20;
        has_override = 1;
        break;
    case 7:
        attacker->unk541_bits.touches_ground = 1;
        attacker->unk541_bits.ignores_gravity = 1;
        attacker->unk542_bits.overrides_silent_hit = 1;
        attacker->unk734 = 30.0f;
        attacker->unk738 = 46.0f;
        attacker->unk5bc = self->unk600 == 0 ? 0x167 : 0x17E;
        attacker->unk5c4 = 0x20;
        has_override = 1;
        break;
    default:
        has_override = 0;
        break;
    }

    battle_apply_attack_hit(attacker, hit_actor, &position, self->unk358, self->unk35c, origin, (s32)(self->unk394 * self->unk390), 0, 0);
    self->unk39d = 1;
    self->unk5f6 = 1;

    if (has_override)
    {
        attacker->unk541_bits.touches_ground = 0;
        attacker->unk541_bits.ignores_gravity = 0;
        attacker->unk542_bits.overrides_silent_hit = 0;
        attacker->unk542_bits.silent_hit = 0;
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

    if (!has_missing_bits(g_battle->status->pause_flags, unk2a4))
    {
        func_003C83D0((Battle3C83D0Object6*)this);

        switch (unk36f)
        {
        case 0:
            if (!(battle_get_part_frame(&part_set) < 41.0f))
            {
                battle_actor_turn_to_actor((BattleActor*)(Battle2A23E0Object*)(Battle2DBCD0Object2*)unk338, (BattleActor*)(Battle2A23E0Object2*)target,
                                           0.11666667f);
                unk36f++;
                return;
            }

            break;
        case 1:
            if (!(battle_get_part_frame(&part_set) < 48.0f))
            {
                first_rotation = ((Battle2DBCD0Object2*)unk338)->unk90;
                rotation = first_rotation;
                func_004CCBE0(&first_rotation, &first_direction);
                direction = first_direction;
                vu0_move_against_xyz(&position, ((Battle2DBCD0Object2*)unk338)->unk60, &first_direction, 187.108f);
                unk36f++;
                return;
            }

            break;
        case 2:
            if (!(battle_get_part_frame(&part_set) < 70.0f))
            {
                battle_actor_turn_to_actor((BattleActor*)(Battle2A23E0Object*)(Battle2DBCD0Object2*)unk338, (BattleActor*)(Battle2A23E0Object2*)target,
                                           0.16666667f);
                unk36f++;
                return;
            }

            break;
        case 3:
            if (!(battle_get_part_frame(&part_set) < 80.0f))
            {
                second_rotation = ((Battle2DBCD0Object2*)unk338)->unk90;
                rotation = second_rotation;
                func_004CCBE0(&second_rotation, &second_direction);
                direction = second_direction;
                vu0_move_against_xyz(&position, ((Battle2DBCD0Object2*)unk338)->unk60, &second_direction, 187.771f);
                unk36f++;
                return;
            }

            break;
        case 4:
            if (!(battle_get_part_frame(&part_set) < 160.0f))
            {
                vu0_move_against_xyz(&last_position, ((Battle2DBCD0Object2*)unk338)->unk60, &direction, 471.304f);
                last_position.y = get_ground_height(&last_position);
                position = last_position;
                unk36f++;
            }

            break;
        }
    }
}
