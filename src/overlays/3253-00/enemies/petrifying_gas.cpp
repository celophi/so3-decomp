#include "overlays/3253-00/enemies/petrifying_gas.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/root_particle_object.h"
#include "overlays/3253-00/effects/sphere_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"

struct Battle315670Object15
{
    Battle315670Object3* unk00;
    float unk04;
    float unk08;
    u8 unk0c;
    u8 unk0d[0x3];
};

class Battle315670Object12
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    u8 unk04[0x20];
    u8 unk24;
    u8 unk25[0x3];
    Battle315670Object15 unk28[4];
    float unk68[11];
    Battle315670Object10* unk94;
    Battle315670Object6* unk98;
    s32 unk9c;
};

struct Battle315670Object3
{
    u8 unk00[0x20];
    FieldVec4A unk20;
    u8 unk30[0x7F0];
    u8 unk820[320];
    s32 unk960;
};

struct Battle315670Object4
{
    u8 unk00[0x78];
    Battle315670Object5* unk78[1];
};

struct Battle315670Object5
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x17C];
    float unk698;

    float get_unk698()
    {
        return unk698;
    }
};

struct Battle315670Object6Bits543
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

struct Battle315670Object6
{
    u8 unk00[0x543];
    union
    {
        u8 unk543;
        Battle315670Object6Bits543 unk543_bits;
    };
};

class Battle315670Object10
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

    virtual void func_slot5C(s32 value0, s32 value1);

    u8 unk04[0xCC];
    u8 unkd0[1];
};

class Battle315670Object9
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

class Battle315670Object11
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

/**
 * @brief Update the gas once per frame: grow, hold and fade its four clouds and hit the actors inside them, each one
 *        only after a delay. The object ends when no cloud is left.
 * @param self The gas.
 */
