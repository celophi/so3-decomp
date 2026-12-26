#include "overlays/3253-00/enemies/sg.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/effects/general_flight_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/enemies/flight_inlines.h"

class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;
struct IndexedRecordTableOwnertext_003C1A40;
struct Obj27E060;

struct Battle350EB0Object13;
class Battle350EB0Object4;
struct Battle350EB0Object9;
struct Battle351350Object;
struct Battle3516D0Object10;
class Battle3516D0Object4;

extern FieldVec4A D_3E5380[];
extern FieldVec4A D_3E5390[];
extern s32 D_3E53A0[];
extern float D_3E53B0[];
extern s32 D_3E5430[];
extern s32 D_3E5434[];
extern s32 D_3E5438[];
extern s32 D_3E543C[];
extern u8 D_3E5440[];
extern u8 D_3E5450[];

class Battle350EB0Object2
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

    virtual s32 func_slot50(s32 value0, s32 value1, s32 value2);

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70(void* value0);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x60];
    s32 unkd0;
    s32 unkd4;
    s32 unkd8;
    float unkdc;
    u8 unke0[0x8];
    s32 unke8;
    u8 unkec[0x4];
    FieldVec4A unkf0;
    u8 unk100[0x74];
    s32 unk174;
    Battle350EB0Object9* unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x2E];
    s8 unk1da;
    u8 unk1db[0x7];
    s8 unk1e2;
    u8 unk1e3[0x39];
    FieldVec4A unk220;
    u8 unk230[0x58];
    Battle320AB0Object3* unk288;
    s32 unk28c;
    float unk290;
    u8 unk294[0x14];
    float unk2a8;
    u8 unk2ac[0x9];
    s8 unk2b5;
    u8 unk2b6[0x3];
    s8 unk2b9;
    u8 unk2ba[0x6];
    s32 unk2c0;
};

struct Battle350EB0Object9
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0x214];
    Battle350EB0Object4* unk268;
    u8 unk26c[0x2FE];
    u8 unk561;
    u8 unk562[0x61D];
    s32 unkb88;
    u8 unkb8c[0x144];
    u8 unkcc0[8912];
    s32 unk2f90;
};

class Battle350EB0Object3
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

class Battle350EB0Object4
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
    u8 unk62[0x2E];
    u8 unk90[12];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

struct Battle350EB0Object5
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
};

extern Battle350EB0Object5 D_3E5410[];

extern Battle350EB0Object5 D_3E5420[];

struct Battle350EB0Object13
{
    u8 unk00[0x208];
    Battle350EB0Object4* unk208;
};

struct Battle350EB0Object7
{
    float unk00;
    float unk04;
    float unk08;
};

extern const Battle350EB0Object7 D_3E53D0[];

struct Battle350EB0Object10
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
    u8 unk30[0x10];
};

/**
 * @brief Turn toward the body of the target, seen from the muzzle.
 * @param self Enemy that acts.
 */
static inline void turn_sg_to_target(BattleSgActor* self)
{
    FieldVec4A direction;
    void* muzzle = self->control_joint3;
    void* target_node = self->target->body_joint;

    if (muzzle == 0)
    {
        func_115C20(525, D_3E7AC8, 0x18A89, 0, 0, 0, 0);
    }

    if (target_node == 0)
    {
        func_115C20(526, D_3E7AC8, 0x18A89, 0, 0, 0, 0);
    }

    get_direction_between_nodes(self, (Battle27C5C0Object*)muzzle, (Battle27C5C0Object2*)target_node, &direction);
    direction.y = 0.0f;
    battle_actor_turn_to(self, &direction, 0.25f);
}

/**
 * @brief Store three numbers in a row.
 * @param out Receives the numbers.
 * @param first First number.
 * @param second Second number.
 * @param third Third number.
 */
static inline void set_range(float* out, float first, float second, float third)
{
    out[0] = first;
    out[1] = second;
    out[2] = third;
}

/**
 * @brief Shoot one bullet from the muzzle, with a flash and a smoke or tail effect.
 * @param self Enemy that acts.
 * @param kind 0 for the shot of attack 0, 1 for the shot of attack 6.
 */
