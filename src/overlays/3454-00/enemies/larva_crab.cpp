#include "overlays/3454-00/enemies/larva_crab.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_behavior.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleEffect;
struct BattleIndexedData;
class LibTransform;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;
struct Obj27E060;

struct Battle320AB0Object3;
struct Battle320DA0Object8;
class Battle321480Object8;
class Battle321930Object2;
class Battle321930Object3;

extern u8 D_3E2D98[];
extern u8 D_3E2DB0[];
extern u8 D_3E2DC8[];
extern u8 D_3E2DE0[];
extern u8 D_3E2E00[];
extern u8 D_3E2E10[];
extern u8 D_3E3CB0[];
extern u8 D_3E3CC0[];
extern u8 D_3E3CD0[];

class Battle320AB0Object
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

    virtual s32 func_slot54(s32 value0, s32 value1, s32 value2, s32 value3);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x1F0];
    s32 unk290;
    s32 unk294;
    s32 unk298;
    float unk29c;
    u8 unk2a0[0x8];
    s32 unk2a8;
    u8 unk2ac[0x88];
    s32 unk334;
    BattleLarvaCrabActor* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x3A];
    s8 unk39a;
    u8 unk39b[0xBE];
    s8 unk459;
    u8 unk45a[0x6];
    FieldVec4A unk460;
    u8 unk470[0x58];
    Battle320AB0Object3* unk4c8;
    s32 unk4cc;
    float unk4d0;
    u8 unk4d4[0x21];
    s8 unk4f5;
    u8 unk4f6[0x2];
    s8 unk4f8;
    u8 unk4f9[0x7];
    s32 unk500;
    u8 unk504[0xC];
    s32 unk510;
};

class Battle320AB0Object2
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

struct Battle320AB0Object5
{
    FieldVec4A unk00;
};

struct Battle320AB0Object6
{
    FieldVec4A unk00;
};

struct Battle320AB0Object7
{
    FieldVec4A unk00;
};

struct Battle320AB0Object4
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
};

struct Battle320AB0Object3
{
    u8 unk0[0xD0];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x105];
    s8 unk1dd;
    u8 unk1de[0x4E];
    s32 unk22c;
};

struct Battle320AB0Object8
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    Battle320AB0Object* unk0c;
};

