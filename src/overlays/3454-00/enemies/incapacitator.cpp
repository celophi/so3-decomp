#include "overlays/3454-00/enemies/incapacitator.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/system/battle_setup.h"

/** @brief Run skill 2: attack with an effect that takes its shape from a node. */
void BattleIncapacitatorActor::update_skill_2()
{
    if (g_battle->status->phase >= 5)
    {
        BattleGeneralAttack* target = this->attack.get();

        if (is_other_object(target, 0) != 0)
        {
            target->is_fading = 1;
            target->fade_rate = 0.035714287f;
            this->attack.object = 0;
        }

        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        this->attack.object =
            ((BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E21C0, 4, (Battle27BF90Object7*)&position,
                                                              (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 20.0f));

        BattleGeneralAttack* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            attack->shape_follows_node = 1;
            attack->shape_node = lib_find_named_entry((LibEntryManager*)attack->model, (char*)D_3E3A50);
            BattleGeneralAttack* attack2 = this->attack.object;
            start_effect_sequencer((BattleGeneralAttack*)(Battle3B3060Object3*)attack2, (void*)battle_get_indexed_entry(&effect_records, 0x1D), 0);
        }

        action_step++;
        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)((void*)((s32)this + 0x1F0))))
        {
            this->attack.object = 0;
        }

        break;
    }

    this->BattleEnemyActor::update_skill_2();
}

/** @brief Run skill 1: attack in one time window. */
void BattleIncapacitatorActor::update_skill_1()
{
    if (g_battle->status->phase >= 5)
    {
        BattleGeneralAttack* target = this->attack.get();

        if (is_other_object(target, 0) != 0)
        {
            target->is_fading = 1;
            target->fade_rate = 0.035714287f;
            this->attack.object = 0;
        }

        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        this->attack.object =
            ((BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E21B0, 4, (Battle27BF90Object7*)&position,
                                                              (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 20.0f));

        BattleGeneralAttack* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            BattleActionTiming* timing = &action_data[action]->timings[1];
            s32 start_frame = timing->start_frame;
            float hit_frame = (float)(u32)start_frame;
            s32 end_frame = timing->end_frame;
            float last_hit_frame = (float)(u32)end_frame;
            add_attack_window((Battle3C8390Object2*)attack, 4, hit_frame, last_hit_frame);
            BattleGeneralAttack* attack2 = this->attack.object;
            start_effect_sequencer((BattleGeneralAttack*)(Battle3B3060Object3*)attack2, (void*)battle_get_indexed_entry(&effect_records, 0x1C), 0);
        }

        action_step++;
        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            this->attack.object = 0;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run the long attack: attack with an effect that takes its shape from a node. */
void BattleIncapacitatorActor::update_attack()
{
    if (g_battle->status->phase >= 5)
    {
        BattleGeneralAttack* target = this->attack.get();

        if (is_other_object(target, 0) != 0)
        {
            target->is_fading = 1;
            target->fade_rate = 0.035714287f;
            this->attack.object = 0;
        }

        action_step = 100;
    }

    if (action == 6)
    {
        switch (action_step)
        {
        case 0:
            this->attack.object =
                ((BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E21A0, 4, (Battle27BF90Object7*)&position,
                                                                  (Battle27BF90Object8*)&rotation, 0, (Battle27BF90Object9*)&this->attack.slot, 20.0f));

            BattleGeneralAttack* attack = this->attack.get();

            if (is_other_object(attack, 0) != 0)
            {
                attack->shape_follows_node = 1;
                attack->shape_node = lib_find_named_entry((LibEntryManager*)attack->model, (char*)D_3E3A50);
                BattleGeneralAttack* attack2 = this->attack.object;
                start_effect_sequencer((BattleGeneralAttack*)(Battle3B3060Object3*)attack2, (void*)battle_get_indexed_entry(&effect_records, 0x1B), 0);
            }

            action_step++;
            break;
        default:
            if (battle_part_is_finished((BattlePartSet*)((void*)((s32)this + 0x1F0))))
            {
                this->attack.object = 0;
            }

            break;
        }
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Fade out the attack.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleIncapacitatorActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleGeneralAttack* target = attack.get();

    if (is_other_object(target, 0) != 0)
    {
        target->is_fading = 1;
        target->fade_rate = 0.035714287f;
        attack.object = 0;
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Pick the variant from the character number. */
void BattleIncapacitatorActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x48:
        variant = 0;
        break;
    case 0x1AA:
        variant = 1;
        break;
    case 0x1AB:
        variant = 2;
        break;
    case 0x1AC:
        variant = 3;
        break;
    case 0x1AD:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
