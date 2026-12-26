#include "overlays/3253-00/effects/guard_mark_effect.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/effects/multi_wave_object.h"
#include "overlays/3253-00/skills/might_discharge_object.h"
#include "overlays/3253-00/system/character_classes_create.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"

class Battle3A9DD0Object3;
class Battle3A9DD0Object4;
class Battle3AA370Object2;
class Battle3AA370Object;
class BattleActor;
struct Battle3A9DD0Object13;
struct Battle3AA370Object4;
struct BattleIndexedData;
struct BattleIndexedDataBlock;
struct BattleVector4View;
struct RecordF5C;

union BattleQuaternionView;
extern u8 D_168BB0[];

class Battle3A9DD0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(FieldVec4A* value0);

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
    s32 unk828;
    s32 unk82c;
    u8 unk830[0xE0];
    FieldVec4A unk910;
    u8 unk920[0x4];
    s32 unk924;
    u8 unk928[0x10];
    s32 unk938;
    s32 unk93c;
    s32 unk940;
    u8 unk944[0x2];
    u8 unk946;
    u8 unk947[0x109];
    s8 unka54;
};

struct Battle3A9DD0Object6
{
    u8 unk00[0x30];
    FieldVec4A unk30;
    FieldVec4A unk40;
    Battle3A9DD0Object2* unk50;
    Battle3A9DD0Object3* unk54;
    Battle3A9DD0Object4* unk58;
};

struct Battle3A9DD0Object8
{
    u8 unk00[0x4];
    Battle3A9DD0Object13* unk04;
};

struct Battle3A9DD0Object13
{
    u8 unk00[0x1B0];
    s32 unk1b0;
    s32 unk1b4;
    u8 unk1b8[0x4];
    u8 unk1bc;
};

struct Battle3A9DD0Object14
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    float unk30;
    float unk34;
    float unk38;
    u8 unk3c[0x44];
    s32 unk80;
    u8 unk84[0x4];
    s32 unk88;
    float unk8c;
    float unk90;
    s32 unk94;
    u8 unk98[0x4];
    float unk9c;
    s32 unka0;
    u8 unka4[0x4];
    float unka8;
    u8 unkac[0x8];
    float unkb4;
    float unkb8;
    float unkbc;
    float unkc0;
    u8 unkc4[0xC];
    s32 unkd0;
    float unkd4;
    u8 unkd8[0x4];
    s32 unkdc;
    s32 unke0;
    float unke4;
    u8 unke8[0x48];
};

class Battle3A9DD0Object3
{
public:
    s32 unk00;
    s32 unk04;
    s8 unk08;
    u8 unk09[0x3];

    virtual void func_slot08(s32 value0);

    virtual s32 func_slot0C(Battle3A9DD0Object14* params);

    virtual void func_slot10(Battle3A9DD0Object14* params);
};

class Battle3A9DD0Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0);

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

struct Battle3A9DD0Object7
{
    u8 unk00[0x8];
};

struct Battle3A9DD0Object3Layout
{
    s32 unk00;
    s32 unk04;
    s8 unk08;
    u8 unk09[0x3];
    u8* unk0c;
};

struct Battle3A9DD0Object4Layout
{
    s32 unk00;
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
    u8 unk29c[0x4];
};

struct Battle3A9DD0Object4LayoutInit2 : Battle3A9DD0Object4Layout
{
    Battle3A9DD0Object4LayoutInit2()
    {
        func_002C5FA0(this);
    }

    ~Battle3A9DD0Object4LayoutInit2();
};

struct Battle3A9DD0Object4LayoutMade2 : Battle3A9DD0Object4LayoutInit2
{
    Battle3A9DD0Object4LayoutMade2()
    {
        unk00 = (s32)D_17F4E0;
        fill_vector((BattleVector4View*)&unk220, 1.0f);
        func_001FCD80((RecordF5C*)unk230);
        func_001FCD80((RecordF5C*)unk240);
        func_001FCD80((RecordF5C*)unk250);
        unk260 = 40.0f;
        unk264 = 0;
        unk268 = 480.0f;
        unk274 = 0;
        unk278 = 44.0f;
        unk27c = 1.0f;
        unk288 = 0;
        unk289 = 0;
        unk28a = 0;
        unk28b = 0;
        unk28c = 0;
        unk28d = 0;
        unk28e = 0;
        unk28f = 0;
        unk290 = 0;
        unk291 = 0;
        unk294 = 0;
        unk298 = 7;
        func_002C5F70(this, 3);
        set_identity_quaternion((BattleQuaternionView*)unk250);
    }
};

/**
 * @brief Set up an empty part list.
 * @param parts The list.
 */
