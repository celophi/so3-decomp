#include "overlays/3253-00/effects/guts_guard_effect.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/characters/character_manager.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/effects/multi_wave_object.h"
#include "overlays/3253-00/effects/guts_guard_object.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_emitters.h"
#include "overlays/3454-00/battle_root_particle.h"
#include "overlays/3253-00/effects/breath_object.h"
#include "overlays/3253-00/effects/counter_aura_object.h"

class Battle3A89C0Actor;
class Battle3A8F80Object14;
class Battle3A9390Object3;
class Battle3A96A0Object;
class Battle3A9940Object2;
class Battle3A9940Object3;
class Battle3A9940Object5;
class BattleActor;
struct Battle2440D0Object3;
struct Battle3A76E0Object19;
struct Battle3A76E0Object22;
struct Battle3A76E0Object3;
struct Battle3A82D0Object;
struct Battle3A8370Object2;
struct Battle3A8370Object5;
struct Battle3A8370Object6;
struct Battle3A8370Object7;
struct Battle3A8370Object8;
struct Battle3A8610Object4;
struct Battle3A8610Object7;
struct Battle3A8610Object8;
struct Battle3A8F80Object2;
struct Battle3A8F80Object3;
struct Battle3A8F80Object5;
struct Battle3A8F80Object6;
struct Battle3A9390Object4;
struct Battle3A94F0Object4;
struct Battle3A96A0Object3;
struct Battle3A9940Object;
struct Battle3A9BD0Object2;
struct Battle3A9BD0Object;
struct BattleIndexedData;
struct BattleIndexedDataBlock;
struct ResidentSoundEmitter;

extern u8 D_168B40[];
extern u8 D_16D440[];
extern u8 D_168AE0[];
extern u8 D_168B00[];
extern u8 D_168B68[];
extern u8 D_168B80[];
extern Battle3A8F80Object5* D_1B6144;
extern u8 D_3E9470[];
extern u8 D_3E9530[];
extern u16 D_3E95F0[];

s32 func_00100E10(u32 size, s32 line, const char* file);

struct Battle3A7540Object4
{
    u8 unk00[0x100];
};

struct Battle3A7540Object3
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x128];
    s32 unk224;
    u8 unk228[0x18];
    Battle3A7540Object4 unk240[3];
    u8 unk540[176];
    s32 unk5f0;
    u8 unk5f4[0x4];
    s8 unk5f8;
};

struct Battle3A7540Object
{
    s32 unk00;
};

struct Battle3A7540Object2
{
    s32 unk00;
    s8 unk04;
    s8 unk05;
    s8 unk06;
    u8 unk07[0x1];
    s32 unk08;
    s8 unk0c;
    s8 unk0d;
    s8 unk0e;
    u8 unk0f[0x1];
    s32 unk10;
    s8 unk14;
    s8 unk15;
    s8 unk16;
    u8 unk17[0x1];
    s32 unk18;
    s8 unk1c;
    s8 unk1d;
    s8 unk1e;
    u8 unk1f[0x1];
    s32 unk20;
    s8 unk24;
    s8 unk25;
    s8 unk26;
    u8 unk27[0x1];
    s32 unk28;
    s8 unk2c;
    s8 unk2d;
    s8 unk2e;
    u8 unk2f[0x1];
    s32 unk30;
    s8 unk34;
    s8 unk35;
    s8 unk36;
    u8 unk37[0x1];
    s32 unk38;
    s8 unk3c;
    s8 unk3d;
    s8 unk3e;
    u8 unk3f[0x1];
};

/**
 * @brief Construct a guard sphere with no lit cells.
 * @param self Guard sphere to construct.
 * @return The guard sphere.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003A1830(Battle3A7540Object3* self)
{
    construct_battle_model_object(self);
    func_003B0FE0((Battle3B60D0Object2*)self->unkd0);
    self->unk00 = (s32)D_16F5E0;
    self->unke8 = (s32)D_1693A0;
    self->unk00 = (s32)D_168AE0;
    self->unke8 = (s32)D_168B00;
    Battle3A7540Object* scene = (Battle3A7540Object*)self->unk540;
    func_004A72F0(scene);
    scene->unk00 = (s32)D_16D440;

    for (s32 i = 0; i < 3; i++)
    {
        Battle3A7540Object2* cells = (Battle3A7540Object2*)&self->unk240[i];
        s32 cell_count = 0;

        do
        {
            cells->unk00 = 0;
            cells->unk04 = 0;
            cell_count += 8;
            cells->unk05 = 0;
            cells->unk06 = 0;
            cells->unk08 = 0;
            cells->unk0c = 0;
            cells->unk0d = 0;
            cells->unk0e = 0;
            cells->unk10 = 0;
            cells->unk14 = 0;
            cells->unk15 = 0;
            cells->unk16 = 0;
            cells->unk18 = 0;
            cells->unk1c = 0;
            cells->unk1d = 0;
            cells->unk1e = 0;
            cells->unk20 = 0;
            cells->unk24 = 0;
            cells->unk25 = 0;
            cells->unk26 = 0;
            cells->unk28 = 0;
            cells->unk2c = 0;
            cells->unk2d = 0;
            cells->unk2e = 0;
            cells->unk30 = 0;
            cells->unk34 = 0;
            cells->unk35 = 0;
            cells->unk36 = 0;
            cells->unk38 = 0;
            cells->unk3c = 0;
            cells->unk3d = 0;
            cells->unk3e = 0;
            cells++;
        } while (cell_count < 0x20);
    }

    self->unk5f8 = 0;
    self->unk224 = 0;
    self->unk5f0 = 0;
    return self;
}

class Battle3A76E0Object2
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
    u8 unkd8[0x10];
    s32 unke8;
    u8 unkec[0xE5];
    s8 unk1dd;
    u8 unk1de[0x3E];
    s32 unk220;
    s32 unk224;
    s32 unk228;
    s32 unk22c;
    u8 pad220[0x4];
};

class Battle3A76E0Object11
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    u8 unk04[0x2C];
    FieldVec4A unk30;
    FieldVec4A unk40;
    Battle3A76E0Object3* unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5c;
    s16 unk60;
    u8 unk62[0x2];
    s32 unk64;
    s32 unk68;
    s32 unk6c;
    u8 unk70[8];
    u8 unk78;
};

struct Battle3A76E0Object3
{
    u8 unk00[0x10];
    Battle3A76E0Object19* unk10;
    u8 unk14[0x48];
    ResidentSoundEmitter* unk58;
};

class Battle3A76E0Object4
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
    u8 unk70[0x220];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x4];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    s32 unk334;
    Battle3A76E0Object3* unk338;
    u8 unk33c[0x52];
    s8 unk39a;
    u8 unk39b[0x7];
    s8 unk3a2;
    u8 unk3a3[0x121];
    Battle3A76E0Object2* unk4c8;
    s32 unk4cc;
    float unk4d0;
    u8 unk4d4[0x21];
    s8 unk4f5;
    u8 unk4f6[0xA];
    s32 unk500;
    u8 unk504[0xC];
    s32 unk510;
    Battle3A76E0Object4* unk514;
    s32 unk518;
    s32 unk51c;
    s32 unk520;
    s32 unk524;
};

struct Battle3A76E0Object19
{
    u8 unk00[0x78];
    s32 unk78[1];
};

class Battle3A76E0Object5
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

class Battle3A76E0Object8
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0, s32 value1);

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

    virtual s32 func_slot108(void* value0, void* value1);

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    u8 unk828[0xE8];
    FieldVec4A unk910;
    u8 unk920[0x4];
    s32 unk924;
    u8 unk928[0x14];
    s32 unk93c;
    s32 unk940;
    u8 unk944[0x2];
    u8 unk946;
    u8 unk947[0x9];
    float unk950;
    float unk954;
    s32 unk958;
    float unk95c;
    float unk960;
    s32 unk964;
    s32 unk968;
    u8 unk96c[0x4];
    FieldVec4A unk970;
    u8 unk980[0x30];
    FieldVec4A unk9b0;
};

struct Battle3A76E0Object15
{
    u8 unk00[0x4];
    Battle3A76E0Object22* unk04;
};

struct Battle3A76E0Object23
{
    s32 unk00;
    s32 unk04;
    u8 unk08[0x4];
    u8 unk0c;
};

struct Battle3A76E0Object22
{
    u8 unk00[0x1C0];
    Battle3A76E0Object23 unk1c0;
};

struct Battle3A76E0Object9
{
    FieldVec4A unk00;
    u8 unk10[32];
    float unk30;
    float unk34;
};

struct Battle3A76E0Object12
{
    u8 unk00[0x8];
};

struct Battle3A76E0Object14
{
    u8 unk00[0x8];
};

/**
 * @brief Set the two parameters handed on to a shot.
 * @param target Shot to change.
 * @param first First parameter.
 * @param second Second parameter.
 */
