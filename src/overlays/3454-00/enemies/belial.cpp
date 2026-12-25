#include "overlays/3454-00/enemies/belial.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_voice.h"
#include "overlays/3454-00/characters/enemy_behavior.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/effects/multi_wave_object.h"
#include "overlays/3454-00/effects/status_effect.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;
struct Obj27E060;

class Battle32CC80Object2;
class Battle32CC80Object3;
struct Battle32D070Object8;
class Battle32D070Object9;
struct Battle32DDE0Object2;
class Battle32E410Object;
struct Battle3C9DF0Object;

extern Battle32CC80Object3* D_1B6624;
extern u8 D_3E2710[];
extern FieldVec4A D_3E2720[];
extern u8 D_3E2730[];
extern u8 D_3E2740[];

u32 func_0010CF80();

struct Battle32CC80Object4
{
    FieldVec4A unk00;
};

struct Battle32CC80Object
{
    u8 unk00[0x2FB0];
    Battle32CC80Object2* unk2fb0[3];
};

class Battle32CC80Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

    u8 unk04[0x21C];
    float unk220;
    float unk224;
    float unk228;
    float unk22c;
    u8 unk230[16];
    u8 unk240[16];
    u8 unk250[16];
    float unk260;
    s32 unk264;
    float unk268;
    u8 unk26c[0x8];
    s32 unk274;
    float unk278;
    float unk27c;
    float unk280;
    u8 unk284[0x4];
    s8 unk288;
    s8 unk289;
    s8 unk28a;
    u8 unk28b;
    s8 unk28c;
    s8 unk28d;
    s8 unk28e;
    s8 unk28f;
    s8 unk290;
    s8 unk291;
    u8 unk292[0x2];
    s32 unk294;
    s32 unk298;
};

class Battle32CC80Object3
{
public:
    u8 unk00[0x10];

    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24(void* value0, s32 value1);
};

s32 func_00100AC0(u32 value0, s32 value1);

struct Battle32CC80Layer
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

struct Battle32CC80Particles
{
    Battle32CC80Layer layers[2];
    FieldVec4A position;
    s32 unkb0;
    s16 unkb4;
    s32 unkb8;
    s32 unkbc;
};

/**
 * @brief Find the first empty slot of a list.
 * @param slots Slots to look through.
 * @param count Number of slots.
 * @return Index of the slot, or -1 when none is free.
 */
static inline s32 find_free_slot(Battle32CC80Object2** slots, s32 count)
{
    if (slots != 0)
    {
        for (s32 i = 0; i < count; i++)
        {
            if (slots[i] == 0)
            {
                return i;
            }
        }
    }

    return -1;
}

/**
 * @brief Create a ring wave and a light that fades.
 * @param self Enemy.
 * @param position Place of both.
 * TODO: My guess is that this is the flash of a shot.
 */
