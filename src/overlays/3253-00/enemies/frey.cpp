#include "overlays/3253-00/enemies/frey.h"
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
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/effects/general_flight_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"

class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;
struct IndexedRecordTableOwnertext_003C1A40;
struct Obj27E060;

struct Battle2510E0Object6;
struct Battle27B1F0Object3;
struct Battle27B1F0Object4;
struct Battle27B1F0Object5;
class Battle30BE20Object3;
struct Battle30BE20Object7;
struct Battle30C2E0Object;
struct Battle30D720Object4;
struct Battle30D720Object6;
struct Battle30D720Object8;
struct Battle30EC50Object6;
class Battle30F0F0Object6;
class Battle30F8C0Object5;

extern u8 D_3DE140[];
extern s8 D_3DE148[];
extern u8 D_3DE150[];
extern s8 D_3DE158[];
extern u8 D_3E6F00[];
extern u8 D_3E6F10[];
extern u8 D_3E6F20[];
extern u8 D_3E6F30[];
extern s32 D_3E6F40[];
extern s32 D_3E6F50[];
extern u8 D_3E6F60[];
extern u8 D_3E6F70[];
extern u8 D_3E6F80[];
extern s32 D_3E6F90[];
extern u8 D_3E6FA0[];
extern u8 D_3E6FB0[];
extern u8 D_3E6FC0[];
extern u8 D_3E6FD0[];
extern u8 D_3E6FE0[];
extern u8 D_3E6FF0[];
extern u8 D_3E7000[];
extern u8 D_3E7010[];
extern s32 D_3E7030[];
extern s32 D_3E7034[];
extern u8 D_3E7040[];
extern u8 D_3E7050[];
extern u8 D_3E7060[];
extern FieldVec4A D_3E70B0[];
extern u8 D_3E70E8[];
extern u8 D_3E70F8[];

float func_004E7600(void* object0, void* object1);

class Battle30BE20Object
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

    virtual s32 func_slot50(s32 value0, s32 value1, s32 value2);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x30];
    s32 unkd0;
    s32 unkd4;
    s32 unkd8;
    s32 unkdc;
    u8 unke0[0x8];
    s32 unke8;
    u8 unkec[0x88];
    s32 unk174;
    Battle30BE20Object7* unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x2E];
    s8 unk1da;
    u8 unk1db[0x41];
    FieldVec4A unk220;
    u8 unk230[0x78];
    float unk2a8;
    u8 unk2ac[0x9];
    s8 unk2b5;
    u8 unk2b6[0x3];
    s8 unk2b9;
    u8 unk2ba[0x6];
    s32 unk2c0;
    u8 unk2c4[0xC];
    Battle30BE20Object7* unk2d0;
    s32 unk2d4;
};

struct Battle30BE20Object7
{
    u8 unk00[0x5C];
    s32 unk58;
    u8 unk5c[0x22C];
    Battle30BE20Object3* unk28c;
    u8 unk290[0x2DA];
    u8 unk561;
    u8 unk562[0xE];
    s8 unk570;
    u8 unk571;
    u8 unk572[0x60D];
    s32 unkb88;
    u8 unkb8c[0x144];
    u8 unkcc0[0x4];
};

class Battle30BE20Object2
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

class Battle30BE20Object3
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

struct Battle30BE20Object9
{
    float unk00;
    float unk04;
};

extern Battle30BE20Object9 D_3E7070[];

struct Battle30BE20Object8
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    Battle30BE20Object* unk0c;
};

s32 func_00100E70(u32 size, s32 line, const char* file);

/**
 * @brief Shoot one shot from her body. The table entry for the current shot gives the direction.
 * @param self Enemy that acts.
 * @param ref Receives the handle of the shot. May be null.
 * @return The shot, or 0 when it could not be created.
 */
