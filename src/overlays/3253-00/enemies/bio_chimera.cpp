#include "overlays/3253-00/enemies/bio_chimera.h"
#include "overlays/3253-00/enemies/enemy_helpers.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_behavior.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/effects/breath_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/effects/general_flight_object.h"
#include "overlays/3253-00/effects/multi_wave_object.h"
#include "overlays/3253-00/enemies/mudman.h"
#include "overlays/3253-00/enemies/petrifying_gas.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"

/**
 * @brief Create the attack a shot leaves at the place it hit, with the values of the action that shot it.
 * @param self Enemy that shot.
 * @param position Place of the hit.
 * @param action Action whose values the attack uses.
 * @param target Actor the attack is meant for.
 */
void create_biochimera_shot_explosion(BattleMudmanActor* self, void* position, s32 action, s32 target)
{
    if (g_battle->status->phase <= 4)
    {
        u8 action2 = self->action;
        self->action = action;
        BattleGeneralAttack* attack = (BattleGeneralAttack*)battle_enemy_create_attack(self, (Battle27BF90Object6*)D_3E6C00, 4, (Battle27BF90Object7*)position,
                                                                                       (Battle27BF90Object8*)&self->rotation, 0, 0, 0.0f);

        if (attack != 0)
        {
            BattleActionData* action_data = self->action_data[self->action];
            BattleActionTiming* timing = &action_data->timings[1];
            set_attack_windows_enabled((Battle3C8350Object*)attack, 0);
            attack->window_count = 0;
            add_attack_window((Battle3C8390Object2*)attack, 4, (float)(u32)timing->start_frame, (float)(u32)timing->end_frame);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, 0, action_data->unk54);
            attack->target = (void*)target;
            attack->hit_mode = 2;
            resident_sound_play_at(g_sound, 382, attack->sound_emitter, 0, 0, 100, 0);
        }

        self->action = action2;
    }
}

struct Battle316560Object3
{
    u8 unk00[0x270];
    Battle316560Object4* unk270;
    u8 unk274[0x2F6];
    u8 unk561;
    u8 unk562[0x115];
    float unk678;
    u8 unk67c[0x504];
    s32 unkb88;
    u8 unkb8c[0x144];
    u8 unkcc0[0x4];
};

class Battle316560Object4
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

class Battle316560Object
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
    Battle316560Object3* unk178;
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
    Battle316560Object3* unk2d0;
    s32 unk2d4;
};

class Battle316560Object2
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

/**
 * @brief Shoot a homing shot from the head every 12 ticks.
 * @param receiver Enemy that acts.
 * @param homing_settings How strongly the shot turns.
 * @param homing_time How long the shot turns.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void shoot_biochimera_shot(void* receiver, void* homing_settings, float homing_time)
{
    FieldVec4A node_position;
    Battle316560Object3* self = (Battle316560Object3*)receiver;
    Battle3C9A30Object2* settings = (Battle3C9A30Object2*)homing_settings;
    float time = self->unk678 - g_frame_ticks;
    self->unk678 = time;

    if (time < 0.0f)
    {
        Battle316560Object4* joint = self->unk270;

        if (joint == 0)
        {
            func_115C20(689, D_3E71B0, 0x18A89, 0, 0, 0, 0);
        }

        if (joint->unk61 == 0)
        {
            joint->func_slot60();
        }

        node_position.x = joint->unk9c;
        node_position.y = joint->unkac;
        node_position.z = joint->unkbc;
        node_position.w = 1.0f;
        FieldVec4A direction(0.0f, -1.0f, 0.0f, 0.0f);
        vu0_dot_matrix_rows(joint->unk90, &direction, &direction);
        FieldVec4A facing;
        func_004E7670(&facing, &direction, 0.0f);
        bool has_failed = 1;
        Battle316560Object* flight = (Battle316560Object*)new (701, D_3E71B0) BattleBioChimeraShot;

        if (flight != 0)
        {
            flight->unk174 = self->unkb88;
            flight->unk178 = self;
            ((Battle316560Object2*)&flight->unkd0)->func_slot2C();
            u8 part = self->unk561;
            flight->unk198 = 1;
            flight->unk19c = part;
            set_flight_homing((Battle3C9A30Object*)&flight->unk220, 2, settings, homing_time);
            flight->unk2b5 = 1;
            flight->unkd8 = 1;
            flight->unkdc = 0x44BB8000;
            set_hit_flash((Battle3B4160Object*)&flight->unkd0, 0x21, 0);
            void* records = self->unkcc0;
            flight->unk60 = node_position;
            flight->unk90 = facing;
            flight->unk220 = D_3E6C10[0];
            s32 entry = battle_get_indexed_entry((BattleIndexedData*)records, D_3E6BF4[0]);
            entry = battle_copy_aligned(entry, battle_get_indexed_entry((BattleIndexedData*)records, D_3E6BF4[0] + 1) - entry);

            if (flight->func_slot50(battle_get_indexed_entry((BattleIndexedData*)records, D_3E6BF0[0]), entry, 1) != 0)
            {
                void* effects = g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)effects, flight, 1, 2);

                if (slot >= 0)
                {
                    battle_get_effect_serial((Battle243E00Object2*)effects, 2, slot);
                    flight->unkd0 = 2;
                    flight->unkd4 = slot;
                    flight->unk1da = 1;
                    flight->unk2a8 = 30.0f;
                    flight->unk2b9 = 1;
                    u8 owner_part = self->unk561;
                    flight->unk2d0 = self;
                    flight->unk2d4 = owner_part;
                    resident_sound_play_at(g_sound, 0x19F, (ResidentSoundEmitter*)joint, 0, 0, 100, 0);
                    has_failed = 0;
                }
            }
        }

        if (has_failed)
        {
            if (flight != 0)
            {
                flight->func_slot08(1);
            }

            FlushCache(0);
        }

        self->unk678 = 12.0f;
    }
}

/** @brief Tear down the shot. */
BattleBioChimeraShot::~BattleBioChimeraShot()
{
}