void func_0032CC80(Battle32CC80Object* self, Battle32CC80Object4* position)
{
    FieldVec4A size;
    FieldVec4A end_size;
    Battle32CC80Particles particles;
    FieldVec4A light_position;
    clear_vector((LibVector4*)&size);
    clear_vector((LibVector4*)&end_size);
    size.x = size.y = 500.0f;
    end_size.x = end_size.y = 1000.0f;
    particles.layers[0].unk38 = 200.0f;
    particles.layers[0].unk30 = -400.0f;
    particles.layers[1].unk30 = -400.0f;
    particles.layers[0].color = 0x80808080;
    particles.layers[0].unk34 = -250.0f;
    particles.layers[1].unk34 = -250.0f;
    particles.layers[0].unk3c = 0;
    particles.layers[1].unk38 = 0.0f;
    particles.layers[1].unk3c = 0;
    particles.layers[1].color = 0;
    particles.layers[0].size = size;
    particles.layers[0].end_size = end_size;
    size.x = size.y = 500.0f;
    end_size.x = end_size.y = 1000.0f;
    particles.layers[1].size = size;
    particles.layers[1].end_size = end_size;
    particles.position = position->unk00;
    particles.position.y = -15.0f;
    particles.unkb0 = 36;
    particles.unkb4 = -1;
    particles.unkb8 = 0;
    particles.unkbc = 0;
    (s32) battle_create_multi_wave((Battle39FAD0Object6*)&particles, 1, 0);
    s32 free_index = find_free_slot(self->unk2fb0, 3);

    if (free_index >= 0)
    {
        Battle32CC80Object2* light = (Battle32CC80Object2*)new (0) LibLight;

        if (light != 0)
        {
            self->unk2fb0[free_index] = light;
            light_position = position->unk00;
            light_position.y -= 30.0f;
            light->func_slot20(&light_position);
            light->unk294 = 5;
            light->unk28b = 2;

            switch (light->unk28b)
            {
            case 0:
            case 1:
                light->unk280 = light->unk268 / light->unk27c;
                break;
            case 2:
                float light_range = light->unk27c;
                float light_distance = light->unk268;
                light->unk280 = light_distance * light_distance / (light_range * light_range);
                break;
            }

            light->unk220 = 1.0f;
            light->unk224 = 1.0f;
            light->unk228 = 0.5f;
            light->unk22c = 1.0f;
            light->unk268 = 220.0f;

            switch (light->unk28b)
            {
            case 0:
            case 1:
                light->unk280 = light->unk268 / light->unk27c;
                break;
            case 2:
                float light_range2 = light->unk27c;
                float light_distance2 = light->unk268;
                light->unk280 = light_distance2 * light_distance2 / (light_range2 * light_range2);
                break;
            }

            light->unk298 = 3;
            light->unk289 = 1;
            light->unk288 = 1;
            light->unk28e = 1;
            light->unk28d = 1;
            light->unk27c = 550.0f;

            switch (light->unk28b)
            {
            case 0:
            case 1:
                light->unk280 = light->unk268 / light->unk27c;
                break;
            case 2:
                float light_range3 = light->unk27c;
                float light_distance3 = light->unk268;
                light->unk280 = light_distance3 * light_distance3 / (light_range3 * light_range3);
                break;
            }

            D_1B6624->func_slot24(light, -1);
        }
    }
}

class Battle32D070Object
{
public:
    s32 unk00;
    s8 unk04;
    s8 unk05;
    s8 unk06;
    s8 unk07;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    float unk18;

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

    virtual void func_slotA4(s32 value0);

    s32 unk20;
    u8 unk24[0x5C];
    FieldVec4A unk80;
    u8 unk90[0x20];
    u8 unkb0[512];
    s32 unk2b0;
    s32 unk2b4;
    s32 unk2b8;
    float unk2bc;
    u8 unk2c0[0x8];
    s32 unk2c8;
    u8 unk2cc[0x4];
    FieldVec4A unk2d0;
    u8 unk2e0[0x74];
    s32 unk354;
    Battle32D070Object8* unk358;
    u8 unk35c[0x1C];
    s32 unk378;
    s32 unk37c;
    u8 unk380[0x3A];
    s8 unk3ba;
    u8 unk3bb[0x7];
    s8 unk3c2;
    u8 unk3c3[0xB5];
    s8 unk478;
    u8 unk479[0x7];
    FieldVec4A unk480;
    u8 unk490[0x58];
    Battle320AB0Object3* unk4e8;
    s32 unk4ec;
    float unk4f0;
    u8 unk4f4[0x21];
    s8 unk515;
    u8 unk516[0xA];
    s32 unk520;
};

struct Battle32D070Head
{
    u8 unk00[0x18];
    s32 unk18;
    s32 unk1c;
};

struct Battle32D070Object2
{
    s32 unk00;
    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0x1B4];
    u8 unk460[160];
    s32 unk500;
};

struct Battle32D070Object8
{
    u8 unk00[0x268];
    Battle32D070Object9* unk268;
    u8 unk26c[0x2F5];
    u8 unk561;
    u8 unk562[0x626];
    s32 unkb88;
    u8 unkb8c[0x134];
    u8 unkcc0[8928];
    s32 unk2fa0;
    s32 unk2fa4;
    s32 unk2fa8;
    Battle320AB0Object3* unk2fac;
};

class Battle32D070Object3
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

class Battle32D070Object9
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
    u8 unk90[1];
};

struct Battle32D070Object4
{
    float unk00;
    float unk04;
    float unk08;
};

extern const Battle32D070Object4 D_3E2690[];

class Battle32D070Object5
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

    virtual u8 func_slot54(s32 value0, s32 value1, s32 value2, s32 value3);
};

s32 func_00100AC0(u32 value0, s32 value1);

float func_004CE4C0(void* object0, const void* object1);

/**
 * @brief Shoot a homing shot.
 * @param self Enemy.
 * @param muzzle_index Row of the muzzle table.
 * @param duration Life time in ticks.
 * @param turns_faster Nonzero for a shot that turns faster.
 */
