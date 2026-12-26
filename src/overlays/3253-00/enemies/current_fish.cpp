#include "overlays/3253-00/enemies/current_fish.h"
#include "overlays/3253-00/enemies/enemy_helpers.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/general_flight_object.h"
#include "overlays/3253-00/enemies/crystal_statue.h"
#include "overlays/3253-00/enemies/giant_bat.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"

class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;
class LibTransform;
struct ResidentSoundEmitter;

class BattleCrystalStatueActor;
class BattleEnemyActor;
struct BattlePartSet;
struct IndexedRecordTableOwnertext_003C1A40;
struct Obj27E060;

struct Battle28BEC0Object18;
struct Battle28BEC0Object19;
struct Battle338E20Object6;
class Battle339620Object2;
struct Battle339B00Object10;
struct Battle339B00Object2;
struct Battle339B00Object3;
struct Battle33A8E0Object2;

extern u8 D_3E5D80[];
extern u8 D_3E5D90[];
extern u8 D_3E5DA0[];
extern u8 D_3E5DF0[];
extern u8 D_3E5E40[];
extern u8 D_3E5E90[];
extern u8 D_3E5EA0[];
extern u8 D_3E5EB0[];
extern u8 D_3E5ED0[];
extern u8 D_3E5EE0[];
extern u8 D_3E5EF0[];
extern float D_3E5F00[];
extern float D_3E5F04[];
extern float D_3E5F08[];

float func_004E7600(void* object0, void* object1);

struct Battle338E20Link
{
    s32 kind;
    s32 slot;

    void set(s32 new_kind, s32 new_slot)
    {
        kind = new_kind;
        slot = new_slot;
    }
};

class Battle338E20Object2
{
public:
    virtual void func_slot08(s32 value0);

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual u8 func_slot50(s32 value0, s32 value1, bool value2);

    u8 unk04[0x58];
    ResidentSoundEmitter* unk58;
    FieldVec4A unk60;
    FieldVec4A unk70;
    u8 unk80[0x10];
    FieldVec4A unk90;
    u8 unka0[0x30];
    Battle338E20Link unkd0;
    s32 unkd8;
    float unkdc;
    u8 unke0[0x8];
    s32 unke8;
    u8 unkec[0x88];
    s32 unk174;
    Battle338E20Object6* unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x2E];
    s8 unk1da;
    u8 unk1db[0x41];
    FieldVec4A unk220;
    u8 unk230[0x85];
    s8 unk2b5;
    s8 unk2b6;
    u8 unk2b7[0x1];
    s8 unk2b8;
    u8 unk2b9[0x7];
    s32 unk2c0;
    u8 unk2c4[0xC];
    float unk2d0;
    float unk2d4;
    u8 unk2d8[0x8];
    FieldVec4A unk2e0;
    FieldVec4A unk2f0;
};

struct Battle338E20Object6
{
    u8 unk00[0x56A];
    u8 unk561;
    u8 unk562[0x61D];
    s32 unkb88;
    u8 unkb8c[0x144];
    u8 unkcc0[0x4];
};

class Battle338E20Object3
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();
};

struct Battle338E20Object4
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
    float unk20;
};

extern Battle338E20Object4 D_3E5F10[];

struct Battle338E20Object7
{
    FieldVec4A unk00;
};

struct Battle338E20Object8
{
    FieldVec4A unk00;
};

struct Battle338E20Object5
{
    s32 unk00;
    s32 unk04;
};

extern Battle338E20Object5 D_3E5EC0[];

s32 func_00100E70(u32 size, s32 line, const char* file);

/**
 * @brief Send out a ring of water.
 * @param self Enemy.
 * @param wave_kind Row of the wave table. Bit 8 marks a ring that cannot hit.
 * @param position Start of the wave.
 * @param rotation Rotation of the wave.
 */