void shoot_sg_bullet(Battle350EB0Object9* self, s32 kind)
{
    Battle350EB0Object2* bullet;
    FieldVec4A start;
    FieldVec4A direction;
    Battle350EB0Object10 tail_settings;
    FieldVec4A flash_position;
    FieldVec4A flash_rotation;
    Battle350EB0Object5* record;

    if (g_battle->status->phase <= 4)
    {
        bullet = (Battle350EB0Object2*)new (394, D_3E7AC8) BattleGeneralFlightModel;

        if (bullet != 0)
        {
            bullet->unk174 = self->unkb88;
            bullet->unk178 = self;
            ((Battle350EB0Object3*)&bullet->unkd0)->func_slot2C();
            s32 action = self->unk561;
            bullet->unk198 = 1;
            bullet->unk19c = action;
            init_flight_homing((FlightHoming*)&bullet->unk220, 0, 0, 0.0f);
            float range = ((float*)D_3E53B0)[self->unk2f90];
            bullet->unkd8 = 1;
            bullet->unkdc = range;
            bullet->unk2b5 = 1;
            Battle350EB0Object4* node = self->unk268;

            if (node == 0)
            {
                func_115C20(408, D_3E7AC8, 0x18A89, 0, 0, 0, 0);
            }

            if (node->unk61 == 0)
            {
                node->func_slot60();
            }

            start.x = node->unk9c;
            start.y = node->unkac;
            start.z = node->unkbc;
            start.w = 1.0f;
            bullet->unk60 = start;
            set_vector((LibVector4*)&direction, 0.0f, -1.0f, 0.0f, 0.0f);
            vu0_dot_matrix_rows(node->unk90, &direction, &direction);
            func_004EA000(&direction);
            bullet->unkf0 = direction;
            bullet->unk1e2 = 0;
            resident_sound_play_at(g_sound, 0x16F, (ResidentSoundEmitter*)node, 0, 0, 0x7F, 0x5DC);
            void* records = self->unkcc0;

            switch (kind)
            {
            case 0:
                record = D_3E5410;
                break;
            case 1:
                record = D_3E5420;
                break;
            }

            s32 shape_data = battle_get_indexed_entry((BattleIndexedData*)records, record->unk04);
            shape_data = battle_copy_aligned(shape_data, battle_get_indexed_entry((BattleIndexedData*)records, (record->unk04 + 1)) - shape_data);
            bool has_failed = 1;

            if (shape_data != 0 && bullet->func_slot50(battle_get_indexed_entry((BattleIndexedData*)records, record->unk00), shape_data, 1) != 0)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, bullet, (s32)1, (s32)2);

                if (slot >= 0)
                {
                    bullet->unk1da = 1;
                    bullet->unkd0 = 2;
                    bullet->unkd4 = slot;
                    has_failed = 0;
                    bullet->unk2a8 = 30.0f;
                    bullet->unk2b9 = 1;
                    clear_vector((LibVector4*)&flash_position);
                    clear_vector((LibVector4*)&flash_rotation);
                    BattleEffectBody* flash = (BattleEffectBody*)(s32)create_enemy_model_effect(
                        (BattleEnemyActor*)self, (Battle27BD10Object3*)D_3E5440, (Battle27BD10Object4*)&flash_position, (Battle27BD10Object5*)&flash_rotation,
                        self->unk50, (Battle27BD10Object6*)0, (float)D_3E53A0[0]);

                    if (flash != 0)
                    {
                        ((Battle350EB0Object13*)flash->sound_emitter)->unk208 = self->unk268;
                    }

                    if (kind != 0)
                    {
                        const Battle350EB0Object7* tail_color = &D_3E53D0[self->unk2f90];
                        set_range(&tail_settings.unk00, tail_color->unk00, tail_color->unk04, tail_color->unk08);
                        tail_settings.unk0c = 96.0f;
                        set_range(&tail_settings.unk10, tail_color->unk00, tail_color->unk04, tail_color->unk08);
                        tail_settings.unk20 = 8.0f;
                        tail_settings.unk24 = 2.0f;
                        tail_settings.unk28 = 6;
                        tail_settings.unk2c = 1;
                        tail_settings.unk1c = 0;
                        bullet->func_slot70(&tail_settings);
                        bullet->unk220 = D_3E5390[0];
                    }
                    else
                    {
                        bullet->unk220 = D_3E5380[0];
                    }

                    s32 trail_record = record->unk08;

                    if (trail_record >= 0)
                    {
                        Battle320AB0Object3* trail_effect = (Battle320AB0Object3*)(s32)create_unplaced_enemy_effect(self, trail_record);

                        if (trail_effect != 0)
                        {
                            if (kind != 0)
                            {
                                bullet->unk288 = trail_effect;
                                bullet->unk28c = 10;
                                bullet->unk290 = 1.0f;
                            }
                            else
                            {
                                bullet->unk288 = trail_effect;
                                bullet->unk28c = 3;
                                bullet->unk290 = 1.0f;
                            }

                            trail_effect->unk1dd = 1;
                        }
                    }
                }
            }

            if (has_failed)
            {
                bullet->func_slot10();
                bullet = 0;
                func_0013DAA0(0);
            }
        }

        if (bullet == 0)
        {
            battle_show_debug_text(new (492, D_3E7AC8) BattleDebugText, D_3E7AD0);
        }
    }
}

