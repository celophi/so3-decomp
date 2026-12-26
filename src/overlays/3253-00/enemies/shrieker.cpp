#include "overlays/3253-00/enemies/shrieker.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/character_update.h"
#include "overlays/3253-00/characters/enemy_behavior.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_flight_object.h"
#include "overlays/3253-00/effects/multi_wave_object.h"
#include "overlays/3253-00/enemies/giant_bat.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"

struct Battle327690Object2
{
    s32 unk00;
    u8 unk04[0x2FD0];
    Battle327690Object* unk2fc4[1];
};

class Battle327690Object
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
};

/**
 * @brief Destroy the enemy with its color tracks.
 * @param self Enemy.
 * @param delete_flags Positive to free the memory too.
 * @return The enemy.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00318A10(Battle327690Object2* self, s16 delete_flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15EB80;

        for (s32 i = 0; i < 4; i++)
        {
            Battle327690Object* color_track = self->unk2fc4[i];

            if (color_track != 0)
            {
                color_track->func_slot58();
                self->unk2fc4[i] = 0;
            }
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_15F780;
            destroy_battle_actor((Battle2A8300Object2*)self, 0);
        }

        if (delete_flags > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle327750Object6
{
    u8 unk00[0x28C];
    Battle327750Object* unk28c;
    u8 unk290[0x378];
    s32 unk600[1];
};

class Battle327750Object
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

struct Battle327750Object2
{
    u8 unk00[0x18];
    BattleData_18* unk18;

    BattleData_18* get_unk18() const
    {
        return unk18;
    }
};

struct Battle327750Object3
{
    u8 unk00[0x78];
    Battle327750Object4* unk78[1];
};

struct Battle327750Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x21C];
    Battle327750Object5* unk28c;
    u8 unk290[0x290];
    float unk520;
};

class Battle327750Object5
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

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

/**
 * @brief Hit every opponent around the body once.
 * @param self Enemy.
 * @param reach Reach beyond the radius of the opponent.
 * @param attack_kind Kind of the attack.
 * @param action Action the hit belongs to.
 */
// TODO: the float comes before the last parameter; whether it is second is a guess.
void hit_actors_near_shrieker(Battle327750Object6* self, float reach, s32 attack_kind, s32 action)
{
    FieldVec4A joint_position;
    FieldVec4A offset;
    FieldVec4A joint_position2;
    FieldVec4A offset2;
    Battle327750Object* body_joint = self->unk28c;

    if (body_joint != 0)
    {
        if (body_joint->unk61 == 0)
        {
            body_joint->func_slot60();
        }

        joint_position.x = body_joint->unk9c;
        joint_position.y = body_joint->unkac;
        joint_position.z = body_joint->unkbc;
        joint_position.w = 1.0f;
        Battle327750Object3* characters = (Battle327750Object3*)((Battle327750Object2*)g_battle)->get_unk18()->characters;
        s32 i = 0;

        while (i < 0xB)
        {
            Battle327750Object4* member = characters->unk78[i];

            if (member != 0 && ((BattleActor*)member)->is_enemy == 0)
            {
                bool can_hit = 1;

                if (self->unk600[i] == 0)
                {
                    if (can_hit && !battle_actor_is_down((BattleActor*)member) && !is_out_of_battle((const BattleObjectB84*)member))
                    {
                        offset = member->unk60;
                        subtract_xyz(&offset, &offset, &joint_position);
                        float distance = vector_length(&offset);
                        distance -= reach + member->unk520;

                        if (distance < 0.0f)
                        {
                            func_004EA000(&offset);
                            float radius = member->unk520;
                            offset.x *= radius;
                            offset.y *= radius;
                            offset.z *= radius;
                            offset.w *= radius;
                            offset2 = offset;
                            Battle327750Object5* body_joint2 = member->unk28c;

                            if (body_joint2->unk61 == 0)
                            {
                                body_joint2->func_slot60();
                            }

                            joint_position2.x = body_joint2->unk9c;
                            joint_position2.y = body_joint2->unkac;
                            joint_position2.z = body_joint2->unkbc;
                            joint_position2.w = 1.0f;
                            add_xyz(&offset, &offset, &joint_position2);
                            battle_apply_attack_hit(self, member, &offset, attack_kind, action, 0, 0x100, 0, 0);
                            self->unk600[i]++;
                        }
                    }

                    goto block_15;
                }

                break;
            }

        block_15:
            i++;
        }
    }
}

struct Battle327A20Link
{
    s32 kind;
    s32 slot;

    void set(s32 new_kind, s32 new_slot)
    {
        kind = new_kind;
        slot = new_slot;
    }
};

