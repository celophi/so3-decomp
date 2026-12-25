#include "overlays/3454-00/skills/cannon_shield_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/effects/inline_methods.h"
#include "overlays/3454-00/effects/root_particle_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/roger.h"
#include "overlays/3454-00/skills/souffle_dance_object.h"

struct Battle2C68A0Object
{
    u8 unk00[0x4B0];
    FieldVec4A unk4b0;
    u8 unk4c0[0x50];
    FieldVec4A unk510;
    float unk520;
};

struct Battle2C68A0Object2
{
    FieldVec4A unk00;
};

/**
 * @brief Turn a missile toward a waypoint that is chosen again at a fixed interval. Far from the target the waypoint lies up to 300 units ahead with a random
 * offset, close to it the waypoint is the target.
 * @param self Missile.
 * @param position Position of the missile.
 * @param target_position Position of the target.
 * @param direction Direction of the flight, which is turned.
 */
void update_cannon_missile_homing(Battle2C68A0Object* self, s32 position, Battle2C68A0Object2* target_position, s32 direction)
{
    FieldVec4A turning;
    FieldVec4A to_target;
    FieldVec4A next_waypoint;
    FieldVec4A goal;
    turning = self->unk4b0;
    float time_left = self->unk520 - g_frame_ticks;
    self->unk520 = time_left;

    if (time_left <= 0.0f)
    {
        self->unk520 = turning.w;

        if (vector_distance((void*)position, target_position) <= 450.0f)
        {
            self->unk510 = target_position->unk00;
        }
        else
        {
            vu0_subtract_xyz(&to_target, target_position, (void*)position);
            func_004CF5E0(&to_target);
            vu0_scale_and_add_vf2_xyz(&next_waypoint, &to_target, 300.0f);
            next_waypoint.x += 120.0f - 240.0f * battle_random_fraction();

            if (!(next_waypoint.y <= -120.0f))
            {
                next_waypoint.y -= 50.0f + 120.0f * battle_random_fraction();
            }
            else
            {
                next_waypoint.y += 60.0f - 150.0f * battle_random_fraction();
            }

            next_waypoint.z += 120.0f - 240.0f * battle_random_fraction();
            self->unk510 = next_waypoint;
        }
    }

    goal = self->unk510;
    turn_direction_toward((void*)position, &goal, (Battle3ADD30Object*)direction, turning.x * g_frame_ticks, 0);
    turning.x += turning.y * g_frame_ticks;

    if (!(turning.y < 0.0f))
    {
        float turn_rate = turning.x;
        turning.x = ee_min(turn_rate, turning.z);
    }
    else
    {
        float turn_rate = turning.x;
        turning.x = ee_max(turn_rate, turning.z);
    }

    self->unk4b0 = turning;
}

/**
 * @brief Fade out the cannon and stop firing.
 * @param self Cannon effect.
 */
void fade_out_cannon_shield(BattleSouffleDanceEffect* self)
{
    fade_out_effect((Battle3B24E0Object6*)self);
    self->state = 4;
}

struct Battle2C6CB0Object7;
class BattleActor;
struct ResidentSoundEmitter;

struct BattlePartSet;

struct Battle2C74B0Object;
struct Battle2C74B0Object2;
struct Battle2C7570Object11;
class Battle2C7570Object3;
class Battle2C7570Object4;
struct Battle2C7570Object6;
struct Battle2C7570Object8;
struct Battle2C7FE0Object2;
struct Battle2C7FE0Object3;
struct Battle3C8A10Object6;
struct Battle3C9A30Object;
struct Battle3C9A30Object2;
struct Battle3CA3C0Object;
struct Battle3CA3C0Object3;

extern u8 D_3E09E0[];
extern u8 D_3E09E8[];
extern u8 D_3E09F0[];
extern u8 D_3E09F8[];
extern u8 D_3E0A00[];
extern u8 D_3E0A08[];