struct Battle351350Object
{
    u8 unk00[0x2];
    u16 unk02;
    u8 unk04[0x1C];
};

struct Battle351350Object3
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0x14];
};

/**
 * @brief Run attack 6: turn to the target and shoot once in each pass of the motion loop, up to nine times.
 * @param self Enemy that acts.
 */
void update_sg_burst_attack(BattleSgActor* self)
{
    s32 marker;
    Battle351350Object3 direction;

    if (g_battle->status->phase >= 5)
    {
        self->action_step = 100;
    }

    BattleSgActor* action_data = (BattleSgActor*)(Battle351350Object*)self->action_data[0];

    switch (self->action_step)
    {
    case 0:
        loop_motion_section(self, 9, 1, 1, 0);
        self->action_step++;
        break;
    case 1:
        Battle351350Object* timing = (Battle351350Object*)action_data + 1;
        float frame = battle_get_part_frame(&self->part_set);

        if (!(frame < (float)(u32)timing->unk02 - 5.0f))
        {
            turn_sg_to_target((BattleSgActor*)self);

            if (!(frame < (float)(u32)timing->unk02))
            {
                shoot_sg_bullet((Battle350EB0Object9*)self, 1);
                self->action_step++;
            }
        }

        break;
    default:
        if (!battle_part_is_finished(&self->part_set) && get_motion_marker(&self->part_set, (float*)&marker) && self->is_section_loop_done == 0)
        {
            self->action_step--;
        }

        break;
    }

    battle_enemy_update_action(self);
}

struct Battle351510Object2
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle351510Object4
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0x8];
};

/**
 * @brief Get a hit window of an action.
 * @param record Address of the action data.
 * @param index Hit window from 0 to 5.
 * @return Hit window, or null when the index is out of range.
 */
static inline Battle351510Object2* get_timing(s32 record, s32 index)
{
    if (index < 0 || index >= 6)
    {
        return 0;
    }

    return (Battle351510Object2*)(record + index * 8 + 0x20);
}

/** @brief Run a normal attack. Attack 0 shoots at the start of each of three hit windows, attack 6 is the burst. */
void BattleSgActor::update_attack()
{
    if (action == 0)
    {
        if (g_battle->status->phase >= 5)
        {
            action_step = 100;
        }

        switch (action_step)
        {
        case 0:
        case 1:
        case 2:
            u8* motion = (u8*)part_set.parts;
            Battle351510Object2* timing = get_timing((s32)action_data[0], action_step);
            float frame = battle_get_part_frame((BattlePartSet*)motion);

            if (!(frame < (float)(u32)timing->unk02 - 5.0f))
            {
                Battle351510Object4 direction;
                turn_sg_to_target(this);

                if (!(frame < (float)(u32)timing->unk02))
                {
                    shoot_sg_bullet((Battle350EB0Object9*)this, 0);
                    action_step++;
                }
            }

            break;
        }

        battle_enemy_update_action(this);
    }
    else if (action == 6)
    {
        update_sg_burst_attack(this);
    }
}