void update_petrifying_gas(Battle315670Object12* self)
{
    s32 unused;
    FieldVec4A position;
    FieldVec4A hit_position;
    FieldVec4A direction;
    FieldVec4A position2;

    if (!has_missing_bits(g_battle->status->pause_flags, self->unk24))
    {
        for (s32 i = 0; i < 0xB; i++)
        {
            self->unk68[i] -= D_1B66B4;
        }

        s32 is_battle_over = (g_battle->status->phase >= 5) & 0xFF;

        if (is_battle_over != 0)
        {
            self->unk9c = 4;
        }

        s32 index = 0;

        while (index < 4)
        {
            Battle315670Object3* vortex = self->unk28[index].unk00;

            if (vortex != 0)
            {
                float time = self->unk28[index].unk04;
                time += D_1B66B4;

                if (is_battle_over != 0 && self->unk28[index].unk0c < 4)
                {
                    time = 0.0f;
                    self->unk28[index].unk0c = 100;
                }

                u8 stage = self->unk28[index].unk0c;

                switch (stage)
                {
                case 0:
                    break;
                case 1:
                    if (!(time < 30.0f))
                    {
                        time = 0.0f;
                        self->unk28[index].unk0c = stage + 1;
                    }

                    break;
                case 2:
                    float opacity = 2.1333334f * time;

                    if (!(opacity < 32.0f))
                    {
                        time = 0.0f;
                        self->unk28[index].unk0c = stage + 1;
                        opacity = 32.0f;
                    }

                    vortex->unk960 = (u8)opacity << 0x18 | 0x703872;
                    break;
                case 3:
                    if (!(time < 180.0f))
                    {
                        time = 0.0f;
                        self->unk28[index].unk0c = stage + 1;
                    }

                    BattleState* battle = g_battle;
                    position = vortex->unk20;
                    Battle315670Object4* characters = (Battle315670Object4*)battle->app->characters;
                    s32 index2 = 0;

                    while (index2 < 0xB)
                    {
                        Battle315670Object5* actor = characters->unk78[index2];

                        if (actor != 0 && ((BattleActor*)actor)->is_enemy == 0 && self->unk68[index2] <= 0.0f &&
                            !battle_actor_is_down((BattleActor*)actor) && !is_out_of_battle((const BattleObjectB84*)actor) &&
                            is_actor_in_range(&position, (BattleActor*)((s32)actor), 250.0f))
                        {
                            hit_position = actor->unk60;
                            hit_position.y -= 0.25f * actor->get_unk698();
                            float x = position.x - hit_position.x;
                            float z = position.z - hit_position.z;
                            float inverse = ee_rsqrt(1.0f, x * x + z * z);
                            float radius = actor->unk520;
                            x *= inverse;
                            z *= inverse;
                            hit_position.x += x * radius;
                            hit_position.z += z * radius;
                            Battle315670Object6* owner = self->unk98;
                            owner->unk543_bits.bit1 = 1;
                            owner->unk543_bits.bit2 = 1;
                            battle_apply_attack_hit(owner, actor, &hit_position, 1, 0x12, 0, 0x100, 0, 0);
                            owner->unk543_bits.bit1 = 0;
                            self->unk68[index2] = 45.0f;
                        }

                        index2++;
                    }

                    if (self->unk94 != 0)
                    {
                        self->unk28[index].unk08 -= D_1B66B4;

                        if (self->unk28[index].unk08 <= 0.0f)
                        {
                            self->unk28[index].unk08 = 6.0f;
                            float* component = &direction.x;

                            for (s32 i = 0; i < 3; i++)
                            {
                                *component = 1.0f - 2.0f * battle_random_fraction();
                                component++;
                            }

                            func_004EA000(&direction);
                            vu0_move_along_xyz(&position2, &position, &direction, 250.0f * battle_random_fraction());
                            self->unk94->func_slot5C((s32)&position2, 1);
                        }
                    }

                    break;
                default:
                    float opacity2 = 32.0f - 1.6f * time;

                    if (opacity2 <= 0.0f)
                    {
                        ((Battle315670Object9*)vortex->unk820)->func_slot0C();
                        self->unk28[index].unk00 = 0;
                    }
                    else
                    {
                        vortex->unk960 = (u8)opacity2 << 0x18 | 0x703872;
                    }

                    break;
                }

                self->unk28[index].unk04 = time;
            }

            index++;
        }

        bool is_finished = 1;

        if (self->unk9c >= 4)
        {
            s32 index3 = 0;

            while (index3 < 4)
            {
                if (self->unk28[index3].unk00 != 0)
                {
                    is_finished = 0;
                    break;
                }

                index3++;
            }

            Battle315670Object10* particles = self->unk94;

            if (particles != 0 && has_live_particles((Battle3B5CC0Object7*)particles->unkd0))
            {
                is_finished = 0;
            }

            if (is_finished)
            {
                Battle315670Object10* particles2 = self->unk94;

                if (particles2 != 0)
                {
                    ((Battle315670Object11*)particles2->unkd0)->func_slot0C();
                    self->unk94 = 0;
                }

                self->func_slot20();
            }
        }
    }
}

class Battle315DD0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* object0);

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

    virtual void func_slotB0();

    virtual void func_slotB4();

    virtual void func_slotB8();

    virtual void func_slotBC();

    virtual void func_slotC0();

    virtual void func_slotC4();

    virtual void func_slotC8();

    virtual void func_slotCC();

    virtual void func_slotD0();

    virtual void func_slotD4();

    virtual void func_slotD8();

    virtual void func_slotDC();

    virtual void func_slotE0();

    virtual void func_slotE4();

    virtual void func_slotE8();

    virtual void func_slotEC();

    virtual void func_slotF0();

    virtual void func_slotF4();

    virtual void func_slotF8();

    virtual void func_slotFC();

    virtual s32 func_slot108();

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    u8 unk828[0x134];
    float unk95c;
    s32 unk960;
    s32 unk964;
    u8 unk968[0xC];
    s32 unk974;
    float unk978;
};

struct Battle315DD0Object4
{
    Battle315DD0Object* unk00;
    u8 unk04[0x8];
    s8 unk0c;
    u8 unk0d[0x3];
};

struct Battle315DD0Object3
{
    u8 unk00[0x28];
    Battle315DD0Object4 unk28[7];
    Battle315DD0Object5* unk98;
    s32 unk9c;
};

struct Battle315DD0Object5
{
    u8 unk00[0x268];
    Battle315DD0Object2* unk268;
};

class Battle315DD0Object2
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

/**
 * @brief Create the next cloud of the gas 250 in front of the mouth.
 * @param self The gas.
 */
