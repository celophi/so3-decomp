#include "overlays/3253-00/enemies/tarantula.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/effects/breath_object.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/system/battle_setup.h"

struct BattleIndexedData;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct Obj27E060;

extern u8 D_3E5460[];
extern const char D_3E7AB0[];
extern const char D_3E7AA0[];
extern u8 D_3E5470[];
extern u8 D_3E54B0[];
extern u8 D_3E7A98[];

struct Battle350760Object4 : public BattleEnemyActor
{
    u8 unk2f90[0x4];
    s32 unk2f94;
};

class Battle350760Object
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

class Battle350760Object2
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

struct Battle350760Object3
{
    float unk00;
    float unk04;
    float unk08;
};

struct Battle350760Object6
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

struct Battle350760Object5
{
    u8 unk00[0x10];
};

/**
 * @brief Shoot one shot out of the tarantula, turned by an angle from where it faces, with a tail line.
 * @param self Enemy that acts.
 * @param angle Angle to turn by.
 * @param unused Unused.
 */
void shoot_tarantula_thread(Battle350760Object4* self, float angle, s16 unused)
{
    FieldVec4A start;
    FieldVec4A rotation;
    Battle350760Object5 turn;
    Battle350760Object6 tail_settings;
    FieldVec4A angles;

    if (g_battle->status->phase <= 4)
    {
        Battle350760Object* node = (Battle350760Object*)lib_find_named_entry((LibEntryManager*)self->model, (char*)D_3E7A98);

        if (node == 0)
        {
            func_115C20(256, D_3E7AA0, 0x18A89, 0, 0, 0, 0);
        }

        if (node->unk61 == 0)
        {
            node->func_slot60();
        }

        start.x = node->unk9c;
        start.y = node->unkac;
        start.z = node->unkbc;
        start.w = 1.0f;
        rotation = self->rotation;
        angles.y = angle;
        angles.w = 1.0f;
        angles.x = 0.0f;
        angles.z = 0.0f;
        lib_quaternion_from_euler((FieldVec4B*)&turn, (float*)&angles);
        func_004E9500(&rotation, &turn);
        lib_normalize_quaternion((FieldVec4B*)&rotation);
        Battle350760Object2* flight = (Battle350760Object2*)battle_enemy_create_flight_model((Battle27B870Object5*)self, (Battle27B870Object6*)D_3E54B0, 500.0f,
                                                                                             (Battle27B870Object7*)&start, (Battle27B870Object8*)&rotation,
                                                                                             (Battle27B870Object9*)D_3E5460, 0);

        if (flight != 0)
        {
            s32 variant = self->unk2f94;
            s32 color_offset = variant * 0xC;
            Battle350760Object3* tail_color = (Battle350760Object3*)((s32)D_3E5470 + color_offset);
            float red = tail_color->unk00;
            tail_settings.unk10 = red;
            tail_settings.unk00 = red;
            float green = tail_color->unk04;
            tail_settings.unk14 = green;
            tail_settings.unk04 = green;
            float blue = tail_color->unk08;
            tail_settings.unk0c = 96.0f;
            tail_settings.unk18 = blue;
            tail_settings.unk20 = 3.0f;
            tail_settings.unk08 = blue;
            tail_settings.unk24 = 2.0f;
            tail_settings.unk28 = 2;
            tail_settings.unk2c = 1;
            tail_settings.unk1c = 0;
            tail_settings.unk30 = 0;
            tail_settings.unk31 = 0;
            tail_settings.unk32 = 0;
            flight->func_slot70(&tail_settings);
            flight->unk2a8 = 30.0f;
            flight->unk2b9 = 1;
            set_hit_flash((Battle3B4160Object*)flight->unkd0, 0, 0);
        }
    }
}

struct Battle350920Object5
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleTarantulaActor* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

/** @brief Run skill 2: breathe on the characters while the hit window is open. */
void BattleTarantulaActor::update_skill_2()
{
    Battle350920Object5 settings;

    if (g_battle->status->phase >= 5)
    {
        BattleBreathObject* target = this->breath;

        if (target != 0)
        {
            target->stop();
            this->breath = 0;
        }

        action_step = 100;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[19]->timings[0];
        float frame = battle_get_part_frame(&part_set);
        u16 start_frame = timing->start_frame;
        float start_time = (float)(u32)start_frame;

        if (!(frame < start_time))
        {
            action_step++;
            s32 node = (s32)control_joint3;

            if (node == 0)
            {
                func_115C20(198, D_3E7AA0, 0x18A89, 0, 0, 0, 0);
            }

            BattleIndexedData* records = &effect_records;
            memcpy(&settings, (void*)battle_get_indexed_entry(records, 20), 0x160);
            settings.unkb8 = battle_get_indexed_entry(records, 0x11);
            settings.unk12c = 0x13;
            settings.unk128 = 1;
            settings.unk124 = this;
            this->breath = battle_create_breath(this, &settings, node, 2, 1, 160.0f);

            if (this->breath != 0)
            {
                start_breath_sequencer((Battle3B6630Object*)this->breath, (void*)battle_get_indexed_entry(records, 0x17));
            }

            if (this->breath == 0)
            {
                battle_show_debug_text(new (218, D_3E7AA0) BattleDebugText, D_3E7AB0);
            }
        }

        break;
    case 1:
        BattleActionTiming* timing2 = &action_data[19]->timings[0];
        float frame2 = battle_get_part_frame(&part_set);
        u16 end_frame = timing2->end_frame;
        float end_time = (float)(u32)end_frame;

        if (!(frame2 < end_time))
        {
            action_step++;
            BattleBreathObject* breath = this->breath;

            if (breath != 0)
            {
                breath->stop();
                this->breath = 0;
            }
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run skill 1: shoot a ring of 16 shots when the hit window opens. */
void BattleTarantulaActor::update_skill_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[18]->timings[0];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->start_frame))
        {
            float angle = 0.0f;
            s32 i = 0;
            action_step++;

            do
            {
                shoot_tarantula_thread((Battle350760Object4*)this, angle, 0x12);
                i++;
                angle += 0.3926991f;
            } while (i < 0x10);

            resident_sound_play_at(g_sound, 472, (ResidentSoundEmitter*)lib_find_named_entry((LibEntryManager*)model, (char*)D_3E7A98), 0, 0, 90, 0x1B58);
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run the special attack: shoot 32 shots when the hit window opens. */
void BattleTarantulaActor::update_special_attack_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[15]->timings[0];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->start_frame))
        {
            float angle = 0.0f;
            s32 i = 0;
            action_step++;

            do
            {
                shoot_tarantula_thread((Battle350760Object4*)this, angle, 0xF);
                i++;
                angle += 0.19634955f;
            } while (i < 0x20);

            resident_sound_play_at(g_sound, 472, (ResidentSoundEmitter*)lib_find_named_entry((LibEntryManager*)model, (char*)D_3E7A98), 0, 0, 90, 0x1B58);
        }

        break;
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Handle a state change: stop the breath.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleTarantulaActor::on_state_change(u8 new_state, u8 previous_state)
{
    if ((previous_state & 0xFF) == 0xC)
    {
        BattleBreathObject* breath = this->breath;

        if (breath != 0)
        {
            breath->stop();
            this->breath = 0;
        }
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Pick the variant from the character id, then look up the joints. */
void BattleTarantulaActor::on_model_created()
{
    switch (record->character_id)
    {
    case 9:
        variant = 0;
        break;
    case 0x86:
        variant = 1;
        break;
    case 0x87:
        variant = 2;
        break;
    case 0x88:
        variant = 3;
        break;
    case 0x89:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