struct Battle3169E0Object2
{
    u8 unk00[0x1F0];
    u8 unk1f0[36];
    s32 unk214[211];
    u8 unk560[0xA];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x67E];
    s32 unkbf8[50];
    u8 unkcc0_old[0x10];
    u8 unkcc0[8916];
    Battle3B6630Object* unk2f94;
};

struct Battle3169E0Object
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle3169E0Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
};

struct Battle3169E0Object4
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    Battle3169E0Object2* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

/**
 * @brief Start the breath when the action reaches its first frame, and go on to the next step.
 * @param self Enemy that acts.
 * @param breath_entries Joint and file entries of the breath.
 * @param breath_length Reach of the breath.
 */
void start_biochimera_breath(Battle3169E0Object2* self, Battle3169E0Object3* breath_entries, float breath_length)
{
    Battle3169E0Object4 breath_settings;
    Battle3169E0Object* timing = (Battle3169E0Object*)(self->unkbf8[self->unk561] + 0x20);
    float frame = battle_get_part_frame((BattlePartSet*)self->unk1f0);
    u16 start_frame = timing->unk02;
    float start_time = (float)(u32)start_frame;

    if (!(frame < start_time))
    {
        void* records;
        self->unk570++;
        s32 joint = self->unk214[breath_entries->unk00];

        if (joint == 0)
        {
            func_115C20(646, D_3E71B0, 0x18A9A, 0, 0, 0, 0);
        }

        records = self->unkcc0;
        memcpy(&breath_settings, (void*)battle_get_indexed_entry((BattleIndexedData*)records, breath_entries->unk04), 0x160);
        breath_settings.unkb8 = battle_get_indexed_entry((BattleIndexedData*)records, breath_entries->unk08);
        breath_settings.unk124 = self;
        breath_settings.unk128 = 1;
        breath_settings.unk12c = self->unk561;
        self->unk2f94 = (Battle3B6630Object*)battle_create_breath(self, &breath_settings, joint, 1, 1, breath_length);

        if (self->unk2f94 != 0)
        {
            start_breath_sequencer(self->unk2f94, (void*)battle_get_indexed_entry((BattleIndexedData*)records, breath_entries->unk0c));
        }

        if (self->unk2f94 == 0)
        {
            battle_show_debug_text(new (666, D_3E71B0) BattleDebugText, D_3E7200);
        }
    }
}