void shoot_belial_flight(Battle32D070Object8* self, s32 muzzle_index, s32 duration, s32 turns_faster)
{
    FieldVec4A position;
    FieldVec4A forward;
    FieldVec4A forward2;
    FieldVec4A angles;
    Battle32D070Object* rotation;

    if ((rotation = (Battle32D070Object*)func_00100AC0(0x530, 0)) != 0)
    {
        Battle32D070Object2* flight = (Battle32D070Object2*)&rotation->unk20;
        ((Battle32D070Head*)rotation)->unk1c = (s32)D_162048;
        rotation->unk04 = 0;
        rotation->unk05 = 0;
        rotation->unk06 = 0;
        rotation->unk07 = 0;
        rotation->unk08 = -1;
        rotation->unk14 = 0;
        ((Battle32D070Head*)rotation)->unk18 = 0x7F7FFFFF;
        (s32) func_003B3430(flight);
        func_003C9DF0((Battle3C9DF0Object*)flight->unk460);
        flight->unk00 = (s32)D_1701D0;
        flight->unk2a8 = (s32)D_1701F4;
        flight->unk500 = (s32)D_170230;
        ((Battle32D070Head*)rotation)->unk1c = (s32)D_161EF0;
        rotation->unk20 = (s32)D_161EFC;
        rotation->unk2c8 = (s32)D_161F20;
        rotation->unk520 = (s32)D_161F5C;
    }

    if (rotation != 0)
    {
        rotation->unk00 = (s32)D_3E2710;
        rotation->unk06 = 1;
        rotation->unk08 = 440;
        rotation->unk0c = 0x7F;
        rotation->unk10 = 0;
        rotation->unk14 = 0;
        rotation->unk18 = 38.0f;
        rotation->unk354 = self->unkb88;
        rotation->unk358 = self;
        ((Battle32D070Object3*)&rotation->unk2b0)->func_slot2C();
        s32 part = self->unk561;
        rotation->unk378 = 1;
        rotation->unk37c = part;
        rotation->unk515 = 1;
        rotation->unk2b8 = 1;
        rotation->unk2bc = duration;
        rotation->unk478 = 1;
        Battle32D070Object9* joint = self->unk268;

        if (joint->unk61 == 0)
        {
            joint->func_slot60();
        }

        const Battle32D070Object4* offset = &D_3E2690[muzzle_index];
        set_xyz(&forward, offset->unk00, offset->unk08, offset->unk04);
        forward.w = 1.0f;
        vu0_dot_matrix_rows(joint->unk90, &forward, &position);
        rotation->unk80 = position;
        forward2.x = -0.25f + 0.5f * battle_random_fraction();
        forward2.y = -1.0f;
        forward2.z = -0.25f + 0.5f * battle_random_fraction();
        forward2.w = 0.0f;

        func_004CF5E0(&forward2);
        forward.y = 0.0f;
        func_004CF5E0(&forward);
        vu0_begin_weighted_sum_xyz(&forward2, &forward, 0.6f, 0.4f);
        vu0_end_weighted_sum_xyz(&forward2);
        vu0_dot_matrix_rows(joint->unk90, &forward2, &forward2);
        rotation->unk2d0 = forward2;
        rotation->unk3c2 = 0;
        clear_vector((LibVector4*)&angles);
        func_004CEE30(&angles, &forward2, 0.0f);
        func_004CE4C0((void*)rotation->unkb0, (void*)&angles);
        rotation->unk480 = D_3E2720[0];

        if (turns_faster == 0)
        {
            set_flight_homing((Battle3C9A30Object*)&rotation->unk480, (s32)3,
                              (Battle3C9A30Object2*)&(const FieldVec4A&)(FieldVec4A(0.10471976f, 0.17453292f, 3.0f, 0.0f)), (float)60.0f);
        }
        else
        {
            set_flight_homing((Battle3C9A30Object*)&rotation->unk480, (s32)3,
                              (Battle3C9A30Object2*)&(const FieldVec4A&)(FieldVec4A(0.10471976f, 0.17453292f, 1.1f, 0.0f)), (float)30.0f);
        }

        s32 shape_data;
        s32 shape_copy;
        void* records = self->unkcc0;
        shape_data = battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x11);
        shape_copy = battle_copy_aligned(shape_data, battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x12) - shape_data);
        bool has_failed = 1;

        if (shape_copy != 0)
        {
            s32 record_entry = battle_get_indexed_entry((BattleIndexedData*)records, (s32)0xF);

            if (((Battle32D070Object5*)&rotation->unk20)
                    ->func_slot54(record_entry, battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x10), shape_copy, 1) &
                0xFF)
            {
                Battle32D070Object* rotation2 = rotation;

                if (rotation2 != 0)
                {
                    rotation2 = (Battle32D070Object*)&rotation2->unk20;
                }

                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, rotation2, (s32)1, (s32)2);

                if (slot >= 0)
                {
                    rotation->unk2b0 = 2;
                    rotation->unk2b4 = slot;
                    rotation->unk3ba = 1;
                    has_failed = 0;

                    if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2fa8, self->unk2fa0, self->unk2fa4) == 0)
                    {
                        self->unk2fa0 = -1;
                        self->unk2fa4 = -1;
                        self->unk2fa8 = -1;
                        self->unk2fac = 0;
                    }

                    Battle320AB0Object3* trail_effect = self->unk2fac;

                    if (trail_effect == 0)
                    {
                        trail_effect = (Battle320AB0Object3*)create_unplaced_enemy_effect(self, 0x12);

                        if (trail_effect != 0)
                        {
                            s32 new_slot = trail_effect->unkd4;
                            s32 new_pool = trail_effect->unkd0;
                            s32 serial = battle_get_effect_serial((Battle243E00Object2*)g_battle->app->effects, new_pool, new_slot);
                            self->unk2fa0 = new_slot;
                            self->unk2fa4 = serial;
                            self->unk2fa8 = new_pool;
                            self->unk2fac = trail_effect;
                        }
                    }

                    if (trail_effect != 0)
                    {
                        rotation->unk4e8 = trail_effect;
                        rotation->unk4ec = 1;
                        rotation->unk4f0 = 1.0f;
                        trail_effect->unk22c++;
                        trail_effect->unk1dd = 1;
                    }
                }
            }
        }

        if (has_failed)
        {
            if (rotation != 0)
            {
                rotation->func_slotA4(1);
            }

            func_00121FE0(0);
        }
    }
}

