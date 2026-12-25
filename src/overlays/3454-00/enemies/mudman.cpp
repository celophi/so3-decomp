#include "overlays/3454-00/enemies/mudman.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_behavior.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/breath_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/effects/multi_wave_object.h"
#include "overlays/3454-00/interface/camera_motion.h"
#include "overlays/3454-00/system/battle_setup.h"

/**
 * @brief Add the actor to the list of those the ground wave has hit.
 * @param hit_actor Actor that was hit.
 * @param attack_kind Kind of the attack, 1 for actions and skills.
 * @param attack_index Action number of the attack.
 */
void BattleMudmanActor::record_damage_dealt(void* hit_actor, s32 attack_kind, s32 attack_index, s32, s32, u8)
{
    if (attack_kind == 1 && attack_index == 0)
    {
        hit_actors[hit_actor_count] = (s32)hit_actor;
        hit_actor_count++;
    }
}

struct Battle3142A0Object3
{
    u8 unk00[0x4];
    u16 unk04;
};

struct Battle3142A0Object6
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleMudmanActor* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

/** @brief Run Poisonous Punch: let a breath come out of the hand and create the attack. */
void BattleMudmanActor::update_skill_3()
{
    Battle3142A0Object6 breath_settings;
    Battle3142A0Object3* records;

    if (g_battle->status->phase >= 5)
    {
        BattleBreathObject* breath = this->breath;

        if (breath != 0)
        {
            breath->stop();
            this->breath = 0;
        }

        action_step = 100;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action] + 0x20);
        float frame = battle_get_part_frame((BattlePartSet*)part_set.parts);
        u16 start_frame = timing->start_frame;
        float start_time = (float)(u32)start_frame;

        if (!(frame < start_time - 15.0f))
        {
            s32 joint = right_hand_joint;
            records = (Battle3142A0Object3*)&effect_records;
            memcpy(&breath_settings, (void*)battle_get_indexed_entry((BattleIndexedData*)records, 0x20), 0x160);
            breath_settings.unkb8 = battle_get_indexed_entry((BattleIndexedData*)records, 0x1D);
            breath_settings.unk124 = this;
            breath_settings.unk128 = 1;
            breath_settings.unk12c = action;
            this->breath = battle_create_breath(this, &breath_settings, joint, 2, 1, 0.0f);
            action_step++;
        }

        break;
    case 1:
        BattleActionTiming* timing2 = (BattleActionTiming*)((s32)action_data[action] + 0x20);
        float frame2 = battle_get_part_frame((BattlePartSet*)part_set.parts);
        u16 start_frame2 = timing2->start_frame;
        float start_time2 = (float)(u32)start_frame2;

        if (!(frame2 < start_time2))
        {
            resident_sound_play_at(g_sound, 0x1A2, body_joint, 0, 0, 0x7F, -0x1B58);
            action_step++;
        }

        break;
    case 2:
        records = (Battle3142A0Object3*)((s32)action_data[action] + 0x20);
        float frame3 = battle_get_part_frame((BattlePartSet*)part_set.parts);
        u16 end_frame = records->unk04;
        float end_time = (float)(u32)end_frame;

        if (!(frame3 < 6.0f + end_time))
        {
            BattleBreathObject* breath2 = this->breath;

            if (breath2 != 0)
            {
                breath2->stop();
                this->breath = 0;
            }

            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run Mudman Blast: create the attack and start its sequence. */
void BattleMudmanActor::update_skill_2()
{
    u8 next_step;

    if (g_battle->status->phase >= 5)
    {
        this->attack.object = 0;
        action_step = 100;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        this->attack.object =
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E3230, 4, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 60.0f);

        void* attack = (void*)(s32)this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            start_effect_sequencer((BattleGeneralAttack*)(Battle3B3060Object3*)attack, (void*)battle_get_indexed_entry(&effect_records, 0x21), 0);
        }

        next_step = action_step + 1;
        action_step = next_step;
        break;
    case 1:
        BattleActionTiming* timing = &action_data[action]->timings[1];
        float frame = battle_get_part_frame(&part_set);
        u16 start_frame = timing->start_frame;
        float start_time = (float)(u32)start_frame;

        if (!(frame < start_time))
        {
            this->attack.object = 0;
            next_step = action_step + 1;
            action_step = next_step;
            break;
        }

        break;
    }

    battle_enemy_update_action(this);
}