void shoot_current_fish_wave(Battle338E20Object6* self, s32 wave_kind, Battle338E20Object7* position, Battle338E20Object8* rotation)
{
    bool owns_shape_data;
    s32 shape_entry;
    FieldVec4A start_scale;
    FieldVec4A end_scale;
    s32 shape_data;

    if (g_battle->status->phase <= 4)
    {
        Battle338E20Object2* wave = (Battle338E20Object2*)new (354, D_3E7680) BattleSoundWave;

        if (wave != 0)
        {
            wave->unk174 = self->unkb88;
            wave->unk178 = self;
            ((Battle338E20Object3*)&wave->unkd0)->func_slot2C();
            s32 action = self->unk561;
            wave->unk198 = 1;
            wave->unk19c = action;
            set_flight_homing((Battle3C9A30Object*)&wave->unk220, 0, 0, 0.0f);
            wave->unk2b5 = 1;
            wave->unk2b6 = 0;
            wave->unkd8 = 2;
            wave->unkdc = 2.0f;
            Battle338E20Object4* entry = &D_3E5F10[wave_kind & 0xFF];
            void* records = self->unkcc0;
            Battle338E20Object5* files = D_3E5EC0;
            set_xyz(&start_scale, entry->unk00, entry->unk04, entry->unk08);
            start_scale.w = 1.0f;
            set_xyz(&end_scale, entry->unk0c, entry->unk10, entry->unk14);
            end_scale.w = 1.0f;
            float pulse_time = entry->unk18;
            wave->unk2e0 = start_scale;
            wave->unk2f0 = end_scale;
            wave->unk2d0 = pulse_time;
            wave->unk2d4 = pulse_time;
            wave->unk70 = wave->unk2e0;
            set_xyz(&start_scale, entry->unk1c, 0.0f, entry->unk20);
            wave->unk220 = start_scale;
            wave->unk60 = position->unk00;
            wave->unk90 = rotation->unk00;

            if (!(wave_kind & 0x100))
            {
                shape_entry = battle_get_indexed_entry((BattleIndexedData*)records, files->unk04);
                shape_data = battle_copy_aligned(shape_entry, battle_get_indexed_entry((BattleIndexedData*)records, files->unk04 + 1) - shape_entry);
                owns_shape_data = 1;
            }
            else
            {
                wave->unk2b8 = 0;
                shape_data = 0;
                owns_shape_data = 0;
            }

            bool has_failed = 1;

            if (wave->func_slot50(battle_get_indexed_entry((BattleIndexedData*)records, files->unk00), shape_data, owns_shape_data) & 0xFF)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), wave, 1, 2);

                if (slot >= 0)
                {
                    wave->unk1da = 1;
                    wave->unkd0.set(2, slot);
                    resident_sound_play_at(g_sound, 0x1E7, wave->unk58, 0, 0, 0x7F, -0x1388);
                    has_failed = 0;
                }
            }

            if (has_failed)
            {
                if (wave != 0)
                {
                    wave->func_slot08(1);
                }

                wave = 0;
                func_0013DAA0(0);
            }
        }

        if (wave == 0)
        {
            battle_show_debug_text(new (418, D_3E7680) BattleDebugText, D_3E7690);
        }
    }
}

class Battle339160Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70(void* value0);

    u8 unk04[0xCC];
    u8 unkd0[0x1C8];
    float unk2a8;
    u8 unk2ac[0xD];
    s8 unk2b9;
};

struct Battle339160Object4
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    s32 unk1c;
    float unk20;
    float unk24;
    s32 unk28;
    s32 unk2c;
    s8 unk30;
    s8 unk31;
    s8 unk32;
    u8 unk33[0xD];
};

struct Battle339160Object3
{
    u8 unk00[0x10];
};

/**
 * @brief Shoot water, turned by an angle.
 * @param self Enemy.
 * @param velocity Velocity before the turn.
 * @param yaw Angle to the side in radians.
 * @param hit_value Value handed to the flight.
 * TODO: My guess is that hit_value is the reach or the speed of the shot.
 */