static inline void set_shot_parameters(Battle3A76E0Object4* target, s32 first, s32 second)
{
    target->unk51c = first;
    target->unk520 = second;
}

/**
 * @brief Shoot the counter aura: play its sound, create its shots with their common particles and a ring, and end this maker.
 * @param self Maker that knows owner, target and damage.
 */
void shoot_counter_aura(Battle3A76E0Object11* self)
{
    Battle3A76E0Object12 file_list;
    Battle3A76E0Object4* made[2];
    Battle3A76E0Object14 file_list2;
    Battle3A76E0Object15 layout;
    FieldVec4A position;
    FieldVec4A direction;
    FieldVec4A velocity;
    FieldVec4A acceleration;
    s32 model_data;
    s32 animation_data;
    s32 shot_count;
    bool has_failed2;
    set_indexed_data((CachedDescriptorF2520*)&file_list, (BattleIndexedDataBlock*)g_battle->status->common_file);
    model_data = battle_get_indexed_entry((BattleIndexedData*)&file_list, 0x30);
    animation_data = battle_get_indexed_entry((BattleIndexedData*)&file_list, 0x31);
    s32 shape_data = battle_get_indexed_entry((BattleIndexedData*)&file_list, 50);
    s32 shape_size = battle_get_indexed_entry((BattleIndexedData*)&file_list, 0x33) - shape_data;
    Battle3A76E0Object2* particles2 = (Battle3A76E0Object2*)new (1000, D_3EA0D0) BattleRootParticle;

    Battle3A76E0Object2* particles = particles2;

    if (particles != 0)
    {
        bool has_failed = 1;

        if (particles->func_slot50(battle_get_indexed_entry((BattleIndexedData*)&file_list, 0x33), 0, 0) & 0xFF)
        {
            s32 particles_slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, particles, (s32)1, (s32)2);

            if (particles_slot >= 0)
            {
                particles->unkd0 = 2;
                particles->unkd4 = particles_slot;
                particles->unk1dd = 1;
                has_failed = 0;
            }
        }

        if (has_failed)
        {
            particles->func_slot10();
            particles = 0;
            func_0013DAA0(0);
        }
    }

    if (particles == 0)
    {
        battle_show_debug_text(new (1018, D_3EA0D0) BattleDebugText, D_3EA0F0);
    }

    Battle3A76E0Object3* owner = self->unk50;
    resident_sound_play_at(g_sound, self->unk64, owner->unk58, 0, 0, 0x7F, 0);
    s32 shot_index = 0;
    position = self->unk30;
    direction = self->unk40;
    s32 target = self->unk54;
    shot_count = self->unk58;

    while (shot_index < shot_count)
    {
        Battle3A76E0Object4* made_shot = (Battle3A76E0Object4*)new (1038, D_3EA0D0) BattleCounterAura;

        Battle3A76E0Object4* shot = made_shot;

        if (shot != 0)
        {
            shot->unk518 = self->unk5c;

            if (target != 0)
            {
                shot->unk334 = target;
            }
            else
            {
                s32 target_count = self->unk78;
                s32 target_number = target_count * battle_random_fraction();

                if (target_number >= target_count)
                {
                    target_number = target_count - 1;
                }

                shot->unk334 = self->unk50->unk10->unk78[self->unk70[target_number]];
            }

            shot->unk338 = owner;
            ((Battle3A76E0Object5*)&shot->unk290)->func_slot2C();
            shot->unk4f5 = 1;
            shot->unk60 = position;
            shot->unk2b0 = direction;
            shot->unk3a2 = 0;
            set_shot_parameters(shot, self->unk68, self->unk6c);

            if (self->unk5c == 2)
            {
                shot->unk524 = shot_index;
            }

            shot->unk4c8 = particles;
            shot->unk4cc = 1;
            shot->unk4d0 = 1.0f;

            if (particles != 0)
            {
                particles->unk22c++;
            }

            s32 shape_copy = func_00100E10(shape_size + 0x80, 826, D_3E9FA0);

            if (shape_copy != 0)
            {
                memcpy((void*)((shape_copy + 0x7F) & ~0x7F), (void*)shape_data, shape_size);
            }

            has_failed2 = 1;

            if (shape_copy != 0 && shot->func_slot54(model_data, animation_data, shape_copy, 1) & 0xFF)
            {
                s32 shot_slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, shot, (s32)1, (s32)2);

                if (shot_slot >= 0)
                {
                    shot->unk39a = 1;
                    shot->unk290 = 2;
                    shot->unk294 = shot_slot;
                    has_failed2 = 0;
                }
            }

            if (has_failed2)
            {
                shot->func_slot10();
                shot = 0;
                func_0013DAA0(0);
            }
        }

        made[shot_index] = shot;

        if (shot == 0)
        {
            battle_show_debug_text(new (1089, D_3EA0D0) BattleDebugText, D_3EA110);
        }

        shot_index++;
    }

    if (self->unk5c == 2)
    {
        if (made[0] != 0)
        {
            Battle3A76E0Object4* second_shot = made[1];
            made[0]->unk514 = second_shot;
        }

        if (made[1] != 0)
        {
            made[1]->unk514 = made[0];
        }
    }

    void* ring_memory = (void*)func_00100E70(0xAC0, 1099, D_3EA0D0);

    if (ring_memory != 0)
    {
        ring_memory = (void*)(s32)func_00390FF0((Battle3977D0Object*)ring_memory);
    }

    Battle3A76E0Object8* ring = (Battle3A76E0Object8*)ring_memory;

    if (ring != 0)
    {
        s16 texture_setting = self->unk60;
        ring->unk924 = (int)g_battle->app->clut_changer->unk00->unk220;
        set_indexed_data((CachedDescriptorF2520*)&file_list2, (BattleIndexedDataBlock*)g_battle->status->common_file);
        func_00456D60(&layout, (void*)battle_get_indexed_entry((BattleIndexedData*)&file_list2, 3));
        Battle3A76E0Object23* look;
        Battle3A76E0Object22* row = layout.unk04;
        look = &row->unk1c0;
        ring->unk93c = row->unk1c0.unk00;
        ring->unk940 = row->unk1c0.unk04;

        if ((s16)texture_setting >= 0)
        {
            ring->unk946 = texture_setting;
        }
        else
        {
            ring->unk946 = look->unk0c;
        }

        ring->unk950 = 100.0f;
        ring->unk958 = 0x80808080;
        ring->unk954 = 128.0f;
        ring->unk95c = -50.0f;
        ring->unk964 = 0x80808080;
        ring->unk960 = 128.0f;
        ring->unk968 = 0;
        ring->unk910 = direction;
        ring->func_slot20(&position, 0x80808080);
        velocity.x = 450.0f;
        velocity.y = 450.0f;
        velocity.z = -400.0f;
        velocity.w = 1.0f;
        acceleration.x = 250.0f;
        acceleration.y = 250.0f;
        acceleration.z = -300.0f;
        acceleration.w = 1.0f;
        Battle3A76E0Object9* outer = (Battle3A76E0Object9*)&ring->unk970;
        ring->unk970 = velocity;
        vu0_scale_xyz(outer->unk10, &acceleration, 0.5f);
        outer->unk30 = -150.0f;
        outer->unk34 = -2000.0f;
        outer->unk34 *= 0.5f;
        Battle3A76E0Object9* inner = (Battle3A76E0Object9*)&ring->unk9b0;
        velocity.z = 0.0f;
        acceleration.z = 0.0f;
        inner->unk00 = velocity;
        vu0_scale_xyz(inner->unk10, &acceleration, 0.5f);
        inner->unk30 = -150.0f;
        inner->unk34 = -2000.0f;
        inner->unk34 *= 0.5f;
        bool is_ring_added = 0;

        if (ring->func_slot108(inner, outer) != 0)
        {
            s32 ring_slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, ring, (s32)0, (s32)2);

            if (ring_slot >= 0)
            {
                is_ring_added = 1;
                ring->unk820 = 2;
                ring->unk824 = ring_slot;
            }
        }

        if (!is_ring_added)
        {
            ring->func_slot10();
            ring = 0;
            func_0013DAA0(0);
        }
    }

    if (ring == 0)
    {
        battle_show_debug_text(new (1127, D_3EA0D0) BattleDebugText, D_3EA130);
    }

    self->func_slot20();
}