class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattleIndexedDataBlock;
struct BattlePartSet;
struct IndexedRecordTableOwnertext_003C1A40;
struct Obj27E060;

struct Battle27B490Object9;
struct Battle27B870Object5;
struct Battle27B870Object6;
struct Battle27B870Object7;
struct Battle27B870Object8;
struct Battle27B870Object9;
class Battle3146E0Object2;
struct Battle314A50Object2;
struct Battle314A50Object3;
class Battle314CB0Object2;
struct Battle3150A0Object;
class Battle3150A0Object5;
class Battle3150A0Object6;
class Battle315370Object;
class Battle315370Object3;
class Battle315670Object10;
struct Battle315670Object3;
struct Battle315670Object4;
struct Battle315670Object5;
struct Battle315670Object6;
class Battle315DD0Object2;
struct Battle315DD0Object5;
struct Battle316140Object4;
class Battle316560Object4;
struct Battle316B20Object7;
struct Battle317090Object2;
struct Battle317090Object3;
struct Battle3A4380Object;
struct Battle3B5CC0Object7;
struct Battle3B6630Object;

extern u8 D_1636C0[];
extern s32 D_1B6664;
extern s32 D_3E3110[];
extern s32 D_3E3114[];
extern u8 D_3E3120[];
extern FieldVec4A D_3E3130[];
extern u8 D_3E3140[];
extern u8 D_3E3160[];
extern u8 D_3E3170[];
extern u8 D_3E3180[];
extern u8 D_3E3190[];
extern u8 D_3E31A0[];
extern u8 D_3E31B0[];
extern float D_3E31C0[];
extern u8 D_3E31D0[];
extern s32 D_3E31F0[];
extern u8 D_3E3200[];
extern u8 D_3E3210[];
extern u8 D_3E3220[];
extern u8 D_3E3BB8[];

s32 func_003745E0(s32 value0);

struct Battle3146E0Object5
{
    u8 unk00[0x90];
    u8 unk90[352];
    u8 unk1f0[36];
    Battle3146E0Object2* unk214[30];
    ResidentSoundEmitter* unk28c;
    u8 unk290[0x2D1];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x687];
    s32 unkbf8[1];
};

struct Battle3146E0Object
{
    u8 unk00[0x2];
    u16 unk02;
    u16 unk04;
};

class Battle3146E0Object2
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

struct Battle3146E0Object7
{
    u8 unk00[0x10];
};

struct Battle3146E0Object3
{
    Battle3146E0Object7 unk00[1];
};

struct Battle3146E0Object4
{
    u8 unk0[0x174];
    s32 unk174;
    u8 unk178[0xA8];
    u8 unk220[150];
    s8 unk2b6;
};

struct Battle3146E0Object6
{
    s32 unk00;
    float unk04;
    s32 unk08;
    float unk0c;
};