void shoot_current_fish_flight(BattleCurrentFishActor* self, void* velocity, float yaw, float hit_value)
{
    FieldVec4A joint_position;
    FieldVec4A rotation;
    Battle339160Object3 rotation2;
    Battle339160Object4 trail_settings;
    FieldVec4A aim_angles;

    if (g_battle->status->phase <= 4)
    {
        LibTransform* joint = (LibTransform*)self->control_joint3;

        if (joint == 0)
        {
            func_115C20(309, D_3E7680, 0x18A89, 0, 0, 0, 0);
        }

        if (!joint->matrix_ready)
        {
            joint->update_transform_matrix();
        }

        joint_position.x = joint->transform.m[0][3];
        joint_position.y = joint->transform.m[1][3];
        joint_position.z = joint->transform.m[2][3];
        joint_position.w = 1.0f;
        rotation = self->rotation;
        aim_angles.y = yaw;
        aim_angles.w = 1.0f;
        aim_angles.x = 0.0f;
        aim_angles.z = 0.0f;
        lib_quaternion_from_euler((FieldVec4B*)&rotation2, (float*)&aim_angles);
        func_004E9500(&rotation, &rotation2);
        lib_normalize_quaternion((FieldVec4B*)&rotation);
        Battle339160Object2* flight = (Battle339160Object2*)battle_enemy_create_flight_model(
            (Battle27B870Object5*)self, (Battle27B870Object6*)D_3E5ED0, hit_value, (Battle27B870Object7*)&joint_position, (Battle27B870Object8*)&rotation,
            (Battle27B870Object9*)velocity, 0);

        if (flight != 0)
        {
            trail_settings.unk0c = 96.0f;
            trail_settings.unk1c = 0;
            trail_settings.unk20 = 25.0f;
            trail_settings.unk31 = 0;
            trail_settings.unk24 = 4.0f;
            trail_settings.unk32 = 0;
            trail_settings.unk28 = 4;
            trail_settings.unk2c = 1;
            trail_settings.unk10 = D_3E5F00[0];
            trail_settings.unk30 = 1;
            trail_settings.unk00 = D_3E5F00[0];
            trail_settings.unk14 = D_3E5F04[0];
            trail_settings.unk04 = D_3E5F04[0];
            trail_settings.unk18 = D_3E5F08[0];
            trail_settings.unk08 = D_3E5F08[0];
            flight->func_slot70(&trail_settings);
            flight->unk2a8 = 30.0f;
            flight->unk2b9 = 1;
            set_hit_flash((Battle3B4160Object*)flight->unkd0, 4, 0);
        }
    }
}

/** @brief Run skill 2: shoot a fan of nine shots. */
void BattleCurrentFishActor::update_skill_2()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[action]->timings[0];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->start_frame))
        {
            s32 i = 0;
            float shot_angle = 0.6981317f;

            do
            {
                shoot_current_fish_flight(this, D_3E5EF0, shot_angle, 800.0f);
                i++;
                shot_angle -= 0.17453292f;
            } while (i < 9);

            resident_sound_play_at(g_sound, 472, control_joint3, 0, 0, 0x7F, 0x7D0);
            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle339450Object4
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0x8];
};