class Battle2C6CB0Object2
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

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[512];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x4];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    s32 unk334;
    s32 unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x34];
    float unk394;
    u8 unk398[0x2];
    s8 unk39a;
    u8 unk39b[0x7];
    s8 unk3a2;
    u8 unk3a3[0xBD];
    FieldVec4A unk460;
    u8 unk470[0x10];
    FieldVec4A unk480;
    u8 unk490[0x38];
    Battle2C6CB0Object7* unk4c8;
    s32 unk4cc;
    float unk4d0;
    u8 unk4d4[0x1C];
    s8 unk4f0;
    s8 unk4f1;
    u8 unk4f2[0xE];
    s32 unk500;
    u8 unk504[0x1C];
    s32 unk520;
    s8 unk524;
};

class Battle2C6CB0Object4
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

    virtual s32 func_slot64();

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

struct Battle2C6CB0Object6
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
};

struct Battle2C6CB0Object7
{
    u8 unk00[0x22C];
    s32 unk22c;
};

static inline void set_origin(Battle2C6CB0Object2* object, s32 kind, s32 index)
{
    object->unk358 = kind;
    object->unk35c = index;
}

/**
 * @brief Fire one missile from a node of the cannon. A lobbed missile goes up and comes down at a random place near the cannon, the others look for the target.
 * @param self Cannon effect.
 * @param node_name Name of the node the missile starts at.
 * @param is_lobbed 1 for a lobbed missile.
 * @return The missile, or null if it could not be made.
 */
void* create_cannon_missile(BattleCannonShieldEffect* self, void* node_name, u8 is_lobbed)
{
    FieldVec4A position;
    FieldVec4A direction;
    FieldVec4A axis;
    FieldVec4A landing_point;
    FieldVec4A angles;
    FieldVec4A homing;
    Battle2C6CB0Object6 lobbed_homing;
    FieldVec4A speed_settings;
    Battle2C6CB0Object2* made;
    Battle2C6CB0Object2* missile;
    Battle2C6CB0Object4* node;
    s32 shape_data;
    bool has_failed;
    s32 effect_slot;
    Battle2C6CB0Object7* trail;

    if (g_battle->status->phase >= 6)
    {
        return 0;
    }

    made = (Battle2C6CB0Object2*)new (0) BattleCannonShieldMissile;

    missile = made;

    if (missile != 0)
    {
        missile->unk334 = (s32)self->target;
        missile->unk338 = (s32)self->unk338;
        ((Battle2B2F50Object2*)&missile->unk290)->func_slot2C();
        set_origin(missile, self->attack_kind, self->attack_index);
        node = (Battle2C6CB0Object4*)func_00473390(self->model, node_name);

        if (node->unk61 == 0)
        {
            node->func_slot60();
        }

        position.x = node->unk9c;
        position.y = node->unkac;
        position.z = node->unkbc;
        position.w = 1.0f;
        missile->unk60 = position;
        clear_vector((LibVector4*)&axis);
        axis.x = 1.0f;
        vu0_dot_matrix_rows((void*)node->func_slot64(), &axis, &direction);
        direction.x += direction.x * battle_random_fraction();
        direction.y -= 0.25f + 0.1f * battle_random_fraction();
        direction.z += direction.z * battle_random_fraction();

        if (is_lobbed == 1)
        {
            direction.y = -2.0f;
            landing_point = position;
            landing_point.x += 350.0f - 700.0f * battle_random_fraction();
            landing_point.z += 350.0f - 700.0f * battle_random_fraction();
            landing_point.y = get_ground_height(&landing_point);
            missile->unk4f1 = 1;
            missile->unk480 = landing_point;
            missile->unk4f0 = 8;
        }

        func_004CF5E0(&direction);
        missile->unk2b0 = direction;
        missile->unk3a2 = 0;
        clear_vector((LibVector4*)&angles);
        func_004CEE30(&angles, &direction, 0.0f);
        func_004CE4C0(missile->unk90, &angles);

        if (is_lobbed == 0)
        {
            homing.x = 0.1308997f;
            homing.y = 0.01134464f;
            homing.z = 0.43633232f;
            homing.w = 10.0f + 5.0f * battle_random_fraction();
            set_flight_homing((Battle3C9A30Object*)&missile->unk460, 100, (Battle3C9A30Object2*)&homing, 100.0f);
        }
        else
        {
            lobbed_homing.unk00 = 0x3DB2B8C2;
            lobbed_homing.unk04 = 0x3C0EFA35;
            lobbed_homing.unk08 = 0x3EE85696;
            lobbed_homing.unk0c = 0;
            set_flight_homing((Battle3C9A30Object*)&missile->unk460, 2, (Battle3C9A30Object2*)&lobbed_homing, 100.0f);
        }

        speed_settings.x = 20.0f;
        speed_settings.y = 0.1f;
        speed_settings.z = 35.0f;
        missile->unk460 = speed_settings;
        shape_data = battle_copy_aligned(self->missile_shape_data, self->missile_shape_size);
        has_failed = 1;

        if (shape_data != 0 && missile->func_slot54(self->missile_model_data, self->missile_animation_data, shape_data, 1) & 0xFF)
        {
            effect_slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), missile, 1, 2);

            if (effect_slot >= 0)
            {
                has_failed = 0;
                missile->unk394 = self->power_rate;
                missile->unk39a = 1;
                missile->unk290 = 2;
                missile->unk294 = effect_slot;
                trail = self->trail_particles;
                missile->unk4c8 = trail;
                missile->unk4cc = 1;
                missile->unk4d0 = 1.0f;

                if (trail != 0)
                {
                    trail->unk22c++;
                }
            }
        }

        if (has_failed)
        {
            missile->func_slot10();
            missile = 0;
            func_00121FE0(0);
        }
    }

    return missile;
}