static inline void construct_parts(Battle3A9DD0Object3Layout* parts)
{
    parts->unk0c = D_15EDA0;
    parts->unk00 = 0;
    parts->unk04 = 0;
    parts->unk08 = 0;
    parts->unk0c = D_16E590;
}

/**
 * @brief Create the waves, the sparks and the light of a guard mark.
 * @param object Guard mark that keeps the parts.
 * @return One, or zero when the waves could not be made.
 */
s32 create_guard_mark_parts(Battle3A9DD0Object6* object)
{
    Battle3A9DD0Object7 file_list;
    Battle3A9DD0Object8 layout;
    Battle3A9DD0Object3* spark_emitter;
    s32 texture;
    Battle3A9DD0Object6* self;
    Battle3A9DD0Object2* waves;
    texture = (int)g_battle->app->clut_changer->unk00->unk220;
    // TODO: My guess is that the function got its object in another type; the registers only fit when self is set after the texture.
    self = (Battle3A9DD0Object6*)(s32)object;
    waves = (Battle3A9DD0Object2*)func_00100E70(0xA60, 139, D_3EA240);

    if (waves != 0)
    {
        waves = (Battle3A9DD0Object2*)(s32)func_0039B6A0((BattleEffectBody*)waves);
    }

    if (waves != 0)
    {
        waves->unka54 = 0x20;
        bool is_added = false;

        if (allocate_waves((Battle3A16D0Object3*)waves, 3) != 0)
        {
            waves->func_slot20(&self->unk30);
            waves->unk910 = self->unk40;
            waves->unk938 = 2;
            waves->unk828 = 1;
            waves->unk82c = 0x3E4CCCCD;
            waves->unk924 = (int)g_battle->app->clut_changer->unk00->unk220;
            set_indexed_data((CachedDescriptorF2520*)&file_list, (BattleIndexedDataBlock*)g_battle->status->common_file);
            func_00456D60(&layout, (void*)battle_get_indexed_entry((BattleIndexedData*)&file_list, 3));
            Battle3A9DD0Object13* layout_view = layout.unk04;
            waves->unk93c = layout_view->unk1b0;
            waves->unk940 = layout_view->unk1b4;
            waves->unk946 = layout_view->unk1bc;

            if (waves->func_slot108() != 0)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, waves, 0, 2);

                if (slot >= 0)
                {
                    is_added = true;
                    waves->unk820 = 2;
                    waves->unk824 = slot;
                    self->unk50 = waves;
                }
            }
        }

        if (!is_added)
        {
            waves->func_slot10();
            waves = 0;
            func_0013DAA0(0);
        }
    }

    if (waves == 0)
    {
        battle_show_debug_text(new (164, D_3EA240) BattleDebugText, D_3EA260);
    }

    if (waves == 0)
    {
        return 0;
    }

    if ((spark_emitter = (Battle3A9DD0Object3*)func_00100E70(0x10, 173, D_3EA240)) != 0)
    {
        construct_parts((Battle3A9DD0Object3Layout*)spark_emitter);
    }

    if (spark_emitter != 0)
    {
        Battle3A9DD0Object14 params;
        spark_emitter->func_slot10(&params);
        params.unk00 = self->unk30;
        params.unk8c = 30.0f;
        params.unk90 = 15.0f;
        params.unk9c = 20.0f;
        params.unk94 = 3;
        params.unk88 = 3;
        params.unk80 = texture;
        params.unka0 = 1;
        params.unka8 = 0.5f;
        FieldVec4A speed;
        clear_vector((LibVector4*)&speed);
        speed.y = -0.5f;
        params.unk30 = 250.0f;
        params.unk34 = 250.0f;
        params.unk38 = 250.0f;
        params.unkb4 = -80.0f;
        params.unkb8 = -120.0f;
        params.unke4 = 0.7f;
        params.unk20 = 192.0f;
        params.unk24 = 128.0f;
        params.unk28 = 48.0f;
        params.unk2c = 128.0f;
        params.unkd0 = 3;
        params.unkd4 = 1.0f;
        params.unke0 = 3;
        params.unkbc = 0.6f;
        params.unkc0 = 0.6f;
        params.unkdc = 40;
        params.unk10 = speed;

        if (spark_emitter->func_slot0C(&params) != 0)
        {
            self->unk54 = spark_emitter;
        }
        else
        {
            if (spark_emitter != 0)
            {
                spark_emitter->func_slot08(1);
            }

            spark_emitter = 0;
            func_0013DAA0(0);
        }
    }

    if (spark_emitter == 0)
    {
        battle_show_debug_text(new (211, D_3EA240) BattleDebugText, D_3EA280);
    }

    Battle3A9DD0Object4* light = (Battle3A9DD0Object4*)new (217, D_3EA240) Battle3A9DD0Object4LayoutMade2;

    if (light != 0)
    {
        self->unk58 = light;
        light->func_slot20((s32)&self->unk30);
        light->unk294 = 5;
        light->unk28b = 2;

        switch (light->unk28b)
        {
        case 0:
        case 1:
            light->unk280 = light->unk268 / light->unk27c;
            break;
        case 2:
            float cutoff = light->unk27c;
            float range = light->unk268;
            light->unk280 = range * range / (cutoff * cutoff);
            break;
        }

        light->unk220 = 1.0f;
        light->unk224 = 1.0f;
        light->unk228 = 1.0f;
        light->unk22c = 1.0f;
        light->unk268 = 250.0f;

        switch (light->unk28b)
        {
        case 0:
        case 1:
            light->unk280 = light->unk268 / light->unk27c;
            break;
        case 2:
            float cutoff2 = light->unk27c;
            float range2 = light->unk268;
            light->unk280 = range2 * range2 / (cutoff2 * cutoff2);
            break;
        }

        light->unk298 = 3;
        light->unk289 = 1;
        light->unk288 = 1;
        light->unk28e = 1;
        light->unk28d = 1;
        light->unk27c = 600.0f;

        switch (light->unk28b)
        {
        case 0:
        case 1:
            light->unk280 = light->unk268 / light->unk27c;
            break;
        case 2:
            float cutoff3 = light->unk27c;
            float range3 = light->unk268;
            light->unk280 = range3 * range3 / (cutoff3 * cutoff3);
            break;
        }

        g_light_list->append_node(light, -1);
    }

    return 1;
}