/**
 * @brief Shoot a larva crab shot.
 * @param self Enemy.
 * @param files Record numbers and flags of the shot.
 * @param position Start of the shot.
 * @param rotation Rotation, or null.
 * @param velocity Velocity of the shot.
 * @param handle Receives slot and serial of the effect, or null.
 * @param duration Life time in ticks.
 * @return The shot, or null if it could not be made.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* shoot_larva_crab_shot(BattleLarvaCrabActor* self, Battle320AB0Object4* files, Battle320AB0Object5* position, Battle320AB0Object6* rotation,
                            Battle320AB0Object7* velocity, Battle320AB0Object8* handle, float duration)
{
    s32 shape_data;
    Battle320AB0Object* shot = (Battle320AB0Object*)new (0) BattleLarvaCrabShot;
    Battle320AB0Object* shot2 = shot;

    s32 slot = -1;
    s32 serial = -1;

    if (shot2 != 0)
    {
        shot2->unk334 = (s32)self->target;
        shot2->unk338 = self;
        ((Battle320AB0Object2*)&shot2->unk290)->func_slot2C();
        s32 action = self->action;
        shot2->unk358 = 1;
        shot2->unk35c = action;
        shot2->unk4f5 = 1;
        shot2->unk39a = 1;
        set_flight_homing((Battle3C9A30Object*)&shot2->unk460, 0, 0, 0.0f);
        shot2->unk60 = position->unk00;

        if (rotation != 0)
        {
            shot2->unk90 = rotation->unk00;
        }

        shot2->unk460 = velocity->unk00;
        shot2->unk298 = 1;
        shot2->unk29c = duration;
        set_hit_flash((Battle3B4160Object*)&shot2->unk290, 2, 0);
        s32 shape_index = files->unk08;
        void* records = (void*)((s32)self + 0xCC0);

        if (shape_index >= 0)
        {
            s32 record_entry = battle_get_indexed_entry((BattleIndexedData*)records, shape_index);
            shape_data = battle_get_indexed_entry((BattleIndexedData*)records, files->unk08 + 1);
            shape_data = battle_copy_aligned(record_entry, shape_data - record_entry);
        }
        else
        {
            shot2->unk4f8 = 0;
            shape_data = 0;
        }

        shot2->unk459 = 1;
        bool has_failed = 1;

        if (shot2->func_slot54(battle_get_indexed_entry((BattleIndexedData*)records, files->unk00),
                               battle_get_indexed_entry((BattleIndexedData*)records, files->unk04), shape_data, 1) != 0)
        {
            void* effects = g_battle->app->effects;
            slot = battle_add_effect((Battle243E90Object3*)effects, shot2, 1, 2);

            if (slot >= 0)
            {
                shot2->unk290 = 2;
                shot2->unk294 = slot;
                serial = battle_get_effect_serial((Battle243E00Object2*)effects, 2, slot);
                has_failed = 0;

                if (files->unk0c >= 0)
                {
                    Battle320AB0Object3* effect = (Battle320AB0Object3*)create_unplaced_enemy_effect(self, files->unk0c);

                    if (effect != 0)
                    {
                        s32 flags = files->unk10;
                        shot2->unk4c8 = effect;
                        shot2->unk4cc = flags;
                        shot2->unk4d0 = 1.0f;
                        effect->unk22c++;
                        effect->unk1dd = 1;
                    }
                }
            }
        }

        if (has_failed)
        {
            shot2->func_slot10();
            shot2 = 0;
            FlushCache(0);
        }
    }

    if (handle != 0)
    {
        handle->unk00 = slot;
        handle->unk04 = serial;
        handle->unk08 = 2;
        handle->unk0c = shot2;
    }

    return shot2;
}

struct Battle320DA0Object4
{
    u8 unk00[0x58];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x404];
    u8 unk460[1];
};

struct Battle320DA0Object10
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    float unk0c;
};

struct Battle320DA0Object7
{
    u8 unk00[0x58];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x404];
    u8 unk460[1];
};

struct Battle320DA0Object11
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    float unk0c;
};

struct Battle320DA0Object8
{
    u8 unk00[0x7D4];
    float unk7d4;
};

s32 func_00473940(void* object0, const char* name);

/** @brief Run skill 2: fire homing shots from two joints in turn, for three rounds. */
void BattleLarvaCrabActor::update_skill_2()
{
    FieldVec4A joint_position;
    FieldVec4A joint_position2;
    Battle320DA0Object10 homing;
    Battle320DA0Object11 homing2;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        skill_effect.object =
            (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E2DC8, (Battle27BD10Object4*)&position, (Battle27BD10Object5*)&rotation,
                                                     (s32)model, (Battle27BD10Object6*)&skill_effect.slot, 0.0f);

        BattleEffect* effect = skill_effect.get();

        if (is_other_object(effect, 0) != 0)
        {
            right_billboard_node = (s32)lib_find_named_entry((LibEntryManager*)effect->model, (char*)D_3E3CB0);
            left_billboard_node = (s32)lib_find_named_entry((LibEntryManager*)skill_effect.object->model, (char*)D_3E3CC0);
            *(s32*)((u8*)this + 0x2FA0) = func_00473940(skill_effect.object->model, (const char*)D_3E3CD0);
            ring_node2 = func_00473940(skill_effect.object->model, (const char*)D_3E3CD0);
            this->ring_phase = 0.0f;
            loop_motion_section((BattleActor*)skill_effect.object, 2, 1, 2, 0);
            volley_count = 3;
            action_step++;
            this->action_counter2 = 0;
            action_counter3 = 1;
        }
        else
        {
            action_step = 3;
        }

        break;
    case 1:
        BattleEffect* effect2 = skill_effect.get();

        if (is_other_object(effect2, 0) != 0 && action_counter3 == 0)
        {
            BattleActionTiming* target6 = &action_data[action]->timings[0];

            if (!(battle_get_part_frame(&effect2->part_set) < (float)(u32)target6->end_frame))
            {
                LibTransform* control_joint4 = this->control_joint4;

                if (!control_joint4->matrix_ready)
                {
                    control_joint4->update_transform_matrix();
                }

                joint_position.x = control_joint4->transform.m[0][3];
                joint_position.y = control_joint4->transform.m[1][3];
                joint_position.z = control_joint4->transform.m[2][3];
                joint_position.w = 1.0f;
                Battle320DA0Object4* target = (Battle320DA0Object4*)battle_enemy_create_flight((Battle27B490Object5*)this, (Battle27B490Object6*)D_3E2DE0,
                                                                                               1000.0f, (Battle27B490Object7*)&joint_position,
                                                                                               (Battle27B490Object8*)&rotation, (const FieldVec4A*)D_3E2E10, 0);

                if (target != 0)
                {
                    homing.unk00 = 0x3D0EFA35;
                    homing.unk04 = 0x3B2B92A6;
                    homing.unk08 = 0x3E32B8C2;
                    homing.unk0c = 1.0f;
                    set_flight_homing((Battle3C9A30Object*)target->unk460, 2, (Battle3C9A30Object2*)&homing, 60.0f);
                    resident_sound_play_at(g_sound, 0x210, target->unk58, 0, 0, 0x7F, -0x3E8);
                }

                action_counter3 = 1;
            }
        }

        if ((battle_part_is_finished(&part_set) & 0xFF) == 1)
        {
            u8 action_counter2 = this->action_counter2;
            this->action_counter2 = action_counter2 + 1;

            if (action_counter2 == volley_count)
            {
                set_motion(0xC1, 0.0f, 0, 0);
                action_step = 3;
            }
            else
            {
                set_motion(0xC0, 0.0f, 0, 0);
                action_step++;
                action_counter3 = 0;
            }
        }

        break;
    case 2:
        BattleEffect* effect3 = skill_effect.get();

        if (is_other_object(effect3, 0) != 0 && action_counter3 == 0)
        {
            BattleActionTiming* timing = &action_data[action]->timings[0];

            if (!(battle_get_part_frame(&effect3->part_set) < (float)(u32)timing->start_frame))
            {
                LibTransform* joint = (LibTransform*)control_joint3;

                if (!joint->matrix_ready)
                {
                    joint->update_transform_matrix();
                }

                joint_position2.x = joint->transform.m[0][3];
                joint_position2.y = joint->transform.m[1][3];
                joint_position2.z = joint->transform.m[2][3];
                joint_position2.w = 1.0f;
                Battle320DA0Object7* flight = (Battle320DA0Object7*)battle_enemy_create_flight((Battle27B490Object5*)this, (Battle27B490Object6*)D_3E2DE0,
                                                                                               1000.0f, (Battle27B490Object7*)&joint_position2,
                                                                                               (Battle27B490Object8*)&rotation, (const FieldVec4A*)D_3E2E10, 0);

                if (flight != 0)
                {
                    homing2.unk00 = 0x3D0EFA35;
                    homing2.unk04 = 0x3B2B92A6;
                    homing2.unk08 = 0x3E32B8C2;
                    homing2.unk0c = 1.0f;
                    set_flight_homing((Battle3C9A30Object*)flight->unk460, 2, (Battle3C9A30Object2*)&homing2, 60.0f);
                    resident_sound_play_at(g_sound, 0x210, flight->unk58, 0, 0, 0x7F, -0x3E8);
                }

                action_counter3 = 1;
            }
        }

        if ((battle_part_is_finished(&part_set) & 0xFF) == 1)
        {
            set_motion(0xBF, 0.0f, 0, 0);
            action_step = 1;
            action_counter3 = 0;
        }

        break;
    case 3:
        if ((battle_part_is_finished(&part_set) & 0xFF) == 1)
        {
            start_next_state();
            skill_effect.object = 0;
            right_billboard_node = 0;
            left_billboard_node = 0;
            *(s32*)((u8*)this + 0x2FA0) = 0;
            ring_node2 = 0;
            action_step++;
        }

        break;
    }

    if (is_other_object(skill_effect.get(), 0) != 0)
    {
        float ring_phase = this->ring_phase;
        ring_phase += 0.05f;
        float ring_phase2 = ring_phase;

        if (!(ring_phase2 < 1.0f))
        {
            ring_phase2 -= 1.0f;
        }

        this->ring_phase = ring_phase2;

        for (s32 i = 0; i < 2; i++)
        {
            Battle320DA0Object8* ring_node = (Battle320DA0Object8*)*(s32*)((u8*)this + i * 4 + 0x2FA0);

            if (ring_node != 0)
            {
                ring_node->unk7d4 = ring_phase2;
            }
        }
    }

    test_attack_hits((Battle2916B0Object4*)(void*)((s32)this));
}