struct Battle3A7E70Node
{
    Battle3A7E70Node* unk00;
    Battle3A7E70Node* unk04;
    u8 unk08;
    u8 unk09;
    u8 unk0a;
};

struct Battle3A7E70NodeMade : Battle3A7E70Node
{
    Battle3A7E70NodeMade()
    {
        unk00 = 0;
        unk04 = 0;
    }
};

struct Battle3A7E70Object6
{
    u8 unk00[0x8];
    Battle3A6600Object4* unk08;
    Battle3A7E70Node* unk0c;
    u8 unk10[3][0x20];
    float unk70;
    u8 unk74;
    u8 unk75;
};

/**
 * @brief Spread the glow over the guard sphere. Every few frames the cells at the edge light their neighbors, and in the later steps some are left out at
 * random.
 * @param self Glow to spread.
 * @return One when the glow has ended.
 */
s32 spread_guard_glow(Battle3A7E70Object6* self)
{
    u8 is_breaking = self->unk75;
    float time = self->unk70;
    bool is_step_due = is_breaking ? time >= 2.0f : time >= 4.0f;

    if (is_step_due)
    {
        s32 step = self->unk74;
        s32 direction_count = step != 1 ? 3 : 6;
        self->unk74 = step + 1;
        bool goes_on = is_breaking ? step + 1 < 9 : step + 1 < 4;
        Battle3A7E70Node* new_nodes = 0;
        Battle3A7E70Node* node = self->unk0c;
        Battle3A7E70Node* last_node = 0;

        for (; node != 0; node = node->unk04)
        {
            u8 phase;

            if (node->unk0a > 0)
            {
                phase = node->unk0a - 1;
            }
            else
            {
                phase = 5;
            }

            u8 row = node->unk08;
            u8* cells = &D_3E9470[node->unk09 * 6];
            u8* phases = &D_3E9530[node->unk09 * 6];

            for (s32 i = 0; i < direction_count; i++)
            {
                u8 cell = cells[phase];

                if (cell != 0xFF)
                {
                    u8 next_row = cell >> 6;
                    u8 column = cell & 0x1F;

                    switch (next_row)
                    {
                    case 1:
                        if (row > 0)
                        {
                            next_row = row - 1;
                        }
                        else
                        {
                            next_row = 2;
                        }

                        break;
                    case 2:
                        next_row = row + 1;

                        if (next_row > 2)
                        {
                            next_row = 0;
                        }

                        break;
                    case 0:
                        next_row = row;
                        break;
                    }

                    u8 next_phase = phases[phase];

                    if (next_phase == 0xFF)
                    {
                        next_phase = phase;
                    }

                    u8* taken = &self->unk10[next_row][column];

                    if (*taken == 0)
                    {
                        if (is_breaking || step + 1 <= 2 || (battle_random() & 0xFF) < 0xFF - (step + 1) * (step + 1) * 20)
                        {
                            if (goes_on)
                            {
                                Battle3A7E70Node* new_node = new (914, D_3EA0D0) Battle3A7E70NodeMade;

                                if (new_node != 0)
                                {
                                    new_node->unk08 = next_row;
                                    new_node->unk09 = column;
                                    new_node->unk0a = next_phase;
                                    new_node->unk00 = last_node;

                                    if (last_node != 0)
                                    {
                                        last_node->unk04 = new_node;
                                    }
                                    else
                                    {
                                        new_nodes = new_node;
                                    }

                                    last_node = new_node;
                                }

                                if (new_node == 0)
                                {
                                    battle_show_debug_text(new (925, D_3EA0D0) BattleDebugText, D_3EA150);
                                }
                            }

                            if (self->unk08 != 0)
                            {
                                light_guts_guard_cell(self->unk08, next_row, column, is_breaking);
                            }
                        }

                        *taken = 1;
                    }
                }

                phase++;

                if (phase > 5)
                {
                    phase = 0;
                }
            }
        }

        node = self->unk0c;

        while (node != 0)
        {
            Battle3A7E70Node* next = node->unk04;
            func_00100D60(node);
            node = next;
        }

        func_0013DAA0(0);
        self->unk0c = new_nodes;
        time = 0.0f;

        if (new_nodes == 0)
        {
            return 1;
        }
    }
    else
    {
        time += D_1B66B4;
    }

    self->unk70 = time;
    return 0;
}

struct Battle3A82D0Object2
{
    u8 unk00[0xC];
    Battle3A82D0Object* unk0c;
    u8 unk10[0x68];
    s32 unk78;
};

struct Battle3A82D0Object
{
    u8 unk00[0x4];
    Battle3A82D0Object* unk04;
};

/**
 * @brief Destroy a spreading glow and its list of edge cells.
 * @param self Glow to destroy.
 * @param flags Positive to also free the memory.
 * @return The glow.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003A2B50(Battle3A82D0Object2* self, s16 flags)
{
    Battle3A82D0Object* next;

    if (self != 0)
    {
        self->unk78 = (s32)D_168B68;
        Battle3A82D0Object* node = self->unk0c;

        if (node != 0)
        {
            do
            {
                next = node->unk04;
                operator delete(node);
                node = next;
            } while (next != 0);
        }

        FlushCache(0);
        self->unk0c = 0;

        if (flags > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle3A8370Object6
{
    u8 unk00[0x2C];
    Battle3A8370Object2* unk58;
    u8 unk5c[0x10];
    u8 unk70[0x4];
};

struct Battle3A8370Object2
{
    u8 unk00[0x58];
    ResidentSoundEmitter* unk58;
};

struct Battle3A8370Object7
{
    FieldVec4A unk00;
};

struct Battle3A8370Object8
{
    FieldVec4A unk00;
};

struct Battle3A8370Object10
{
    u8 unk00[0x98];
    s32 unk98;
    u8 unk9c[0x68];
    Battle3A8370Object2* unk104;
    s32 unk108;
    s32 unk10c;
    s8 unk110;
    u8 unk111[0x2F];
};

class Battle3A8370Object3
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

    virtual s32 func_slot48(void* value0);

    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    float unk1c;
    s32 unk20;
    float unk24;
    s32 unk28;
    s8 unk2c;
    s8 unk2d;
    s8 unk2e;
    u8 unk2f[0x1];
    s32 unk30;
    Battle3A8370Object5* unk34;
    s8 unk38;
    u8 unk39[0x3];
    s32 unk3c;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    u8 unk4c[0x11];
    s8 unk5d;
};

struct Battle3A8370Object4
{
    u8 unk00[0x18];
    s32 unk18;
    s32 unk1c;
};

struct Battle3A8370Object5
{
    u8 unk00[0x110];
    s32 unk110;
    s32 unk114;
};

struct Battle3A8370Object9
{
    u8 unk00[0x8];
};

/**
 * @brief Answer a guarded attack with a short breath.
 * @param self Guard effect that keeps the request.
 * @param position Where the breath starts.
 * @param direction Direction of the breath.
 */