class Battle316B20Object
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

    virtual void func_slot50();

    virtual u8 func_slot54(s32 value0, s32 value1, s32 value2, s32 value3);

    u8 unk04[0x4C];
    Battle316B20Object7* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x1F0];
    s32 unk290;
    s32 unk294;
    s32 unk298;
    float unk29c;
    u8 unk2a0[0x94];
    s32 unk334;
    BattleBioChimeraActor* unk338;
    u8 unk33c[0x51];
    s8 unk399;
    u8 unk39a[0x5];
    s8 unk39f;
    s8 unk3a0;
    s8 unk3a1;
    u8 unk3a2[0xB2];
    s8 unk458;
};

struct Battle316B20Object2Base
{
    u8 unk00[0x18];
};

class Battle316B20Object2 : public Battle316B20Object2Base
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
};

struct Battle316B20Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
};

struct Battle316B20Object7
{
    u8 unk00[0x7C];
    s32 unk7c;
};

struct Battle316B20Object4
{
    FieldVec4A unk00;
};

struct Battle316B20Object5
{
    FieldVec4A unk00;
};

struct Battle316B20Object6
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    Battle316B20Object* unk0c;
};

/**
 * @brief Create an effect from the file of the enemy.
 * @param self Enemy that acts.
 * @param entries File entries of the effect.
 * @param position Place of the effect. May be null.
 * @param rotation Rotation of the effect. May be null.
 * @param model Model the effect is tied to, or 0.
 * @param ref Receives the handle of the effect. May be null.
 * @param duration Time the effect lasts. Zero lasts until its animation ends, below zero has no limit.
 * @return The effect, or null when it could not be created.
 * TODO: My guess is that a time of zero means until the animation ends and a negative one means no limit.
 */
void* create_biochimera_effect(BattleBioChimeraActor* self, Battle316B20Object3* entries, Battle316B20Object4* position, Battle316B20Object5* rotation,
                               s32 model, Battle316B20Object6* ref, float duration)
{
    s32 serial;
    bool has_failed;
    Battle316B20Object* effect;
    s32 slot;
    s32 pool;
    bool is_timed;
    s32 animation_index;
    void* records;
    s32 animation;
    void* effects;
    effect = (Battle316B20Object*)operator new(0x450, 549, D_3E71B0);

    if (effect != 0)
    {
        effect = (Battle316B20Object*)func_003AE200(effect);
    }

    slot = -1;
    serial = -1;
    pool = -1;

    if (effect != 0)
    {
        has_failed = 1;
        effect->unk334 = (s32)self->target;
        effect->unk338 = self;
        ((Battle316B20Object2*)&effect->unk290)->func_slot2C();
        effect->unk399 = entries->unk08;

        if (model == 0)
        {
            pool = 2;
        }
        else
        {
            pool = 4;
            effect->unk50->unk7c = model;
        }

        if (duration < 0.0f)
        {
            is_timed = 1;
        }
        else if (duration == 0.0f)
        {
            is_timed = 0;
            effect->unk298 = 3;
            effect->unk29c = 0.0f;
        }
        else
        {
            effect->unk298 = 1;
            is_timed = 1;
            effect->unk29c = duration;
        }

        effect->unk458 = is_timed;
        effect->unk39f = 1;
        effect->unk3a1 = 1;
        effect->unk3a0 = 1;

        if (position != 0)
        {
            effect->unk60 = position->unk00;
        }

        if (rotation != 0)
        {
            effect->unk90 = rotation->unk00;
        }

        animation_index = entries->unk04;
        records = &self->effect_records;
        animation = animation_index >= 0 ? battle_get_indexed_entry((BattleIndexedData*)records, animation_index) : 0;

        if (effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)records, entries->unk00), animation, 0, 0) & 0xFF)
        {
            effects = g_battle->app->effects;
            slot = battle_add_effect((Battle243E90Object3*)effects, effect, 1, pool);

            if (slot >= 0)
            {
                effect->unk290 = pool;
                effect->unk294 = slot;
                serial = battle_get_effect_serial((Battle243E00Object2*)effects, pool, slot);
                has_failed = 0;
            }
        }

        if (has_failed)
        {
            if (effect != 0)
            {
                effect->func_slot08(1);
            }

            effect = 0;
            FlushCache(0);
        }
    }

    if (ref != 0)
    {
        ref->unk00 = slot;
        ref->unk04 = serial;
        ref->unk08 = pool;
        ref->unk0c = effect;
    }

    return effect;
}