class Battle321480Object4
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

    u8 unk04[0x4C];
    s32 unk50;
    u8 unk54[0x4];
    s32 unk58;
    u8 unk5c[0x4];
    u8 unk60[1];
    u8 unk61;
    u8 unk62[0x2E];
    u8 unk90[12];
    float unk9c;
    u8 unka0[12];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
    u8 unkc0[0x130];

    u8* get_unk60()
    {
    return unk60;
    }

    u8* get_unk90()
    {
    return unk90;
    }

    u8 unk1f0[128];
    Battle321480Object4* unk270;
    u8 unk274[0x2BC];
    s8 unk530;
    u8 unk531[0x30];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571;
    u8 unk572[0x686];
    s32 unkbf8[2280];
    s32 unk2f98;
    s32 unk2f9c;
    s32 unk2fa0;
    s32 unk2fa4;
    u8 unk2fa8[12];
    s32 unk2fb4;
};

struct Battle321480Object2
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle321480Object3
{
    u8 unk00[0x4];
    u16 unk04;
};

class Battle321480Object8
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

    virtual float func_slot38(s32 value0, s32 value1);
};

/** @brief Run skill 1: shoot one shot and hop back. */
void BattleLarvaCrabActor::update_skill_1()
{
    Battle321480Object4* self = (Battle321480Object4*)this;
    float marker;
    FieldVec4A joint_position;
    FieldVec4A offset_value;

    if (g_battle->status->phase >= 5)
    {
        self->unk570 = 100;
    }

    switch (self->unk570)
    {
    case 0:
        Battle321480Object2* timing = (Battle321480Object2*)(self->unkbf8[self->unk561] + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)timing->unk02))
        {
            self->unk2fb4 = 0;
            self->unk2f98 = 0;
            self->unk2f9c = 0;
            self->unk2fa0 = 0;
            self->unk2fa4 = 0;
            self->unk2fb4 = (s32)create_enemy_model_effect((BattleEnemyActor*)self, (Battle27BD10Object3*)D_3E2D98, (Battle27BD10Object4*)self->get_unk60(),
                                                           (Battle27BD10Object5*)self->get_unk90(), self->unk50, (Battle27BD10Object6*)self->unk2fa8, 0.0f);
            self->unk570++;
        }

        break;
    case 1:
        Battle321480Object3* timing2 = (Battle321480Object3*)(self->unkbf8[self->unk561] + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)timing2->unk04))
        {
            Battle321480Object4* part = self->unk270;

            if (part->unk61 == 0)
            {
                part->func_slot60();
            }

            BattleState* battle = g_battle;
            joint_position.x = part->unk9c;
            joint_position.y = part->unkac;
            joint_position.z = part->unkbc;
            joint_position.w = 1.0f;
            joint_position.y =
                ee_min(joint_position.y, ((Battle321480Object8*)battle->app->stage_holder->stage)->func_slot38((s32)&joint_position, 0) - 150.0f);
            shoot_larva_crab_shot((BattleLarvaCrabActor*)self, (Battle320AB0Object4*)D_3E2DB0, (Battle320AB0Object5*)&joint_position,
                                  (Battle320AB0Object6*)self->get_unk90(), (Battle320AB0Object7*)D_3E2E00, 0, 1000.0f);
            resident_sound_play_at(g_sound, 0x20D, (ResidentSoundEmitter*)self->unk58, 0, 0, 0x7F, -0x1388);
            self->unk570++;
        }

        break;
    }

    offset_value.x = 0.0f;
    offset_value.y = -25.0f;
    offset_value.z = -25.0f;
    offset_value.w = 0.0f;

    FieldVec4A* offset = &offset_value;

    if (g_battle->status->phase >= 5)
    {
        self->unk571 = 100;
    }

    switch (self->unk571)
    {
    case 0:
        get_motion_marker((BattlePartSet*)self->unk1f0, &marker);

        if (!(marker < 1.0f))
        {
            self->unk571++;
            vu0_dot_matrix_rows((void*)(self->unk58 + 0x90), offset, self->unka0);
            self->unk530 = 0;
            resident_sound_play_at(g_sound, 0x210, (ResidentSoundEmitter*)self->unk58, 0, 0, 0x7F, -0x1388);
        }

        break;
    }

    battle_enemy_update_action((BattleEnemyActor*)self);
}