struct Battle3AA370Object3
{
    s32 unk00;
    u8 unk04[0x18];
    Battle3AA370Object4* unk1c;
    s32 unk20;
    u8 unk24[0x30];
    Battle3AA370Object* unk54;
    Battle3AA370Object2* unk58;
};

struct Battle3AA370ObjectBase
{
    u8 unk00[0xC];
};

class Battle3AA370Object : public Battle3AA370ObjectBase
{
public:
    virtual void func_slot08(s32 value0);
};

class Battle3AA370Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

struct Battle3AA370Object4
{
    s32 unk00[1];
};

/**
 * @brief Destroy a guard mark with its sparks, light and sounds.
 * @param self Guard mark to destroy.
 * @param flags Positive to also free the memory.
 * @return The guard mark.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003A5120(Battle3AA370Object3* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_168BB0;
        Battle3AA370Object* spark_emitter = self->unk54;

        if (spark_emitter != 0)
        {
            if (spark_emitter != 0)
            {
                spark_emitter->func_slot08(1);
            }

            self->unk54 = 0;
            FlushCache(0);
        }

        Battle3AA370Object2* light = self->unk58;

        if (light != 0)
        {
            light->func_slot10();
            self->unk58 = 0;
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

struct Battle3AA510Object2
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
    u8 unk26[0xA];
    u8 unk30[16];
    u8 unk40[16];
    s32 unk50;
    s32 unk54;
    s32 unk58;
    float unk5c;
    s8 unk60;
};

struct Battle3AA510Object
{
    FieldVec4A unk00;
};

/**
 * @brief Construct a guard mark in front of an actor, on the side where the hit came from.
 * @param self Guard mark to construct.
 * @param target Actor that was attacked.
 * @param hit_point Where the hit landed.
 * @return The guard mark.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
s32 func_003AA510(Battle3AA510Object2* self, BattleActor* target, s32 hit_point)
{
    FieldVec4A direction;
    FieldVec4A center;
    self->unk00 = (s32)D_1575F0;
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
    self->unk00 = (s32)D_168BB0;
    float height = target->height;
    float radius = target->radius;
    float half_height = 0.5f * height;
    float distance = ee_max(half_height, radius);
    vu0_load_vf1((void*)hit_point);
    Battle3AA510Object* target_position = (Battle3AA510Object*)&target->position;
    center = target_position->unk00;
    center.y -= half_height;
    vu0_subtract_from_vf1_xyz(&direction, &center);
    func_004EA000(&direction);
    vu0_load_vf1_direction_and_scale(&direction, 30.0f + distance);
    vu0_store_vf2_moved_along_vf1(self->unk30);
    vu0_store_opposite_vf1(self->unk40);
    self->unk60 = 0;
    self->unk5c = 0.0f;
    self->unk50 = 0;
    self->unk54 = 0;
    self->unk58 = 0;
    return (s32)self;
}