/** @brief Run the reaction to a push and show an effect around the body first. */
void BattleBioChimeraActor::update_pushed()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        create_biochimera_effect(this, (Battle316B20Object3*)D_3E6C90, (Battle316B20Object4*)&position, (Battle316B20Object5*)&rotation, 0, 0, 0.0f);
        action_step++;
        break;
    }

    this->BattleEnemyActor::update_pushed();
}

/** @brief Run the fourth skill: show an effect around the body until the motion ends. */
void BattleBioChimeraActor::update_skill_4()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        set_motion(0xE8, 0.0f, 0, 0);
        skill_effect.object =
            (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E6C80, (Battle27BD10Object4*)&position, (Battle27BD10Object5*)&rotation,
                                                     (s32)model, (Battle27BD10Object6*)&skill_effect.slot, 0.0f);
        action_step++;
        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            skill_effect.object = 0;
        }

        break;
    }
}

struct Battle316F00Object4
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    float unk0c;
};

/** @brief Run Lunatic Breath: breathe out during the frames of the action. */
void BattleBioChimeraActor::update_skill_3()
{
    Battle316F00Object4 homing;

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

    s32 step = action_step;

    switch (step)
    {
    case 0:
        action_step = step + 1;
        action_timer = 0.0f;
        break;
    case 1:
        start_biochimera_breath((Battle3169E0Object2*)this, (Battle3169E0Object3*)D_3E6C60, 400.0f);
        break;
    case 2:
        BattleActionTiming* timing = &action_data[action]->timings[0];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->end_frame))
        {
            BattleBreathObject* breath2 = this->breath;

            if (breath2 != 0)
            {
                breath2->stop();
                this->breath = 0;
            }

            action_step++;
        }
        else
        {
            homing.unk00 = 0x3DD67750;
            homing.unk04 = 0xBAE4C388;
            homing.unk08 = 0x3D567750;
            homing.unk0c = 1.0f;
            shoot_biochimera_shot(this, &homing, 30.0f);
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle317090Object2
{
    u8 unk00[0x5C];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x230];
    u8 unk290[180];
    Battle317090Object3* unk344;
    u8 unk348[0x4];
    s32 unk34c;
    u8 unk350[0x3E];
    s8 unk39a;
    u8 unk39b[0x157];
    s8 unk4f6;
};

struct Battle317090Object3
{
    s32 unk00;
};

struct Battle317090Object5
{
    u8 unk00[0x10];
};

struct Battle317090Layer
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

struct Battle317090Particles
{
    Battle317090Layer layers[2];
    FieldVec4A position;
    s32 unkb0;
    s16 unkb4;
    s32 unkb8;
    s32 unkbc;
};

