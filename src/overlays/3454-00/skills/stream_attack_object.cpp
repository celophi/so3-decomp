#include "overlays/3454-00/skills/stream_attack_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/effects/general_laser_object.h"
#include "overlays/3454-00/effects/inline_methods.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/cannon_shield_object.h"
#include "overlays/3454-00/skills/roger.h"

class Battle2B5570Object;
struct Battle2BF720Object2;
class BattleActor;

struct BattlePartSet;

struct Battle2C8A10Object3;
struct Battle2C8C60Object;
struct Battle2C8C60Object4;
struct Battle3B5870Object;
struct Battle3C92E0Object;
struct Battle3C92E0Object2;

struct Battle2C8A10Object5
{
    FieldVec4A unk00;
};

struct Battle2C8A10Object3
{
    u8 unk00[0x2FE1];
    s8 unk2fe1;
    u8 unk2fe2[0x30];
    s8 unk3012;
};

struct Battle2C8A10Object2Init2 : Battle2C7570Object7
{
    Battle2C8A10Object2Init2()
    {
    }

    ~Battle2C8A10Object2Init2();
};

struct Battle2C8A10Object2Made2 : Battle2C8A10Object2Init2
{
    Battle2C8A10Object2Made2()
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
 * @brief Show a burst where the shell hits, apply the hit and tell Roger that the shell has landed.
 * @param self Shell.
 * @param origin Point the hit comes from.
 * @param contact_point Point of contact.
 * @param actor Actor that was hit.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void hit_actor_with_stream_shell(BattleStreamAttackShell* self, s32 origin, Battle2C8A10Object5* contact_point, s32 actor)
{
    bool has_failed;
    Battle2C7570Object3* bursts = (Battle2C7570Object3*)new (0) BattleClass170350;

    if (bursts != 0)
    {
        FieldVec4A bursts_position;
        clear_vector((LibVector4*)&bursts_position);
        bursts_position.w = 1.0f;
        bursts->unk60 = bursts_position;
        has_failed = 1;

        if (bursts->func_slot50(self->burst_data, 0, 0) & 0xFF)
        {
            s32 effect_slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, bursts, 1, 2);

            if (effect_slot >= 0)
            {
                bursts->unkd0 = 2;
                bursts->unkd4 = effect_slot;
                set_burst_particle_sizes((BattleClass170350*)bursts, 3.0f, 1.7f);
                has_failed = 0;
                Battle2C7570Object7* burst = new (0) Battle2C8A10Object2Made2;

                if (burst != 0)
                {
                    burst->unk10 = contact_point->unk00;
                    burst->unk20 = 8.0f;
                    burst->unk2c = 1.0f;
                    burst->unk28 = 1;
                    burst->unk34 = 1;
                    burst->unk38 = 30.0f;
                    burst->unk3c = 25.0f;
                    add_burst((Battle3CA3C0Object3*)bursts, (Battle3CA3C0Object*)burst);
                }

                bursts->unk1dd = 1;
            }
        }

        if (has_failed)
        {
            bursts->func_slot10();
            FlushCache(0);
        }
    }

    hit_actor_with_model_flight((Battle3C92E0Object*)self, origin, (Battle3C92E0Object2*)contact_point, (void*)actor);
    Battle2C8A10Object3* caster = (Battle2C8A10Object3*)self->unk338;

    if (battle_get_side((BattleActor*)caster, caster) == 0)
    {
        ((Battle2C8A10Object3*)self->unk338)->unk2fe1 = 1;
        return;
    }

    ((Battle2C8A10Object3*)self->unk338)->unk3012 = 1;
}

struct Battle2C8C60Object3
{
    FieldVec4A unk00;
};

struct Battle2C8C60Object2
{
    u8 unk00[0x338];
    Battle2C8C60Object* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x30];
    s32 unk390;
    float unk394;
    u8 unk398[0xDC];
    Battle2C8C60Object4* unk474[11];
    s32 unk4a0;
};

struct Battle2C8C60Object
{
    u8 unk00[0x541];
    union
    {
    u8 unk541;
    BattleFlagBits unk541_bits;
    };
    union
    {
    u8 unk542;
    BattleFlagBits unk542_bits;
    };
    u8 unk543[0x79];
    s32 unk5bc;
    u8 unk5c0[0x4];
    s32 unk5c4;
    s32 unk5c8;
    u8 unk5cc[0x168];
    float unk734;
    float unk738;
};

struct Battle2C8C60Object4
{
    u8 unk00[0xA0];
    FieldVec4A unka0;
};