/** @brief Run Mudman Punch: shoot two homing pieces of mud, one after the other. */
void BattleMudmanActor::update_skill_1()
{
    Battle3146E0Object5* self = (Battle3146E0Object5*)this;
    FieldVec4A node_position;
    Battle3146E0Object6 homing;
    float end_frame;

    if (g_battle->status->phase >= 5)
    {
        self->unk570 = 100;
    }

    s32 step = self->unk570;

    switch (step)
    {
    case 0:
    case 1:
        Battle3146E0Object* timing = (Battle3146E0Object*)(self->unkbf8[self->unk561] + 0x20);

        end_frame = step == 0 ? (float)(u32)timing->unk02 : (float)(u32)timing->unk04;

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < end_frame))
        {
            Battle3146E0Object2* joint = self->unk214[D_3E31F0[self->unk570]];

            if (joint->unk61 == 0)
            {
                joint->func_slot60();
            }

            node_position.x = joint->unk9c;
            node_position.y = joint->unkac;
            node_position.z = joint->unkbc;
            node_position.w = 1.0f;
            Battle3146E0Object4* flight = (Battle3146E0Object4*)battle_enemy_create_flight_model(
                (Battle27B870Object5*)self, (Battle27B870Object6*)((void*)((s32)((Battle3146E0Object3*)D_3E31D0) + self->unk570 * 0x10)), 9000.0f,
                (Battle27B870Object7*)&node_position, (Battle27B870Object8*)self->unk90, (Battle27B870Object9*)D_3E3200, 0);

            if (flight != 0)
            {
                flight->unk2b6 = 0;
                homing.unk00 = 0x3C8EFA35;
                homing.unk04 = 0.25f;
                homing.unk08 = 0x3DD67750;
                homing.unk0c = 1.0f;
                set_flight_homing((Battle3C9A30Object*)flight->unk220, 2, (Battle3C9A30Object2*)&homing, 20.0f);
                resident_sound_play_at(g_sound, 0x1A2, self->unk28c, 0, 0, 0x7F, -0x1B58);
            }

            self->unk570++;
        }

        break;
    }

    battle_enemy_update_action((BattleEnemyActor*)self);
}

/** @brief Run the special attack: create the attack and play its sound when it starts to hit. */
void BattleMudmanActor::update_special_attack_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        attack.object = (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E3220, 4, (Battle27BF90Object7*)&position,
                                                                         (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&attack.slot, 0.0f);
        action_step++;
        break;
    case 1:
        BattleActionTiming* timing = &action_data[action]->timings[0];
        float frame = battle_get_part_frame(&part_set);
        u16 start_frame = timing->start_frame;
        float start_time = (float)(u32)start_frame;

        if (!(frame <= start_time))
        {
            resident_sound_play_at(g_sound, 0x1FA, body_joint, 0, 0, 0x7F, -0x1B58);
            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle314A50Object2
{
    u8 unk00[0x78];
    Battle314A50Object3* unk78[1];
};

struct Battle314A50Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x174];
    float unk698;

    float get_unk698() const
    {
    return unk698;
    }

    float get_unk520() const
    {
    return unk520;
    }
};

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

/**
 * @brief Hit every opponent within 500 of a point that this attack has not hit yet, and knock it back.
 * @param self Enemy that acts.
 * @param center Center of the area.
 */
void hit_actors_near_mudman(BattleMudmanActor* self, FieldVec4A* center)
{
    s32 side = battle_get_side(self->target, 0) & 0xFF;
    Battle314A50Object2* characters = (Battle314A50Object2*)g_battle->app->characters;
    s32 index = 0;

    while (index < 0xB)
    {
        Battle314A50Object3* actor = characters->unk78[index];

        if (actor != 0 && (side & 0xFF) == (battle_get_side((BattleActor*)actor, 0) & 0xFF) && !battle_actor_is_down((BattleActor*)actor) &&
            !is_out_of_battle((const BattleObjectB84*)actor))
        {
            bool is_new_target = 1;
            s32 index2 = 0;

            while (index2 < self->hit_actor_count)
            {
                if ((s32)actor == self->hit_actors[index2])
                {
                    is_new_target = 0;
                    break;
                }

                index2++;
            }

            if (is_new_target && is_actor_in_range(center, (BattleActor*)((s32)actor), 500.0f))
            {
                FieldVec4A position = actor->unk60;
                FieldVec4A hit_position = position;
                float height = 0.35f * actor->get_unk698();
                hit_position.y -= height;
                float x = center->x - hit_position.x;
                float z = center->z - hit_position.z;
                float length = ee_rsqrt(1.0f, x * x + z * z);
                x *= length;
                z *= length;
                float reach = 1.15f * actor->get_unk520();
                hit_position.x += x * reach;
                hit_position.z += z * reach;
                self->unk541_bits.touches_ground = 1;
                self->knockback_forward = 40.0f;
                self->knockback_up = 35.0f;
                battle_apply_attack_hit(self, actor, &hit_position, 1, self->action, center, 0xC0, 0, 0);
                self->unk541_bits.touches_ground = 0;
            }
        }

        index++;
    }
}

