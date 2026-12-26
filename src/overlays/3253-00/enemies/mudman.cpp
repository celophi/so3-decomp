#include "overlays/3253-00/enemies/mudman.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_behavior.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/breath_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_flight_object.h"
#include "overlays/3253-00/effects/multi_wave_object.h"
#include "overlays/3253-00/interface/camera_motion.h"
#include "overlays/3253-00/system/battle_setup.h"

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
            resident_sound_play_at(g_sound, 0x168, body_joint, 0, 0, 0x7F, -0x1B58);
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
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E6D10, 4, (Battle27BF90Object7*)&position,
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

extern u8 D_15DAA0[];
extern s32 D_1B6690;
extern s32 D_3E6BF0[];
extern s32 D_3E6BF4[];
extern u8 D_3E6C00[];
extern FieldVec4A D_3E6C10[];
extern u8 D_3E6C20[];
extern u8 D_3E6C40[];
extern u8 D_3E6C50[];
extern u8 D_3E6C60[];
extern u8 D_3E6C70[];
extern u8 D_3E6C80[];
extern u8 D_3E6C90[];
extern float D_3E6CA0[];
extern u8 D_3E6CB0[];
extern s32 D_3E6CD0[];
extern u8 D_3E6CE0[];
extern u8 D_3E6CF0[];
extern u8 D_3E6D00[];
extern u8 D_3E71A0[];

s32 func_00367960(s32 value0);