/** @brief Run Vortices: send four whirls out in four directions, with waves on the ground. */
void BattleBioChimeraActor::update_skill_2()
{
    FieldVec4A position;
    FieldVec4A rotation;
    Battle317090Object5 rotation2;
    FieldVec4A size;
    FieldVec4A end_size;
    Battle317090Particles particles;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action] + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->start_frame))
        {
            position = this->position;
            position.y -= 25.0f;
            rotation = this->rotation;
            lib_quaternion_from_euler((FieldVec4B*)&rotation2, (float*)&FieldVec4A(0.0f, 1.5707964f, 0.0f, 0.0f));

            for (s32 i = 0; i < 4; i++)
            {
                vortices[i].object = (BattleEffect*)battle_enemy_create_flight((Battle27B490Object5*)this, (Battle27B490Object6*)D_3E6C20, 2000.0f,
                                                                               (Battle27B490Object7*)&position, (Battle27B490Object8*)&rotation,
                                                                               (const FieldVec4A*)D_3E6C40, (Battle27B490Object9*)&vortices[i]);

                if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, vortices[i].pool, vortices[i].slot, vortices[i].serial) == 0)
                {
                    vortices[i].slot = -1;
                    vortices[i].serial = -1;
                    vortices[i].pool = -1;
                    vortices[i].object = 0;
                }

                Battle317090Object2* vortex = (Battle317090Object2*)vortices[i].object;

                if (is_other_object(vortex, 0) != 0)
                {
                    vortex->unk4f6 = 0;
                    ((Battle317090Object2*)vortices[i].object)->unk39a = 2;
                    allocate_sound_slots((Battle3B5AC0Object2*)((Battle317090Object2*)vortices[i].object)->unk290, 1);
                    s32 sound = resident_sound_play_at(g_sound, 0x1C1, ((Battle317090Object2*)vortices[i].object)->unk58, 0, 0, 40, 0);
                    set_effect_sound(*vortices[i].object, 0, sound);
                    vortices[i].object->sound_fade_time = 20;
                }

                func_004E9500(&rotation, &rotation2);
                lib_normalize_quaternion((FieldVec4B*)&rotation);
            }

            particles.layers[0].color = 0x70FFFFFF;
            clear_vector((LibVector4*)&size);
            particles.layers[0].unk38 = 25.0f;
            clear_vector((LibVector4*)&end_size);
            particles.layers[0].unk30 = -200.0f;
            particles.layers[0].unk34 = -120.0f;
            particles.layers[0].unk3c = 0;
            size.x = size.y = 400.0f;
            end_size.x = end_size.y = 800.0f;
            particles.layers[1].unk30 = -200.0f;
            particles.layers[1].unk34 = -120.0f;
            particles.layers[1].unk38 = 0.0f;
            particles.layers[1].unk3c = 0;
            particles.layers[1].color = 0x10FFFFFF;
            particles.layers[0].size = size;
            particles.layers[0].end_size = end_size;
            size.x = size.y = 400.0f;
            end_size.x = end_size.y = 400.0f;
            particles.layers[1].size = size;
            particles.layers[1].end_size = end_size;
            particles.position = this->position;
            particles.unkb0 = 36;
            particles.unkb4 = -1;
            particles.unkb8 = 0;
            particles.unkbc = 0;
            (s32) battle_create_multi_wave((Battle39FAD0Object6*)&particles, 1, 0);
            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

class Battle3173A0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    u8 unk04[0x10];
    s32 unk14;
    s32 unk18;
    u8 unk1c[0x7C];
    BattleBioChimeraActor* unk98;
};

/** @brief Run Petrifying Breath: breathe out and add a new cloud of gas every 22 ticks. */
void BattleBioChimeraActor::update_skill_1()
{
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
        start_biochimera_breath((Battle3169E0Object2*)this, (Battle3169E0Object3*)D_3E6C70, 0.0f);
        break;
    case 1:
        action_step = step + 1;
        action_timer = 0.0f;
        Battle3173A0Object2* gas = (Battle3173A0Object2*)operator new(160, 297, D_3E71B0);

        if (gas != 0)
        {
            gas = (Battle3173A0Object2*)construct_petrifying_gas(gas);
        }

        if (gas != 0)
        {
            gas->unk98 = this;
            gas->func_slot1C();
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, gas, 1, 2);

            if (slot >= 0)
            {
                gas->unk14 = 2;
                gas->unk18 = slot;
            }
            else
            {
                gas->func_slot10();
                gas = 0;
                FlushCache(0);
            }
        }

        this->gas = gas;
    case 2:
        float time = action_timer - g_frame_ticks;

        if (time <= 0.0f)
        {
            time = 22.0f;
            add_petrifying_gas_cloud((Battle315DD0Object3*)this->gas);
        }

        BattleActionTiming* timing = &action_data[action]->timings[0];
        float frame = battle_get_part_frame(&part_set);
        u16 end_frame = timing->end_frame;
        float end_time = (float)(u32)end_frame;

        if (!(frame < end_time))
        {
            action_step++;
            BattleBreathObject* breath2 = this->breath;

            if (breath2 != 0)
            {
                breath2->stop();
                this->breath = 0;
            }
        }
        else
        {
            action_timer = time;
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle3175D0Object4
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    float unk0c;
};

