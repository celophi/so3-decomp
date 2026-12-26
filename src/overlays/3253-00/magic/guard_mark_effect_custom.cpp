#include "overlays/3253-00/magic/guard_mark_effect_custom.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3253-00/effects/multi_wave_object.h"
#include "overlays/3253-00/effects/sphere_object.h"
#include "overlays/3253-00/interface/effect_manager.h"

class BattleActor;

struct Battle37CB90Object5;
class Battle37CE00Object;
struct Battle37CE00Object3;
class Battle37CFD0Object4;
struct Battle37CFD0Object6;
struct Battle37D290Object3;
class Battle37D400Object4;
struct Battle39FE30Object2;
struct Battle39FE80Object2;
struct Battle39FF00Object2;
struct Battle39FF50Object3;
struct Battle3A16D0Object3;

extern u8 D_165D40[];
extern Battle37D400Object4* D_1B6650;

class Battle37CE00Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual float func_slot20(s32 value0, s32 value1);

    u8 unk04[0x228];
    float unk22c;
};

class Battle37CB90Object6
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0);

    u8 unk04[0xF0];
    Battle37CB90Object5* unkf4[6];
    Battle37CE00Object* unk10c;
    u8 unk110[0x4];
    float unk114;
    u8 unk118;
    u8 unk119;
    u8 unk11a[6];
    float unk120[1];
};

struct Battle37CB90Object5
{
    u8 unk00[0xA52];
    s8 unka56;
};

/**
 * @brief Update the effect of an item that protects from a status: send out six waves one after another, dim the light and end after 90 ticks.
 * @param self Effect to work on.
 */
void update_item_protection_effect(Battle37CB90Object6* self)
{
    BattleStatus* status = g_battle->status;

    if (status->pause_flags == 0)
    {
        if (status->phase >= 6)
        {
            self->unk118 = 3;
        }

        Battle37CE00Object* light = self->unk10c;
        float time = self->unk114;

        if (light != 0)
        {
            float brightness = light->unk22c;
            brightness -= 0.04f * D_1B66B4;
            float new_brightness = brightness;
            new_brightness = ee_max(new_brightness, 0.0f);
            self->unk10c->unk22c = new_brightness;

            if (new_brightness <= 0.0f)
            {
                Battle37CE00Object* old_light = self->unk10c;

                if (old_light != 0)
                {
                    old_light->func_slot10();
                    self->unk10c = 0;
                }
            }
        }

        u8 wave_index = self->unk119;

        if (wave_index < 6)
        {
            create_protection_wave_ring((Battle37CFD0Object6*)self, wave_index);
            self->unk119++;
        }

        switch (self->unk118)
        {
        case 0:
            s32 started_count = 0;
            s32 point = 0;

            while (point < 6)
            {
                if (self->unk11a[point] <= 0)
                {
                    if (!(time < self->unk120[point]))
                    {
                        start_protection_wave((Battle37CE00Object3*)self, point);
                        self->unk120[point] += 6.0f;
                        self->unk11a[point]++;
                    }
                }
                else
                {
                    started_count++;
                }

                point++;
            }

            if (started_count == 6)
            {
                self->unk118++;
            }

            break;
        case 1:
            if (!(time < 90.0f))
            {
                self->unk118 = 3;
            }

            break;
        case 3:
            s32 index = 0;

            while (index < 6)
            {
                if (self->unkf4[index] != 0)
                {
                    self->unkf4[index]->unka56 = 1;
                    self->unkf4[index] = 0;
                }

                index++;
            }

            self->func_slot20(index);
            self->unk118++;
            return;
        }

        time += D_1B66B4;
        self->unk114 = time;
    }
}

struct Battle37CE00Object4
{
    u8 unk00[0x10];
};

struct Battle37CE00Object3
{
    u8 unk00[0x30];
    Battle37CE00Object4 unk30[12];
    u8 unkf0[0x4];
    s32 unkf4[6];
    Battle37CE00Object* unk10c;
    s32 unk110;
};

struct Battle37CE00Object2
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

/**
 * @brief Move the light to one of the six points and start the wave there. Later points are weaker.
 * @param self Effect to work on.
 * @param index Number of the point.
 */