void shoot_counter_breath(Battle3A8370Object6* self, Battle3A8370Object7* position, Battle3A8370Object8* direction)
{
    Battle3A8370Object9 file_list;
    Battle3A8370Object10 settings_tail;
    FieldVec4A direction_copy;
    FieldVec4A settings;
    s32 target_side;
    set_indexed_data((CachedDescriptorF2520*)&file_list, (BattleIndexedDataBlock*)(g_battle->status->common_file));
    memcpy(&settings, (void*)(battle_get_indexed_entry((BattleIndexedData*)&file_list, 0x2D)), 0x160);
    Battle3A8370Object2* owner = self->unk58;
    BattleState* battle = g_battle;
    settings = position->unk00;
    direction_copy = direction->unk00;
    settings_tail.unk98 = (s32)battle->app->clut_changer->unk00->unk220;

    if (get_actor_side((BattleActor*)owner) == 0)
    {
        target_side = 1;
    }
    else
    {
        target_side = 0;
    }

    settings_tail.unk110 = target_side;
    settings_tail.unk104 = owner;
    settings_tail.unk108 = -1;
    settings_tail.unk10c = -1;
    vu0_move_along_xyz(&settings_tail, &settings, &direction_copy, 300.0f);
    Battle3A8370Object3* breath = (Battle3A8370Object3*)new (730, D_3EA0D0) BattleBreathObject;

    if (breath != 0)
    {
        Battle3A8370Object4* request = (Battle3A8370Object4*)self->unk70;
        bool has_failed = 1;

        if (breath->func_slot48(&settings) != 0)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), breath, 1, 2);

            if (slot >= 0)
            {
                Battle3A8370Object5* grid = breath->unk34;
                has_failed = 0;
                s32 hp_damage;
                s32 mp_damage = request->unk1c;
                hp_damage = request->unk18;
                grid->unk110 = hp_damage;
                grid->unk114 = mp_damage;
                breath->unk44 = 0;
                breath->unk1c = 15.0f;
                breath->unk14 = 2;
                breath->unk18 = slot;
            }
        }

        if (has_failed)
        {
            breath->func_slot10();
            breath = 0;
            func_0013DAA0(0);
        }
    }

    if (breath == 0)
    {
        battle_show_debug_text(new (751, D_3EA0D0) BattleDebugText, D_3EA180);
    }
}

struct Battle3A8610Object8
{
    u8 unk00[0x2C];
    Battle3A8610Object4* unk58;
    u8 unk5c[0x10];
    u8 unk70[0x4];
};

struct Battle3A8610Object
{
    u8 unk00[0x10];
    s32 unk10;
    u8 unk14[0x4];
    s32 unk18;
    s32 unk1c;
};

struct Battle3A8610Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x630];
    float unk698;
};

class Battle3A8610Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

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
    u8 unk26[0xA];
    FieldVec4A unk30;
    s32 unk40;
    s32 unk44;
    Battle3A8610Object4* unk48;
    s32 unk4c;
    u8 unk50[0x8];
    s32 unk58;
    s32 unk5c;
};

struct Battle3A8610Object10
{
    u8 unk00[0x98];
    s32 unk98;
    u8 unk9c[0x68];
    Battle3A8610Object4* unk104;
    s32 unk108;
    s32 unk10c;
    s8 unk110;
    u8 unk111[0x2F];
};

class Battle3A8610Object5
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

    virtual s32 func_slot48(void* value0);

    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    float unk1c;
    s32 unk20;
    float unk24;
    s32 unk28;
    s8 unk2c;
    s8 unk2d;
    s8 unk2e;
    u8 unk2f[0x1];
    s32 unk30;
    Battle3A8610Object7* unk34;
    s8 unk38;
    u8 unk39[0x3];
    s32 unk3c;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    u8 unk4c[0x11];
    s8 unk5d;
};

struct Battle3A8610Object7
{
    u8 unk00[0x110];
    s32 unk110;
    s32 unk114;
};

struct Battle3A8610Object9
{
    u8 unk00[0x8];
};

/**
 * @brief Set the two ends of a range.
 * @param target Object with the range.
 * @param first First end.
 * @param second Second end.
 */
static inline void set_range(Battle3A8610Object2* target, s32 first, s32 second)
{
    target->unk40 = first;
    target->unk44 = second;
}

/**
 * @brief Set the two limits.
 * @param target Object with the limits.
 * @param first First limit.
 * @param second Second limit.
 */
static inline void set_limits(Battle3A8610Object7* target, s32 first, s32 second)
{
    target->unk110 = first;
    target->unk114 = second;
}

/**
 * @brief Answer a guarded attack with an aura around the owner and a breath that rises from it.
 * @param self Guard effect that keeps the request.
 */
void start_counter_aura_around(Battle3A8610Object8* self)
{
    Battle3A8610Object9 file_list;
    FieldVec4A center;
    Battle3A8610Object10 settings_tail;
    FieldVec4A direction_copy;
    FieldVec4A settings;
    FieldVec4A up;
    Battle3A8610Object* request = (Battle3A8610Object*)self->unk70;
    center = self->unk58->unk60;
    float height = self->unk58->unk698;
    center.y -= 0.5f * height;
    Battle3A8610Object2* around_effect = (Battle3A8610Object2*)new (599, D_3EA0D0) BattleCounterAuraAroundEffect;

    if (around_effect != 0)
    {
        around_effect->unk30 = center;
        around_effect->unk4c = request->unk10;
        around_effect->unk48 = self->unk58;
        set_range(around_effect, request->unk18, request->unk1c);
        s32 around_slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), around_effect, 1, 2);

        if (around_slot >= 0)
        {
            around_effect->unk14 = 2;
            around_effect->unk18 = around_slot;
        }
        else
        {
            around_effect->func_slot10();
            around_effect = 0;
            func_0013DAA0(0);
        }
    }

    if (around_effect == 0)
    {
        battle_show_debug_text(new (615, D_3EA0D0) BattleDebugText, D_3EA1A0);
    }

    set_indexed_data((CachedDescriptorF2520*)&file_list, (BattleIndexedDataBlock*)(g_battle->status->common_file));
    memcpy(&settings, (void*)(battle_get_indexed_entry((BattleIndexedData*)&file_list, 0x3D)), 0x160);
    Battle3A8610Object4* owner = self->unk58;
    BattleState* battle = g_battle;
    clear_vector((LibVector4*)&up);
    settings = center;
    up.y = -1.0f;
    direction_copy = up;
    settings_tail.unk98 = (s32)battle->app->clut_changer->unk00->unk220;
    settings_tail.unk110 = get_actor_side((BattleActor*)owner) == 0 ? 1 : 0;
    settings_tail.unk104 = owner;
    settings_tail.unk108 = -1;
    settings_tail.unk10c = -1;
    vu0_move_along_xyz(&settings_tail, &settings, &direction_copy, 300.0f);
    Battle3A8610Object5* breath = (Battle3A8610Object5*)new (659, D_3EA0D0) BattleBreathObject;

    if (breath != 0)
    {
        Battle3A8610Object* breath_request = (Battle3A8610Object*)self->unk70;
        bool has_failed = 1;

        if (breath->func_slot48(&settings) != 0)
        {
            s32 breath_slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), breath, 1, 2);

            if (breath_slot >= 0)
            {
                Battle3A8610Object7* grid = breath->unk34;
                has_failed = 0;
                set_limits(grid, breath_request->unk18 >> 2, breath_request->unk1c >> 2);
                breath->unk44 = 0;
                breath->unk1c = 20.0f;
                breath->unk14 = 2;
                breath->unk18 = breath_slot;
            }
        }

        if (has_failed)
        {
            breath->func_slot10();
            breath = 0;
            func_0013DAA0(0);
        }
    }

    if (breath == 0)
    {
        battle_show_debug_text(new (680, D_3EA0D0) BattleDebugText, D_3EA1C0);
    }
}

