#include "overlays/3454-00/enemies/berserker.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_voice.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/status_effect.h"

class BattleGeneralAttack;
class LibTransform;

class BattleEnemyActor;
struct Obj27E060;

extern u8 D_3E1670[];
extern u8 D_3E1680[];

/** @brief Run skill 2: make an attack at the foot when the second hit window opens, and dust when it closes. */
void BattleBerserkerActor::update_skill_2()
{
    FieldVec4A position;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        battle_enemy_play_voice(this, 0x168B);
        action_step++;
        break;
    case 1:
        BattleActionTiming* timing = &action_data[action]->timings[1];
        float frame = battle_get_part_frame(&part_set);
        u16 start_frame = timing->start_frame;
        float start_time = (float)(u32)start_frame;

        if (!(frame < start_time))
        {
            action_step++;
            LibTransform* node = right_step_joint;

            if (!node->matrix_ready)
            {
                node->update_transform_matrix();
            }

            position.x = node->transform.m[0][3];
            position.y = node->transform.m[1][3];
            position.z = node->transform.m[2][3];
            position.w = 1.0f;
            battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E1680, 4, (Battle27BF90Object7*)&position, (Battle27BF90Object8*)&rotation, (s32)model, 0,
                                       20.0f);
        }

        break;
    case 2:
        BattleActionTiming* timing2 = &action_data[action]->timings[1];
        float frame2 = battle_get_part_frame(&part_set);
        u16 end_frame = timing2->end_frame;
        float end_time = (float)(u32)end_frame;

        if (!(frame2 < end_time))
        {
            action_step++;
            func_003BCBE0((Battle3BCBE0Object2*)g_battle->app->unkf0, (Battle3BCBE0Object3*)&this->position, 0, 100.0f);
            resident_sound_play_at(g_sound, 0x199, sound_emitter, 0, 0, 0x7F, -0x5DC);
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run skill 1: play a voice line and the motion. */
void BattleBerserkerActor::update_skill_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        battle_enemy_play_voice(this, 0x168C);
        action_step++;
        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run the special attack: make an attack with a second hit window. */
void BattleBerserkerActor::update_special_attack_1()
{
    switch (action_step)
    {
    case 0:
        store_model_direction(this);
        this->attack.object =
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E1670, 4, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 0.0f);

        void* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            BattleActionTiming* timing = &action_data[action]->timings[1];
            add_attack_window((Battle3C8390Object2*)attack, 8, (float)(u32)timing->start_frame, (float)(u32)timing->end_frame);
        }

        action_step++;
        break;
    }

    if (battle_part_is_finished(&part_set))
    {
        unk545_bits.silent_hit = 1;
        unk545_bits.has_experience_bonus = 1;
        this->attack.object = 0;
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Handle a state change: let the attack of the old action fade.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleBerserkerActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleGeneralAttack* attack = this->attack.get();

    if (is_other_object(attack, 0) != 0)
    {
        attack->is_fading = 1;
        attack->fade_rate = 0.035714287f;
        this->attack.object = 0;
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}
