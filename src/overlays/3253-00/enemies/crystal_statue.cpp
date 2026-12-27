#include "overlays/3253-00/enemies/crystal_statue.h"
#include "overlays/3253-00/enemies/enemy_helpers.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_behavior.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/vector.h"

/** @brief Run skill 2: three attacks side by side, 45 degrees apart. */
void BattleCrystalStatueActor::update_skill_2()
{
    if (g_battle->status->phase >= 5)
    {
        skill_attacks[0].object = 0;
        skill_attacks[1].object = 0;
        skill_attacks[2].object = 0;
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[action]->timings[1];

        if (!(motion_player.get_frame() < (float)(u32)timing->start_frame - 31.0f))
        {
            FieldVec4A attack_rotation;
            FieldVec4A turn;
            lib_quaternion_from_euler((FieldVec4B*)&turn, (const float*)&FieldVec4A(0.0f, -0.7853982f, 0.0f, 1.0f));
            attack_rotation = rotation;
            lib_quaternion_multiply_assign(*(FieldVec4B*)(&attack_rotation), *(const FieldVec4B*)(&turn));
            lib_normalize_quaternion((FieldVec4B*)&attack_rotation);
            lib_quaternion_from_euler((FieldVec4B*)&turn, (const float*)&FieldVec4A(0.0f, 0.7853982f, 0.0f, 1.0f));

            for (s32 i = 0; i < 3; i++)
            {
                skill_attacks[i].object =
                    (BattleEffect*)enemy_create_attack((Battle27BF90Object6*)D_3E5D90, 4, (Battle27BF90Object7*)&position,
                                                              (Battle27BF90Object8*)&attack_rotation, (s32)model, (Battle27BF90Object9*)&skill_attacks[i], 30.0f);
                BattleEffect* effect = skill_attacks[i].get();

                if (is_other_object(effect, 0) != 0)
                {
                    ((BattleActor*)effect)->loop_motion_section(6, 1, 1, 0);
                    skill_attacks[i].object->hit_mode = 2;
                }

                lib_quaternion_multiply_assign(*(FieldVec4B*)(&attack_rotation), *(const FieldVec4B*)(&turn));
                lib_normalize_quaternion((FieldVec4B*)&attack_rotation);
            }

            action_step++;
        }

        break;
    case 1:
        BattleEffect* effect = skill_attacks[0].get();

        if (is_other_object(effect, 0) != 0)
        {
            BattleActionTiming* timing = &action_data[action]->timings[0];

            if (!(effect->motion_player.get_frame() < (float)(u32)timing->start_frame))
            {
                if (is_other_object(skill_attacks[0].get(), 0) != 0)
                {
                    sound_handles[0] = resident_sound_play_at(g_sound, 0x1B4, sound_emitter, 0, 0, 0x40, 0);
                    sound_handles[1] = resident_sound_play_at(g_sound, 0x1C7, sound_emitter, 0, 0, 0x40, 0xE10);
                }

                action_step++;
            }
        }
        else
        {
            action_step++;
        }

        break;
    case 2:
        BattleEffect* effect2 = skill_attacks[0].get();

        if (is_other_object(effect2, 0) != 0)
        {
            BattleActionTiming* timing = &action_data[action]->timings[0];

            if (!(effect2->motion_player.get_frame() < (float)(u32)timing->end_frame))
            {
                for (s32 i = 0; i < 2; i++)
                {
                    if (sound_handles[i] >= 0)
                    {
                        resident_sound_stop(g_sound, sound_handles[i], 20);
                        sound_handles[i] = -1;
                    }
                }

                action_step++;
            }
        }
        else
        {
            action_step++;
        }

        break;
    }

    enemy_update_action();
}

/** @brief Run the special attack with its own knockback, first up and then forward. */
void BattleCrystalStatueActor::update_special_attack_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        store_model_direction();
        overrides_knockback = 1;
        overrides_knockback_power = 1;
        overrides_knockback_resistance = 1;
        knockback_forward = 30.0f;
        knockback_up = 105.0f;
        knockback_power = (void*)0x20;
        knockback_resistance = 0;
        action_step++;
        break;
    case 1:
        BattleActionTiming* timing = &action_data[action]->timings[0];
        float frame = motion_player.get_frame();
        u16 end_frame = timing->end_frame;
        float last_hit_frame = (float)(u32)end_frame;

        if (!(frame < last_hit_frame))
        {
            knockback_forward = 100.0f;
            *(s32*)&knockback_up = 0;
            knockback_power = (void*)0x20;
            knockback_resistance = 0;
            action_step++;
        }

        break;
    }

    enemy_update_action();
}

