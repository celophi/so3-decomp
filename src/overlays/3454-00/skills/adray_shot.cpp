#include "overlays/3454-00/skills/adray_shot.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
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
    cylinder = (void*)func_00473940(model, (const char*)D_3E1028);
    second_cylinder = func_00473940(model, (const char*)D_3E1038);
}

struct Battle2F13A0Object
{
    u8 unk00[0x1F0];
    u8 unk1f0[168];
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x1C0];
    FieldVec4A unk460;
    u8 unk470[0x88];
    s8 unk4f8;
};

/**
 * @brief Stop the shot where it is and play the last part of its motion.
 * @param self Effect to work on.
 */
void end_adray_shot(Battle2F13A0Object* self)
{
    self->unk4f8 = 0;

    if (battle_get_part_frame((BattlePartSet*)self->unk1f0) <= 95.0f)
    {
        set_motion_repeat((BattlePartSet*)self->unk1f0, 0);
        battle_set_part_frame((BattlePartSet*)self->unk1f0, 95.0f);
        self->unk298 = 1;
        self->unk29c = 0;
        FieldVec4A velocity;
        clear_vector((LibVector4*)&velocity);
        self->unk460 = velocity;
    }
}

struct Battle2F1420Object2
{
    u8 unk00[0x58];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x180];
    u8 unk1f0[168];
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x4];
    u8 unk2a4;
    u8 unk2a5[0xB];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    BattleActor* unk334;
    s32 unk338;
    u8 unk33c[0x33];
    u8 unk36f;
    u8 unk370[0xF0];
    FieldVec4A unk460;
    u8 unk470[0x30];
    FieldVec4A unk4a0;
    u8 unk4b0[0x44];
    u8 unk4f4;
    u8 unk4f5[0x3];
    s8 unk4f8;
    u8 unk4f9[0x17];
    Battle2F1420Object3* unk510;
    Battle2F1420Object3* unk514;
    float unk518;
    u8 unk51c[0x14];
    float unk530;
    float unk534;
    float unk538;
    u8 unk53c[0x4];
    float unk540;
    Battle2F1420Object4* unk544;
    s32 unk548;
    s32 unk54c;
    s32 unk550;
};

struct Battle2F1420Object
{
    float unk00;
};

struct Battle2F1420Object3
{
    u8 unk00[0x30];
    u8 unk30[1956];
    float unk7d4;
    float unk7d8;
};

struct Battle2F1420Object4
{
    u8 unk00[0x460];
    Battle2C4690Object3* unk460;
};

/**
 * @brief Update the shot. It stays at the charge until that is over, flies at the target and plays its last part at the end.
 */