/** @brief Destroy the object. */
BattleFollowUpFlight::~BattleFollowUpFlight()
{
}

/**
 * @brief Measure the distance from an actor to its target.
 * @param self Actor.
 * @param target Target.
 * @return Distance over x, y and z.
 */
static inline float get_target_distance(BattleBelialActor* self, BattleActor* opponent)
{
    FieldVec4A out;
    vu0_link_distance(&self->position, &opponent->position, &out);
    return out.x;
}

/** @brief Run skill 2: charge at the target. */
void BattleBelialActor::update_skill_2()
{
    float marker;
    FieldVec4A offset;
    s32 voice_id;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;

        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->attack.pool, this->attack.slot, this->attack.serial) == 0)
        {
            this->attack.slot = -1;
            this->attack.serial = -1;
            this->attack.pool = -1;
            this->attack.object = 0;
        }

        BattleGeneralAttack* target = this->attack.object;

        if (is_other_object(target, 0) != 0)
        {
            target->is_fading = 1;
            target->fade_rate = 0.035714287f;
            this->attack.object = 0;
        }
    }

    switch (action_step)
    {
    case 0:
        this->attack.object = (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E2740, 4, 0, 0, (s32)model,
                                                                               (Battle27BF90Object9*)&this->attack.slot, 20.0f);

        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->attack.pool, this->attack.slot, this->attack.serial) == 0)
        {
            this->attack.slot = -1;
            this->attack.serial = -1;
            this->attack.pool = -1;
            this->attack.object = 0;
        }

        BattleGeneralAttack* attack = this->attack.object;

        if (is_other_object(attack, 0) != 0)
        {
            attack->shape_follows_node = 1;
            attack->shape_node = (void*)func_00473390(attack->model, D_3E3860);
            loop_motion_section((BattleActor*)this->attack.object, 0, 1, 1, 0);
            BattleGeneralAttack* object = this->attack.object;
            object->loops_endlessly = 1;
        }

        u32 roll = battle_random();

        if ((roll & 0xFF) <= 0x7F)
        {
            voice_id = 0x15FA;
        }
        else
        {
            voice_id = 0x15FB;
        }

        battle_enemy_play_voice(this, voice_id);
        action_step++;
    case 1:
        get_motion_marker((BattlePartSet*)part_set.parts, &marker);

        if (!(marker < 1.0f))
        {
            action_step++;

            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->attack.pool, this->attack.slot, this->attack.serial) == 0)
            {
                this->attack.slot = -1;
                this->attack.serial = -1;
                this->attack.pool = -1;
                this->attack.object = 0;
            }

            BattleGeneralAttack* target5 = this->attack.object;

            if (is_other_object(target5, 0) != 0)
            {
                sound_handles[0] = resident_sound_play_at(g_sound, 0x20, target5->sound_emitter, 0, 0, 0x7F, 0);
                sound_handles[1] = resident_sound_play_at(g_sound, 0x21, this->attack.object->sound_emitter, 0, 0, 60, 0);
            }

            charge_distance = 2000.0f;
            set_motion_repeat((BattlePartSet*)part_set.parts, 1);
        }

        battle_actor_turn_to_actor(this, this->target, 0.5f);
        break;
    case 2:
        bool has_arrived = 0;
        float ticks = charge_distance - 20.0f * D_1B6688;
        charge_distance = ticks;

        if (ticks <= 0.0f)
        {
            has_arrived = 1;
        }

        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->attack.pool, this->attack.slot, this->attack.serial) == 0)
        {
            this->attack.slot = -1;
            this->attack.serial = -1;
            this->attack.pool = -1;
            this->attack.object = 0;
        }

        BattleGeneralAttack* attack3 = this->attack.object;

        if (is_other_object(attack3, 0) != 0 && attack3->has_hit != 0)
        {
            has_arrived = 1;
        }

        if (get_target_distance(this, this->target) < 10.0f + (radius + this->target->radius))
        {
            has_arrived = 1;
        }

        subtract_xyz(&offset, &this->target->position, &position);
        func_004CF5E0(&offset);
        offset.x *= 20.0f;
        offset.y *= 20.0f;
        offset.z *= 20.0f;
        offset.w = 1.0f;
        battle_actor_turn_to_actor(this, this->target, 0.05f);
        velocity = offset;

        if (has_arrived)
        {
            action_step++;

            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->attack.pool, this->attack.slot, this->attack.serial) == 0)
            {
                this->attack.slot = -1;
                this->attack.serial = -1;
                this->attack.pool = -1;
                this->attack.object = 0;
            }

            BattleGeneralAttack* attack2 = this->attack.object;

            if (is_other_object(attack2, 0) != 0)
            {
                set_motion_repeat((BattlePartSet*)attack2->part_set.parts, 0);
                this->attack.object->loops_endlessly = 0;
                BattleGeneralAttack* attack4 = this->attack.object;
                set_attack_windows_enabled((Battle3C8350Object*)attack4, 0);
                attack4->window_count = 0;
                this->attack.object = 0;
            }

            set_motion_repeat((BattlePartSet*)part_set.parts, 0);
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle32DDE0Object3
{
    u8 unk00[0x60];
    u8 unk60[400];
    u8 unk1f0[120];
    ResidentSoundEmitter* unk268;
    u8 unk26c[0x2F5];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x687];
    Battle32DDE0Object2* unkbf8[1];
};