void start_protection_wave(Battle37CE00Object3* self, s32 index)
{
    FieldVec4A outer_size;
    FieldVec4A outer_growth;
    FieldVec4A inner_size;
    FieldVec4A inner_growth;
    Battle37CE00Object* light = self->unk10c;
    float strength = 1.0f - index / 9.0f;

    if (light != 0)
    {
        light->func_slot20((s32)&self->unk30[index], 0x41100000);
        self->unk10c->unk22c = strength;
    }

    s32 alpha = (u32)(128.0f * strength);
    s32 color = (self->unk110 & 0xFFFFFF) | (alpha & 0xFF) << 0x18;
    void* ring = (void*)self->unkf4[index];

    if (ring != 0)
    {
        s32 wave_index = find_free_wave((Battle39FF00Object2*)ring);

        if (wave_index >= 0)
        {
            reset_wave((Battle39FE30Object2*)ring, wave_index);
            Battle37CE00Object2* wave = (Battle37CE00Object2*)reset_wave_ring((Battle39FE80Object2*)ring, wave_index);
            outer_size.x = 400.0f;
            outer_size.y = 400.0f;
            outer_size.z = 400.0f;
            outer_growth.x = 200.0f;
            outer_growth.y = 200.0f;
            outer_growth.z = 300.0f;
            wave->unk00 = outer_size;
            wave->unk10 = outer_growth;
            wave->unk30 = -150.0f;
            wave->unk34 = -2000.0f;
            wave->unk38 = 120.0f;
            wave->unk3c = 10.0f;
            wave->unk44 = color;
            inner_size.x = 400.0f;
            inner_size.y = 400.0f;
            inner_size.z = 40.0f;
            inner_growth.x = 200.0f;
            inner_growth.y = 200.0f;
            inner_growth.z = 100.0f;
            wave->unk50 = inner_size;
            wave->unk60 = inner_growth;
            wave->unk80 = -150.0f;
            wave->unk84 = -2000.0f;
            wave->unk88 = 10.0f;
            wave->unk94 = color;
            start_wave((Battle39FF50Object3*)ring, wave_index);
        }
    }
}

struct Battle37CFD0Object7
{
    u8 unk00[0x10];
};

struct Battle37CFD0Object6
{
    Battle37CFD0Object7 unk00[15];
    u8 unkf0[0x4];
    Battle37CFD0Object4* unkf4[17];
    float unk138;
    float unk13c;
    FieldVec4A unk140;
};

struct Battle37CFD0Object
{
    u8 unk00[0x30];
    FieldVec4A unk30;
    u8 unk40[0x50];
    FieldVec4A unk90;
};

class Battle37CFD0Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0);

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
    u8 unk920[0x18];
    s32 unk938;
    u8 unk93c[0x114];
    s8 unka54;
};

/**
 * @brief Pick a random point around the actor and make the wave model that will be shown there.
 * @param self Effect to work on.
 * @param index Number of the point.
 * @return Whether the wave model was made.
 */
bool create_protection_wave_ring(Battle37CFD0Object6* self, s32 index)
{
    Battle37CFD0Object4* ring;
    FieldVec4A* position;
    bool was_added;
    FieldVec4A* direction;
    Battle37CFD0Object* point;
    FieldVec4A tilt;
    FieldVec4A moved;
    point = (Battle37CFD0Object*)&self->unk00[index];
    direction = &point->unk90;
    position = &point->unk30;
    func_004E6CF0(3.1415927f * func_0010D3B0() / 4.0f, &tilt);
    float* forward = &tilt.z;
    direction->x = *forward * func_004E70B0(self->unk13c);
    direction->z = *forward * func_004E6EF0(self->unk13c);
    direction->y = -tilt.w;
    *position = self->unk140;
    FieldVec4A step = scaled(*direction, self->unk138);
    add_to(*position, step);
    moved = *position;
    direction->x = -direction->x;
    direction->y = -direction->y;
    direction->z = -direction->z;
    self->unk13c += 1.5707964f + 3.1415927f * func_0010D3B0();
    ring = (Battle37CFD0Object4*)operator new(0xA60, 116, D_3E8210);

    if (ring != 0)
    {
        ring = (Battle37CFD0Object4*)(s32)func_0039B6A0((BattleEffectBody*)ring);
    }

    if (ring != 0)
    {
        ring->unka54 = 0x10;
        was_added = 0;

        if (allocate_waves((Battle3A16D0Object3*)ring, 1) != 0)
        {
            ring->func_slot20((s32)&point->unk30);
            ring->unk910 = *direction;
            ring->unk938 = 1;
            ring->unk828 = 1;
            ring->unk82c = 0x3E4CCCCD;
            set_shared_texture((BattleBufferedModel*)ring, 0x1B, -1);

            if (ring->func_slot108() != 0)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, ring, 0, 2);

                if (slot >= 0)
                {
                    ring->unk820 = 2;
                    ring->unk824 = slot;
                    was_added = 1;
                    self->unkf4[index] = ring;
                }
            }
        }

        if (!was_added)
        {
            ring->func_slot10();
            ring = 0;
            func_0013DAA0(0);
        }
    }

    if (ring == 0)
    {
        battle_show_debug_text(new (141, D_3E8210) BattleDebugText, D_3E8230);
    }

    if (ring == 0)
    {
        return false;
    }

    return true;
}

struct Battle37D290Object2
{
    s32 unk00;
    u8 unk04[0x18];
    Battle37D290Object3* unk1c;
    s32 unk20;
    u8 unk24[0xE8];
    Battle37CE00Object* unk10c;
};

struct Battle37D290Object3
{
    s32 unk00[1];
};