class Battle327A20Object2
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

    virtual u8 func_slot50(s32 value0, s32 value1, s32 value2);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    FieldVec4A unk70;
    u8 unk80[0x10];
    FieldVec4A unk90;
    u8 unka0[0x30];
    Battle327A20Link unkd0;
    s32 unkd8;
    float unkdc;
    u8 unke0[0x8];
    s32 unke8;
    u8 unkec[0x88];
    s32 unk174;
    Battle327A20Object6* unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x2E];
    s8 unk1da;
    u8 unk1db[0x41];
    FieldVec4A unk220;
    u8 unk230[0x85];
    s8 unk2b5;
    u8 unk2b6[0xA];
    s32 unk2c0;
    u8 unk2c4[0xC];
    float unk2d0;
    float unk2d4;
    u8 unk2d8[0x8];
    FieldVec4A unk2e0;
    FieldVec4A unk2f0;
};

struct Battle327A20Object6
{
    u8 unk00[0x56A];
    u8 unk561;
    u8 unk562[0x61D];
    s32 unkb88;
    u8 unkb8c[0x144];
    u8 unkcc0[8912];
    s32 unk2f90;
};

class Battle327A20Object3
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

struct Battle327A20Object4
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
    float unk20;
};

extern Battle327A20Object4 D_3E6390[];

struct Battle327A20Object7
{
    FieldVec4A unk00;
};

struct Battle327A20Object8
{
    FieldVec4A unk00;
};

struct Battle327A20Object5
{
    s32 unk00;
    s32 unk04;
};

extern Battle327A20Object5 D_3E6380[];

s32 func_00100E70(u32 size, s32 line, const char* file);

/**
 * @brief Send out a sound wave.
 * @param self Enemy.
 * @param wave_kind Row of the wave table: sizes, pulse time and speed.
 * @param position Start of the wave.
 * @param rotation Rotation of the wave.
 * @return The wave, or zero if it could not be made.
 */
s32 shoot_shrieker_sound_wave(Battle327A20Object6* self, s32 wave_kind, Battle327A20Object7* position, Battle327A20Object8* rotation)
{
    FieldVec4A start_scale;
    FieldVec4A end_scale;

    if (g_battle->status->phase >= 5)
    {
        return 0;
    }

    Battle327A20Object2* wave = (Battle327A20Object2*)new (514, D_3E7488) BattleSoundWave;

    if (wave != 0)
    {
        wave->unk174 = self->unkb88;
        wave->unk178 = self;
        ((Battle327A20Object3*)&wave->unkd0)->func_slot2C();
        s32 action = self->unk561;
        wave->unk198 = 1;
        wave->unk19c = action;
        set_flight_homing((Battle3C9A30Object*)&wave->unk220, 0, 0, 0.0f);
        wave->unk2b5 = 1;
        wave->unkd8 = 2;
        wave->unkdc = 30.0f;
        Battle327A20Object4* entry = &D_3E6390[wave_kind];
        void* records = self->unkcc0;
        set_xyz(&start_scale, entry->unk00, entry->unk04, entry->unk08);
        start_scale.w = 1.0f;
        set_xyz(&end_scale, entry->unk0c, entry->unk10, entry->unk14);
        end_scale.w = 1.0f;
        float pulse_time = entry->unk18;
        wave->unk2e0 = start_scale;
        wave->unk2f0 = end_scale;
        wave->unk2d0 = pulse_time;
        wave->unk2d4 = pulse_time;
        wave->unk70 = wave->unk2e0;
        set_xyz(&start_scale, entry->unk1c, 0.0f, entry->unk20);
        wave->unk220 = start_scale;
        wave->unk60 = position->unk00;
        wave->unk90 = rotation->unk00;
        Battle327A20Object5* files = &D_3E6380[self->unk2f90 >> 4];
        s32 record_entry = battle_get_indexed_entry((BattleIndexedData*)records, files->unk04);
        s32 record_entry2 = battle_copy_aligned(record_entry, battle_get_indexed_entry((BattleIndexedData*)records, files->unk04 + 1) - record_entry);
        bool has_failed = 1;

        if (record_entry2 != 0 && wave->func_slot50(battle_get_indexed_entry((BattleIndexedData*)records, files->unk00), record_entry2, 1) & 0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), wave, 1, 2);

            if (slot >= 0)
            {
                wave->unk1da = 1;
                wave->unkd0.set(2, slot);
                has_failed = 0;
            }
        }

        if (has_failed)
        {
            if (wave != 0)
            {
                wave->func_slot08(1);
            }

            wave = 0;
            func_0013DAA0(0);
        }
    }

    if (wave == 0)
    {
        battle_show_debug_text(new (567, D_3E7488) BattleDebugText, D_3E74A0);
    }

    return (s32)wave;
}