/**
 * @brief Run the special attack: hop back.
 * @param self Enemy.
 * @param unused Unused.
 */
void update_larva_crab_special_attack_1(BattleLarvaCrabActor* self, s32 unused)
{
    float marker;
    FieldVec4A offset_value;
    FieldVec4A* offset = &offset_value;
    offset_value.y = -20.0f;
    offset_value.x = 0.0f;
    offset_value.z = -10.0f;
    offset_value.w = 0.0f;

    if (g_battle->status->phase >= 5)
    {
        self->action_counter2 = 100;
    }

    switch (self->action_counter2)
    {
    case 0:
        get_motion_marker((BattlePartSet*)self->part_set.parts, &marker);

        if (!(marker < 1.0f))
        {
            self->action_counter2++;
            vu0_dot_matrix_rows((void*)((s32)self->sound_emitter + 0x90), offset, (u8*)&self->velocity);
            self->is_on_ground = 0;
            resident_sound_play_at(g_sound, 0x210, self->sound_emitter, 0, 0, 0x7F, -0x1388);
        }

        break;
    }

    battle_enemy_update_action(self);
}

struct Battle321930Object4
{
    u8 unk00[0x544];
    union
    {
    u8 unk544;
    BattleFlagBits unk544_bits;
    };
    u8 unk545[0x2A53];
    Battle321930Object2* unk2f98[4];
    s32 unk2fa8;
    s32 unk2fac;
    s32 unk2fb0;
    void* unk2fb4;
};

