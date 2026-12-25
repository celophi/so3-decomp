#include "overlays/3454-00/enemies/storm_brigade.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"

/** @brief Run the special attack: create the attack and let its shape follow a node of the model. */
void BattleStormBrigadeActor::update_special_attack_1()
{
    if (g_battle->status->phase >= 5)
    {
        this->attack.object = 0;
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        this->attack.object =
            ((BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E34E0, 4, (Battle27BF90Object7*)&position,
                                                              (Battle27BF90Object8*)&rotation, 0, (Battle27BF90Object9*)&this->attack.slot, 0.0f));

        BattleGeneralAttack* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            attack->shape_follows_node = 1;
            attack->shape_node = lib_find_named_entry((LibEntryManager*)attack->model, (char*)D_3E3860);
        }

        action_step++;
        break;
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Run the current attack: create it with the files of the light or the heavy attack and play its sound at the
 *        start of the hit window.
 * @param self Enemy that acts.
 * @param unused Not used.
 */
void update_storm_brigade_attack(BattleStormBrigadeActor* self, s32 unused)
{
    s32 sound;
    s32 pitch;
    s32 volume;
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
            settings = D_3E34C0;
        }
        else if (action == 6)
        {
            settings = D_3E34D0;
        }

        self->attack.object = (BattleGeneralAttack*)battle_enemy_create_attack(self, (Battle27BF90Object6*)settings, 4, (Battle27BF90Object7*)&self->position,
                                                                               (Battle27BF90Object8*)&self->rotation, (s32)self->model,
                                                                               (Battle27BF90Object9*)&self->attack.slot, 0.0f);

        BattleGeneralAttack* attack = self->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            attack->shape_follows_node = 1;
            attack->shape_node = (void*)(s32)lib_find_named_entry((LibEntryManager*)attack->model, (char*)D_3E3860);
        }

        self->action_step++;
        break;
    case 1:
        BattleActionTiming* timing = &self->action_data[self->action]->timings[0];

        if (!(battle_get_part_frame(&self->part_set) < (float)(u32)timing->start_frame))
        {
            u8 action2 = self->action;

            if (action2 == 0)
            {
                sound = 0x210;
                pitch = 0x3E8;
                volume = 90;
            }
            else if (action2 == 6)
            {
                sound = 0x1D8;
                pitch = 0x7D0;
                volume = 0x7F;
            }

            resident_sound_play_at(g_sound, sound, self->sound_emitter, 0, 0, volume, pitch);
            self->action_step++;
        }

        break;
    }

    battle_enemy_update_action(self);
}

/**
 * @brief Fade the attack out when the state changes.
 * @param new_state State the enemy enters.
 * @param previous_state State the enemy leaves.
 */
void BattleStormBrigadeActor::on_state_change(u8 new_state, u8 previous_state)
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

/** @brief Store which kind of this enemy it is and find the joints in the new model. */
void BattleStormBrigadeActor::on_model_created()
{
    switch (record->character_id)
    {
    case 90:
        variant = 0;
        break;
    case 0x1F2:
        variant = 1;
        break;
    case 0x1F3:
        variant = 2;
        break;
    case 500:
        variant = 3;
        break;
    case 0x1F5:
        variant = 3;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