/** @brief Run the attacks and the answer to a hit. */
void BattleCrystalStatueActor::update_attack()
{
    if (g_battle->status->phase >= 5)
    {
        skill_attacks[0].object = 0;
        skill_attacks[1].object = 0;
        skill_attacks[2].object = 0;
        action_step = 100;
    }

    u8 action = this->action;

    if (action == 0)
    {
        switch (action_step)
        {
        case 0:
            BattleActionTiming* timing = &action_data[action]->timings[1];

            if (!(motion_player.get_frame() < (float)(u32)timing->start_frame))
            {
                FieldVec4A attack_position;
                FieldVec4A attack_rotation;
                clear_vector((LibVector4*)&attack_position);
                lib_quaternion_from_euler((FieldVec4B*)&attack_rotation, (const float*)&FieldVec4A(1.5707964f, 0.0f, 0.0f, 1.0f));
                attack.object = (BattleGeneralAttack*)enemy_create_attack((Battle27BF90Object6*)D_3E5D80, 4, (Battle27BF90Object7*)&attack_position,
                                                                                 (Battle27BF90Object8*)&attack_rotation, (s32)model,
                                                                                 (Battle27BF90Object9*)&attack.slot, 0.0f);
                BattleGeneralAttack* created = attack.get();

                if (is_other_object(created, 0) != 0)
                {
                    LibTransform* joint = control_joint4;
                    created->unk458[0] = 1;
                    ((LibTransform*)attack.object->sound_emitter)->parent_transform = joint;
                    sound_handles[0] = resident_sound_play_at(g_sound, 0x1FA, sound_emitter, 0, 0, 120, 0x1000);
                    sound_handles[1] = resident_sound_play_at(g_sound, 0x23, sound_emitter, 0, 0, 0x23, 0x1000);
                }

                action_step++;
            }

            if (counter_step == 2)
            {
                FieldVec4A direction;
                get_direction_between_nodes(this, (LibTransform*)sound_emitter, (LibTransform*)target->sound_emitter, &direction);
                direction.y = 0.0f;
                turn_to(&direction, 0.5f);
                counter_step = 0;
            }

            break;
        case 1:
            BattleActionTiming* timing2 = &action_data[action]->timings[1];

            if (!(motion_player.get_frame() < (float)(u32)timing2->end_frame))
            {
                BattleGeneralAttack* old_attack = attack.get();

                if (is_other_object(old_attack, 0) != 0)
                {
                    old_attack->release();
                    attack.object = 0;
                }

                for (s32 i = 0; i < 2; i++)
                {
                    if (sound_handles[i] >= 0)
                    {
                        resident_sound_stop(g_sound, sound_handles[i], 20);
                        sound_handles[i] = -1;
                    }
                }

                action_step++;
            }
            else
            {
                FieldVec4A forward;
                ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&forward);
                velocity = scale_vector(forward, 14.0f);
            }

            break;
        }
    }
    else
    {
        switch (action_step)
        {
        case 0:
            store_model_direction();
            overrides_knockback = 1;
            overrides_knockback_power = 1;
            overrides_knockback_resistance = 1;
            knockback_forward = 30.0f;
            knockback_up = 90.0f;
            knockback_power = (void*)0x20;
            knockback_resistance = 0;
            action_step++;
            break;
        case 1:
            BattleActionTiming* timing3 = &action_data[action]->timings[0];

            if (!(motion_player.get_frame() < (float)(u32)timing3->end_frame))
            {
                knockback_forward = 50.0f;
                knockback_up = 30.0f;
                knockback_power = (void*)0x20;
                knockback_resistance = 0;
                action_step++;
            }

            break;
        case 2:
            BattleActionTiming* timing4 = &action_data[action]->timings[1];

            if (!(motion_player.get_frame() < (float)(u32)timing4->start_frame))
            {
                FieldVec4A attack_position;
                FieldVec4A attack_rotation;
                clear_vector((LibVector4*)&attack_position);
                attack_position.z = -90.0f;
                lib_quaternion_from_euler((FieldVec4B*)&attack_rotation, (const float*)&FieldVec4A(2.7925268f, -0.7853982f, 0.0f, 1.0f));
                attack.object = (BattleGeneralAttack*)enemy_create_attack((Battle27BF90Object6*)D_3E5D80, 4, (Battle27BF90Object7*)&attack_position,
                                                                                 (Battle27BF90Object8*)&attack_rotation, (s32)model,
                                                                                 (Battle27BF90Object9*)&attack.slot, 0.0f);
                BattleGeneralAttack* created = attack.get();

                if (is_other_object(created, 0) != 0)
                {
                    LibTransform* joint = control_joint4;
                    created->unk458[0] = 1;
                    ((LibTransform*)attack.object->sound_emitter)->parent_transform = joint;
                    sound_handles[0] = resident_sound_play_at(g_sound, 0x1FA, sound_emitter, 0, 0, 0x7F, 0x1000);
                }

                action_step++;
            }

            break;
        case 3:
            BattleActionTiming* timing5 = &action_data[action]->timings[1];

            if (!(motion_player.get_frame() < (float)(u32)timing5->end_frame))
            {
                BattleGeneralAttack* old_attack = attack.get();

                if (is_other_object(old_attack, 0) != 0)
                {
                    old_attack->release();
                    attack.object = 0;
                }

                if (sound_handles[0] >= 0)
                {
                    resident_sound_stop(g_sound, sound_handles[0], 20);
                    sound_handles[0] = -1;
                }

                action_step++;
            }

            break;
        }
    }

    enemy_update_action();
}