/**
 * @brief Destroy the protection effect with its light and stop its sounds.
 * @param self Effect to destroy.
 * @param flags Above zero to free the memory too.
 * @return The effect.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00370C20(Battle37D290Object2* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_165D40;
        Battle37CE00Object* light = self->unk10c;

        if (light != 0)
        {
            light->func_slot10();
            self->unk10c = 0;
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

struct Battle37D400Object6
{
    s32 unk00;
};

struct Battle37D400Object5
{
    Battle37D400Object6 unk00[1];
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
    u8 unk30[96];
    u8 unk90[96];
    BattleActor* unkf0;
    s32 unkf4[6];
    LibLight* unk10c;
    u32 unk110;
    s32 unk114;
    s8 unk118;
    s8 unk119;
    s8 unk11a[6];
    float unk120[6];
    float unk138;
    float unk13c;
    FieldVec4A unk140;
};

class Battle37D400Object4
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

    virtual void func_slot24(s32 value0, s32 value1);
};

/**
 * @brief Walk over the entries of an array whose constructor does nothing.
 * @param entry First entry.
 * @param end End of the array.
 */
static inline void construct_entries(u8* entry, u8* end)
{
    do
    {
        entry += 0x10;
    } while (entry != end);
}

/**
 * @brief Set the color of a light.
 * @param target Light to change.
 * @param red Red.
 * @param green Green.
 * @param blue Blue.
 * @param alpha Alpha.
 */
static inline void set_color(LibLight* target, float red, float green, float blue, float alpha)
{
    target->color.x = red;
    target->color.y = green;
    target->color.z = blue;
    target->color.w = alpha;
}

/**
 * @brief Scale a value.
 * @param value Value to scale.
 * @param scale Scale.
 * @return Scaled value.
 */
static inline float scaled(const float& value, float scale)
{
    return value * scale;
}

/**
 * @brief Construct the protection effect around an actor, with a random first angle and a light in the given color.
 * @param self Effect to construct.
 * @param actor Actor in the middle.
 * @param color Color of the waves and of the light.
 * @return The effect.
 */
s32 func_00370D90(Battle37D400Object5* self, BattleActor* actor, u32 color)
{
    self->unk00[0].unk00 = (s32)D_1575F0;
    self->unk00[0].unk00 = (s32)D_157600;
    self->unk04 = 0;
    self->unk08 = 0;
    s32 named6 = (s32)D_157610;
    self->unk00[0].unk00 = named6;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00[0].unk00 = (s32)D_15ED70;
    self->unk14 = -1;
    self->unk18 = -1;
    self->unk1c = 0;
    self->unk20 = 0;
    self->unk00[0].unk00 = (s32)D_165D40;
    construct_entries(self->unk30, self->unk90);
    construct_entries(self->unk90, (u8*)&self->unkf0);
    self->unkf0 = actor;
    self->unk118 = 0;
    self->unk119 = 0;
    s32 index = 0;
    self->unk114 = 0;

    while (index < 6)
    {
        self->unkf4[index] = 0;
        self->unk11a[index] = 0;
        self->unk120[index] = 6.0f * (float)index;
        index++;
    }

    self->unk10c = 0;
    self->unk110 = color;
    float half_height;
    float radius;
    float height;
    float half = 0.5f;
    height = actor->height;
    radius = actor->radius;
    half_height = half * height;
    self->unk138 = ee_max(half_height, radius);
    self->unk138 += 95.0f;
    const FieldVec4A* position = &actor->position;
    self->unk140 = *position;
    self->unk140.y -= half_height;
    self->unk13c = 3.1415927f * (2.0f * func_0010D3B0());
    LibLight* light = new (62, D_3E8210) LibLight;

    if (light != 0)
    {
        self->unk10c = light;
        light->kind = 5;
        light->falloff = 2;

        switch (light->falloff)
        {
        case 0:
        case 1:
            light->cutoff_attenuation = light->range / light->cutoff_distance;
            break;
        case 2:
            float value268 = light->range;
            float value27c = light->cutoff_distance;
            light->cutoff_attenuation = value268 * value268 / (value27c * value27c);
            break;
        }

        set_color(light, (float)(self->unk110 & 0xFF) / 255.0f, (float)((self->unk110 >> 8) & 0xFF) / 255.0f, (float)((self->unk110 >> 16) & 0xFF) / 255.0f,
                  1.0f);
        light->range = 250.0f;

        switch (light->falloff)
        {
        case 0:
        case 1:
            light->cutoff_attenuation = light->range / light->cutoff_distance;
            break;
        case 2:
            float value2682 = light->range;
            float value27c2 = light->cutoff_distance;
            light->cutoff_attenuation = value2682 * value2682 / (value27c2 * value27c2);
            break;
        }

        light->mask = 3;
        light->unk289 = 1;
        light->unk288 = 1;
        light->unk28e = 1;
        light->has_cutoff = 1;
        light->cutoff_distance = 600.0f;

        switch (light->falloff)
        {
        case 0:
        case 1:
            light->cutoff_attenuation = light->range / light->cutoff_distance;
            break;
        case 2:
            float value2683 = light->range;
            float value27c3 = light->cutoff_distance;
            light->cutoff_attenuation = value2683 * value2683 / (value27c3 * value27c3);
            break;
        }

        D_1B6650->func_slot24((s32)light, -1);
    }

    return (s32)self;
}