s32 shoot_freya_shot(Battle30BE20Object7* self, Battle30BE20Object8* ref)
{
    FieldVec4A node_position;
    FieldVec4A direction;
    FieldVec4A facing;
    bool has_failed = 1;
    Battle30BE20Object* flight = (Battle30BE20Object*)new (267, D_3E70C0) BattleFreyShot;

    Battle30BE20Object* flight2;
    s32 slot = -1;
    flight2 = flight;
    s32 serial = -1;

    if (flight2 != 0)
    {
        flight2->unk174 = self->unkb88;
        flight2->unk178 = self;
        ((Battle30BE20Object2*)&flight2->unkd0)->func_slot2C();
        s32 action = self->unk561;
        flight2->unk198 = 1;
        flight2->unk19c = action;
        set_flight_homing((Battle3C9A30Object*)&flight2->unk220, 0, 0, 0.0f);
        flight2->unk2b5 = 1;
        flight2->unkd8 = 1;
        flight2->unkdc = 0x461C3C00;
        set_hit_flash((Battle3B4160Object*)&flight2->unkd0, 0x27, 0);
        Battle30BE20Object3* body_node = self->unk28c;

        if (body_node == 0)
        {
            func_115C20(284, D_3E70C0, 0x18A9A, 0, 0, 0, 0);
        }

        if (body_node->unk61 == 0)
        {
            body_node->func_slot60();
        }

        node_position.x = body_node->unk9c;
        float y = body_node->unkac;
        node_position.y = y;
        node_position.z = body_node->unkbc;
        node_position.w = 1.0f;
        set_vector((LibVector4*)&direction, D_3E7070[self->unk571].unk00, 0.0f, D_3E7070[self->unk571].unk04, 0.0f);
        vu0_dot_matrix_rows((void*)(self->unk58 + 0x90), &direction, &direction);
        direction.y = -node_position.y;
        func_004EA000(&direction);
        func_004E7670(&facing, &direction, 0.0f);
        void* records = self->unkcc0;
        flight2->unk60 = node_position;
        flight2->unk90 = facing;
        flight2->unk220 = D_3E70B0[0];
        s32 entry = battle_get_indexed_entry((BattleIndexedData*)records, D_3E7034[0]);
        entry = battle_copy_aligned(entry, battle_get_indexed_entry((BattleIndexedData*)records, D_3E7034[0] + 1) - entry);

        if (flight2->func_slot50(battle_get_indexed_entry((BattleIndexedData*)records, D_3E7030[0]), entry, 1) != 0)
        {
            void* effects = (void*)(s32)g_battle->app->effects;
            slot = battle_add_effect((Battle243E90Object3*)effects, flight2, 1, 2);

            if (slot >= 0)
            {
                serial = battle_get_effect_serial((Battle243E00Object2*)effects, 2, slot);
                has_failed = 0;
                flight2->unkd0 = 2;
                flight2->unkd4 = slot;
                flight2->unk1da = 1;
                flight2->unk2a8 = 30.0f;
                flight2->unk2b9 = 1;
                flight2->unk2d0 = self;
            }
        }
    }

    if (has_failed)
    {
        if (flight2 != 0)
        {
            flight2->func_slot08(1);
        }

        flight2 = 0;
        func_0013DAA0(0);
        self->unk570 = 100;
    }

    if (ref != 0)
    {
        ref->unk00 = slot;
        ref->unk04 = serial;
        ref->unk08 = 2;
        ref->unk0c = flight2;
    }

    return (s32)flight2;
}

/** @brief Tear down the shot. */
BattleFreyShot::~BattleFreyShot()
{
}

struct Battle30C2E0Object
{
    u8 unk00[0x28];
    u8 unk28[8];
    u8 unk30[36];
    u16 unk54;
    u16 unk56;
};

struct Battle30C2E0Object2
{
    u8 unk00[0x2];
    u16 unk02;
    u16 unk04;
};

struct Battle30C2E0Object3
{
    u8 unk00[0x2];
    u16 unk02;
    u16 unk04;
};

/** @brief Run Ether Strike: create the attack with its two hit windows and its sequence. */
void BattleFreyActor::update_skill_1()
{
    u8 next_step;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        this->attack.object =
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E7060, 4, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 0.0f);

        void* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            Battle30C2E0Object* action_data = (Battle30C2E0Object*)this->action_data[action];
            Battle30C2E0Object2* first_timing = (Battle30C2E0Object2*)action_data->unk28;
            u16 start_frame = first_timing->unk02;
            float start_time = (float)(u32)start_frame;
            u16 end_frame = first_timing->unk04;
            float end_time = (float)(u32)end_frame;
            add_attack_window((Battle3C8390Object2*)attack, 8, start_time, end_time);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)this->attack.object, 1, action_data->unk54);
            Battle30C2E0Object3* second_timing = (Battle30C2E0Object3*)action_data->unk30;
            u16 start_frame2 = second_timing->unk02;
            float start_time2 = (float)(u32)start_frame2;
            u16 end_frame2 = second_timing->unk04;
            float end_time2 = (float)(u32)end_frame2;
            add_attack_window((Battle3C8390Object2*)this->attack.object, 0x10, start_time2, end_time2);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)this->attack.object, 2, action_data->unk56);
            void* attack2 = this->attack.object;
            start_effect_sequencer((BattleGeneralAttack*)attack2, (void*)battle_get_indexed_entry(&effect_records, 0x25), 0);
        }

        next_step = action_step + 1;
        action_step = next_step;
        break;
    case 1:
        BattleActionTiming* timing = &this->action_data[action]->timings[1];
        float frame = battle_get_part_frame(&part_set);
        u16 start_frame3 = timing->start_frame;
        float start_time3 = (float)(u32)start_frame3;

        if (!(frame < start_time3))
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