// TODO: this one only matches with changed optimizer settings; I haven't worked out what the original did.
#pragma push
#pragma inline_depth(6)

struct Battle3A89C0Actors
{
    u8 unk00[0x78];
    Battle3A89C0Actor* unk78[11];
};

class Battle3A89C0Actor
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

    virtual s32 func_slot70(s32 value0);

    u8 unk04[0xC];
    Battle3A89C0Actors* unk10;
    u8 unk14[0x4C];
    FieldVec4A unk60;
    u8 unk70[0x630];
    float unk698;
};

struct Battle3A89C0Request
{
    FieldVec4A unk00;
    Battle3A89C0Actor* unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
};

struct Battle3A89C0Shield
{
    u8 unk00[0x5E4];
    float unk5f4;
};

struct Battle3A89C0Object
{
    u8 unk00[0x2C];
    Battle3A89C0Actor* unk58;
    Battle3A89C0Shield* unk5c;
    u8 unk60[0xC];
    Battle3A89C0Request unk70;
};

/**
 * @brief Get an actor's position.
 * @param actor The actor.
 * @return Its position.
 */
static inline const FieldVec4A& position_of(const Battle3A89C0Actor* actor)
{
    return actor->unk60;
}

/**
 * @brief Get an actor's height.
 * @param actor The actor.
 * @return Its height.
 */
static inline float height_of(const Battle3A89C0Actor* actor)
{
    return actor->unk698;
}

/**
 * @brief Get the middle of an actor.
 * @param out Receives the point.
 * @param actor The actor.
 */
static inline void get_center(FieldVec4A* out, const Battle3A89C0Actor* actor)
{
    *out = position_of(actor);
    out->y -= 0.5f * height_of(actor);
}

/**
 * @brief Aim from the middle of an actor at the middle of another one.
 * @param position Receives the start.
 * @param direction Receives the direction.
 * @param actor Actor to aim from.
 * @param target Actor to aim at.
 */
static inline void aim_at(FieldVec4A* position, FieldVec4A* direction, const Battle3A89C0Actor* actor, const Battle3A89C0Actor* target)
{
    FieldVec4A center;
    get_center(position, actor);
    get_center(&center, target);
    vu0_difference_xyz_vf1(direction, position, &center);
    func_004EA000(direction);
}

/** BattlePooledEffect with vtable D_168B40. */
class BattleCounterAuraMaker : public BattlePooledEffect
{
public:
    BattleCounterAuraMaker()
    {
    }

    virtual ~BattleCounterAuraMaker();

    virtual void update();

    virtual void func_slot1C();

    void set_range(s32 first, s32 second)
    {
        hp_damage = first;
        mp_damage = second;
    }

    FieldVec4A position;
    FieldVec4A direction;
    Battle3A89C0Actor* unk50;
    Battle3A89C0Actor* target;
    s32 shot_count;
    s32 aura_kind;
    s32 unk60;
    s32 sound;
    s32 hp_damage;
    s32 mp_damage;
    u8 target_indices[8];
    u8 target_count;
};

/**
 * @brief Start the counter aura that the owner has set. The kind decides how many shots fly, whom they aim at and how they look.
 * @param self Guard effect that keeps the request.
 */
void start_counter_aura(Battle3A89C0Object* self)
{
    u8 targets[8];
    FieldVec4A position;
    FieldVec4A direction;
    s32 shot_count;
    u8 target_count;
    s32 texture_setting;
    s32 sound;
    Battle3A89C0Request* request = &self->unk70;
    Battle3A89C0Actor* owner = self->unk58;
    s32 kind = owner->func_slot70(5);

    if (kind <= 0)
    {
        return;
    }

    Battle3A89C0Actor* target = request->unk10;

    switch (kind)
    {
    case 1:
        shot_count = 1;
        aim_at(&position, &direction, owner, target);
        texture_setting = 8;
        sound = 0x1E9;

        {
            float radius = self->unk5c->unk5f4;
            position.x += direction.x * radius;
            position.z += direction.z * radius;
        }

        break;
    case 2:
        shot_count = 2;
        aim_at(&position, &direction, owner, target);
        texture_setting = 3;
        sound = 0x1E9;

        {
            float radius = self->unk5c->unk5f4;
            position.x += direction.x * radius;
            position.z += direction.z * radius;
        }

        break;
    case 4:
        start_counter_aura_around((Battle3A8610Object8*)self);
        return;
    case 8:
        shot_count = 1;
        texture_setting = 1;
        sound = 0x1EB;
        direction = ((FieldVec4A*)D_1B6140)[request->unk14];
        position = request->unk00;
        break;
    case 0x10:
    {
        target = 0;
        shot_count = 4;
        target_count = 0;
        direction = ((FieldVec4A*)D_1B6140)[request->unk14];
        position = request->unk00;
        u8 side = get_actor_side((BattleActor*)self->unk58);
        Battle3A89C0Actors* actors = self->unk58->unk10;

        for (s32 i = 0; i < 11; i++)
        {
            Battle3A89C0Actor* actor = actors->unk78[i];

            if (actor != 0 && side != get_actor_side((BattleActor*)actor) && !battle_actor_is_down((BattleActor*)actor) &&
                !is_out_of_battle((const BattleObjectB84*)actor))
            {
                targets[target_count++] = i;
            }
        }

        if (target_count == 0)
        {
            shot_count = 0;
        }

        texture_setting = 10;
        sound = 0x1EB;
        break;
    }
    case 0x20:
    {
        target = owner;
        shot_count = 4;
        texture_setting = 2;
        sound = 0x1EB;
        direction = ((FieldVec4A*)D_1B6140)[request->unk14];
        position = request->unk00;
        break;
    }
    default:
        aim_at(&position, &direction, owner, target);
        shoot_counter_breath((Battle3A8370Object6*)self, (Battle3A8370Object7*)&position, (Battle3A8370Object8*)&direction);
        return;
    }

    BattleCounterAuraMaker* maker = new (556, D_3EA0D0) BattleCounterAuraMaker;

    if (maker != 0)
    {
        s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, maker, 1, 2);

        if (slot >= 0)
        {
            maker->pool = 2;
            maker->slot = slot;
            maker->position = position;
            maker->direction = direction;
            maker->unk50 = owner;
            maker->target = target;
            maker->shot_count = shot_count;
            maker->aura_kind = kind;
            maker->unk60 = texture_setting;
            maker->sound = sound;
            maker->set_range(request->unk18, request->unk1c);

            if (target == 0)
            {
                maker->target_count = target_count;

                for (s32 i = 0; i < target_count; i++)
                {
                    maker->target_indices[i] = targets[i];
                }
            }
        }
        else
        {
            maker->destroy();
            maker = 0;
            func_0013DAA0(0);
        }
    }

    if (maker == 0)
    {
        battle_show_debug_text(new (573, D_3EA0D0) BattleDebugText, D_3EA1E0);
    }
}
#pragma pop

