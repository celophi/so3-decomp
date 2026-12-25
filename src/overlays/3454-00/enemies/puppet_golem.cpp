#include "overlays/3454-00/enemies/puppet_golem.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"

struct Battle33FAA0Object
{
    u8 unk00[0x9C];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

struct Battle33FAA0Object6
{
    float unk00;
    s32 unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
};

struct Battle33FAA0Object8
{
    u8 unk00[0x78];
    Battle33FAA0Object3* unk78[1];
};

struct Battle33FAA0Object3
{
    u8 unk00[0x58];
    Battle33FAA0Object4* unk58;
    u8 unk5c[0x4C4];
    float unk520;
    u8 unk524[0x660];
    Battle33FAA0Object9* unkb84;
};

struct Battle33FAA0Object9
{
    u8 unk00[0x2];
    s16 unk02;
};

struct Battle33FAA0Object4
{
    u8 unk00[0x9C];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

/**
 * @brief Set the four components of a vector.
 * @param p Vector to fill.
 * @param x First component.
 * @param y Second component.
 * @param z Third component.
 * @param w Fourth component.
 */
static inline void set4(Battle33FAA0Object6* p, float x, float y, float z, float w)
{
    p->unk00 = x;
    p->unk04 = y;
    p->unk08 = z;
    p->unk0c = w;
}

/**
 * @brief Look for an actor near the enemy.
 * @param self Enemy.
 * @param search_kind Zero for one of its own side that it touches, one for an opponent within 300 units.
 * @return The actor, or zero if there is none.
 */
s32 find_actor_near_puppet_golem(BattlePuppetGolemActor* self, s32 search_kind)
{
    Battle33FAA0Object8* characters = (Battle33FAA0Object8*)g_battle->app->characters;
    float range;

    if (search_kind == 0)
    {
        range = 10.0f + self->radius;
    }
    else
    {
        range = 300.0f;
    }

    Battle33FAA0Object* emitter = (Battle33FAA0Object*)self->sound_emitter;
    FieldVec4A origin;
    origin.x = emitter->unk9c;
    origin.y = emitter->unkac;
    origin.z = emitter->unkbc;
    origin.w = 1.0f;

    for (s32 i = 0; i < 0xB; i++)
    {
        Battle33FAA0Object3* member = characters->unk78[i];

        if (member != 0 && (void*)member != (void*)self)
        {
            if ((search_kind == 0 && member->unkb84->unk02 == 1) || (search_kind == 1 && member->unkb84->unk02 == 0))
            {
                Battle33FAA0Object4* transform = member->unk58;
                FieldVec4A delta;
                delta.x = transform->unk9c;
                delta.y = transform->unkac;
                delta.z = transform->unkbc;
                delta.w = 1.0f;
                subtract_xz(&delta, &delta, &origin);

                float radius = member->unk520;

                if (vector_length(&delta) < range + radius)
                {
                    return (s32)member;
                }
            }
        }
    }

    return 0;
}

/** @brief Run skill 1: attack at the place where the enemy stood at the start. */
void BattlePuppetGolemActor::update_skill_1()
{
    if (g_battle->status->phase >= 5)
    {
        this->attack.object = 0;
        unk2fa4.object = 0;
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        attack_position = position;
        action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 25.0f))
        {
            this->attack.object =
                (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E2120, 4, (Battle27BF90Object7*)&attack_position,
                                                                 (Battle27BF90Object8*)&rotation, 0, (Battle27BF90Object9*)&this->attack.slot, 60.0f);

            BattleGeneralAttack* attack = this->attack.get();

            if (is_other_object(attack, 0) != 0)
            {
                resident_sound_play_at(g_sound, 520, (ResidentSoundEmitter*)(s32)attack->sound_emitter, 0, 0, 100, 0);
                resident_sound_play_at(g_sound, 0x20E, (ResidentSoundEmitter*)(s32)(this->attack.object)->sound_emitter, 0, 0, 0x7F, 0);
            }

            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Fade out the attack and the effect.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattlePuppetGolemActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleGeneralAttack* target = attack.get();

    if (is_other_object(target, 0) != 0)
    {
        target->is_fading = 1;
        target->fade_rate = 0.035714287f;
        attack.object = 0;
    }

    BattleEffect* effect = unk2fa4.get();

    if (is_other_object(effect, 0) != 0)
    {
        effect->is_fading = 1;
        effect->fade_rate = 0.035714287f;
        unk2fa4.object = 0;
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Pick the variant from the character number. */
void BattlePuppetGolemActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x31:
        variant = 0;
        break;
    case 0x146:
        variant = 1;
        break;
    case 0x147:
        variant = 2;
        break;
    case 0x148:
        variant = 3;
        break;
    case 0x149:
        variant = 4;
        break;
    }

    attack.object = 0;
    find_model_joints((Battle2A1390Object4*)this);
}