/**
 * @brief Hit an actor with a strong push to the side, and keep it in the list of actors the shell can follow.
 * @param self Attack effect.
 * @param origin Point the hit comes from.
 * @param contact_point Point of contact.
 * @param actor Actor that was hit.
 */
void hit_actor_with_stream_attack(Battle2C8C60Object2* self, s32 origin, Battle2C8C60Object3* contact_point, Battle2C8C60Object4* actor)
{
    FieldVec4A hit_position;
    FieldVec4A velocity;
    FieldVec4A zero;
    FieldVec4A sine_cosine;
    hit_position = contact_point->unk00;
    Battle2C8C60Object* caster = self->unk338;
    caster->unk541_bits.touches_ground = 1;
    caster->unk542_bits.overrides_silent_hit = 1;
    caster->unk542_bits.silent_hit = 1;
    caster->unk541_bits.ignores_gravity = 1;
    caster->unk734 = 55.0f;
    caster->unk738 = 95.0f;
    caster->unk5c4 = 0x20;
    caster->unk5c8 = 0xFF;
    caster->unk5bc = 0x171;
    battle_apply_attack_hit(caster, actor, &hit_position, self->unk358, self->unk35c, (void*)origin, (s32)(self->unk394 * self->unk390), 0, 0);
    velocity = actor->unka0;
    clear_vector((LibVector4*)&zero);
    float angle = battle_get_angle_between(&zero, &velocity, 0);
    angle -= 1.1868238f;
    func_004CC2D0(angle, &sine_cosine);
    velocity.x = 18.0f * sine_cosine.z;
    velocity.z = 18.0f * sine_cosine.w;
    actor->unka0 = velocity;
    caster->unk541_bits.touches_ground = 0;
    caster->unk542_bits.overrides_silent_hit = 0;
    caster->unk542_bits.silent_hit = 0;
    caster->unk541_bits.ignores_gravity = 0;
    self->unk474[self->unk4a0] = actor;
    self->unk4a0++;
}

struct Battle2C8E60Object8
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x180];
    u8 unk1f0[160];
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0xB];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    BattleActor* unk334;
    s32 unk338;
    u8 unk33c[0x14];
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xF];
    u8 unk36f;
    u8 unk370[0x24];
    float unk394;
    u8 unk398[0x2];
    s8 unk39a;
    u8 unk39b[0xE];
    u8 unk3a9;
    u8 unk3aa[0xB6];
    s32 unk460;
    s32 unk464;
    s32 unk468;
    s32 unk46c;
    s32 unk470;
    BattleActor* unk474[11];
    s32 unk4a0;
    u8 unk4a4;
};

class Battle2C8E60Object3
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
    u8 unk70[0x20];
    u8 unk90[64];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x9C];
    BattleActor* unk174;
    s32 unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x34];
    float unk1d4;
    u8 unk1d8[0x80];
    float unk258;
    float unk25c;
    float unk260;
    float unk264;
    s32 unk268;
    u8 unk26c[0x4];
    s32 unk270;
    u8 unk274[0x2];
    s8 unk276;
};

class Battle2C8E60Object5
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
    s32 unkd8;
    float unkdc;
    u8 unke0[0x8];
    s32 unke8;
    u8 unkec[0x4];
    FieldVec4A unkf0;
    u8 unk100[0x74];
    BattleActor* unk174;
    s32 unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x18];
    float unk1b8;
    float unk1bc;
    s32 unk1c0;
    u8 unk1c4[0x4];
    s32 unk1c8;
    s32 unk1cc;
    s32 unk1d0;
    float unk1d4;
    u8 unk1d8;
    u8 unk1d9[0x1];
    s8 unk1da;
    u8 unk1db[0x7];
    s8 unk1e2;
    u8 unk1e3[0x3D];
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
    s32 unk2d0;
};

class Battle2C8E60Object7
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

static inline void set_origin(Battle2C8E60Object3* object, s32 kind, s32 index)
{
    object->unk198 = kind;
    object->unk19c = index;
}

static inline void set_origin(Battle2C8E60Object5* object, s32 kind, s32 index)
{
    object->unk198 = kind;
    object->unk19c = index;
}

/**
 * @brief Update the attack effect: fire five lasers in a fan, test the blow, and last shoot a shell after an actor the blow has hit.
 */