/** @brief Run the special attack: keep shooting homing shots during the frames of the action. */
void BattleBioChimeraActor::update_special_attack_1()
{
    Battle3175D0Object4 homing;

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
            action_step++;
            action_timer = 0.0f;
        }

        break;
    case 1:
        BattleActionTiming* timing2 = &action_data[action]->timings[0];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing2->end_frame))
        {
            action_step++;
        }
        else
        {
            homing.unk00 = 0x3DD67750;
            homing.unk04 = 0xBA64C388;
            homing.unk08 = 0x3D0EFA35;
            homing.unk0c = 1.0f;
            shoot_biochimera_shot(this, &homing, 120.0f);
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run the current attack: a breath whose length depends on the attack. */
void BattleBioChimeraActor::update_attack()
{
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
        if (action == 0)
        {
            start_biochimera_breath((Battle3169E0Object2*)this, (Battle3169E0Object3*)D_3E6C50, 200.0f);
        }
        else
        {
            start_biochimera_breath((Battle3169E0Object2*)this, (Battle3169E0Object3*)D_3E6C60, 400.0f);
        }

        break;
    case 1:
        BattleActionTiming* timing = &action_data[action]->timings[0];
        float frame = battle_get_part_frame(&part_set);
        u16 end_frame = timing->end_frame;
        float end_time = (float)(u32)end_frame;

        if (!(frame < end_time))
        {
            action_step++;
            BattleBreathObject* breath2 = this->breath;

            if (breath2 != 0)
            {
                breath2->stop();
                this->breath = 0;
            }
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Update it once per frame: start the fourth skill when it is due and bend the paths of the four whirls. */
void BattleBioChimeraActor::update()
{
    FieldVec4A direction;
    FieldVec4A quaternion;

    if (flag546 != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->pause_flags == 0)
        {
            u8 phase = status->phase;

            if (phase <= 8)
            {
                if (phase == 4 && wants_rage_skill != 0)
                {
                    wants_rage_skill = 0;
                    this->rage_skill_delay = 800.0f;
                    battle_actor_set_state((Battle2A0720Object4*)this, 0xC);
                    set_action(0x15);
                }

                float rage_skill_delay = this->rage_skill_delay;

                if (!(rage_skill_delay <= 0.0f))
                {
                    this->rage_skill_delay = rage_skill_delay - g_frame_ticks;
                }

                FieldVec4A forward(0.0f, 0.0f, 1.0f, 0.0f);
                s32 index = 0;

                while (index < 4)
                {
                    if (!(battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, vortices[index].pool, vortices[index].slot,
                                                  vortices[index].serial) &
                          0xFF))
                    {
                        vortices[index].slot = -1;
                        vortices[index].serial = -1;
                        vortices[index].pool = -1;
                        vortices[index].object = 0;
                    }

                    BattleEffect* vortex = vortices[index].object;

                    if (is_other_object(vortex, 0) != 0)
                    {
                        vu0_dot_matrix_rows((void*)((s32)vortex->sound_emitter + 0x90), &forward, &direction);
                        float old_x = direction.x;
                        float old_z = direction.z;
                        func_004E6CF0(0.05235988f, &quaternion);
                        direction.x = old_x * quaternion.z + old_z * quaternion.w;
                        direction.z = old_x * -quaternion.w + old_z * quaternion.z;
                        BattleEffect* vortex2 = vortices[index].object;
                        vortex2->direction = direction;
                        vortex2->takes_rotation_direction = 0;
                    }

                    index++;
                }
            }
        }

        update_enemy_actor((Battle27F800Object4*)this);
    }
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief End the breath and the effect when the state changes. With at most 40 percent of its HP left it may ask for
 *        the fourth skill.
 * @param new_state State the enemy enters.
 * @param previous_state State the enemy leaves.
 */
void BattleBioChimeraActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleBreathObject* breath = this->breath;

    if (breath != 0)
    {
        breath->stop();
        this->breath = 0;
    }

    BattleEffect* skill_effect = this->skill_effect.get();

    if (is_other_object(skill_effect, 0) != 0)
    {
        skill_effect->is_fading = 1;
        skill_effect->fade_rate = 0.035714287f;
        this->skill_effect.object = 0;
    }

    if (rage_skill_delay <= 0.0f)
    {
        if ((float)character_hp(record) / (float)character_max_hp(record) <= 0.4f && resident_random_fraction() < 0.1f)
        {
            wants_rage_skill = 1;
        }
    }

    reset_enemy_plan_on_state_change(this, new_state, previous_state);
}
#pragma pop

/** @brief Store which kind of this enemy it is and find the joints in the new model. */
void BattleBioChimeraActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x52:
        variant = 0;
        break;
    case 0x1D2:
        variant = 1;
        break;
    case 0x1D3:
        variant = 2;
        break;
    case 0x1D4:
        variant = 3;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