void add_petrifying_gas_cloud(Battle315DD0Object3* self)
{
    FieldVec4A position;
    FieldVec4A direction;
    FieldVec4A axis;

    if (g_battle->status->phase <= 4)
    {
        Battle315DD0Object* memory = (Battle315DD0Object*)operator new(0x980, 882, D_3E71B0);

        if (memory != 0)
        {
            memory = (Battle315DD0Object*)func_0039E420((Battle3A4380Object*)memory);
        }

        Battle315DD0Object* vortex = memory;

        if (vortex != 0)
        {
            Battle315DD0Object2* joint = self->unk98->unk268;

            if (joint->unk61 == 0)
            {
                joint->func_slot60();
            }

            position.x = joint->unk9c;
            position.y = joint->unkac;
            position.z = joint->unkbc;
            position.w = 1.0f;
            clear_vector((LibVector4*)&axis);
            axis.y = -1.0f;
            vu0_dot_matrix_rows((void*)joint->func_slot64(), &axis, &direction);
            func_004EA000(&direction);
            vu0_move_along_xyz(&position, &position, &direction, 250.0f);
            vortex->func_slot20(&position);
            vortex->unk974 = 3;
            vortex->unk964 = 8;
            vortex->unk95c = 300.0f;
            vortex->unk960 = 0;
            vortex->unk978 = 7.0f;
            set_shared_texture((BattleBufferedModel*)vortex, 20, -1);
            bool is_added = 0;

            if (vortex->func_slot108() != 0)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, vortex, 0, 2);

                if (slot >= 0)
                {
                    is_added = 1;
                    vortex->unk820 = 2;
                    vortex->unk824 = slot;
                }
            }

            if (!is_added)
            {
                vortex->func_slot10();
                vortex = 0;
                FlushCache(0);
            }
        }

        self->unk28[self->unk9c].unk00 = vortex;
        self->unk28[self->unk9c].unk0c = 1;
        self->unk9c++;

        if (vortex == 0)
        {
            battle_show_debug_text(new (938, D_3E71B0) BattleDebugText, D_3E71C0);
        }
    }
}

class Battle316030Object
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
};

struct Battle316030Object2
{
    u8 unk00[0x94];
    Battle316030Object* unk94;
};

struct Battle316030Object3
{
    u8 unk00[0x8];
};

/**
 * @brief Create the particles the gas puts at random places in its clouds.
 * @param self The gas.
 * @return Always 1.
 */
s32 create_petrifying_gas_particles(Battle316030Object2* self)
{
    Battle316030Object3 records;
    Battle316030Object* particles = (Battle316030Object*)operator new(0x220, 839, D_3E71B0);

    if (particles != 0)
    {
        particles = (Battle316030Object*)func_003977C0((Battle39DE90Object*)particles);
    }

    if (particles != 0)
    {
        set_indexed_data((CachedDescriptorF2520*)&records, (BattleIndexedDataBlock*)g_battle->status->common_file);
        bool has_failed = 1;

        if (particles->func_slot50(battle_get_indexed_entry((BattleIndexedData*)&records, 0x3E), 0, 0) & 0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, particles, 1, 2);

            if (slot >= 0)
            {
                has_failed = 0;
                particles->unkd0 = 2;
                particles->unkd4 = slot;
            }
        }

        if (has_failed)
        {
            particles->func_slot10();
            particles = 0;
            FlushCache(0);
        }
    }

    self->unk94 = particles;

    if (particles == 0)
    {
        battle_show_debug_text(new (860, D_3E71B0) BattleDebugText, D_3E71E0);
    }

    return 1;
}

struct Battle316140Object5
{
    s32 unk00;
    u8 unk04[0xC];
};

struct Battle316140Object3
{
    s32 unk00;
    u8 unk04[0x18];
    Battle316140Object4* unk1c;
    s32 unk20;
    u8 unk24[0x4];
    Battle316140Object5 unk28[6];
    u8 unk88[0xC];
    s32 unk94;
};

struct Battle316140ObjectBase
{
    u8 unk00[0x18];
};

class Battle316140Object : public Battle316140ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

struct Battle316140Object2Base
{
    u8 unk00[0x18];
};

class Battle316140Object2 : public Battle316140Object2Base
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

struct Battle316140Object4
{
    s32 unk00[1];
};

