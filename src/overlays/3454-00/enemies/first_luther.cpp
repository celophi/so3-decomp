#include "overlays/3454-00/enemies/first_luther.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/general_attack_object.h"

/** @brief Run the special attack: make an attack with two hit windows and play a sound when the first one opens. */
void BattleFirstLutherActor::update_special_attack_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        store_model_direction(this);
        this->attack.object =
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E1650, 4, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 30.0f);

        void* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            BattleActionData* action_data = this->action_data[action];
            BattleActionTiming* window_timing = &action_data->timings[1];
            add_attack_window((Battle3C8390Object2*)attack, 8, (float)(u32)window_timing->start_frame, (float)(u32)window_timing->end_frame);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)this->attack.object, 1, action_data->unk54);
        }

        action_step++;
        break;
    case 1:
        BattleActionTiming* timing = &this->action_data[action]->timings[0];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->start_frame))
        {
            if (is_other_object(this->attack.get(), 0) != 0)
            {
                resident_sound_play_at(g_sound, 0x209, sound_emitter, 0, 0, 0x7F, 0);
            }

            action_step++;
        }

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
 * @brief Run a normal attack: make the attack for the action. Attack 6 turns to the target once more before it hits.
 * @param self Enemy that attacks.
 * @param unused Unused.
 */
void update_first_luther_attack(BattleFirstLutherActor* self, s32 unused)
{
    void* record = (void*)unused;

    if (g_battle->status->phase >= 5)
    {
        self->action_step = 100;
    }

    u8 step = self->action_step;

    switch (step)
    {
    case 0:
        if (self->action == 0)
        {
            record = D_3E1620;
        }
        else if (self->action == 6)
        {
            record = D_3E1630;
        }
        else if (self->action == 7)
        {
            record = D_3E1640;
        }

        self->attack.object = (BattleGeneralAttack*)(s32)battle_enemy_create_attack(
            self, (Battle27BF90Object6*)record, 4, (Battle27BF90Object7*)&self->position, (Battle27BF90Object8*)&self->rotation, (s32)self->model,
            (Battle27BF90Object9*)&self->attack.slot, 30.0f);

        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->attack.pool, self->attack.slot, self->attack.serial) == 0)
        {
            self->attack.slot = -1;
            self->attack.serial = -1;
            self->attack.pool = -1;
            self->attack.object = 0;
        }

        BattleGeneralAttack* attack = self->attack.object;

        if (is_other_object(attack, 0) != 0)
        {
            BattleActionData* action_data = self->action_data[self->action];
            BattleActionTiming* window_timing = (BattleActionTiming*)&action_data->timings[1].shape_mask;
            add_attack_window((Battle3C8390Object2*)attack, (s8)8, (float)(u32)window_timing->start_frame, (float)(u32)window_timing->end_frame);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)self->attack.object, 1, action_data->unk54);

            if (self->action == 6)
            {
                BattleGeneralAttack* attack2 = self->attack.object;
                attack2->shape_follows_node = 1;
                attack2->shape_node = (void*)(s32)lib_find_named_entry((LibEntryManager*)attack2->model, (char*)D_3E3870);
            }
        }

        self->action_step++;
        self->has_turned = 0;
        break;
    case 1:
        if (self->action == 6)
        {
            if (self->has_turned == 0)
            {
                if (!(battle_get_part_frame((BattlePartSet*)self->part_set.parts) < 140.0f))
                {
                    battle_actor_turn_to_actor(self, self->target, (float)0.1f);
                    self->has_turned = 1;
                }
            }
            else
            {
                if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->attack.pool, self->attack.slot, self->attack.serial) == 0)
                {
                    self->attack.slot = -1;
                    self->attack.serial = -1;
                    self->attack.pool = -1;
                    self->attack.object = 0;
                }

                BattleGeneralAttack* attack3 = self->attack.object;

                if (is_other_object(attack3, 0) != 0)
                {
                    attack3->rotation = self->rotation;

                    if (!(battle_get_part_frame((BattlePartSet*)self->part_set.parts) < 146.0f))
                    {
                        self->action_step++;
                    }
                }
                else
                {
                    self->action_step++;
                }
            }
        }
        else
        {
            self->action_step = step + 1;
        }

        break;
    case 2:
        BattleActionTiming* timing = self->action_data[self->action]->timings;

        if (!(battle_get_part_frame((BattlePartSet*)self->part_set.parts) < (float)(u32)timing->start_frame))
        {
            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->attack.pool, self->attack.slot, self->attack.serial) == 0)
            {
                self->attack.slot = -1;
                self->attack.serial = -1;
                self->attack.pool = -1;
                self->attack.object = 0;
            }

            if (is_other_object(self->attack.object, 0) != 0)
            {
                if (self->action == 0)
                {
                    resident_sound_play_at(g_sound, 0x209, self->sound_emitter, 0, 0, 0x7F, 0);
                }
                else if (self->action == 6)
                {
                    resident_sound_play_at(g_sound, 0x211, self->sound_emitter, 0, 0, 0x7F, 0);
                }
                else if (self->action == 7)
                {
                    resident_sound_play_at(g_sound, 0x20A, self->sound_emitter, 0, 0, 80, 0);
                    resident_sound_play_at(g_sound, 0x209, self->sound_emitter, 0, 0, 0x7F, 0);
                }
            }

            self->action_step++;
        }

        break;
    }

    battle_enemy_update_action(self);
}

/**
 * @brief Handle a state change: let the attack of the old action fade and stop the sound.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleFirstLutherActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleGeneralAttack* attack = this->attack.get();

    if (is_other_object(attack, 0) != 0)
    {
        attack->is_fading = 1;
        attack->fade_rate = 0.035714287f;
        this->attack.object = 0;
    }

    s32 sound = attack_sound;

    if (sound >= 0)
    {
        resident_sound_stop(g_sound, sound, 10);
        attack_sound = -1;
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}