/** @brief Destroy the sound wave. */
BattleSoundWave::~BattleSoundWave()
{
}

struct Battle327E30Object8
{
    u8 unk00[0x5C];
    ResidentSoundEmitter* unk58;
    u8 unk60[556];
    Battle327E30Object4* unk28c;
    u8 unk290[0x378];
    s32 unk600[2660];
    u8 unk2f98_old[0x8];
    s32 unk2f90;
    float unk2f94;
    s32 unk2f98;
    s32 unk2f9c;
    s32 unk2fa0;
    BattleEffectBody* unk2fa4;
};

struct Battle327E30Object14
{
    u8 unk00[0xC];
};

struct Battle327E30Object2
{
    Battle327E30Object14 unk00[1];
};

extern Battle327E30Object2 D_3E6310[];

class Battle327E30Object4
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

struct Battle327E30Object16
{
    u8 unk00[0x14];
};

struct Battle327E30Object5
{
    Battle327E30Object16 unk00[1];
};

extern Battle327E30Object5 D_3E6330[];

struct Battle327E30Object17
{
    u8 unk00[0x10];
};

struct Battle327E30Object6
{
    Battle327E30Object17 unk00[1];
};

extern Battle327E30Object6 D_3E6360[];

struct Battle327E30Object15
{
    u8 unk00[0x78];
    s32 unk78[1];
};

struct Battle327E30Object9
{
    u8 unk00[0x10];
};

float func_004E8EE0(void* object0, const void* object1);

struct Battle327E30Layer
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

struct Battle327E30Particles
{
    Battle327E30Layer layers[2];
    FieldVec4A position;
    s32 unkb0;
    s16 unkb4;
    s32 unkb8;
    s32 unkbc;
};

/**
 * @brief Send out a shock wave that hits for half a second.
 * @param self Enemy.
 * @param unused Unused.
 */
