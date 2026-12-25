#include "overlays/3454-00/enemies/novice_fighter.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/general_attack_object.h"

/** @brief Run the special attack and take over the direction of the model at its end. */
void BattleNoviceFighterActor::update_special_attack_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        store_model_direction(this);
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

/** @brief Run skill 1: attack in a time window. The upper half of the variant cannot use it. */
void BattleNoviceFighterActor::update_skill_1()
{
    if (g_battle->status->phase > 4 || variant >> 4 != 0)
    {
        attack.object = 0;
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleActionData* timing = action_data[action];

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->timings[2].start_frame))
        {
            attack.object =
                (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E24F0, 4, (Battle27BF90Object7*)&position,
                                                                 (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&attack.slot, 20.0f);

            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, attack.pool, attack.slot, attack.serial) == 0)
            {
                attack.slot = -1;
                attack.serial = -1;
                attack.pool = -1;
                attack.object = 0;
            }

            if (is_other_object((void*)attack.object, 0) != 0)
            {
                BattleActionTiming* range = (BattleActionTiming*)&timing->timings[1].shape_mask;
                set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack.object,
                                        add_attack_window((Battle3C8390Object2*)attack.object, 8, (float)(u32)range->start_frame, (float)(u32)range->end_frame),
                                        timing->hit_sound);
            }

            resident_sound_play_at(g_sound, 0x209, sound_emitter, 0, 0, 0x7F, -0x1900);
            action_step++;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            attack.object = 0;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Fade out the attack.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleNoviceFighterActor::on_state_change(u8 new_state, u8 previous_state)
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
void BattleNoviceFighterActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x29:
        variant = 0;
        break;
    case 290:
        variant = 1;
        break;
    case 0x123:
        variant = 2;
        break;
    case 0x124:
        variant = 3;
        break;
    case 0x125:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