/**
 * @brief Destroy the gas with its clouds, its particles and its sounds.
 * @param self The gas.
 * @param delete_flags Greater than zero to free the memory too.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* destroy_petrifying_gas(Battle316140Object3* self, s16 delete_flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15DAA0;

        for (s32 i = 0; i < 4; i++)
        {
            s32 vortex = self->unk28[i].unk00;

            if (vortex != 0)
            {
                ((Battle316140Object*)(vortex + 0x820))->func_slot0C();
                self->unk28[i].unk00 = 0;
            }
        }

        s32 particles = self->unk94;

        if (particles != 0)
        {
            ((Battle316140Object2*)(particles + 0xD0))->func_slot0C();
            self->unk94 = 0;
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_15ED70;

            if (self->unk1c != 0)
            {
                for (s32 j = 0; j < self->unk20; j++)
                {
                    s32 sound = self->unk1c->unk00[j];

                    if (sound >= 0 && resident_sound_is_active(g_sound, sound) != 0)
                    {
                        resident_sound_stop(g_sound, sound, 0);
                        self->unk1c->unk00[j] = -1;
                    }
                }

                operator delete[](self->unk1c);
                self->unk1c = 0;
            }

            if (self != 0)
            {
                self->unk00 = (s32)D_157610;
                lib_object_detach_owner(self);

                if (self != 0)
                {
                    self->unk00 = (s32)D_157600;

                    if (self != 0)
                    {
                        self->unk00 = (s32)D_1575F0;
                    }
                }
            }
        }

        if (delete_flags > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle3162F0Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    u8 unk24[0x1];
    s8 unk25;
    u8 unk26[0x2];
    s32 unk28;
    float unk2c;
    float unk30;
    s8 unk34;
    u8 unk35[0x3];
    s32 unk38;
    float unk3c;
    float unk40;
    s8 unk44;
    u8 unk45[0x3];
    s32 unk48;
    float unk4c;
    float unk50;
    s8 unk54;
    u8 unk55[0x3];
    s32 unk58;
    float unk5c;
    float unk60;
    s8 unk64;
    u8 unk65[0x3];
    float unk68;
    s32 unk6c;
    s32 unk70;
    s32 unk74;
    s32 unk78;
    u8 unk7c[0x18];
    s32 unk94;
    u8 unk98[0x4];
    s32 unk9c;
};

struct Battle3162F0Object2
{
    float unk00;
    u8 unk04[0x64];
};

/**
 * @brief Set the gas up with no clouds and all timers at zero.
 * @param memory Memory of the new object.
 * @return The object.
 */
s32 construct_petrifying_gas(void* memory)
{
    Battle3162F0Object* self = (Battle3162F0Object*)memory;
    self->unk00 = (s32)D_1575F0;
    s32 index = 0;
    Battle3162F0Object* timers = self;
    self->unk00 = (s32)D_157600;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_157610;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15ED70;
    self->unk14 = -1;
    self->unk18 = -1;
    self->unk1c = 0;
    self->unk20 = 0;
    self->unk00 = (s32)D_15DAA0;

    do
    {
        timers->unk68 = 0.0f;
        timers->unk6c = 0;
        index += 5;
        timers->unk70 = 0;
        timers->unk74 = 0;
        timers->unk78 = 0;
        timers = (Battle3162F0Object*)((u8*)timers + 20);
    } while (index < 6);

    Battle3162F0Object2* last_timer = (Battle3162F0Object2*)(index * 4);
    last_timer = (Battle3162F0Object2*)((s32)last_timer + (s32)self);
    last_timer++;
    last_timer->unk00 = 0.0f;
    self->unk28 = 0;
    self->unk2c = 0.0f;
    self->unk30 = 0.0f;
    self->unk34 = 0;
    self->unk38 = 0;
    self->unk3c = 0.0f;
    self->unk40 = 0.0f;
    self->unk44 = 0;
    self->unk48 = 0;
    self->unk4c = 0.0f;
    self->unk50 = 0.0f;
    self->unk54 = 0;
    self->unk58 = 0;
    self->unk5c = 0.0f;
    self->unk60 = 0.0f;
    self->unk64 = 0;
    self->unk94 = 0;
    self->unk9c = 0;
    return (s32)self;
}