void create_shrieker_shock_wave(Battle327E30Object8* self, s32 unused)
{
    if (g_battle->status->phase <= 4)
    {
        FieldVec4A joint_position;
        FieldVec4A flight_scale;
        Battle327E30Object9 rotation;
        float hit_value;
        s32 size_kind = self->unk2f90 >> 4;
        self->unk2fa4 = (BattleEffectBody*)(s32)create_enemy_model_effect((BattleEnemyActor*)self, (Battle27BD10Object3*)&D_3E6310[0].unk00[size_kind],
                                                                          (Battle27BD10Object4*)self->unk60, 0, 0, (Battle27BD10Object6*)&self->unk2f98, 1.2f);

        if (battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), self->unk2fa0, self->unk2f98, self->unk2f9c) == 0)
        {
            self->unk2f98 = -1;
            self->unk2f9c = -1;
            self->unk2fa0 = -1;
            self->unk2fa4 = 0;
        }

        if (is_other_object(self->unk2fa4, 0) != 0 && size_kind != 0)
        {
            self->unk2fa4->model_scale = FieldVec4A(0.5f, 0.5f, 0.5f, 0.0f);
        }

        Battle327E30Object4* body_joint = self->unk28c;

        if (body_joint->unk61 == 0)
        {
            body_joint->func_slot60();
        }

        joint_position.x = body_joint->unk9c;
        joint_position.y = body_joint->unkac;
        joint_position.z = body_joint->unkbc;
        joint_position.w = 1.0f;

        if (size_kind == 0)
        {
            flight_scale.x = 1.3f;
            hit_value = 10.0f;
            flight_scale.y = 1.3f;
            flight_scale.z = 1.3f;
        }
        else
        {
            flight_scale.x = 0.6f;
            hit_value = 6.0f;
            flight_scale.y = 0.6f;
            flight_scale.z = 0.6f;
        }

        joint_position.y -= 10.0f;

        func_004E8EE0(&rotation, &FieldVec4A(1.5707964f, 0.0f, 0.0f, 1.0f));
        BattleEffect* flight = (BattleEffect*)battle_enemy_create_flight((Battle27B490Object5*)self, (Battle27B490Object6*)&D_3E6330[0].unk00[size_kind],
                                                                         hit_value, (Battle27B490Object7*)&joint_position, (Battle27B490Object8*)&rotation,
                                                                         (const FieldVec4A*)&D_3E6360[0].unk00[size_kind], 0);

        if (flight != 0)
        {
            flight->model_scale = flight_scale;
        }

        Battle327E30Object4* body_joint2 = self->unk28c;

        if (body_joint2 != 0)
        {
            if (body_joint2->unk61 == 0)
            {
                body_joint2->func_slot60();
            }

            FieldVec4A size;
            FieldVec4A end_size;
            FieldVec4A center;
            center.x = body_joint2->unk9c;
            center.y = body_joint2->unkac;
            center.z = body_joint2->unkbc;
            center.w = 1.0f;
            Battle327E30Particles particles;
            Battle327E30Layer* layers = particles.layers;
            layers[0].unk30 = -200.0f;
            layers[0].unk34 = -120.0f;
            layers[0].color = 0x70FFFFFF;
            clear_vector((LibVector4*)&size);
            clear_vector((LibVector4*)&end_size);
            layers[0].unk3c = 0;

            if (size_kind == 0)
            {
                layers[0].unk38 = 50.0f;
                size.x = size.y = 400.0f;
                end_size.x = end_size.y = 1000.0f;
            }
            else
            {
                layers[0].unk38 = 25.0f;
                size.x = size.y = 200.0f;
                end_size.x = end_size.y = 500.0f;
            }

            layers[0].size = size;
            layers[0].end_size = end_size;
            layers[1].unk30 = -200.0f;
            layers[1].unk34 = -120.0f;
            layers[1].unk38 = 0.0f;
            layers[1].unk3c = 0;
            layers[1].color = 0x10FFFFFF;

            if (size_kind == 0)
            {
                size.x = size.y = 400.0f;
                end_size.x = end_size.y = 500.0f;
            }
            else
            {
                size.x = size.y = 200.0f;
                end_size.x = end_size.y = 250.0f;
            }

            layers[1].size = size;
            layers[1].end_size = end_size;
            particles.position = center;
            particles.position.y = -25.0f;
            particles.unkb0 = 0x24;
            particles.unkb4 = -1;
            particles.unkb8 = 0;
            particles.unkbc = 0;
            (s32) battle_create_multi_wave((Battle39FAD0Object6*)&particles, 0, 0);
        }

        s32 i;
        Battle327E30Object15* table = (Battle327E30Object15*)g_battle->app->characters;

        for (i = 0; i < 0xB; i++)
        {
            void* member = (void*)table->unk78[i];

            if (member != 0 && ((BattleActor*)member)->is_enemy == 0)
            {
                self->unk600[i] = 0;
            }
        }

        resident_sound_play_at(g_sound, 0x1DA, self->unk58, 0, 0, 0x7F, 0);
        self->unk2f94 = 30.0f;
    }
}

struct Battle328270Object3
{
    u8 unk00[0x202];
    s8 unk202;
};

struct Battle328270Slots
{
    Battle328270Object3* unk00[8];
    u8 unk20[0x3];
    u8 unk23;
};

struct Battle328270Entry
{
    u16 unk00;
    u16 unk02;
    u16 unk4;
    u8 unk6[0x2];
};

struct Battle328270Data
{
    u8 unk00[0x20];
    Battle328270Entry unk20[6];
};

/**
 * @brief Look up one of the attack's six timing entries.
 * @param data Attack data.
 * @param index Entry to look up.
 * @return The entry, or null for an index out of range.
 */
static inline Battle328270Entry* get_entry(Battle328270Data* timing, s32 index)
{
    if (index < 0 || index >= 6)
    {
        return 0;
    }

    return &timing->unk20[index];
}

/** @brief Run skill 2: send out several shock waves. */
void BattleShriekerActor::update_skill_2()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    s32 step = action_step;

    switch (step)
    {
    case 0:
        if (variant >> 4 == 0)
        {
            Battle328270Slots* slots = (Battle328270Slots*)part_set.parts;
            slots->unk00[slots->unk23]->unk202 = 1;
        }
    case 6:
    case 4:
    case 2:
        Battle328270Data* timing = (Battle328270Data*)action_data[action];
        Battle328270Entry* entry = get_entry(timing, action_step >> 1);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)entry->unk02))
        {
            create_shrieker_shock_wave((Battle327E30Object8*)this, 1);
            action_step++;
        }

        break;
    case 5:
    case 3:
    case 1:
        if (variant >> 4 == 0)
        {
            Battle328270Entry* timing2 = get_entry((Battle328270Data*)action_data[action], step >> 1);

            if (battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing2->unk02)
            {
                s32 step2 = action_step;

                if (step2 == 5)
                {
                    battle_actor_set_state((Battle2A0720Object4*)this, 0);
                }
                else
                {
                    action_step = step2 + 1;
                }
            }
        }
        else
        {
            action_step = step + 1;
        }

        break;
    }

    if (variant >> 4 != 0)
    {
        battle_enemy_update_action(this);
    }
}