void BattleStreamAttackEffect::update()
{
    Battle2C8E60Object8* self = (Battle2C8E60Object8*)this;
    FieldVec4A origin;
    FieldVec4A aim_point;
    FieldVec4A direction;
    FieldVec4A zero;
    FieldVec4A sine_cosine;
    FieldVec4A laser_direction;
    FieldVec4A laser_angles;
    FieldVec4A laser_position;
    Battle2C6CB0Object6 homing;
    FieldVec4A shell_position;
    FieldVec4A shell_direction;
    FieldVec4A axis;
    FieldVec4A speed_settings;

    if (has_missing_bits(g_battle->status->pause_flags, self->unk2a4))
    {
        return;
    }

    func_003B2750((Battle3B2750Object11*)self);

    if (self->unk3a9 != 0)
    {
        return;
    }

    switch (self->unk36f)
    {
    case 0:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 38.0f))
        {
            self->unk4a0 = 0;
            self->unk4a4 = 0;

            if (g_battle->status->phase < 5)
            {
                if (!get_emitter_position((Battle3B5BE0Object3*)self->unk290, &origin, 3))
                {
                    origin = self->unk60;
                    origin.y -= 70.0f;
                }

                BattleActor* target_actor = self->unk334;
                s32 caster = self->unk338;
                aim_point = target_actor->position;
                float height = target_actor->height;
                aim_point.y -= 0.65f * height;
                direction = self->unk2b0;
                turn_direction_by_yaw_pitch(&origin, &aim_point, (Battle3AE190Object*)&direction, (float)0.0f, (float)1.0471976f);
                clear_vector((LibVector4*)&zero);
                float angle = battle_get_angle_between(&zero, &direction, (u8)0) - 0.5235988f;
                float step = 0.2617994f;

                for (s32 laser_index = 0; laser_index < 5; laser_index++)
                {
                    Battle2C8E60Object3* made = (Battle2C8E60Object3*)func_00100AC0(640, 0);

                    if (made != 0)
                    {
                        made = (Battle2C8E60Object3*)(s32)func_003C7DA0((Battle3C7DA0Object*)made);
                    }

                    Battle2C8E60Object3* laser = made;

                    if (laser != 0)
                    {
                        laser->unk174 = target_actor;
                        laser->unk178 = caster;
                        ((Battle2B2F50Object2*)&laser->unkd0)->func_slot2C();
                        set_origin(laser, self->unk358, self->unk35c);
                        laser->unk276 = 1;
                        laser->unk264 = 350.0f;
                        laser->unk268 = 0x3B3B3EE7;
                        set_hit_flash((Battle3B4160Object*)&laser->unkd0, 20, 0);
                        laser->unk258 = 100.0f;
                        laser->unk25c = 800.0f;
                        laser->unk260 = 160.0f;
                        laser->unk270 = 3;
                        func_004CC2D0(angle, &sine_cosine);
                        clear_vector((LibVector4*)&laser_direction);
                        laser_direction.x = sine_cosine.z;
                        laser_direction.z = sine_cosine.w;
                        func_004CF5E0(&laser_direction);
                        clear_vector((LibVector4*)&laser_angles);
                        func_004CEE30(&laser_angles, &laser_direction, 0.0f);
                        func_004CE4C0(laser->unk90, &laser_angles);
                        vu0_move_along_xyz(&laser_position, &origin, &laser_direction, 80.0f);
                        s32 failed_value = 1;
                        s32 has_laser_failed = failed_value & 0xFF;
                        laser->unk60 = laser_position;

                        if (laser->func_slot50(self->unk460, 0, 0) & 0xFF)
                        {
                            s32 laser_slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), laser, (s32)1, (s32)2);

                            if (laser_slot >= 0)
                            {
                                has_laser_failed = 0;
                                laser->unk1d4 = self->unk394;
                                laser->unkd0 = 2;
                                laser->unkd4 = laser_slot;
                            }
                        }

                        if (has_laser_failed != 0)
                        {
                            laser->func_slot10();
                            func_00121FE0(0);
                        }
                    }

                    angle += step;
                }
            }

            self->unk350 = 15.0f;
            self->unk39a = 2;
            self->unk36f++;
            return;
        }

        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 82.0f))
        {
            self->unk36f++;
            return;
        }

        break;
    case 2:
        test_effect_hit((Battle3B5870Object*)self->unk290, (void*)(s32)&self->unk60, 3, 4);

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 89.0f))
        {
            self->unk36f++;
            return;
        }

        break;
    case 3:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 130.0f))
        {
            bool was_target_hit = 0;
            s32 hit_index = 0;

            while (hit_index < self->unk4a0)
            {
                if (self->unk474[hit_index] == self->unk334)
                {
                    was_target_hit = 1;
                    self->unk4a4 = 1;
                    break;
                }

                hit_index++;
            }

            if (!was_target_hit && self->unk4a0 > 0)
            {
                self->unk334 = self->unk474[0];
                self->unk4a4 = 1;
            }

            self->unk36f++;
            return;
        }

        break;
    case 4:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 140.0f))
        {
            if (g_battle->status->phase < 5)
            {
                Battle2C8E60Object5* shell = (Battle2C8E60Object5*)new (0) BattleStreamAttackShell;

                if (shell != 0)
                {
                    shell->unk174 = self->unk334;
                    shell->unk178 = self->unk338;
                    ((Battle2B2F50Object2*)&shell->unkd0)->func_slot2C();
                    set_origin(shell, self->unk358, self->unk35c);

                    if (self->unk4a4 != 0)
                    {
                        homing.unk00 = 0x3DE85696;
                        homing.unk04 = 0x3C8EFA35;
                        homing.unk0c = 0;
                        homing.unk08 = 0x3E567750;
                        set_flight_homing((Battle3C9A30Object*)&shell->unk220, 2, (Battle3C9A30Object2*)&homing, 12.0f);
                    }
                    else
                    {
                        set_flight_homing((Battle3C9A30Object*)&shell->unk220, 0, 0, 0.0f);
                    }

                    shell->unk2b5 = 1;
                    shell->unkd8 = 1;
                    shell->unkdc = 800.0f;
                    Battle2C8E60Object7* node = (Battle2C8E60Object7*)func_00473390(self->unk50, D_3E0888);

                    if (node->unk61 == 0)
                    {
                        node->func_slot60();
                    }

                    shell_position.x = node->unk9c;
                    shell_position.y = node->unkac;
                    shell_position.z = node->unkbc;
                    shell_position.w = 1.0f;
                    shell->unk60 = shell_position;
                    clear_vector((LibVector4*)&axis);
                    axis.y = -1.0f;
                    vu0_dot_matrix_rows((void*)node->func_slot64(), &axis, &shell_direction);
                    shell->unkf0 = shell_direction;
                    shell->unk1e2 = 0;
                    set_vector((LibVector4*)&speed_settings, 55.0f, 0.0f, 55.0f, 0.0f);
                    shell->unk220 = speed_settings;
                    s32 shape_data = battle_copy_aligned(self->unk468, self->unk46c);
                    bool has_shell_failed = 1;

                    if (shape_data != 0 && shell->func_slot50(self->unk464, shape_data, 1) & 0xFF)
                    {
                        s32 shell_slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), shell, (s32)1, (s32)2);

                        if (shell_slot >= 0)
                        {
                            has_shell_failed = 0;
                            shell->unk1d4 = self->unk394;
                            shell->unk2d0 = self->unk470;
                            shell->unk2a8 = 15.0f;
                            shell->unk2b9 = 1;
                            shell->unk1da = 1;
                            shell->unkd0 = 2;
                            shell->unkd4 = shell_slot;
                            shell->unk1b8 = 40.0f;
                            shell->unk1bc = 20.0f;
                            shell->unk1d8 |= 1;
                            shell->unk1c0 = 0x1BB;
                            shell->unk1d8 |= 2;
                            shell->unk1c8 = 0x20;
                            shell->unk1d8 |= 8;
                            shell->unk1cc = 0xFF;
                            shell->unk1d8 |= 0x10;
                            shell->unk1d0 = 0x180;
                        }
                    }

                    if (has_shell_failed)
                    {
                        shell->func_slot10();
                        func_00121FE0(0);
                    }
                }
            }

            self->unk36f++;
        }

        break;
    }
}

/**
 * @brief Stop Stream Attack: release its sounds, show the hidden models again and fade the effect out.
 * @param self Roger.
 */
void stop_stream_attack(BattleRogerActor* self)
{
    self->ability_active = 0;
    void* sequencer = (void*)(s32)self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    for (s32 i = 0; i < 2; i++)
    {
        Battle2B5570Object* model = (Battle2B5570Object*)self->axe_shapes[i];

        if (model != 0)
        {
            model->func_slot84(0);
            FieldVec4A color = model->unk570;
            color.w = 128.0f;
            model->unk570 = color;
            model->func_slot8C();
        }
    }

    if (g_battle->status->phase <= 5)
    {
        Battle2BF720Object2* effect = (Battle2BF720Object2*)self->ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->ability_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->unk3a9 = 1;
                effect->unk360 = 0x3D124925;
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