struct Battle3A8F80Object9
{
    FieldVec4A unk00;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
};

struct Battle3A8F80Object10
{
    u8 unk00[0x28];
    Battle3A8F80Object3* unk54;
    Battle3A8F80Object14* unk58;
    Battle3A8F80Object2* unk5c;
    u8 unk60[0xC];
    Battle3A8F80Object9 unk70;
    float unk90;
    float unk94;
    float unk98;
    s8 unk9c;
};

struct Battle3A8F80Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x574];
    float unk5f4;
};

struct Battle3A8F80Object3
{
    Battle3A8F80Object3* unk00;
    Battle3A8F80Object3* unk04;
    Battle3A8F80Object2* unk08;
    Battle3A8F80Object6* unk0c;
    u8 unk10[3][32];
    s32 unk70;
    u8 unk74;
    u8 unk75;
    u8 unk76[0x2];
    s32 unk78;
};

class Battle3A8F80Object14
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

    virtual s32 func_slot70(s32 value0);

    u8 unk04[0x5C];
    FieldVec4A unk60;
};

struct Battle3A8F80Object16
{
    u8 unk00[0x10];
};

struct Battle3A8F80Object4
{
    Battle3A8F80Object16 unk00[1];
};

struct Battle3A8F80Object5
{
    u8 unk00;
    u8 unk01;
};

struct Battle3A8F80Object6
{
    s32 unk00;
    s32 unk04;
    u8 unk08;
    u8 unk09;
    s8 unk0a;
};

struct Battle3A8F80Object6Init : Battle3A8F80Object6
{
    Battle3A8F80Object6Init()
    {
    }

    ~Battle3A8F80Object6Init();
};

struct Battle3A8F80Object6Made : Battle3A8F80Object6Init
{
    Battle3A8F80Object6Made()
    {
        unk00 = 0;
        unk04 = 0;
    }
};

/**
 * @brief Fill in a request; the last two values are never below 0.
 * @param request The request.
 * @param position Position.
 * @param object Object it belongs to.
 * @param index Index.
 * @param value First value.
 * @param value2 Second value.
 */
static inline void set_request(Battle3A8F80Object9* request, const FieldVec4A& position, void* object, s32 index, s32 value, s32 value2)
{
    request->unk00 = position;
    request->unk10 = (s32)object;
    request->unk14 = index;

    if (value < 0)
    {
        value = 0;
    }

    if (value2 < 0)
    {
        value2 = 0;
    }

    request->unk18 = value;
    request->unk1c = value2;
}

/**
 * @brief Light the first cell of a glow.
 * @param glow The glow.
 * @param row Row of the cell.
 * @param column Column of the cell.
 */
void light_first_glow_cell(Battle3A8F80Object3* glow, u8 row, u8 column)
{
    Battle3A8F80Object6* edge_cell = new (807, D_3EA0D0) Battle3A8F80Object6Made;

    if (edge_cell != 0)
    {
        edge_cell->unk08 = row;
        edge_cell->unk09 = column;
        edge_cell->unk0a = 1;
        glow->unk0c = edge_cell;
    }

    if (edge_cell == 0)
    {
        battle_show_debug_text(new (815, D_3EA0D0) BattleDebugText, D_3EA150);
    }

    if (glow->unk08 != 0)
    {
        light_guts_guard_cell((Battle3A6600Object4*)glow->unk08, row, column, glow->unk75);
    }

    glow->unk10[row][column] |= 1;
    glow->unk74 = 1;
}

/**
 * @brief Light the guard sphere where a guarded hit landed. A guts guard also asks for a counter aura against the attacker.
 * @param self Guard effect of the actor.
 * @param hit_point Where the hit landed.
 * @param attacker Actor that attacked.
 * @param guard_kind 1 for a guts guard, 2 for a broken guard.
 * @param hp_damage HP damage that the counter aura deals.
 * @param mp_damage MP damage that the counter aura deals.
 */
void show_guts_guard(Battle3A8F80Object10* self, void* hit_point, void* attacker, u8 guard_kind, s32 hp_damage, s32 mp_damage)
{
    if (g_battle->status->phase <= 6)
    {
        Battle3A8F80Object2* sphere = self->unk5c;
        Battle3A8F80Object3* glow = (Battle3A8F80Object3*)func_00100E70(0x7C, 255, D_3EA0D0);

        if (glow != 0)
        {
            glow->unk78 = (s32)D_168B68;
            glow->unk00 = 0;
            glow->unk04 = 0;
            glow->unk0c = 0;
            memset(glow->unk10, 0, 0x60);
            glow->unk70 = 0;
            glow->unk74 = 0;
            glow->unk75 = 0;
        }

        if (glow != 0)
        {
            FieldVec4A direction;
            FieldVec4A center;
            s32 index;
            glow->unk08 = sphere;
            center = self->unk58->unk60;
            center.y -= self->unk90;
            vu0_subtract_xyz(&direction, hit_point, &center);
            func_004EA000(&direction);

            if (!(direction.x < 0.0f))
            {
                if (!(direction.y < 0.0f))
                {
                    if (!(direction.z < 0.0f))
                    {
                        index = 0;
                    }
                    else
                    {
                        index = 1;
                    }
                }
                else if (!(direction.z < 0.0f))
                {
                    index = 2;
                }
                else
                {
                    index = 3;
                }
            }
            else if (!(direction.y < 0.0f))
            {
                if (!(direction.z < 0.0f))
                {
                    index = 4;
                }
                else
                {
                    index = 5;
                }
            }
            else if (!(direction.z < 0.0f))
            {
                index = 6;
            }
            else
            {
                index = 7;
            }

            u16 vertex_range = D_3E95F0[index];
            u8 vertex_count = vertex_range;
            u8 first_vertex = vertex_range >> 8;

            if (guard_kind == 2)
            {
                glow->unk75 = 1;
            }

            s32 nearest_vertex = find_nearest_point(&direction, &D_1B6140->unk00[first_vertex], vertex_count, 0);
            nearest_vertex += first_vertex;
            Battle3A8F80Object5* cell_place = &D_1B6144[nearest_vertex];
            light_first_glow_cell(glow, cell_place->unk00, cell_place->unk01);

            if (self->unk54 != 0)
            {
                self->unk54->unk00 = glow;
                glow->unk04 = self->unk54;
            }

            self->unk54 = glow;

            if (guard_kind == 1)
            {
                self->unk9c = 1;

                if (self->unk58->func_slot70(5) != 0x40)
                {
                    self->unk94 = 20.0f;
                }
                else
                {
                    self->unk94 = 5.0f;
                }

                self->unk98 = 0.0f;
                FieldVec4A position;
                FieldVec4A* sphere_position = &sphere->unk60;
                position = *sphere_position;
                float radius = sphere->unk5f4;
                position.y -= radius;
                vu0_move_along_xyz(&position, &position, &D_1B6140->unk00[nearest_vertex], radius);
                Battle3A8F80Object9* request = &self->unk70;
                set_request(request, position, attacker, nearest_vertex, hp_damage, mp_damage);
            }
        }

        if (glow == 0)
        {
            battle_show_debug_text(new (372, D_3EA0D0) BattleDebugText, D_3EA200);
        }
    }
}

struct Battle3A9390Object2
{
    u8 unk00[0x28];
    Battle3A9390Object3* unk54;
    u8 unk58[0x38];
    float unk94;
    float unk98;
    u8 unk9c;
};