void BattleAdrayShot::update()
{
    Battle2F1420Object2* self = (Battle2F1420Object2*)this;
    s32 node_index;
    bool starts_flight;
    float marker;
    FieldVec4A node_angles;
    FieldVec4A charge_position;
    FieldVec4A velocity;
    FieldVec4A target_position;
    FieldVec4A direction;
    FieldVec4A zero_velocity;
    Battle2F1420Object3* cylinder;
    Battle2F1420Object4* rotation_or_charge;
    u8 pause_mask = self->unk2a4;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, pause_mask) || status->phase >= 9)
    {
        return;
    }

    func_003C8B30((Battle3C8B30Object4*)self);
    s32 index = 0;
    Battle2F1420Object* scroll_speed = ((Battle2F1420Object*)D_3DD658);
    Battle2F1420Object2* phase_view = self;

    do
    {
        if (index == 2)
        {
            cylinder = self->unk514;
        }
        else
        {
            cylinder = self->unk510;
        }

        if (cylinder != 0)
        {
            float phase = phase_view->unk518 + g_frame_ticks * scroll_speed->unk00;

            if (!(phase <= 1.0f))
            {
                phase = 0.0f;
            }

            phase_view->unk518 = phase;

            if (index == 1)
            {
                cylinder->unk7d8 = phase;
            }
            else
            {
                cylinder->unk7d4 = phase;
            }
        }

        index++;
        scroll_speed++;
        phase_view = (Battle2F1420Object2*)((u8*)phase_view + 4);
    } while (index < 3);

    float turn_step = 0.10471976f * g_frame_ticks;
    float spin_time = self->unk540 + g_frame_ticks;

    if (spin_time < 15.0f)
    {
        self->unk538 += turn_step;
    }
    else if (spin_time < 30.0f)
    {
        self->unk530 += turn_step;
    }
    else
    {
        self->unk534 += turn_step;

        if (!(spin_time < 45.0f))
        {
            spin_time = 0.0f;
        }
    }

    node_index = 0;
    self->unk540 = spin_time;
    Battle2F1420Object2* node_view = self;

    do
    {
        Battle2F1420Object3* spun_cylinder = node_view->unk510;
        rotation_or_charge = (Battle2F1420Object4*)spun_cylinder->unk30;

        if (spun_cylinder != 0)
        {
            ((LibVector4*)&node_angles)->func_004CDA40((LibVector4*)rotation_or_charge);
            node_angles.x += self->unk530;
            node_angles.y += self->unk534;
            node_angles.z += self->unk538;
            lib_quaternion_from_euler((FieldVec4B*)rotation_or_charge, (float*)&node_angles);
        }

        node_index++;
        node_view = (Battle2F1420Object2*)((u8*)node_view + 4);
    } while (node_index < 2);

    switch (self->unk36f)
    {
    case 0:
        rotation_or_charge = self->unk544;
        starts_flight = 0;

        if (rotation_or_charge != 0)
        {
            bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk548, self->unk54c, self->unk550);

            if (is_loaded)
            {
                LibTransform* charge_node = (LibTransform*)rotation_or_charge->unk460;

                if (!charge_node->matrix_ready)
                {
                    charge_node->update_transform_matrix();
                }

                charge_position.x = charge_node->transform.m[0][3];
                charge_position.y = charge_node->transform.m[1][3];
                charge_position.z = charge_node->transform.m[2][3];
                charge_position.w = 1.0f;
                self->unk60 = charge_position;
            }
            else
            {
                self->unk544 = 0;
                starts_flight = 1;
            }
        }

        if (!starts_flight)
        {
            get_motion_marker((BattlePartSet*)self->unk1f0, &marker);

            if (!(marker < 1.0f))
            {
                starts_flight = 1;
            }
        }

        if (starts_flight)
        {
            self->unk4a0 = self->unk60;
            func_004CCBE0((void*)(self->unk338 + 0x90), &self->unk2b0);
            battle_set_part_frame((BattlePartSet*)self->unk1f0, 77.0f);
            set_motion_repeat((BattlePartSet*)self->unk1f0, 1);
            self->unk4f8 = 1;
            velocity.x = 30.0f;
            velocity.z = 30.0f;
            velocity.y = 0.0f;
            velocity.w = 0.0f;
            self->unk460 = velocity;
            target_position = self->unk334->position;
            target_position.y -= 0.5f * self->unk334->height;
            func_004CCBE0((void*)(self->unk338 + 0x90), &direction);
            turn_direction_by_yaw_pitch(&self->unk60, &target_position, (Battle3AE190Object*)&direction, 0.0f, 0.34906584f);
            self->unk2b0 = direction;
            self->unk36f++;
            resident_sound_play_at(g_sound, 0x20A, self->unk58, 0, 0, 0x7F, -0x1388);
        }

        break;
    case 1:
        if (self->unk4f4 != 0)
        {
            if (battle_get_part_frame((BattlePartSet*)self->unk1f0) <= 95.0f)
            {
                self->unk4f8 = 0;

                if (battle_get_part_frame((BattlePartSet*)self->unk1f0) <= 95.0f)
                {
                    set_motion_repeat((BattlePartSet*)self->unk1f0, 0);
                    battle_set_part_frame((BattlePartSet*)self->unk1f0, 95.0f);
                    self->unk298 = 1;
                    self->unk29c = 0;
                    clear_vector((LibVector4*)&zero_velocity);
                    self->unk460 = zero_velocity;
                }
            }

            self->unk36f++;
        }

        break;
    }
}

/** @brief Find the node where the shot appears, once the model exists. */
void BattleAdrayCharge::on_model_created()
{
    N57Owner460text_002EF9F0* effect = (N57Owner460text_002EF9F0*)this;
    ((BattleEffectBody*)this)->BattleEffectBody::on_model_created();
    effect->unk460 = func_473390(effect->unk50, D_3E1048);
}