struct Battle2C74B0Object3
{
    u8 unk00[0x1F0];
    u8 unk1f0[380];
    s8 unk36c;
    u8 unk36d[0x11F];
    Battle2C74B0Object* unk48c;
    Battle2C74B0Object2* unk490;
};

struct Battle2C74B0Object
{
    u8 unk00[0x1DD];
    s8 unk1dd;
};

struct Battle2C74B0Object2
{
    u8 unk00[0x1DD];
    s8 unk1dd;
};

/**
 * @brief Skip the rest of the shots: go to the end of the motion and let the trail and the bursts end.
 * @param self Cannon effect.
 */
void cancel_cannon_shield(Battle2C74B0Object3* self)
{
    battle_set_part_frame((BattlePartSet*)self->unk1f0, 120.0f);
    self->unk36c = 3;
    Battle2C74B0Object* trail = self->unk48c;

    if (trail != 0)
    {
        trail->unk1dd = 1;
        self->unk48c = 0;
    }

    Battle2C74B0Object2* bursts = self->unk490;

    if (bursts != 0)
    {
        bursts->unk1dd = 1;
        self->unk490 = 0;
    }
}

struct Battle2C7520Object
{
    u8 unk00[0x36F];
    s8 unk36f;
};

/**
 * @brief Set how many missiles each of the three shots fires: one, two from level 4 and three from level 8.
 * @param self Cannon effect.
 * @param level Level of the ability.
 */
void set_cannon_shield_level(Battle2C7520Object* self, u32 level)
{
    u8 missile_level;

    switch (level)
    {
    case 0:
        missile_level = 0;
        break;
    case 3:
    case 2:
    case 1:
        missile_level = 0;
        break;
    case 7:
    case 6:
    case 5:
    case 4:
        missile_level = 1;
        break;
    default:
        missile_level = 2;
        break;
    }

    self->unk36f = missile_level;
}

struct Battle2C7570Object13
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x4];
    s32 unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x4B];
    s8 unkeb;
    u8 unkec[0x104];
    u8 unk1f0[160];
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0x8F];
    s32 unk334;
    s32 unk338;
    u8 unk33c[0x8];
    Battle2C7570Object8* unk344;
    u8 unk348[0x10];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    u8 unk36c;
    u8 unk36d;
    u8 unk36e;
    u8 unk36f;
    u8 unk370[0x24];
    float unk394;
    u8 unk398[0xC8];
    BattleActor* unk460;
    u8 unk464[0x10];
    s32 unk474;
    s32 unk478;
    s32 unk47c;
    s32 unk480;
    s32 unk484;
    s32 unk488;
    Battle2C7570Object4* unk48c;
    Battle2C7570Object3* unk490;
    Battle2C7570Object6* unk494[9];
};