/** @brief Run the special attack: create the attack and start its sequence. */
void BattleFreyActor::update_special_attack_1()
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
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E7050, 4, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 0.0f);

        void* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            start_effect_sequencer((BattleGeneralAttack*)attack, (void*)battle_get_indexed_entry(&effect_records, 0x24), 0);
        }

        action_step++;
        break;
    }

    battle_enemy_update_action(this);
}

struct Battle30C6A0Object4
{
    FieldVec4A unk00;
};

/**
 * @brief Run the current attack. The close light attack fires seven shots, the others are blows that turn to the
 *        target.
 */
void BattleFreyActor::update_attack()
{
    FieldVec4A direction;

    if (g_battle->status->phase >= 5)
    {
        this->attack.object = 0;
        effect.object = 0;
        action_step = 100;
    }

    u8 action = this->action;

    if (action == 0)
    {
        switch (action_step)
        {
        case 0:
            effect.object =
                (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E7010, (Battle27BD10Object4*)&position,
                                                         (Battle27BD10Object5*)&this->rotation, (s32)model, (Battle27BD10Object6*)&effect.slot, 0.0f);
            action_step++;
            break;
        case 1:
            BattleActionTiming* timing = &action_data[action]->timings[1];

            if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->start_frame))
            {
                action_timer = 0.0f;
                action_step++;
                action_counter2 = 0;
            }

            break;
        case 2:
            float time = action_timer - g_frame_ticks;
            action_timer = time;

            if (time <= 0.0f)
            {
                shoot_freya_shot((Battle30BE20Object7*)this, 0);

                if (action_counter2 % 3 == 0)
                {
                    resident_sound_play_at(g_sound, 0x1D0, sound_emitter, 0, 0, 60, 0x2000);
                }

                action_timer = 3.0f;
                action_counter2++;

                if (action_counter2 >= 7)
                {
                    action_step++;
                }
            }

            break;
        }
    }
    else
    {
        switch (action_step)
        {
        case 0:
            this->attack.object = (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E7040, 4, (Battle27BF90Object7*)&position,
                                                                                   (Battle27BF90Object8*)&this->rotation, (s32)model,
                                                                                   (Battle27BF90Object9*)&this->attack.slot, 0.0f);

            BattleGeneralAttack* attack = this->attack.get();

            if (is_other_object(attack, 0) != 0)
            {
                start_effect_sequencer(attack, (void*)battle_get_indexed_entry(&effect_records, 0x23), 0);
            }

            action_step++;
            break;
        case 1:
            BattleActionTiming* timing2 = &action_data[action]->timings[0];

            if (!(battle_get_part_frame(&part_set) < (float)(u32)timing2->start_frame - 20.0f))
            {
                battle_actor_turn_to_actor(this, this->target, 0.2f);
                action_step++;
            }

            break;
        case 2:
            if (this->attack.get() != 0)
            {
                Battle30C6A0Object4* rotation = (Battle30C6A0Object4*)&this->rotation;
                func_004E7600(rotation, &direction);
                this->attack.object->rotation = rotation->unk00;
                BattleGeneralAttack* attack2 = this->attack.object;
                attack2->direction = direction;
                attack2->takes_rotation_direction = 0;
            }

            BattleActionTiming* timing3 = &action_data[this->action]->timings[0];

            if (!(battle_get_part_frame(&part_set) < (float)(u32)timing3->start_frame))
            {
                action_step++;
            }

            break;
        }
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Fade the attack and the effect out when the state changes.
 * @param new_state State the enemy enters.
 * @param previous_state State the enemy leaves.
 */
void BattleFreyActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleGeneralAttack* attack = this->attack.get();

    if (is_other_object(attack, 0) != 0)
    {
        attack->is_fading = 1;
        attack->fade_rate = 0.035714287f;
        this->attack.object = 0;
    }

    BattleEffect* effect = this->effect.get();

    if (is_other_object(effect, 0) != 0)
    {
        effect->is_fading = 1;
        effect->fade_rate = 0.035714287f;
        this->effect.object = 0;
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}