/** @brief Update the enemy and start its answer to a hit. */
void BattleCrystalStatueActor::update()
{
    if (counter_step == 1)
    {
        target = last_attacker;
        set_action(0);
        battle_actor_set_state((Battle2A0720Object4*)this, 5);
        begin_attack();

        if (brief_invincibility_timer < 30.0f)
        {
            brief_invincibility_timer = 30.0f;
        }

        counter_step = 2;
    }

    update_enemy_actor((Battle27F800Object4*)this);
}

/**
 * @brief Start a motion. The idle motion is sometimes replaced with a variation.
 * @param motion Motion number.
 * @param blend_frames Frames to blend from the last motion.
 * @param is_looping Nonzero to repeat the motion.
 * @param keeps_time Nonzero to keep the time of the last motion.
 */
void BattleCrystalStatueActor::set_crystal_statue_motion(s32 motion, float blend_frames, bool is_looping, s32 keeps_time)
{
    if (motion == 0)
    {
        if (resident_random_fraction() <= 0.3f)
        {
            motion = 0x12;
            is_looping = 0;
        }
    }

    set_actor_motion(motion, blend_frames, is_looping, keeps_time);
}

/**
 * @brief Decide by chance to answer a hit, and remember the attacker then.
 * @param attacker Attacker, or null.
 * @param unused Unused.
 * @param unused2 Unused.
 * @param hp_damage HP damage.
 * @param mp_damage MP damage.
 * @param can_counter Nonzero if the enemy may answer the hit.
 */
void BattleCrystalStatueActor::record_damage_taken(void* attacker, s32 unused, s32 unused2, s32 hp_damage, s32 mp_damage, s32 can_counter)
{
    if (resident_random_below(100) < 50)
    {
        last_attacker = (BattleActor*)attacker;
        counter_step = 1;
    }

    record_enemy_damage((Battle28BEC0Object18*)this, (BattleActor*)attacker, unused, unused2, hp_damage, mp_damage, can_counter);
}

/**
 * @brief Fade out the attacks, stop the sounds and end the special knockback.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleCrystalStatueActor::on_state_change(u8 new_state, u8 previous_state)
{
    s32 old_state = previous_state;

    if (old_state == 0xD || old_state == 5)
    {
        overrides_knockback = 0;
        overrides_knockback_power = 0;
        overrides_knockback_resistance = 0;

        if (old_state == 0xD)
        {
            unk545_2 = 1;
            aligns_to_model = 1;
        }
    }

    for (s32 i = 0; i < 3; i++)
    {
        BattleEffect* effect = skill_attacks[i].get();

        if (is_other_object(effect, 0) != 0)
        {
            effect->is_fading = 1;
            effect->fade_rate = 0.035714287f;
            skill_attacks[i].object = 0;
        }
    }

    BattleGeneralAttack* attack = this->attack.get();

    if (is_other_object(attack, 0) != 0)
    {
        attack->release();
        this->attack.object = 0;
    }

    for (s32 j = 0; j < 2; j++)
    {
        s32 sound_handle = sound_handles[j];

        if (sound_handle >= 0)
        {
            resident_sound_stop(g_sound, sound_handle, 10);
            sound_handles[j] = -1;
        }
    }

    ((BattleEnemyActor*)this)->reset_enemy_plan_on_state_change(new_state, previous_state);
}

/** @brief Pick the variant from the character number and clear the attacks. */
void BattleCrystalStatueActor::on_model_created()
{
    switch (record->character_id)
    {
    case 60:
        variant = 0;
        break;
    case 0x17A:
        variant = 1;
        break;
    case 0x17B:
        variant = 2;
        break;
    case 380:
        variant = 3;
        break;
    case 0x17D:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