struct Battle3A9390Object3Base
{
    Battle3A9390Object4* unk00;
    Battle3A9390Object3* unk04;
    u8 unk08[0x70];
};

class Battle3A9390Object3 : public Battle3A9390Object3Base
{
public:
    virtual void func_slot08(s32 value0);
};

struct Battle3A9390Object4
{
    u8 unk00[0x4];
    Battle3A9390Object3* unk04;
};

/**
 * @brief Update the guard effect of an actor: count down the attacker timers, spread the glows and start a waiting counter aura.
 * @param self Guard effect to update.
 */
void update_guts_guard(Battle3A9390Object2* self)
{
    bool has_freed;
    Battle3A9390Object3* glow;
    Battle3A9390Object3* next;
    Battle3A9390Object4* previous;
    float counter_time;

    if (g_battle->status->phase <= 8)
    {
        has_freed = 0;
        glow = self->unk54;

        if (glow != 0)
        {
            do
            {
                next = glow->unk04;

                if (spread_guard_glow((Battle3A7E70Object6*)glow) != 0)
                {
                    previous = glow->unk00;

                    if (previous != 0)
                    {
                        previous->unk04 = next;
                    }
                    else
                    {
                        self->unk54 = next;
                    }

                    if (next != 0)
                    {
                        next->unk00 = previous;
                    }

                    if (glow != 0)
                    {
                        glow->func_slot08(1);
                    }

                    has_freed = 1;
                }

                glow = next;
            } while (next != 0);
        }

        if (has_freed)
        {
            FlushCache(0);
        }

        if (self->unk9c != 0)
        {
            counter_time = self->unk98 + g_frame_ticks;
            self->unk98 = counter_time;

            if (!(counter_time < self->unk94))
            {
                start_counter_aura((Battle3A89C0Object*)self);
                self->unk9c = 0;
            }
        }
    }
}

class Battle3A94F0Object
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
    float unk70;
    u8 unk74[0x100];
    Battle3A94F0Object4* unk174;
};

struct Battle3A94F0Object2
{
    u8 unk00[0xF];
    u8 unk0f;
    u8 unk10[0x1C];
    Battle3A94F0Object4* unk58;
    Battle3A94F0Object* unk5c;
    s32 unk60;
    u8 unk64[0x28];
    float unk90;
};

struct Battle3A94F0Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

struct Battle3A94F0Object3
{
    u8 unk00[0x8];
};

/**
 * @brief Create the guard sphere of the actor.
 * @param self Guard effect that keeps the sphere.
 * @return Always one.
 */
s32 create_guts_guard_model(Battle3A94F0Object2* self)
{
    Battle3A94F0Object3 file_list;
    FieldVec4A position;
    Battle3A94F0Object* sphere = (Battle3A94F0Object*)func_00100E70(0x5F0, 121, D_3EA0D0);

    if (sphere != 0)
    {
        sphere = (Battle3A94F0Object*)func_003A1830((Battle3A7540Object3*)sphere);
    }

    if (sphere != 0)
    {
        sphere->unk174 = self->unk58;
        set_indexed_data((CachedDescriptorF2520*)&file_list, (BattleIndexedDataBlock*)g_battle->status->common_file);
        s32 shape_data = battle_get_indexed_entry((BattleIndexedData*)&file_list, 5);
        s32 shape_size = battle_get_indexed_entry((BattleIndexedData*)&file_list, 6) - shape_data;
        s32 shape_copy = (s32) operator new[](shape_size + 0x80, 826, D_3E9FA0);

        if (shape_copy != 0)
        {
            memcpy((void*)((shape_copy + 0x7F) & ~0x7F), (void*)shape_data, shape_size);
        }

        u8 ready = sphere->func_slot50(battle_get_indexed_entry((BattleIndexedData*)&file_list, 4), shape_copy, 1);
        self->unk90 = 106.232f * sphere->unk70;

        if (ready)
        {
            sphere->unk60 = position = self->unk58->unk60;
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, sphere, 1, 0);

            if (slot >= 0)
            {
                self->unk5c = sphere;
                self->unk60 = slot;
            }
            else
            {
                sphere->func_slot10();
                sphere = 0;
                func_0013DAA0(0);
            }
        }
        else
        {
            sphere->func_slot10();
            sphere = 0;
            func_0013DAA0(0);
        }
    }

    if (sphere == 0)
    {
        battle_show_debug_text(new (158, D_3EA0D0) BattleDebugText, D_3EA220);
    }

    self->unk0f |= 4;
    return 1;
}

struct Battle3A96A0Object2
{
    s32 unk00;
    u8 unk04[0x18];
    Battle3A96A0Object3* unk1c;
    s32 unk20;
    u8 unk24[0x4];
    Battle3A96A0Object* unk54;
    u8 unk58[0x4];
    s32 unk5c;
    s32 unk60;
};

struct Battle3A96A0ObjectBase
{
    u8 unk00[0x4];
    Battle3A96A0Object* unk04;
    u8 unk08[0x70];
};

class Battle3A96A0Object : public Battle3A96A0ObjectBase
{
public:
    virtual void func_slot08(s32 value0);
};

struct Battle3A96A0Object3
{
    s32 unk00[1];
};

/**
 * @brief Destroy the guard effect of an actor with its sphere, glows and sounds.
 * @param self Guard effect to destroy.
 * @param flags Positive to also free the memory.
 * @return The guard effect.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003A42C0(Battle3A96A0Object2* self, s16 flags)
{
    Battle3A96A0Object* next;

    if (self != 0)
    {
        self->unk00 = (s32)D_168B80;
        Battle3A96A0Object* glow = self->unk54;

        if (glow != 0)
        {
            do
            {
                next = glow->unk04;

                if (glow != 0)
                {
                    glow->func_slot08(1);
                }

                glow = next;
            } while (next != 0);
        }

        FlushCache(0);
        self->unk54 = 0;

        if (self->unk5c != 0)
        {
            battle_remove_effect((Battle2440D0Object3*)g_battle->app->effects, 0, self->unk60);
            self->unk5c = 0;
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_15ED70;

            if (self->unk1c != 0)
            {
                for (s32 i = 0; i < self->unk20; i++)
                {
                    s32 sound = self->unk1c->unk00[i];

                    if (sound >= 0 && resident_sound_is_active(g_sound, sound) != 0)
                    {
                        resident_sound_stop(g_sound, sound, 0);
                        self->unk1c->unk00[i] = -1;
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

        if (flags > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

class Battle3A9850Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C(s32 value0);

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
    u8 unk24[0x4];
    s32 unk54;
    s32 unk58;
    s32 unk5c;
    u8 unk60[0x2C];
    float unk90;
    u8 unk94[0x8];
    s8 unk9c;
};

/**
 * @brief Construct the guard effect of an actor and create its sphere.
 * @param self Guard effect to construct.
 * @param owner Actor that guards.
 * @return The guard effect.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
s32 func_003A4470(Battle3A9850Object* self, void* owner)
{
    *(s32*)((u8*)self) = (s32)D_1575F0;
    *(s32*)((u8*)self) = (s32)D_157600;
    self->unk04 = 0;
    self->unk08 = 0;
    *(s32*)((u8*)self) = (s32)D_157610;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    *(s32*)((u8*)self) = (s32)D_15ED70;
    self->unk14 = -1;
    self->unk18 = -1;
    self->unk1c = 0;
    self->unk20 = 0;
    *(s32*)((u8*)self) = (s32)D_168B80;

    self->unk54 = 0;
    self->unk58 = (s32)owner;
    self->unk5c = 0;
    self->unk90 = 0.0f;
    self->unk9c = 0;
    self->func_slot1C((s32)owner);
    return (s32)self;
}

class Battle3A9940Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    u8 unk04[0x4C];
    Battle3A9940Object* unk50;
    Battle3A9940Object3* unk54;
    Battle3A9940Object2* unk58;
    float unk5c;
    u8 unk60;
};

struct Battle3A9940Object
{
    u8 unk00[0xA52];
    s8 unka56;
};

class Battle3A9940Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x228];
    float unk22c;
};

class Battle3A9940Object3
{
public:
    Battle3A9940Object5* unk00;
    u8 unk04[0x8];

    virtual void func_slot08(s32 value0);

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual u8 func_slot18();
};

class Battle3A9940Object5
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

    virtual void func_slotFC();
};

/**
 * @brief Update a guard mark: send three waves shortly after each other, let the light fade, and end once the sparks are gone.
 * @param self Guard mark to update.
 */