class Battle2C7570Object3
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

    virtual u8 func_slot50(s32 value0, s32 value1, s32 value2);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x60];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x10];
    s32 unke8;
    u8 unkec[0xF1];
    s8 unk1dd;
    u8 unk1de[0x42];
    s32 unk220;
};

class Battle2C7570Object4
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

    virtual u8 func_slot50(s32 value0, s32 value1, s32 value2);

    u8 unk04[0xCC];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x105];
    s8 unk1dd;
};

class Battle2C7570Object5
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

struct Battle2C7570Object6
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x2F0];
    s32 unk360;
    u8 unk364[0x39];
    u8 unk39d;
    u8 unk39e[0xB];
    s8 unk3a9;
    u8 unk3aa[0xC6];
    FieldVec4A unk470;
    u8 unk480[0x75];
    s8 unk4f5;
    u8 unk4f6[0x2E];
    u8 unk524;
};

struct Battle2C7570Object7
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x4];
    FieldVec4A unk10;
    float unk20;
    s32 unk24;
    s32 unk28;
    float unk2c;
    s32 unk30;
    s32 unk34;
    float unk38;
    float unk3c;
    s32 unk40;
    u8 unk44[0x8];
    s8 unk4c;
};

struct Battle2C7570Object8
{
    s32 unk00[1];
};

class Battle2C7570Object9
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

    u8 unk04[0x54];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x220];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x9C];
    s32 unk334;
    s32 unk338;
    u8 unk33c[0x8];
    Battle2C7570Object11* unk344;
    u8 unk348[0x8];
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x30];
    s32 unk390;
    float unk394;
    u8 unk398[0x2];
    s8 unk39a;
};

struct Battle2C7570Object11
{
    s32 unk00;
};

struct Battle2C7570Object16
{
    u8 unk00[0x208];
    s32 unk208;
};

// TODO: this one only matches with loop-invariant motion off; I haven't worked out what the original did.
#pragma push
#pragma opt_loop_invariants off
struct Battle2C7570Object7Init2 : Battle2C7570Object7
{
    Battle2C7570Object7Init2()
    {
    }

    ~Battle2C7570Object7Init2();
};

struct Battle2C7570Object7Made2 : Battle2C7570Object7Init2
{
    Battle2C7570Object7Made2()
    {
    unk00 = (s32)D_15BE40;
    unk00 = (s32)D_15BE50;
    unk04 = 0;
    unk08 = 0;
    unk00 = (s32)D_15FA70;
    unk24 = 0;
    unk30 = 0;
    unk40 = 0;
    unk4c = 0;
    }
};

struct Battle2C7570Object12Init3 : Battle2C7570Object7
{
    Battle2C7570Object12Init3()
    {
    }

    ~Battle2C7570Object12Init3();
};

struct Battle2C7570Object12Made3 : Battle2C7570Object12Init3
{
    Battle2C7570Object12Made3()
    {
    unk00 = (s32)D_15BE40;
    unk00 = (s32)D_15BE50;
    unk04 = 0;
    unk08 = 0;
    unk00 = (s32)D_15FA70;
    unk24 = 0;
    unk30 = 0;
    unk40 = 0;
    unk4c = 0;
    }
};

/**
 * @brief Update the cannon: follow its owner, fire three shots and watch the missiles. A missile that ends in the air bursts, one that lands leaves an
 * explosion that can hit.
 */