struct Battle3146E0Object5
{
    u8 unk00[0x90];
    u8 unk90[352];
    u8 unk1f0[36];
    Battle3146E0Object2* unk214[30];
    ResidentSoundEmitter* unk28c;
    u8 unk290[0x2DA];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x67E];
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
    u8 unk178[0x98];
    u8 unk210[0x96];
    s8 unk2a6;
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
            Battle3146E0Object2* joint = self->unk214[D_3E6CD0[self->unk570]];

            if (joint->unk61 == 0)
            {
                joint->func_slot60();
            }

            node_position.x = joint->unk9c;
            node_position.y = joint->unkac;
            node_position.z = joint->unkbc;
            node_position.w = 1.0f;
            Battle3146E0Object4* flight = (Battle3146E0Object4*)battle_enemy_create_flight_model(
                (Battle27B870Object5*)self, (Battle27B870Object6*)((void*)((s32)((Battle3146E0Object3*)D_3E6CB0) + self->unk570 * 0x10)), 9000.0f,
                (Battle27B870Object7*)&node_position, (Battle27B870Object8*)self->unk90, (Battle27B870Object9*)D_3E6CE0, 0);

            if (flight != 0)
            {
                flight->unk2a6 = 0;
                Battle3146E0Object6 homing;
                homing.unk00 = 0x3C8EFA35;
                homing.unk04 = 0.25f;
                homing.unk08 = 0x3DD67750;
                homing.unk0c = 1.0f;
                set_flight_homing_speeds((Battle3C9A30Object*)flight->unk210, 2, (const FieldVec4A*)&homing, 20.0f);
                resident_sound_play_at(g_sound, 0x168, self->unk28c, 0, 0, 0x7F, -0x1B58);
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
        attack.object = (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E6D00, 4, (Battle27BF90Object7*)&position,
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
            resident_sound_play_at(g_sound, 0x168, body_joint, 0, 0, 0x7F, -0x1B58);
            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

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
            BattleActionTiming* timing = &action_data[action]->timings[0];

            if (!(battle_get_part_frame(&part_set) <= timing->end_frame))
            {
                Battle314CB0Object2* joint = (Battle314CB0Object2*)left_hand_joint;

                if (this->action == 0)
                {
                    if (joint->unk61 == 0)
                    {
                        joint->func_slot60();
                    }

                    FieldVec4A node_position;
                    node_position.x = joint->unk9c;
                    node_position.y = joint->unkac;
                    node_position.z = joint->unkbc;
                    node_position.w = 1.0f;
                    node_position.y = ((Battle314CB0Object5*)g_battle->app->stage_holder->stage)->func_slot38((s32)&node_position, 0);
                    FieldVec4A size;
                    FieldVec4A end_size;
                    clear_vector((LibVector4*)&size);
                    clear_vector((LibVector4*)&end_size);
                    Battle314CB0Particles particles;
                    Battle314CB0Layer* layers = particles.layers;
                    layers[0].unk30 = -200.0f;
                    layers[0].unk34 = -120.0f;
                    layers[0].unk3c = 0;
                    layers[0].color = 0xA0FFFFFF;

                    if (this->action == 0)
                    {
                        layers[0].unk38 = 30.0f;
                        size.x = size.y = 800.0f;
                        end_size.x = end_size.y = 800.0f;
                    }
                    else
                    {
                        layers[0].unk38 = 20.0f;
                        size.x = size.y = 500.0f;
                        end_size.x = end_size.y = 500.0f;
                    }

                    layers[0].size = size;
                    layers[0].end_size = end_size;
                    layers[1].unk30 = -200.0f;
                    layers[1].unk34 = -120.0f;
                    layers[1].unk38 = 0.0f;
                    layers[1].unk3c = 0;
                    layers[1].color = 0x10FFFFFF;

                    if (this->action == 0)
                    {
                        size.x = size.y = 600.0f;
                        end_size.x = end_size.y = 600.0f;
                    }
                    else
                    {
                        size.x = size.y = 300.0f;
                        end_size.x = end_size.y = 300.0f;
                    }

                    layers[1].size = size;
                    layers[1].end_size = end_size;
                    particles.position = node_position;
                    particles.unkb0 = 0x24;
                    particles.unkb4 = -1;
                    particles.unkb8 = 0;
                    particles.unkbc = 0;
                    LibTransform* wave = (LibTransform*)battle_create_multi_wave((Battle39FAD0Object6*)&particles, 1, 0);

                    if (this->action == 1)
                    {
                        FieldVec4A turn;
                        func_004E8EE0(&turn, &FieldVec4A(0.0f, 1.5707964f, 0.0f, 0.0f));
                        wave->set_orientation((const LibVector4*)&turn);
                    }
                }

                if (this->action == 0)
                {
                    resident_sound_play_at(g_sound, 0x21D, (ResidentSoundEmitter*)joint, 0, 0, 90, 0xBB8);
                    shake_size = 15;
                }
                else
                {
                    resident_sound_play_at(g_sound, 0x21D, (ResidentSoundEmitter*)joint, 0, 0, 90, 0xFA0);
                    shake_size = 10;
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
                (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E6CF0, 4, (Battle27BF90Object7*)&position,
                                                                 (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&attack.slot, 0.0f);
            action_step++;
            break;
        case 1:
            BattleActionTiming* timing2 = &action_data[action]->timings[0];

            if (!(battle_get_part_frame(&part_set) <= timing2->start_frame))
            {
                resident_sound_play_at(g_sound, 0x168, body_joint, 0, 0, 0x7F, -0x1B58);
                action_step++;
            }

            break;
        }
    }

    if (shake_size != 0)
    {
        FieldVec4A shake(shake_size, shake_size, 0.0f, 1.0f);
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

    virtual void func_slot50(s32 value0, float value1);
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

s32 func_004A1120(void* object0, const char* name);

/**
 * @brief Update it once per frame: scroll the mud texture, and for Magma Man let the color and the glow follow their
 *        tracks.
 */
void BattleMudmanActor::update()
{
    float glow;
    FieldVec4A color;
    s32 hp;

    if (flag546 != 0)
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
                Battle3150A0Object2* body_node = (Battle3150A0Object2*)func_004A1120(model, (const char*)D_3E71A0);

                for (s32 i = 0; i < 2; i++)
                {
                    float scroll = scroll_time / D_3E6CA0[i];

                    if (i != 0)
                    {
                        body_node->unk7dc = scroll;
                    }
                    else
                    {
                        body_node->unk7d4 = scroll;
                    }

                    scroll_time += g_frame_ticks;

                    if (!(scroll_time <= D_3E6CA0[i]))
                    {
                        scroll_time = 0.0f;
                    }
                }

                if (variant == 5)
                {
                    ((Battle3150A0Object5*)color_track)->func_slot50((s32)&color, color_time);
                    color.w = this->scale.w;
                    battle_effect_body_set_color((Battle270810Object6*)this, &color);
                    color_time += g_frame_ticks;

                    if (!(color_time <= 200.0f))
                    {
                        color_time = 0.0f;
                    }

                    if (glow_material != 0)
                    {
                        ((Battle3150A0Object6*)glow_track)->func_slot50((s32)&glow, glow_time);
                        (glow_material)->unk5c = glow;
                        glow_time += g_frame_ticks;

                        if (!(glow_time <= 200.0f))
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

extern Battle315370Object8 D_3DE110;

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

    virtual Battle3150A0Object4* func_slotB0();
};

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
        color_track = (Battle315370Object*)func_00367820(D_1B6694);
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
        Battle315370Object8 glow_keys = D_3DE110;
        glow_track = (Battle315370Object3*)func_00367960(D_1B6690);
        ((Battle315370Object3*)glow_track)->func_slot0C(3);
        ((Battle315370Object3*)glow_track)->func_slot18(0);
        ((Battle315370Object3*)glow_track)->func_slot20((s32)&glow_keys.unk00[0], 0.0f, 0, 0);
        ((Battle315370Object3*)glow_track)->func_slot20((s32)&glow_keys.unk00[1], 65.0f, 0, 0);
        ((Battle315370Object3*)glow_track)->func_slot20((s32)&glow_keys.unk00[2], 200.0f, 0, 0);
        Battle315370Object4* node2 = (Battle315370Object4*)func_004A1120(model, (const char*)D_3E71A0);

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

    find_model_joints((Battle2A1390Object4*)this);
}