void update_guard_mark(Battle3A9940Object4* self)
{
    BattleStatus* status = g_battle->status;

    if (status->pause_flags == 0)
    {
        if (status->phase >= 6)
        {
            self->unk60 = 3;
            Battle3A9940Object* ended_waves = self->unk50;

            if (ended_waves != 0)
            {
                ended_waves->unka56 = 1;
                self->unk50 = 0;
            }
        }

        Battle3A9940Object2* light = self->unk58;
        float time = self->unk5c;

        if (light != 0)
        {
            float brightness = light->unk22c;
            brightness -= 0.04f * g_frame_ticks;
            float new_brightness = brightness;
            new_brightness = ee_max(new_brightness, 0.0f);
            self->unk58->unk22c = new_brightness;

            if (new_brightness <= 0.0f)
            {
                Battle3A9940Object2* old_light = self->unk58;

                if (old_light != 0)
                {
                    old_light->func_slot10();
                    self->unk58 = 0;
                }
            }
        }

        switch (self->unk60)
        {
        case 0:
            self->func_slot1C();
            add_guard_mark_wave((BattleCounterAuraMaker*)self);
            Battle3A9940Object3* spark_emitter = self->unk54;

            if (spark_emitter != 0)
            {
                spark_emitter->unk00->func_slotFC();
            }

            self->unk60++;
            break;
        case 1:
            if (!(time < 6.0f))
            {
                add_guard_mark_wave((BattleCounterAuraMaker*)self);
                self->unk60++;
            }

            break;
        case 2:
            if (!(time < 12.0f))
            {
                add_guard_mark_wave((BattleCounterAuraMaker*)self);
                self->unk60++;
                Battle3A9940Object* last_waves = self->unk50;

                if (last_waves != 0)
                {
                    last_waves->unka56 = 1;
                    self->unk50 = 0;
                }
            }

            break;
        case 3:
            Battle3A9940Object3* waiting_emitter = self->unk54;

            if (waiting_emitter == 0)
            {
                self->func_slot20();
                self->unk60++;
                return;
            }

            if (!(waiting_emitter->func_slot18() & 0xFF))
            {
                Battle3A9940Object3* old_emitter = self->unk54;

                if (old_emitter != 0)
                {
                    old_emitter->func_slot08(1);
                }

                self->unk54 = 0;
                FlushCache(0);
            }

            break;
        }

        float new_time = time + g_frame_ticks;

        if (!(new_time < 100.0f))
        {
            self->func_slot20();
        }

        self->unk5c = new_time;
    }
}

struct Battle3A9BD0Object
{
    u8 unk00[0xA38];
    struct Battle3A9BD0Object5* unka3c;
    Battle3A9BD0Object2* unka40;
    u8 unka44[0xC];
    s32 unka50;
};

struct Battle3A9BD0Object2
{
    FieldVec4A unk0;
    s32 unk10;
    u8 unk14;
    s8 unk15;
    u8 unk16[0xA];
};

struct Battle3A9BD0Object4
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    u8 unk20[0x10];
    float unk30;
    float unk34;
    float unk38;
    float unk3c;
    u8 unk40[0x4];
    s32 unk44;
    u8 unk48[0x8];
    FieldVec4A unk50;
    FieldVec4A unk60;
    u8 unk70[0x10];
    float unk80;
    float unk84;
    float unk88;
    u8 unk8c[0x8];
    s32 unk94;
};

struct Battle3A9BD0Object5
{
    u8 unk00[0x40];
    float unk40;
    u32 unk44;
    u8 unk48[0x8];
};

/**
 * @brief Find an entry that is not in use.
 * @param object Object that owns the entries.
 * @return Its index, or -1 when all are in use.
 */
static inline s32 find_free_entry(Battle3A9BD0Object* object)
{
    s32 i = 0;
    Battle3A9BD0Object2* entries = object->unka40;

    for (; i < object->unka50; i++, entries++)
    {
        if (entries->unk14 == 0)
        {
            return i;
        }
    }

    printf(D_3E9E10);
    return -1;
}

/**
 * @brief Set an entry back to its defaults.
 * @param object Object that owns the entries.
 * @param index Index of the entry.
 */
static inline void reset_entry(Battle3A9BD0Object* object, s32 index)
{
    Battle3A9BD0Object2* entry = &object->unka40[index];

    if (entry != 0)
    {
        clear_vector((LibVector4*)&entry->unk0);
        entry->unk0.w = 1.0f;
        entry->unk10 = 0;
        entry->unk14 = 0;
        entry->unk15 = 1;
    }
}

/**
 * @brief Mark an entry as used and take the alpha of its two parts from their colors.
 * @param object Object that owns the entries.
 * @param value Index of the entry.
 */
static inline void show_entry(Battle3A9BD0Object* object, s32 value)
{
    object->unka40[value].unk14 = 1;
    s32 index = value * 2;
    Battle3A9BD0Object5* target = &object->unka3c[index];
    target->unk40 = (float)(target->unk44 >> 24);
    (target + 1)->unk40 = (float)((target + 1)->unk44 >> 24);
}

/**
 * @brief Start the next wave of a guard mark.
 * @param self Guard mark that sends the wave.
 */
void add_guard_mark_wave(BattleCounterAuraMaker* self)
{
    FieldVec4A outer_velocity;
    FieldVec4A outer_acceleration;
    FieldVec4A inner_velocity;
    FieldVec4A inner_acceleration;
    Battle3A9BD0Object* waves = (Battle3A9BD0Object*)self->unk50;

    if (waves != 0)
    {
        s32 index = find_free_entry(waves);

        if (index >= 0)
        {
            reset_entry(waves, index);
            Battle3A9BD0Object4* ring = (Battle3A9BD0Object4*)reset_wave_ring((Battle39FE80Object2*)waves, index);
            outer_velocity.x = 400.0f;
            outer_velocity.y = 400.0f;
            outer_velocity.z = 400.0f;
            outer_acceleration.x = 200.0f;
            outer_acceleration.y = 200.0f;
            outer_acceleration.z = 300.0f;
            ring->unk00 = outer_velocity;
            ring->unk10 = outer_acceleration;
            ring->unk30 = -150.0f;
            ring->unk34 = -2000.0f;
            ring->unk38 = 120.0f;
            ring->unk3c = 10.0f;
            ring->unk44 = 0x80E0804E;
            inner_velocity.x = 400.0f;
            inner_velocity.y = 400.0f;
            inner_velocity.z = 40.0f;
            inner_acceleration.x = 200.0f;
            inner_acceleration.y = 200.0f;
            inner_acceleration.z = 100.0f;
            ring->unk50 = inner_velocity;
            ring->unk60 = inner_acceleration;
            ring->unk80 = -150.0f;
            ring->unk84 = -2000.0f;
            ring->unk88 = 10.0f;
            ring->unk94 = 0x80E0804E;
            show_entry(waves, index);
        }
    }
}