struct Battle32DDE0Object2
{
    u8 unk00[0x20];
    Battle328270Entry unk20[1];
};

/**
 * @brief Look up one of the attack's six timing entries.
 * @param data Attack data.
 * @param index Entry to look up.
 * @return The entry, or null for an index out of range.
 */
static inline Battle328270Entry* get_entry(Battle32DDE0Object2* timing, s32 index)
{
    if (index < 0 || index >= 6)
    {
        return 0;
    }

    return &timing->unk20[index];
}

/** @brief Run skill 1: fire three volleys of four shots. */
void BattleBelialActor::update_skill_1()
{
    Battle32DDE0Object3* self = (Battle32DDE0Object3*)this;

    if (g_battle->status->phase >= 5)
    {
        self->unk570 = 100;
    }

    s32 step = self->unk570;

    switch (step)
    {
    case 0:
        battle_enemy_play_voice((BattleEnemyActor*)self, !(func_0010CF80() & 1) ? 0x15F9 : 0x15F8);
        self->unk570++;
        break;
    case 1:
    case 2:
    case 3:
        Battle328270Entry* timing = get_entry(self->unkbf8[self->unk561], step - 1);

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)timing->unk02))
        {
            shoot_belial_flight((Battle32D070Object8*)self, 3, 0x5DC, 1);
            shoot_belial_flight((Battle32D070Object8*)self, 5, 0x5DC, 1);
            shoot_belial_flight((Battle32D070Object8*)self, 6, 0x5DC, 1);
            shoot_belial_flight((Battle32D070Object8*)self, 7, 0x5DC, 1);
            resident_sound_play_at(g_sound, 0x20A, self->unk268, 0, 0, 0x7F, 0);
            func_0032CC80((Battle32CC80Object*)self, (Battle32CC80Object4*)self->unk60);
            func_003BCBE0((Battle3BCBE0Object2*)(g_battle->app->unkf0), (Battle3BCBE0Object3*)self->unk60, 0, 100.0f);
            self->unk570++;
        }

        break;
    }

    battle_enemy_update_action((BattleEnemyActor*)self);
}

