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
 * @param search_kind Zero for one of its own side that it touches, one for an opponent within 300 units.
 * @return The actor, or zero if there is none.
 */
s32 BattlePuppetGolemActor::find_actor_near_puppet_golem(s32 search_kind)
{
    BattleCharacterManager* characters = g_battle->app->characters;
    float range;

    if (search_kind == 0)
    {
        range = 10.0f + this->radius;
    }
    else
    {
        range = 300.0f;
    }

    LibTransform* emitter = sound_emitter;
    FieldVec4A origin;
    origin.x = emitter->transform.m[0][3];
    origin.y = emitter->transform.m[1][3];
    origin.z = emitter->transform.m[2][3];
    origin.w = 1.0f;

    for (s32 i = 0; i < 0xB; i++)
    {
        BattleActor* member = characters->actors[i];

        if (member != 0 && (void*)member != (void*)this)
        {
            if ((search_kind == 0 && member->record->stat_limit_type == 1) || (search_kind == 1 && member->record->stat_limit_type == 0))
            {
                LibTransform* transform = member->sound_emitter;
                FieldVec4A delta;
                delta.x = transform->transform.m[0][3];
                delta.y = transform->transform.m[1][3];
                delta.z = transform->transform.m[2][3];
                delta.w = 1.0f;
                subtract_xz(&delta, &delta, &origin);

                float radius = member->radius;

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
                (BattleGeneralAttack*)battle_enemy_create_attack((Battle27BF90Object6*)D_3E2120, 4, (Battle27BF90Object7*)&attack_position,
                                                                 (Battle27BF90Object8*)&rotation, 0, (Battle27BF90Object9*)&this->attack.slot, 60.0f);

            BattleGeneralAttack* attack = this->attack.get();

            if (is_other_object(attack, 0) != 0)
            {
                resident_sound_play_at(g_sound, 520, (LibTransform*)(s32)attack->sound_emitter, 0, 0, 100, 0);
                resident_sound_play_at(g_sound, 0x20E, (LibTransform*)(s32)(this->attack.object)->sound_emitter, 0, 0, 0x7F, 0);
            }

            action_step++;
        }

        break;
    }

    battle_enemy_update_action();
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

    ((BattleEnemyActor*)((Obj27E060*)this))->reset_enemy_plan_on_state_change(new_state, previous_state);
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