void BattleCannonShieldEffect::update()
{
    Battle2C7570Object13* self = (Battle2C7570Object13*)this;
    FieldVec4A origin;
    FieldVec4A burst_position;
    FieldVec4A explosion_position;
    FieldVec4A last_position;
    u8 pause_mask = self->unk2a4;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, pause_mask) || status->phase >= 9)
    {
        return;
    }

    func_003B2750((Battle3B2750Object11*)self);
    self->unk60 = self->unk460->position;
    self->unk90 = self->unk460->rotation;

    switch (self->unk36c)
    {
    case 0:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 71.0f))
        {
            self->unk36c = 0;
            Battle2C7570Object3* made_bursts = (Battle2C7570Object3*)new (0) BattleClass170350;
            Battle2C7570Object3* bursts = made_bursts;

            if (bursts != 0)
            {
                clear_vector((LibVector4*)&origin);
                origin.w = 1.0f;
                bursts->unk60 = origin;
                bool has_bursts_failed = 1;

                if (bursts->func_slot50(self->unk474, 0, 0) & 0xFF)
                {
                    s32 bursts_slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, bursts, (s32)1, (s32)2);

                    if (bursts_slot >= 0)
                    {
                        bursts->unkd0 = 2;
                        bursts->unkd4 = bursts_slot;
                        set_burst_particle_sizes((BattleClass170350*)bursts, 3.0f, 1.7f);
                        has_bursts_failed = 0;
                    }
                }

                if (has_bursts_failed)
                {
                    bursts->func_slot10();
                    bursts = 0;
                    func_00121FE0(0);
                }
            }

            self->unk490 = bursts;
            Battle2C7570Object4* trail = (Battle2C7570Object4*)func_00100AC0(0x240, 0);

            if (trail != 0)
            {
                trail = (Battle2C7570Object4*)(s32)func_0039DE90((Battle39DE90Object*)trail);
            }

            if (trail != 0)
            {
                bool has_trail_failed = 1;

                if (trail->func_slot50(self->unk478, 0, 0) & 0xFF)
                {
                    s32 trail_slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, trail, (s32)1, (s32)2);

                    if (trail_slot >= 0)
                    {
                        has_trail_failed = 0;
                        trail->unkd0 = 2;
                        trail->unkd4 = trail_slot;
                    }
                }

                if (has_trail_failed)
                {
                    trail->func_slot10();
                    trail = 0;
                    func_00121FE0(0);
                }
            }

            self->unk48c = trail;
            self->unk494[0] = (Battle2C7570Object6*)create_cannon_missile((BattleCannonShieldEffect*)self, (((u8*)D_3E08F0)), (u8)0);

            if (self->unk36f > 0)
            {
                self->unk494[1] = (Battle2C7570Object6*)create_cannon_missile((BattleCannonShieldEffect*)self, D_3E09E0, (u8)1);

                if (self->unk36f >= 2)
                {
                    self->unk494[2] = (Battle2C7570Object6*)create_cannon_missile((BattleCannonShieldEffect*)self, D_3E09E8, (u8)0);
                }
            }

            self->unk36c = 1;
        }

        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 94.0f))
        {
            self->unk494[3] = (Battle2C7570Object6*)create_cannon_missile((BattleCannonShieldEffect*)self, D_3E09E0, (u8)0);

            if (self->unk36f > 0)
            {
                self->unk494[4] = (Battle2C7570Object6*)create_cannon_missile((BattleCannonShieldEffect*)self, D_3E09F0, (u8)1);

                if (self->unk36f >= 2)
                {
                    self->unk494[5] = (Battle2C7570Object6*)create_cannon_missile((BattleCannonShieldEffect*)self, D_3E09F8, (u8)0);
                }
            }

            self->unk36c = 2;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 112.0f))
        {
            self->unk494[6] = (Battle2C7570Object6*)create_cannon_missile((BattleCannonShieldEffect*)self, D_3E09F0, (u8)0);

            if (self->unk36f > 0)
            {
                self->unk494[7] = (Battle2C7570Object6*)create_cannon_missile((BattleCannonShieldEffect*)self, D_3E09E8, (u8)1);

                if (self->unk36f >= 2)
                {
                    self->unk494[8] = (Battle2C7570Object6*)create_cannon_missile((BattleCannonShieldEffect*)self, D_3E0A00, (u8)0);
                }
            }

            self->unk36c = 3;
            Battle2C7570Object4* old_trail = self->unk48c;

            if (old_trail != 0)
            {
                old_trail->unk1dd = 1;
                self->unk48c = 0;
            }
        }

        break;
    default:
        if (self->unk36d == 0 && battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            Battle2C7570Object16* node = (Battle2C7570Object16*)func_00473390(self->unk50, D_3E0A08);
            node->unk208 = self->unk58;
            self->unkeb = 0;
            stop_effect_emitters(self->unk290);
            self->unk36d = 1;
        }

        if (self->unk36d != 0 && self->unk36e != 0 && !has_live_particles((Battle3B5CC0Object7*)self->unk290))
        {
            ((Battle2C7570Object5*)self->unk290)->func_slot0C();
        }

        break;
    }

    if (self->unk36e == 0)
    {
        bool are_missiles_done = 1;

        if (g_battle->status->phase <= 5)
        {
            Battle2C7570Object6** child = self->unk494;

            for (s32 j = 0; j < 9; j++, child++)
            {
                Battle2C7570Object6* missile = *child;

                if (missile != 0)
                {
                    if (missile->unk39d == 0)
                    {
                        are_missiles_done = 0;
                    }
                    else if (missile->unk524 == 0)
                    {
                        if (self->unk490 != 0 && self->unk36c <= 3)
                        {
                            Battle2C7570Object7* burst = new (0) Battle2C7570Object7Made2;

                            if (burst != 0)
                            {
                                burst->unk10 = burst_position = missile->unk470;
                                burst->unk20 = 8.0f;
                                burst->unk2c = 1.0f;
                                burst->unk28 = 1;
                                burst->unk34 = 1;
                                burst->unk38 = 30.0f;
                                burst->unk3c = 25.0f;
                                add_burst((Battle3CA3C0Object3*)self->unk490, (Battle3CA3C0Object*)burst);
                            }

                            s32 sound_index = find_free_sound_slot((Battle3B5A00Object*)self->unk290);

                            if (sound_index >= 0)
                            {
                                s32 sound = resident_sound_play_at(g_sound, 0x1BB, (ResidentSoundEmitter*)self->unk58, 0, 0, 0x7F, 0);
                                Battle2C7570Object8* sounds = self->unk344;

                                if (sounds != 0)
                                {
                                    sounds->unk00[sound_index] = sound;
                                }
                            }
                        }

                        missile->unk4f5 = 1;
                        missile->unk3a9 = 1;
                        missile->unk360 = 0x3EAAAAAB;
                        *child = 0;
                    }
                    else
                    {
                        Battle2C7570Object9* explosion = (Battle2C7570Object9*)func_00100AC0(0x600, 0);

                        if (explosion != 0)
                        {
                            explosion = (Battle2C7570Object9*)(s32)func_003C8680(explosion);
                        }

                        if (explosion != 0)
                        {
                            explosion->unk334 = self->unk334;
                            explosion->unk338 = self->unk338;
                            ((Battle2B2F50Object2*)&explosion->unk290)->func_slot2C();
                            s32 index = self->unk35c;
                            explosion->unk358 = self->unk358;
                            explosion->unk35c = index;
                            explosion->unk60 = explosion_position = missile->unk470;
                            s32 shape_data = battle_copy_aligned(self->unk484, self->unk488);
                            bool has_explosion_failed = 1;

                            if (shape_data != 0 && explosion->func_slot54(self->unk47c, self->unk480, shape_data, 1) & 0xFF)
                            {
                                s32 explosion_slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, explosion, (s32)1, (s32)2);

                                if (explosion_slot >= 0)
                                {
                                    explosion->unk39a = 2;
                                    explosion->unk290 = 2;
                                    explosion->unk294 = explosion_slot;
                                    has_explosion_failed = 0;
                                    explosion->unk394 = self->unk394;
                                    explosion->unk390 = 0x40;
                                    explosion->unk350 = 16.0f;
                                    add_attack_window((Battle3C8390Object2*)explosion, (s8)4, (float)1.0f, (float)32.0f);

                                    if (allocate_sound_slots((Battle3B5AC0Object2*)&explosion->unk290, 1) != 0)
                                    {
                                        s32 explosion_sound = resident_sound_play_at(g_sound, 440, explosion->unk58, 0, 0, 0x7F, 0);
                                        Battle2C7570Object11* explosion_sounds = explosion->unk344;

                                        if (explosion_sounds != 0)
                                        {
                                            explosion_sounds->unk00 = explosion_sound;
                                        }
                                    }
                                }
                            }

                            if (has_explosion_failed)
                            {
                                explosion->func_slot10();
                                func_00121FE0(0);
                            }
                        }

                        missile->unk4f5 = 1;
                        missile->unk3a9 = 1;
                        missile->unk360 = 0x3EAAAAAB;
                        *child = 0;
                    }
                }
            }

            if (are_missiles_done && self->unk36c >= 3)
            {
                self->unk36e = 1;
                Battle2C7570Object3* old_bursts = self->unk490;

                if (old_bursts != 0)
                {
                    old_bursts->unk1dd = 1;
                    self->unk490 = 0;
                }
            }
        }
        else
        {
            Battle2C7570Object6** child = self->unk494;

            for (s32 i = 0; i < 9; i++, child++)
            {
                Battle2C7570Object6* flying_missile = *child;

                if (flying_missile != 0)
                {
                    if (self->unk490 != 0)
                    {
                        Battle2C7570Object7* last_burst = new (0) Battle2C7570Object12Made3;

                        if (last_burst != 0)
                        {
                            last_burst->unk10 = last_position = flying_missile->unk60;
                            last_burst->unk20 = 8.0f;
                            last_burst->unk2c = 1.0f;
                            last_burst->unk28 = 1;
                            last_burst->unk34 = 1;
                            last_burst->unk38 = 30.0f;
                            last_burst->unk3c = 25.0f;
                            add_burst((Battle3CA3C0Object3*)self->unk490, (Battle3CA3C0Object*)last_burst);
                        }
                    }

                    flying_missile->unk4f5 = 1;
                    finish_flight((Battle3C8A10Object6*)flying_missile);
                    flying_missile->unk3a9 = 1;
                    flying_missile->unk360 = 0x3EAAAAAB;
                    *child = 0;
                }
            }

            self->unk36e = 1;
            Battle2C7570Object4* last_trail = self->unk48c;

            if (last_trail != 0)
            {
                last_trail->unk1dd = 1;
                self->unk48c = 0;
            }

            Battle2C7570Object3* last_bursts = self->unk490;

            if (last_bursts != 0)
            {
                last_bursts->unk1dd = 1;
                self->unk490 = 0;
            }
        }
    }
}
#pragma pop