/** @brief Run skill 1: turn to the target and shoot water. */
void BattleCurrentFishActor::update_skill_1()
{
    Battle339450Object4 direction;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[action]->timings[0];

        if (battle_get_part_frame(&part_set) < (float)(u32)timing->start_frame - 3.0f)
        {
            void* joint = control_joint3;
            void* target_joint = target->body_joint;

            if (joint == 0)
            {
                func_115C20(234, D_3E7680, 0x18A89, 0, 0, 0, 0);
            }

            if (target_joint == 0)
            {
                func_115C20(235, D_3E7680, 0x18A89, 0, 0, 0, 0);
            }

            get_direction_between_nodes(this, (Battle27C5C0Object*)joint, (Battle27C5C0Object2*)target_joint, (FieldVec4A*)&direction);
            direction.unk04 = 0;
            battle_actor_turn_to(this, &direction, 0.05f);
        }
        else
        {
            action_step++;
        }

        break;
    case 1:
        BattleActionTiming* timing2 = &action_data[action]->timings[0];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing2->start_frame))
        {
            shoot_current_fish_flight(this, D_3E5EE0, 0.0f, 800.0f);
            resident_sound_play_at(g_sound, 472, control_joint3, 0, 0, 0x7F, 0x7D0);
            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

class Battle339620Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

/** @brief Run the attacks: shoot water, or send out five rings in a row. */
void BattleCurrentFishActor::update_attack()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    u8 action = this->action;

    if (action == 0)
    {
        switch (action_step)
        {
        case 0:
            BattleActionTiming* timing = action_data[action]->timings;

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->start_frame))
            {
                shoot_current_fish_flight(this, D_3E5EF0, 0.0f, 1000.0f);
                resident_sound_play_at(g_sound, 472, control_joint3, 0, 0, 0x7F, 0x7D0);
                action_step++;
            }

            break;
        }
    }
    else
    {
        u8 step = action_step;

        switch (step)
        {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)action_data[action & 0xFF]->timings[0].start_frame + 5.0f * step))
            {
                if (action_step == 0)
                {
                    Battle339620Object2* joint = (Battle339620Object2*)control_joint3;

                    if (joint->unk61 == 0)
                    {
                        joint->func_slot60();
                    }

                    wave_position.x = joint->unk9c;
                    wave_position.y = joint->unkac;
                    wave_position.z = joint->unkbc;
                    wave_position.w = 1.0f;
                    wave_rotation = rotation;
                }

                shoot_current_fish_wave((Battle338E20Object6*)this, 1, (Battle338E20Object7*)&wave_position.x, (Battle338E20Object8*)&wave_rotation);
                action_step++;
            }

            break;
        }
    }

    battle_enemy_update_action(this);
}

struct Battle339880Object4
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    float unk0c;
};

/** @brief Run the special attack: send out three rings, eight ticks apart. Only the first one hits. */
void BattleCurrentFishActor::update_special_attack_1()
{
    Battle339880Object4 trail_settings;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[action]->timings[0];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->start_frame))
        {
            LibTransform* node = (LibTransform*)lib_find_named_entry((LibEntryManager*)model, (char*)D_3E7360);

            if (!node->matrix_ready)
            {
                node->update_transform_matrix();
            }

            wave_position.x = node->transform.m[0][3];
            wave_position.y = node->transform.m[1][3];
            wave_position.z = node->transform.m[2][3];
            wave_position.w = 1.0f;
            wave_position.y = position.y - 15.0f;
            trail_settings.unk00 = 0xBFC90FDB;
            trail_settings.unk0c = 1.0f;
            trail_settings.unk04 = 0;
            trail_settings.unk08 = 0;
            lib_quaternion_from_euler((FieldVec4B*)&wave_rotation, (float*)&trail_settings);
            shoot_current_fish_wave((Battle338E20Object6*)this, 0, (Battle338E20Object7*)&wave_position.x, (Battle338E20Object8*)&wave_rotation);
            action_timer = 0.0f;
            action_step++;
        block_15:;
        }

        break;
    case 1:
    case 2:
        float ticks = action_timer + g_frame_ticks;
        action_timer = ticks;

        if (!(ticks < 8.0f))
        {
            shoot_current_fish_wave((Battle338E20Object6*)this, 0x100, (Battle338E20Object7*)&wave_position.x, (Battle338E20Object8*)&wave_rotation);
            action_timer = 0.0f;
            action_step++;
            goto block_15;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Pick the variant from the character number. */
void BattleCurrentFishActor::on_model_created()
{
    switch (record->character_id)
    {
    case 5:
        variant = 0;
        break;
    case 0x76:
        variant = 1;
        break;
    case 0x77:
        variant = 2;
        break;
    case 120:
        variant = 3;
        break;
    case 0x79:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