class Battle314CB0Object2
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

    virtual float func_slot60();

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

class Battle314CB0Object5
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

struct Battle314CB0Layer
{
    FieldVec4A size;
    FieldVec4A end_size;
    u8 unk20[0x10];
    float unk30;
    float unk34;
    float unk38;
    s32 unk3c;
    u8 unk40[0x4];
    u32 color;
    u8 unk48[0x8];
};

struct Battle314CB0Particles
{
    Battle314CB0Layer layers[2];
    FieldVec4A position;
    s32 unkb0;
    s16 unkb4;
    s32 unkb8;
    s32 unkbc;
};

/**
 * @brief Run the current attack. Most of them pound the ground, which sends waves out and shakes the camera. The close
 *        heavy one is a plain attack.
 */
void BattleMudmanActor::update_attack()
{
    FieldVec4A node_position;
    FieldVec4A size;
    FieldVec4A end_size;
    Battle314CB0Particles particles;
    FieldVec4A shake;

    if (g_battle->status->phase >= 5)
    {
        attack.object = 0;
        action_step = 100;
    }

    s32 action = this->action;
    s32 shake_size = 0;

    if (action != 6)
    {
        switch (action_step)
        {
        case 0:
            hit_actor_count = 0;
            action_step++;
            break;
        case 1:
            BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action] + 0x20);

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) <= (float)(u32)timing->end_frame))
            {
                Battle314CB0Object2* joint = (Battle314CB0Object2*)left_hand_joint;

                if (this->action == 0)
                {
                    if (joint->unk61 == 0)
                    {
                        joint->func_slot60();
                    }

                    node_position.x = joint->unk9c;
                    node_position.y = joint->unkac;
                    node_position.z = joint->unkbc;
                    node_position.w = 1.0f;
                    node_position.y = ((Battle314CB0Object5*)g_battle->app->stage_holder->stage)->func_slot38((s32)&node_position, 0);
                    particles.layers[0].color = 0xA0FFFFFF;
                    clear_vector((LibVector4*)&size);
                    particles.layers[0].unk38 = 30.0f;
                    clear_vector((LibVector4*)&end_size);
                    particles.layers[0].unk30 = -450.0f;
                    particles.layers[0].unk34 = -260.0f;
                    particles.layers[0].unk3c = 0;
                    size.x = size.y = 1500.0f;
                    end_size.x = end_size.y = 2000.0f;
                    particles.layers[1].unk30 = -450.0f;
                    particles.layers[1].unk34 = -260.0f;
                    particles.layers[1].unk38 = 0.0f;
                    particles.layers[1].unk3c = 0;
                    particles.layers[1].color = 0x10FFFFFF;
                    particles.layers[0].size = size;
                    particles.layers[0].end_size = end_size;
                    size.x = size.y = 400.0f;
                    end_size.x = end_size.y = 800.0f;
                    particles.layers[1].size = size;
                    particles.layers[1].end_size = end_size;
                    particles.position = node_position;
                    particles.unkb0 = 0x1E;
                    particles.unkb4 = -1;
                    particles.unkb8 = 0;
                    particles.unkbc = 0;
                    (s32) battle_create_multi_wave((Battle39FAD0Object6*)&particles, 1, 0);
                    hit_actors_near_mudman(this, &node_position);
                }

                shake_size = 20;

                if (this->action == 0)
                {
                    resident_sound_play_at(g_sound, 0x257, (ResidentSoundEmitter*)joint, 0, 0, 90, 0xBB8);
                }
                else
                {
                    resident_sound_play_at(g_sound, 0x257, (ResidentSoundEmitter*)joint, 0, 0, 90, 0xFA0);
                }

                action_step++;
            }

            break;
        }
    }
    else if (action == 6)
    {
        switch (action_step)
        {
        case 0:
            attack.object =
                (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E3210, 4, (Battle27BF90Object7*)&position,
                                                                 (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&attack.slot, 0.0f);
            action_step++;
            break;
        case 1:
            BattleActionTiming* timing2 = (BattleActionTiming*)((s32)action_data[action] + 0x20);

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) <= (float)(u32)timing2->start_frame))
            {
                resident_sound_play_at(g_sound, 0x20C, body_joint, 0, 0, 0x7F, -0x1B58);
                action_step++;
            }

            break;
        }
    }

    if (shake_size != 0)
    {
        shake.w = 1.0f;
        float shake_value = shake_size;
        shake.x = shake_value;
        shake.y = shake_value;
        shake.z = 0.0f;
        start_battle_camera_shake_at(g_battle->app->camera, &shake, 0, 15.0f, 0.0f);
    }

    battle_enemy_update_action(this);
}