class Battle3516D0Object2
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
    u8 unk70[0x220];
    s32 unk290;
    s32 unk294;
    s32 unk298;
    float unk29c;
    u8 unk2a0[0x8];
    s32 unk2a8;
    u8 unk2ac[0x4];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    BattleActor* unk334;
    BattleSgActor* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x2E];
    s8 unk39a;
    u8 unk39b[0x7];
    s8 unk3a2;
    u8 unk3a3[0xB9];
    FieldVec4A unk460;
    u8 unk470[0x58];
    Battle320AB0Object3* unk4c8;
    s32 unk4cc;
    float unk4d0;
    u8 unk4d4[0x14];
    float unk4e8;
    u8 unk4ec[0x9];
    s8 unk4f5;
    u8 unk4f6[0x3];
    s8 unk4f9;
    u8 unk4fa[0x6];
    s32 unk500;
};

class Battle3516D0Object3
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

class Battle3516D0Object4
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
    u8 unk62[0x2E];
    u8 unk90[12];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

struct Battle3516D0Object10
{
    u8 unk00[0x208];
    Battle3516D0Object4* unk208;
};

/**
 * @brief Create the muzzle flash of the gun without moving or turning it.
 * @param self Enemy that shoots.
 * @return The flash, or null when no effect could be created.
 */
static inline BattleEffectBody* create_sg_muzzle_flash(BattleSgActor* self)
{
    FieldVec4A position;
    FieldVec4A rotation;
    clear_vector((LibVector4*)&position);
    clear_vector((LibVector4*)&rotation);

    return (BattleEffectBody*)create_enemy_model_effect(self, (Battle27BD10Object3*)D_3E5440, (Battle27BD10Object4*)&position,
                                                        (Battle27BD10Object5*)&rotation, (s32)self->model, 0, D_3E53A0[0]);
}