/** @brief Destroy the object. */
BattleCannonShieldEffect::~BattleCannonShieldEffect()
{
}

struct Battle2C7F70Object
{
    s32 unk00;
    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0xC0];
    s8 unk36c;
    u8 unk36d[0x11F];
    s32 unk48c;
    s32 unk490;
    s32 unk494[1];
};

extern u8 D_160584[];

#pragma push
#pragma auto_inline on
/** @brief Construct the cannon effect without missiles, trail or bursts. */
BattleCannonShieldEffect::BattleCannonShieldEffect()
{
    state = 0;
    trail_particles = 0;
    burst_effect = 0;

    for (s32 i = 0; i < 9; i++)
    {
        missiles[i] = 0;
    }
}
#pragma pop

struct Battle2C7FE0Object
{
    u8 unk00[0x1F0];
    u8 unk1f0[380];
    s8 unk36c;
    u8 unk36d[0x11F];
    Battle2C7FE0Object2* unk48c;
    Battle2C7FE0Object3* unk490;
};

struct Battle2C7FE0Object2
{
    u8 unk00[0x1DD];
    s8 unk1dd;
};

struct Battle2C7FE0Object3
{
    u8 unk00[0x1DD];
    s8 unk1dd;
};

/**
 * @brief Stop Cannon Shield: release the sounds and skip the shots that are left.
 * @param self Roger.
 */
void stop_cannon_shield(BattleRogerActor* self)
{
    self->ability_active = 0;
    void* sequencer = (void*)(s32)self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        Battle2C7FE0Object* effect = (Battle2C7FE0Object*)self->ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->ability_effect.is_registered();

            if (is_loaded != 0)
            {
                battle_set_part_frame((BattlePartSet*)effect->unk1f0, 120.0f);
                effect->unk36c = 3;
                Battle2C7FE0Object2* trail = effect->unk48c;

                if (trail != 0)
                {
                    trail->unk1dd = 1;
                    effect->unk48c = 0;
                }

                Battle2C7FE0Object3* bursts = effect->unk490;

                if (bursts != 0)
                {
                    bursts->unk1dd = 1;
                    effect->unk490 = 0;
                }
            }

            self->ability_effect.object = 0;
            self->ability_effect.pool = -1;
            self->ability_effect.slot = -1;
            self->ability_effect.serial = -1;
        }
    }
    else
    {
        self->ability_effect.object = 0;
    }
}