/** @brief Run the special attack. */
void BattleBelialActor::update_special_attack_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        store_model_direction(this);
        attack.object =
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E2730, 4, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&attack.slot, 20.0f);
        action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 37.0f))
        {
            resident_sound_play_at(g_sound, 0x209, sound_emitter, 0, 0, 0x7F, 0);
            action_step++;
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            unk545_bits.silent_hit = 1;
            unk545_bits.has_experience_bonus = 1;
            attack.object = 0;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run the attacks: three shots, or ten shots. */
void BattleBelialActor::update_attack()
{
    u8 next_step;
    u8 action = this->action;

    if (action == 0)
    {
        switch (action_step)
        {
        case 0:
            BattleActionTiming* target = &action_data[action]->timings[0];

            if (!(battle_get_part_frame(&part_set) < (float)(u32)target->start_frame))
            {
                shoot_belial_flight((Battle32D070Object8*)this, 5, 800, 0);
                shoot_belial_flight((Battle32D070Object8*)this, 6, 800, 0);
                shoot_belial_flight((Battle32D070Object8*)this, 7, 800, 0);
                resident_sound_play_at(g_sound, 0x20A, control_joint3, 0, 0, 0x7F, 0);
                action_step++;
            }

            break;
        }
    }

    u8 action2 = this->action;

    if (action2 == 6)
    {
        switch (action_step)
        {
        case 0:
            aim_position = this->target->position;
            next_step = action_step + 1;
            action_step = next_step;
            break;
        case 1:
            BattleActionTiming* timing = &action_data[action2]->timings[0];

            if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->start_frame))
            {
                for (s32 i = 0; i < 10; i++)
                {
                    shoot_belial_flight((Battle32D070Object8*)this, i, 0x4B0, 0);
                }

                resident_sound_play_at(g_sound, 0x20A, control_joint3, 0, 0, 0x7F, 0);
                next_step = action_step + 1;
                action_step = next_step;
                break;
            }

            break;
        }
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Fade out the attack and stop the sounds.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleBelialActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleGeneralAttack* target = attack.get();

    if (is_other_object(target, 0) != 0)
    {
        target->is_fading = 1;
        target->fade_rate = 0.035714287f;
        attack.object = 0;
    }

    for (s32 i = 0; i < 2; i++)
    {
        s32 sound_handle = sound_handles[i];

        if (sound_handle >= 0)
        {
            resident_sound_stop(g_sound, sound_handle, 0);
            sound_handles[i] = -1;
        }
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

struct Battle32E410Object2
{
    u8 unk00[0x544];
    union
    {
    u8 unk544;
    BattleFlagBits unk544_bits;
    };
    u8 unk545[0x2A6B];
    Battle32E410Object* unk2fb0[1];
};

class Battle32E410Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x228];
    float unk22c;
};

/** @brief Update the enemy and fade its lights. */
void BattleBelialActor::update()
{
    Battle32E410Object2* self = (Battle32E410Object2*)this;

    if (self->unk544_bits.is_countered != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->pause_flags == 0 && status->phase <= 8)
        {
            s32 i = 0;
            float ticks = 0.025f * g_frame_ticks;

            while (i < 3)
            {
                Battle32E410Object* light = self->unk2fb0[i];

                if (light != 0)
                {
                    float old_intensity = light->unk22c;
                    float new_intensity = ee_max(old_intensity - ticks, 0.0f);
                    light->unk22c = new_intensity;

                    if (new_intensity <= 0.0f)
                    {
                        Battle32E410Object* light2 = self->unk2fb0[i];

                        if (light2 != 0)
                        {
                            light2->func_slot10();
                            self->unk2fb0[i] = 0;
                        }
                    }
                }

                i++;
            }
        }

        update_enemy_actor((Battle27F800Object4*)self);
    }
}
