#include "overlays/3454-00/enemies/lenneth.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/system/battle_setup.h"

/** @brief Run Nibelung Valesti: create the attack with its hit windows and its sequence. */
void BattleLennethActor::update_skill_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        this->attack.object =
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E3520, 4, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 0.0f);

        BattleGeneralAttack* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            attack->shape_follows_node = 1;
            attack->shape_node = (void*)(s32)lib_find_named_entry((LibEntryManager*)attack->model, (char*)D_3E3AE8);
            BattleActionData* action_data = this->action_data[action];
            BattleActionTiming* timing = &action_data->timings[1];
            s32 start_frame = timing->start_frame;
            float start_time = (float)(u32)start_frame;
            s32 end_frame = timing->end_frame;
            float end_time = (float)(u32)end_frame;
            add_attack_window((Battle3C8390Object2*)this->attack.object, 8, start_time, end_time);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)this->attack.object, 1, action_data->unk54);
            BattleGeneralAttack* attack2 = this->attack.object;
            start_effect_sequencer(attack2, (void*)battle_get_indexed_entry(&effect_records, 0x22), 0);
        }

        action_step++;
        break;
    case 1:
        BattleActionTiming* timing2 = &this->action_data[action]->timings[1];
        float frame = battle_get_part_frame(&part_set);
        s32 start_frame2 = timing2->start_frame;
        float start_time2 = (float)(u32)start_frame2;

        if (!(frame < start_time2))
        {
            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run the special attack: create the attack and start its sequence. */
void BattleLennethActor::update_special_attack_1()
{
    if (g_battle->status->phase >= 5)
    {
        this->attack.object = 0;
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        store_model_direction(this);
        this->attack.object =
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E3510, 4, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 0.0f);

        void* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            start_effect_sequencer((BattleGeneralAttack*)attack, (void*)battle_get_indexed_entry(&effect_records, 0x21), 0);
        }

        action_step++;
        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            unk545_bits.silent_hit = 1;
            unk545_bits.has_experience_bonus = 1;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Run the current attack: create it with the files of the light or the heavy attack.
 * @param self Enemy that acts.
 * @param unused Not used.
 */
void update_lenneth_attack(BattleLennethActor* self, s32 unused)
{
    s32 unset_entry;
    s32 sequence_entry = unset_entry;
    void* settings = (void*)unused;

    if (g_battle->status->phase >= 5)
    {
        self->attack.object = 0;
        self->action_step = 100;
    }

    switch (self->action_step)
    {
    case 0:
        u8 action = self->action;

        if (action == 0)
        {
            sequence_entry = 0x1F;
            settings = D_3E34F0;
        }
        else if (action == 6)
        {
            sequence_entry = 0x20;
            settings = D_3E3500;
        }

        self->attack.object = (BattleGeneralAttack*)battle_enemy_create_attack(self, (Battle27BF90Object6*)settings, 4, (Battle27BF90Object7*)&self->position,
                                                                               (Battle27BF90Object8*)&self->rotation, (s32)self->model,
                                                                               (Battle27BF90Object9*)&self->attack.slot, 0.0f);

        void* attack = self->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            u8 action2 = self->action;

            if (action2 == 0)
            {
                BattleActionData* action_data = self->action_data[action2];
                BattleActionTiming* timing = &action_data->timings[1];
                s32 start_frame = timing->start_frame;
                float start_time = (float)(u32)start_frame;
                s32 end_frame = timing->end_frame;
                float end_time = (float)(u32)end_frame;
                add_attack_window((Battle3C8390Object2*)attack, 8, start_time, end_time);
                set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)self->attack.object, 1, action_data->unk54);
            }

            void* attack2 = self->attack.object;
            start_effect_sequencer((BattleGeneralAttack*)attack2, (void*)battle_get_indexed_entry(&self->effect_records, sequence_entry), 0);
        }

        self->action_step++;
        break;
    }

    battle_enemy_update_action(self);
}

/**
 * @brief Fade the attack out when the state changes.
 * @param new_state State the enemy enters.
 * @param previous_state State the enemy leaves.
 */
void BattleLennethActor::on_state_change(u8 new_state, u8 previous_state)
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