/** @brief Run skill 1: turn to the target and shoot one heavy shot when the hit window opens. */
void BattleSgActor::update_skill_1()
{
    FieldVec4A start;
    FieldVec4A direction2;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[6] + 0x20);
        float frame = battle_get_part_frame((BattlePartSet*)part_set.parts);

        if (!(frame < (float)(u32)timing->start_frame - 5.0f))
        {
            turn_sg_to_target(this);

            if (!(frame < (float)(u32)timing->start_frame))
            {
                action_step++;
                Battle3516D0Object2* flight = (Battle3516D0Object2*)new (204, D_3E7AC8) BattleGeneralFlight;

                if (flight != 0)
                {
                    flight->unk334 = this->target;
                    flight->unk338 = this;
                    ((Battle3516D0Object3*)&flight->unk290)->func_slot2C();
                    s32 action = this->action;
                    flight->unk358 = 1;
                    flight->unk35c = action;
                    init_flight_homing((FlightHoming*)&flight->unk460, 0, 0, 0.0f);
                    flight->unk4f5 = 1;
                    float range = D_3E53B0[variant];
                    flight->unk298 = 1;
                    flight->unk29c = range;
                    Battle3516D0Object4* node = (Battle3516D0Object4*)control_joint3;

                    if (node == 0)
                    {
                        func_115C20(217, D_3E7AC8, 0x18A89, 0, 0, 0, 0);
                    }

                    if (node->unk61 == 0)
                    {
                        node->func_slot60();
                    }

                    start.x = node->unk9c;
                    start.y = node->unkac;
                    start.z = node->unkbc;
                    start.w = 1.0f;
                    flight->unk60 = start;
                    set_vector((LibVector4*)&direction2, 0.0f, -1.0f, 0.0f, 0.0f);
                    vu0_dot_matrix_rows(node->unk90, &direction2, &direction2);
                    func_004EA000(&direction2);
                    flight->unk2b0 = direction2;
                    flight->unk3a2 = 0;
                    resident_sound_play_at(g_sound, 0x16F, (ResidentSoundEmitter*)node, 0, 0, 0x7F, 0x5DC);
                    void* records = &effect_records;
                    flight->unk460 = D_3E5390[0];
                    s32 shape_data = battle_get_indexed_entry((BattleIndexedData*)records, D_3E5438[0]);
                    shape_data = battle_copy_aligned(shape_data, battle_get_indexed_entry((BattleIndexedData*)records, D_3E5438[0] + 1) - shape_data);
                    bool has_failed = 1;

                    if (shape_data != 0)
                    {
                        if (flight->func_slot54(battle_get_indexed_entry((BattleIndexedData*)records, D_3E5430[0]),
                                                battle_get_indexed_entry((BattleIndexedData*)records, D_3E5434[0]), shape_data, 1) != 0)
                        {
                            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, flight, 1, 2);

                            if (slot >= 0)
                            {
                                has_failed = 0;
                                flight->unk39a = 1;
                                flight->unk290 = 2;
                                flight->unk294 = slot;
                                flight->unk4e8 = 30.0f;
                                flight->unk4f9 = 1;

                                if (D_3E543C[0] >= 0)
                                {
                                    Battle320AB0Object3* trail_effect = (Battle320AB0Object3*)create_unplaced_enemy_effect(this, D_3E543C[0]);

                                    if (trail_effect != 0)
                                    {
                                        flight->unk4c8 = trail_effect;
                                        flight->unk4cc = 1;
                                        flight->unk4d0 = 1.0f;
                                        trail_effect->unk1dd = 1;
                                        BattleEffectBody* flash = create_sg_muzzle_flash(this);

                                        if (flash != 0)
                                        {
                                            ((Battle3516D0Object10*)flash->sound_emitter)->unk208 = (Battle3516D0Object4*)control_joint3;
                                        }
                                    }
                                }
                            }
                        }
                    }

                    if (has_failed)
                    {
                        flight->func_slot10();
                        flight = 0;
                        FlushCache(0);
                    }

                    if (flight == 0)
                    {
                        battle_show_debug_text(new (269, D_3E7AC8) BattleDebugText, D_3E7AE0);
                    }
                }
            }
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run the special attack: make an attack with two hit windows and play a sound when the first one opens. */
void BattleSgActor::update_special_attack_1()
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
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E5450, 4, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 15.0f);

        BattleGeneralAttack* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            BattleActionData* action_data = this->action_data[action];
            BattleActionTiming* target5 = &action_data->timings[1];
            add_attack_window((Battle3C8390Object2*)attack, 8, (float)(u32)target5->start_frame, (float)(u32)target5->end_frame);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)this->attack.object, 1, action_data->unk54);
        }

        action_step++;
        break;
    case 1:
        BattleActionTiming* timing = &this->action_data[action]->timings[0];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->start_frame))
        {
            BattleGeneralAttack* attack2 = this->attack.get();

            if (is_other_object(attack2, 0) != 0)
            {
                resident_sound_play_at(g_sound, 382, attack2->sound_emitter, 0, 0, 90, 0);
                this->attack.object = 0;
            }

            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Handle a state change: let the attack of the old action fade.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleSgActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleGeneralAttack* attack = this->attack.get();

    if (is_other_object(attack, 0) != 0)
    {
        attack->release();
        this->attack.object = 0;
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Look up the joints and the weapon node, and pick the variant from the character id. */
void BattleSgActor::on_model_created()
{
    find_model_joints((Battle2A1390Object4*)this);
    muzzle_node = (s32)lib_find_named_entry((LibEntryManager*)model, (char*)D_3E7AF8);

    switch (record->character_id)
    {
    case 0x20F:
        variant = 0;
        break;
    case 0x227:
        variant = 1;
        break;
    case 0x228:
        variant = 2;
        break;
    case 0x229:
        variant = 3;
        break;
    case 0x20E:
        variant = 4;
        break;
    }
}