class Battle321930Object2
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

    virtual void func_slot38(s32 value0);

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

    u8 unk04[0x4C];
    s8 unk50;
    u8 unk51[0x10];
    u8 unk61;
    u8 unk62[0x1A6];
    Battle321930Object3* unk208;
};

class Battle321930Object3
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

    u8 unk04[0x4D];
    u8 unk51;
    u8 unk52[0xF];
    u8 unk61;
    u8 unk62[0x6E];
    u8 unkd0[1];
};

struct Battle321930Object5
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    FieldVec4A unk20;
    FieldVec4A unk30;
};

/** @brief Turn two nodes of the model to the camera and move the pattern of the two rings. */
void BattleLarvaCrabActor::update()
{
    Battle321930Object4* self = (Battle321930Object4*)this;
    Battle321930Object5 facing_matrix;
    FieldVec4A rotation;
    void* parent_matrix;

    if (self->unk544_bits.is_countered != 0)
    {
        // TODO: The flag is read here but never used, this is a guess at why.
        u8 pause_flags = g_battle->status->pause_flags;

        if (pause_flags == 0)
        {
            pause_flags = 1;
        }

        if (!(battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), self->unk2fb0, self->unk2fa8, self->unk2fac) & 0xFF))
        {
            self->unk2fa8 = -1;
            self->unk2fac = -1;
            self->unk2fb0 = -1;
            self->unk2fb4 = 0;
        }

        s32 i = 0;

        if (is_other_object(self->unk2fb4, 0) != 0)
        {
            while (i < 2)
            {
                Battle321930Object2* right_billboard_node = self->unk2f98[i];

                if (right_billboard_node != 0)
                {
                    if (right_billboard_node->unk61 == 0)
                    {
                        right_billboard_node->func_slot60();
                    }

                    Battle321930Object2* right_billboard_node2 = self->unk2f98[i];
                    Battle321930Object3* parent = right_billboard_node2->unk208;

                    if (parent == 0)
                    {
                        parent_matrix = 0;
                    }
                    else
                    {
                        if (parent->unk61 == 0)
                        {
                            parent->func_slot60();

                            if (right_billboard_node2->unk208->unk51 != 0)
                            {
                                right_billboard_node2->unk50 = 1;
                            }
                        }

                        parent_matrix = right_billboard_node2->unk208->unkd0;
                    }

                    vu0_start_microprogram_2d0_vf1_vf4(parent_matrix);
                    vu0_wait_microprogram();
                    vu0_store_vf1_vf4(&facing_matrix);
                    func_004CBAC0(&rotation, &facing_matrix);
                    self->unk2f98[i]->func_slot38((s32)&rotation);
                    self->unk2f98[i]->func_slot60();
                }

                i++;
            }
        }

        update_enemy_actor((Battle27F800Object4*)self);
    }
}

/**
 * @brief Fade out the effect of the skill and forget its nodes.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleLarvaCrabActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleEffect* target = skill_effect.get();

    if (is_other_object(target, 0) != 0)
    {
        target->is_fading = 1;
        target->fade_rate = 0.035714287f;
        skill_effect.object = 0;
        right_billboard_node = 0;
        left_billboard_node = 0;
        ring_node = 0;
        ring_node2 = 0;
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Pick the variant from the character number and clear the effect. */
void BattleLarvaCrabActor::on_model_created()
{
    switch (record->character_id)
    {
    case 7:
        variant = 0;
        break;
    case 0x7E:
        variant = 1;
        break;
    case 0x7F:
        variant = 2;
        break;
    case 0x80:
        variant = 3;
        break;
    case 0x81:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
