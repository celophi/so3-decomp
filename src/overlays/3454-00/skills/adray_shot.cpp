#include "overlays/3454-00/skills/adray_shot.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/effects/effect_global.h"

/** @brief Find the two cylinders of the shot, once its model exists. */
void BattleAdrayShot::on_model_created()
{
    this->BattleEffectBody::on_model_created();
    void* model = this->model;
    cylinders[0] = (LibBlendTarget*)lib_find_renderable_entry((LibEntryManager*)model, g_cylinder01_text);
    cylinders[1] = (LibBlendTarget*)lib_find_renderable_entry((LibEntryManager*)model, g_cylinder02_text);
}

/** @brief Stop the shot where it is and play the last part of its motion. */
void BattleAdrayShot::end_shot()
{
    play_ending();
}

/**
 * @brief Update the shot. It stays at the charge until that is over, flies at the target and plays its last part at the end.
 */
void BattleAdrayShot::update()
{
    s32 node_index;
    bool starts_flight;
    float marker;
    FieldVec4A node_angles;
    FieldVec4A charge_position;
    FieldVec4A velocity;
    FieldVec4A target_position;
    FieldVec4A direction;
    LibBlendTarget* cylinder;
    BattleAdrayCharge* rotation_or_charge;
    u8 pause_mask = effect_pause_mask;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, pause_mask) || status->phase >= 9)
    {
        return;
    }

    BattleGeneralFlight::update();
    s32 index = 0;

    do
    {
        if (index == 2)
        {
            cylinder = cylinders[1];
        }
        else
        {
            cylinder = cylinders[0];
        }

        if (cylinder != 0)
        {
            float phase = scroll_phases[index] + g_frame_ticks * D_3DD658[index];

            if (!(phase <= 1.0f))
            {
                phase = 0.0f;
            }

            scroll_phases[index] = phase;

            if (index == 1)
            {
                cylinder->unk7d0.z = phase;
            }
            else
            {
                cylinder->unk7d0.y = phase;
            }
        }

        index++;
    } while (index < 3);

    float turn_step = 0.10471976f * g_frame_ticks;
    float next_spin_time = spin_time + g_frame_ticks;

    if (next_spin_time < 15.0f)
    {
        spin_angles.z += turn_step;
    }
    else if (next_spin_time < 30.0f)
    {
        spin_angles.x += turn_step;
    }
    else
    {
        spin_angles.y += turn_step;

        if (!(next_spin_time < 45.0f))
        {
            next_spin_time = 0.0f;
        }
    }

    node_index = 0;
    spin_time = next_spin_time;

    do
    {
        LibBlendTarget* spun_cylinder = cylinders[node_index];
        rotation_or_charge = (BattleAdrayCharge*)&spun_cylinder->orientation;

        if (spun_cylinder != 0)
        {
            ((LibVector4*)&node_angles)->func_004CDA40((LibVector4*)rotation_or_charge);
            node_angles.x += spin_angles.x;
            node_angles.y += spin_angles.y;
            node_angles.z += spin_angles.z;
            lib_quaternion_from_euler((FieldVec4B*)rotation_or_charge, (float*)&node_angles);
        }

        node_index++;
    } while (node_index < 2);

    switch (third_step)
    {
    case 0:
        rotation_or_charge = charge;
        starts_flight = 0;

        if (rotation_or_charge != 0)
        {
            bool is_loaded = g_battle->app->effects->is_loaded(charge_pool, charge_slot, charge_serial);

            if (is_loaded)
            {
                LibTransform* charge_node = rotation_or_charge->ball_node;

                if (!charge_node->matrix_ready)
                {
                    charge_node->update_transform_matrix();
                }

                charge_position.x = charge_node->transform.m[0][3];
                charge_position.y = charge_node->transform.m[1][3];
                charge_position.z = charge_node->transform.m[2][3];
                charge_position.w = 1.0f;
                position = charge_position;
            }
            else
            {
                charge = 0;
                starts_flight = 1;
            }
        }

        if (!starts_flight)
        {
            motion_player.get_marker(&marker);

            if (!(marker < 1.0f))
            {
                starts_flight = 1;
            }
        }

        if (starts_flight)
        {
            previous_position = position;
            ((FieldVec4B*)&((BattleActor*)attacker)->rotation)->lib_quaternion_inverse_z_direction(&this->direction);
            motion_player.set_frame(77.0f);
            motion_player.set_repeat(1);
            can_hit = 1;
            velocity.x = 30.0f;
            velocity.z = 30.0f;
            velocity.y = 0.0f;
            velocity.w = 0.0f;
            speed = velocity;
            target_position = ((BattleActor*)target)->position;
            target_position.y -= 0.5f * ((BattleActor*)target)->height;
            ((FieldVec4B*)&((BattleActor*)attacker)->rotation)->lib_quaternion_inverse_z_direction(&direction);
            turn_direction_by_yaw_pitch(&position, &target_position, (FieldVec4A*)&direction, 0.0f, 0.34906584f);
            this->direction = direction;
            third_step++;
            resident_sound_play_at(g_sound, 0x20A, sound_emitter, 0, 0, 0x7F, -0x1388);
        }

        break;
    case 1:
        if (is_ending != 0)
        {
            if (motion_player.get_frame() <= 95.0f)
            {
                play_ending();
            }

            third_step++;
        }

        break;
    }
}

/** @brief Find the node where the shot appears, once the model exists. */
void BattleAdrayCharge::on_model_created()
{
    N57Owner460text_002EF9F0* effect = (N57Owner460text_002EF9F0*)this;
    BattleEffectBody::on_model_created();
    effect->unk460 = (u32)lib_find_named_entry((const LibEntryManager*)effect->unk50, g_dummy_tama_text);
}