struct Battle3284A0Object2
{
    u8 unk00[0x20];
    Battle328270Entry unk20[6];
};

/**
 * @brief Look up one of the attack's six timing entries.
 * @param data Attack data.
 * @param index Entry to look up.
 * @return The entry, or null for an index out of range.
 */
static inline Battle328270Entry* get_entry(Battle3284A0Object2* timing, s32 index)
{
    if (index < 0 || index >= 6)
    {
        return 0;
    }

    return &timing->unk20[index];
}

/** @brief Run skill 1: send out two shock waves. */
void BattleShriekerActor::update_skill_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
    case 1:
        Battle328270Entry* timing = get_entry((Battle3284A0Object2*)action_data[action], step);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->unk02))
        {
            create_shrieker_shock_wave((Battle327E30Object8*)this, 0);
            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run the attacks: send out three sound waves, six ticks apart. */
void BattleShriekerActor::update_attack()
{
    FieldVec4A joint_position;
    Battle327A20Object8 rotation;
    s32 wave_kind;
    s32 pitch;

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
            action_counter2 = 1;
        }

        break;
    case 1:
        BattleActionTiming* timing2 = &action_data[action]->timings[0];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing2->end_frame))
        {
            action_step++;
            action_counter2 = 1;
        }

        break;
    }

    battle_enemy_update_action(this);

    switch (action_counter2)
    {
    case 5:
    case 3:
    case 1:
        LibTransform* joint = (LibTransform*)control_joint3;

        if (!joint->matrix_ready)
        {
            joint->update_transform_matrix();
        }

        joint_position.x = joint->transform.m[0][3];
        joint_position.y = joint->transform.m[1][3];
        joint_position.z = joint->transform.m[2][3];
        joint_position.w = 1.0f;
        lib_matrix_to_quaternion((FieldVec4B*)&rotation, &joint->transform);

        if (action == 0)
        {
            if (variant >> 4 == 0)
            {
                wave_kind = 2;
            }
            else
            {
                wave_kind = 3;
            }

            pitch = -0x7D0;
        }
        else
        {
            if (variant >> 4 == 0)
            {
                wave_kind = 4;
            }
            else
            {
                wave_kind = 5;
            }

            pitch = 0;
        }

        resident_sound_play_at(g_sound, 0x1E7, (ResidentSoundEmitter*)joint, 0, 0, 0x7F, pitch);
        shoot_shrieker_sound_wave((Battle327A20Object6*)this, wave_kind, (Battle327A20Object7*)&joint_position, &rotation);
        action_counter2++;
        action_value = 0.0f;
        break;
    case 4:
    case 2:
        float ticks = action_value + g_frame_ticks;
        action_value = ticks;

        if (!(ticks < 6.0f))
        {
            action_counter2++;
            return;
        }
    default:
        break;
    case 6:
        action_counter2 = 0;
        break;
    }
}

/** @brief Hit everyone near the enemy while the shock wave lasts. */
void BattleShriekerActor::update()
{
    float hit_reach;

    if (flag546 != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->pause_flags == 0 && status->phase < 9 && !(wave_hit_time <= 0.0f))
        {
            if (variant >> 4 == 0)
            {
                hit_reach = 200.0f;
            }
            else
            {
                hit_reach = 100.0f;
            }

            hit_actors_near_shrieker((Battle327750Object6*)this, hit_reach, 1, action);
            wave_hit_time -= g_frame_ticks;
        }

        update_enemy_actor((Battle27F800Object4*)this);
    }
}

/** @brief Fade out the effect of the shock wave. */
void BattleShriekerActor::on_state_change(u8, u8)
{
    BattleEffect* target = wave_effect.get();

    if (is_other_object(target, 0) != 0)
    {
        target->release();
        wave_effect.object = 0;
    }
}

/** @brief Pick the variant from the character number. The upper half of the variant marks the small kind. */
void BattleShriekerActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x2F:
        variant = 0;
        break;
    case 0x13A:
        variant = 1;
        break;
    case 0x13B:
        variant = 2;
        break;
    case 0x13C:
        variant = 3;
        break;
    case 0x13D:
        variant = 4;
        break;
    case 0x63:
        variant = 0x10;
        break;
    case 0x13E:
        variant = 0x11;
        break;
    case 0x13F:
        variant = 0x12;
        break;
    case 0x140:
        variant = 0x13;
        break;
    case 0x141:
        variant = 0x14;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