struct Battle3150A0Object
{
    u8 unk00[0x8];
    s32 unk08;
    s32 unk0c;
    u8 unk10[0x78];
    s32 unk88;
    u8 unk8c[0x1C];
    s32 unka8;
};

struct Battle3150A0Object2
{
    u8 unk00[0x7D4];
    float unk7d4;
    u8 unk7d8[0x4];
    float unk7dc;
};

class Battle3150A0Object5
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

    virtual void func_slot50(s32 value0, s32 value1, float value2);
};

class Battle3150A0Object6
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

    virtual void func_slot50(s32 value0, float value1);
};

struct Battle3150A0Object4
{
    u8 unk0[0x8];
    Battle3150A0Object4* unk8;
    u8 unkc[0x34];
    u8 unk40;
    u8 unk41[0x1B];
    float unk5c;
};

/**
 * @brief Update it once per frame: scroll the mud texture, and for Magma Man let the color and the glow follow their
 *        tracks.
 */
void BattleMudmanActor::update()
{
    float glow;
    FieldVec4A color;
    s32 hp;

    if (unk544_bits.is_countered != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->pause_flags == 0 && status->phase <= 8)
        {
            Battle3150A0Object* character = (Battle3150A0Object*)record;
            u32 key = character->unka8;
            s32 stored_hp = character->unk08;

            if (character->unk88 != (key ^ (character->unk0c ^ (stored_hp + key))))
            {
                hp = 5;
            }
            else
            {
                hp = stored_hp ^ 0x7DE3F7E3;
            }

            if (!(hp & 0x2D))
            {
                if (this->body_node != 0)
                {
                    for (s32 i = 0; i < 2; i++)
                    {
                        Battle3150A0Object2* body_node = this->body_node;
                        float scroll = scroll_times[i] / D_3E31C0[i];

                        if (i != 0)
                        {
                            body_node->unk7dc = scroll;
                        }
                        else
                        {
                            body_node->unk7d4 = scroll;
                        }

                        float time = scroll_times[i] + g_frame_ticks;
                        scroll_times[i] = time;

                        if (!(time < D_3E31C0[i]))
                        {
                            scroll_times[i] = 0.0f;
                        }
                    }
                }

                if (variant == 5)
                {
                    ((Battle3150A0Object5*)color_track)->func_slot50((s32)&color, key, color_time);
                    color.w = this->scale.w;
                    battle_effect_body_set_color((Battle270810Object6*)this, &color);
                    float time2 = color_time + g_frame_ticks;
                    color_time = time2;

                    if (!(time2 < 200.0f))
                    {
                        color_time = 0.0f;
                    }

                    if (glow_material != 0)
                    {
                        ((Battle3150A0Object6*)glow_track)->func_slot50((s32)&glow, glow_time);
                        (glow_material)->unk5c = glow;
                        float time3 = glow_time + g_frame_ticks;
                        glow_time = time3;

                        if (!(time3 < 200.0f))
                        {
                            glow_time = 0.0f;
                        }
                    }
                }
            }
        }

        update_enemy_actor((Battle27F800Object4*)this);
    }
}

/**
 * @brief End the breath and fade the attack out when the state changes.
 * @param new_state State the enemy enters.
 * @param previous_state State the enemy leaves.
 */
void BattleMudmanActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleGeneralAttack* attack = this->attack.get();

    if (is_other_object(attack, 0) != 0)
    {
        attack->is_fading = 1;
        attack->fade_rate = 0.035714287f;
        this->attack.object->advances_motion = 0;
        this->attack.object = 0;
    }

    BattleBreathObject* breath = this->breath;

    if (breath != 0)
    {
        breath->stop();
        this->breath = 0;
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

class Battle315370Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C(s32 value0);

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18(s32 value0);

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);
};

struct Battle315370Object9
{
    s32 unk00;
    s32 unk04;
    float unk08;
    float unk0c;
};

struct Battle315370Object8
{
    float unk00[3];
};

extern Battle315370Object8 D_3DDAF0;

class Battle315370Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C(s32 value0);

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18(s32 value0);

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);
};

class Battle315370Object4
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

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7C();

    virtual void func_slot80();

    virtual void func_slot84();

    virtual void func_slot88();

    virtual void func_slot8C();

    virtual void func_slot90();

    virtual void func_slot94();

    virtual void func_slot98();

    virtual void func_slot9C();

    virtual void func_slotA0();

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual void func_slotAC();

    virtual Battle3150A0Object4* func_slotB0();
};

s32 func_00473940(void* object0, const char* name);

/**
 * @brief Store which kind of this enemy it is, find the joints and the body in the new model, and make the color and
 *        glow tracks for Magma Man.
 */
void BattleMudmanActor::on_model_created()
{
    FieldVec4A scale;
    Battle315370Object9 bright_color;
    FieldVec4A scale2;

    switch (record->character_id)
    {
    case 0x57:
        variant = 0;
        break;
    case 0x1E6:
        variant = 1;
        break;
    case 0x1E7:
        variant = 2;
        break;
    case 0x1E8:
        variant = 3;
        break;
    case 0x1E9:
        variant = 4;
        break;
    case 0x231:
        variant = 5;
        color_track = (Battle315370Object*)func_003744C0(D_1B6668);
        ((Battle315370Object*)color_track)->func_slot0C(3);
        ((Battle315370Object*)color_track)->func_slot18(0);
        scale.x = 1.0f;
        scale.y = 1.0f;
        scale.z = 1.0f;
        scale.w = 1.0f;
        ((Battle315370Object*)color_track)->func_slot20((s32)&scale, 0.0f, 0, 0);
        bright_color.unk00 = 0x3FB33333;
        bright_color.unk04 = 0x3F8CCCCD;
        bright_color.unk08 = 1.0f;
        bright_color.unk0c = 1.0f;
        ((Battle315370Object*)color_track)->func_slot20((s32)&bright_color, 35.0f, 0, 0);
        scale2.x = 1.0f;
        scale2.y = 1.0f;
        scale2.z = 1.0f;
        scale2.w = 1.0f;
        ((Battle315370Object*)color_track)->func_slot20((s32)&scale2, 200.0f, 0, 0);
        Battle315370Object8 glow_keys = D_3DDAF0;
        glow_track = (Battle315370Object3*)func_003745E0(D_1B6664);
        ((Battle315370Object3*)glow_track)->func_slot0C(3);
        ((Battle315370Object3*)glow_track)->func_slot18(0);
        ((Battle315370Object3*)glow_track)->func_slot20((s32)&glow_keys.unk00[0], 0.0f, 0, 0);
        ((Battle315370Object3*)glow_track)->func_slot20((s32)&glow_keys.unk00[1], 65.0f, 0, 0);
        ((Battle315370Object3*)glow_track)->func_slot20((s32)&glow_keys.unk00[2], 200.0f, 0, 0);
        Battle315370Object4* node2 = (Battle315370Object4*)func_00473940(model, (const char*)D_3E3BB8);

        if (node2 != 0)
        {
            Battle3150A0Object4* node = node2->func_slotB0()->unk8;

            while (true)
            {
                if (node2->func_slotB0() == node)
                {
                    break;
                }

                if (node->unk40 == 2)
                {
                    glow_material = node;
                    break;
                }

                node = node->unk8;
            }
        }

        break;
    }

    body_node = (Battle3150A0Object2*)func_00473940(model, (const char*)D_3E3BB8);
    find_model_joints((Battle2A1390Object4*)this);
}
