#include "overlays/3454-00/effects/root_particle_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_root_particle.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"

struct Battle39D000Object;
class Battle39D0B0Object2;
struct Battle39D0B0Object3;
class Battle39D0B0Object7;
class Battle39D0B0Object9;
class Battle39D660Object;
struct Battle39D770Object;
struct Battle39D8F0Object;
class Battle39D990Object2;
struct Battle39D990Object3;
class Battle39D990Object6;
class Battle39D990Object7;
class Battle39DD40Object;
class Battle39DD40Object2;
struct Battle3AD010Object4;
struct Battle3B5CC0Object7;
struct Battle3B60D0Object2;

extern u8 D_16D678[];

struct Battle39D000Object2
{
    u8 unk00[0x220];
    Battle39D000Object* unk220;
    s32 unk224;
    u8 unk228[0x48];
    u8 unk270;
};

struct Battle39D000Object
{
    s32 unk00;
    s32 unk04;
    Battle39D000Object* unk08;
    u8 unk0c[0x4];
    FieldVec4A unk10;
    s8 unk20;
    u8 unk21;
};

struct Battle39D000Object3
{
    FieldVec4A unk00;
};

/**
 * @brief Ask the root emitter for particles at a position. The next update emits them and can add a short light there.
 * @param self Particle object to ask.
 * @param position Where the particles start.
 * @param count Number of particles.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void queue_lit_particle_request(Battle39D000Object2* self, Battle39D000Object3* position, s8 count)
{
    if (self->unk224 != 0)
    {
        Battle39D000Object* request = (Battle39D000Object*)operator new(0x30, 0);

        if (request != 0)
        {
            request->unk00 = (s32)D_15BE40;
            request->unk00 = (s32)D_15BE50;
            request->unk04 = 0;
            request->unk08 = 0;
            request->unk00 = (s32)D_16D678;
        }

        if (request != 0)
        {
            request->unk10 = position->unk00;
            request->unk20 = count;
            request->unk21 = self->unk270;
            request->unk08 = self->unk220;
            self->unk220 = request;
        }
    }
}

struct Battle39D0B0Object6
{
    u8 unk00[0xD0];
    u8 unkd0[20];
    u8 unke4;
    u8 unke5[0xF8];
    u8 unk1dd;
    u8 unk1de[0x42];
    Battle39D0B0Object7* unk220;
    Battle39D0B0Object9* unk224;
    u8 unk228[0x4];
    s32 unk22c;
    float unk230;
    u8 unk234[0xC];
    Battle39D0B0Object3* unk240;
    u8 unk244[0xC];
    FieldVec4A unk250;
    s32 unk260;
    float unk264;
    float unk268;
    float unk26c;
};

struct Battle39D0B0Object3
{
    Battle39D0B0Object2* unk00[1];
};

class Battle39D0B0Object2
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
    FieldVec4A unk220;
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

class Battle39D0B0Object9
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

    virtual void func_slot90(s32 value0, void* value1, s32 value2, s32 value3, s32 value4, s32 value5, s32 value6, s32 value7, s32 value8, s32 value9,
                         s32 value10);
};

class Battle39D0B0Object7
{
public:
    virtual void func_slot08(s32 value0);

    u8 unk04[0x4];
    Battle39D0B0Object7* unk08;
    u8 unk0c[0x4];
    u8 unk10[16];
    u8 unk20;
    u8 unk21;
};

class Battle39D0B0Object5
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

/**
 * @brief Find an empty place in the list of an object.
 * @param self The object.
 * @return The place, or -1 when the list is full or missing.
 */
static inline s32 find_free_index(Battle39D0B0Object6* self)
{
    if (self->unk240 != 0)
    {
        s32 count = self->unk260;
        s32 i;

        for (i = 0; i < count; i++)
        {
            if (self->unk240->unk00[i] == 0)
            {
                return i;
            }
        }
    }

    return -1;
}

/**
 * @brief Emit the requested particles, put a light at each request that wants one, and fade the lights out. The object removes itself after a short idle time
 * once it was told to end.
 */
void BattleRootParticleObject::update()
{
    Battle39D0B0Object6* self = (Battle39D0B0Object6*)this;
    s32 light_capacity;
    s32 live_light_count;
    s32 request_count;
    float light_fade_rate;
    float light_radius;
    Battle39D0B0Object3* lights;
    Battle39D0B0Object7* request;
    s32 i;
    s32 free_index;
    Battle39D0B0Object7* next;

    if (!has_missing_bits(g_battle->status->pause_flags, self->unke4))
    {
        lights = self->unk240;
        live_light_count = 0;

        if (lights != 0)
        {
            light_capacity = self->unk260;
            light_fade_rate = self->unk268;
            Battle39D0B0Object2** light_slot = lights->unk00;

            for (i = 0; i < light_capacity; i++)
            {
                Battle39D0B0Object2* fading_light = (*light_slot);

                if (fading_light != 0)
                {
                    float brightness = fading_light->unk220.w;
                    brightness = ee_max(brightness - light_fade_rate, 0.0f);
                    fading_light->unk220.w = brightness;

                    if (brightness > 0.0f)
                    {
                        live_light_count++;
                    }
                    else if ((*light_slot) != 0)
                    {
                        (*light_slot)->func_slot10();
                        (*light_slot) = 0;
                    }
                }

                light_slot++;
            }
        }

        if (self->unk224 != 0)
        {
            request = self->unk220;
            request_count = 0;

            while (request != 0)
            {
                self->unk224->func_slot90(request->unk20, request->unk10, 0, 0, 0, 0, 0, 0, 0, 0, 0);

                if (request->unk21 != 0)
                {
                    Battle39D0B0Object3* light_list = self->unk240;

                    if (light_list != 0)
                    {
                        free_index = find_free_index(self);

                        if (free_index >= 0)
                        {
                            Battle39D0B0Object2* light = (Battle39D0B0Object2*)new (0) LibLight;

                            if (light != 0)
                            {
                                light_radius = self->unk26c;
                                self->unk240->unk00[free_index] = light;
                                light->func_slot20(request->unk10);
                                light->unk294 = 5;
                                light->unk28b = 2;

                                switch (light->unk28b)
                                {
                                case 0:
                                case 1:
                                    light->unk280 = light->unk268 / light->unk27c;
                                    break;
                                case 2:
                                    float range = light->unk268;
                                    float cutoff = light->unk27c;
                                    light->unk280 = range * range / (cutoff * cutoff);
                                    break;
                                }

                                FieldVec4A light_color = light->unk220 = self->unk250;
                                light->unk220.w = self->unk264;
                                light->unk268 = light_radius;

                                switch (light->unk28b)
                                {
                                case 0:
                                case 1:
                                    light->unk280 = light->unk268 / light->unk27c;
                                    break;
                                case 2:
                                    float range2 = light->unk268;
                                    float cutoff2 = light->unk27c;
                                    light->unk280 = range2 * range2 / (cutoff2 * cutoff2);
                                    break;
                                }

                                light->unk298 = 3;
                                light->unk289 = 1;
                                light->unk288 = 1;
                                light->unk28e = 1;
                                light->unk28d = 1;
                                light->unk27c = 2.5f * light_radius;

                                switch (light->unk28b)
                                {
                                case 0:
                                case 1:
                                    light->unk280 = light->unk268 / light->unk27c;
                                    break;
                                case 2:
                                    float range3 = light->unk268;
                                    float cutoff3 = light->unk27c;
                                    light->unk280 = range3 * range3 / (cutoff3 * cutoff3);
                                    break;
                                }

                                g_light_list->append_node(light, -1);
                            }
                        }
                    }
                }

                next = request->unk08;

                if (request != 0)
                {
                    request->func_slot08(1);
                }

                request = next;
                request_count++;
            }

            if (request_count > 0)
            {
                func_00121FE0(0);
                self->unk220 = 0;
            }
        }

        ((BattleModelObject*)((BattleModelObject*)self))->BattleModelObject::update();

        if (self->unk1dd != 0 && live_light_count <= 0 && self->unk22c <= 0 && has_emitter_particles((Battle3AD010Object4*)self->unk224) == 0 &&
            !has_live_particles((Battle3B5CC0Object7*)self->unkd0))
        {
            float idle_time = self->unk230 + D_1B6688;
            self->unk230 = idle_time;

            if (!(idle_time < 12.0f))
            {
                ((Battle39D0B0Object5*)self->unkd0)->func_slot0C();
            }
        }
    }
}

/** Fixed-capacity list of pointers, with vtable D_175380 in main data; its data comes before the vptr. */
class LibPointerList
{
public:
    s16 capacity;
    s16 count;
    void** items;

    /**
     * @brief Allocate room for a number of pointers.
     * @param size Capacity to allocate.
     */
    LibPointerList(s32 size);

    /** @brief Free the pointer array. */
    virtual ~LibPointerList()
    {
    delete[] items;
    }

    /**
     * @brief Append an item; a full list ignores it.
     * @param item Item to append.
     */
    virtual void append(void* item);

    /**
     * @brief Replace the pointer array with an empty one of a new capacity.
     * @param size Capacity to allocate; stays zero when allocation fails.
     */
    void reserve(s32 size)
    {
    delete[] items;
    items = new (0) void*[size];

    if (items)
    {
        capacity = size;
    }

    count = 0;
    }
};

/** Node of a scene's object list, with vtable D_175390 in main data. */
class LibClass175390 : public LibListSentinel
{
public:
    LibClass175390(void* owner, LibPointerList* items, s32 kind) : owner(owner), items(items), kind(kind)
    {
    }

    /** @brief Destroy the node. */
    virtual ~LibClass175390();

    void* owner;
    LibPointerList* items;
    s32 kind;
};

#pragma push
#pragma optimization_level 4
/** @brief Destroy the node. */
LibClass175390::~LibClass175390()
{
}
#pragma pop

struct Battle39D660Object3
{
    Battle39D660Object* unk00[1];
};

class Battle39D660Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

/** @brief Destroy the object and the lights that still shine. */
BattleRootParticleObject::~BattleRootParticleObject()
{
    if (unk240 != 0)
    {
        s32 light_capacity = this->light_capacity;

        for (s32 i = 0; i < light_capacity; i++)
        {
            Battle39D660Object* light = (unk240)->unk00[i];

            if (light != 0)
            {
                light->func_slot10();
                (unk240)->unk00[i] = 0;
            }
        }

        operator delete[](unk240);
        unk240 = 0;
        FlushCache(0);
    }
}

struct Battle39D770Object2
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x134];
    s32 unk220;
    s32 unk224;
    s32 unk228;
    s32 unk22c;
    s32 unk230;
    u8 unk234[0xC];
    Battle39D770Object* unk240;
    u8 unk244[0x1C];
    s32 unk260;
    u8 unk264[0xC];
    s8 unk270;
};

struct Battle39D770Object
{
    s32 unk00[1];
};

/**
 * @brief Create a particle effect with room for a number of particles.
 * @param self Particle effect to set up.
 * @param count Number of particles.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0039D770(Battle39D770Object2* self, s32 count)
{
    construct_battle_model_object(self);
    func_003B60D0((Battle3B60D0Object2*)self->unkd0);
    self->unk00 = (s32)D_16F5E0;
    self->unke8 = (s32)D_16F600;
    self->unk00 = (s32)D_16E720;
    self->unke8 = (s32)D_16E740;
    self->unk224 = 0;
    self->unk220 = 0;
    self->unk228 = 0;
    self->unk22c = 0;
    self->unk230 = 0;
    self->unk00 = (s32)D_16E6C0;
    self->unke8 = (s32)D_16E6E0;
    self->unk260 = count;
    self->unk270 = 1;
    self->unk240 = (Battle39D770Object*)operator new[](count * 4, 0);

    if (self->unk240 != 0)
    {
        s32 index = 0;

        while (index < count)
        {
            self->unk240->unk00[index] = 0;
            index++;
        }
    }

    return self;
}

struct Battle39D8F0Object2
{
    u8 unk00[0x220];
    Battle39D8F0Object* unk220;
    s32 unk224;
};

struct Battle39D8F0Object
{
    s32 unk00;
    s32 unk04;
    Battle39D8F0Object* unk08;
    u8 unk0c[0x4];
    FieldVec4A unk10;
    s8 unk20;
};

struct Battle39D8F0Object3
{
    FieldVec4A unk00;
};

/**
 * @brief Ask the root emitter for particles at a position. The next update emits them.
 * @param self Particle object to ask.
 * @param position Where the particles start.
 * @param count Number of particles.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void func_0039D8F0(Battle39D8F0Object2* self, Battle39D8F0Object3* position, s8 count)
{
    if (self->unk224 != 0)
    {
        Battle39D8F0Object* request = (Battle39D8F0Object*)operator new(0x30, 0);

        if (request != 0)
        {
            request->unk00 = (s32)D_15BE40;
            request->unk00 = (s32)D_15BE50;
            request->unk04 = 0;
            request->unk08 = 0;
            request->unk00 = (s32)D_16D678;
        }

        if (request != 0)
        {
            request->unk10 = position->unk00;
            request->unk20 = count;
            request->unk08 = self->unk220;
            self->unk220 = request;
        }
    }
}

struct Battle39D990Object4
{
    Battle39D990Object7* unk00;
    u8 unk04[0xCC];
    u8 unkd0[20];
    u8 unke4;
    u8 unke5[0xF8];
    u8 unk1dd;
    u8 unk1de[0x42];
    Battle39D990Object2* unk220;
    Battle39D990Object2* unk224;
    Battle39D990Object6* unk228;
    s32 unk22c;
    float unk230;
};

class Battle39D990Object6
{
public:
    virtual void func_slot08(s32 value0);

    Battle39D990Object3* unk04;
    Battle39D990Object6* unk08;
    u8 unk0c[0x4];
    u8 unk10[16];
    FieldVec4A unk20;
    float unk30;
    float unk34;
    float unk38;
    float unk3c;
    float unk40;
    float unk44;
    u8 unk48;
};

class Battle39D990Object2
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

    virtual void func_slot90(s32 value0, s32 value1, s32 value2, s32 value3, s32 value4, s32 value5, s32 value6, s32 value7, s32 value8, s32 value9,
                         s32 value10);

    u8 unk04[0x4];
    Battle39D990Object2* unk08;
    u8 unk0c[0x4];
    u8 unk10[16];
    u8 unk20;
    u8 unk21[0x24F];
    FieldVec4A unk270;
    u8 unk280[0x120];
    float unk3a0;
    float unk3a4;
};

struct Battle39D990Object3
{
    u8 unk00[0x8];
    Battle39D990Object6* unk08;
};

class Battle39D990Object7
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

    virtual void func_slot90(s32 value0, s32 value1, s32 value2, s32 value3, s32 value4, s32 value5, s32 value6);
};

class Battle39D990Object5
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

/**
 * @brief Emit the particles of all requests. Repeating requests emit at an interval until their time is over. The object removes itself after a short idle time
 * once it was told to end.
 */
void BattleRootParticle::update()
{
    Battle39D990Object4* self = (Battle39D990Object4*)this;

    if (has_missing_bits(g_battle->status->pause_flags, self->unke4))
    {
        return;
    }

    bool has_freed = false;
    Battle39D990Object6* repeating = self->unk228;

    while (repeating != 0)
    {
        Battle39D990Object6* next = repeating->unk08;
        repeating->unk44 += D_1B6688;

        if (!(repeating->unk44 < repeating->unk34))
        {
            repeating->unk44 = 0.0f;

            if (self->unk224 != 0)
            {
                FieldVec4A old_direction = self->unk224->unk270;
                self->unk224->unk270 = repeating->unk20;
                float start_speed = repeating->unk38;
                Battle39D990Object2* emitter = self->unk224;
                emitter->unk3a0 = start_speed;
                emitter->unk3a4 = start_speed;
                self->unk224->func_slot90(repeating->unk48, (s32)repeating->unk10, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                float old_speed = repeating->unk3c;
                Battle39D990Object2* emitter2 = self->unk224;
                emitter2->unk3a0 = old_speed;
                emitter2->unk3a4 = old_speed;
                self->unk224->unk270 = old_direction;
            }
        }

        repeating->unk40 += D_1B6688;

        if (!(repeating->unk40 < repeating->unk30))
        {
            Battle39D990Object3* previous = repeating->unk04;

            if (previous != 0)
            {
                previous->unk08 = next;
            }
            else
            {
                self->unk228 = next;
            }

            if (next != 0)
            {
                next->unk04 = previous;
            }

            if (repeating != 0)
            {
                repeating->func_slot08(1);
            }

            has_freed = true;
        }

        repeating = next;
    }

    if (self->unk224 != 0)
    {
        Battle39D990Object2* request = self->unk220;

        while (request != 0)
        {
            self->unk224->func_slot90(request->unk20, (s32)request->unk10, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            Battle39D990Object2* next = request->unk08;

            if (request != 0)
            {
                request->func_slot08(1);
            }

            has_freed = true;
            request = next;
        }

        self->unk220 = 0;
    }

    if (has_freed)
    {
        func_00121FE0(0);
    }

    ((BattleModelObject*)((BattleModelObject*)self))->BattleModelObject::update();

    if (self->unk1dd != 0 && self->unk22c <= 0 && has_emitter_particles((Battle3AD010Object4*)self->unk224) == 0 &&
        !has_live_particles((Battle3B5CC0Object7*)self->unkd0))
    {
        float idle_time = self->unk230 + D_1B6688;
        self->unk230 = idle_time;

        if (!(idle_time < 12.0f))
        {
            ((Battle39D990Object5*)self->unkd0)->func_slot0C();
        }
    }
}

struct Battle39DC60Object
{
    s32 unk00;
};

/**
 * @brief Destroy a repeating particle request.
 * @param self Request to destroy.
 * @param flags Positive to also free the memory.
 * @return The request.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0039DC60(Battle39DC60Object* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16D668;

        if (self != 0)
        {
            self->unk00 = (s32)D_15BE50;

            if (self != 0)
            {
                self->unk00 = (s32)D_15BE40;
            }
        }

        if (flags > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle39DCD0Object
{
    u8 unk00[0x50];
    LibScene* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x1B4];
    s32 unk224;
};

/**
 * @brief Load the model of a particle object and find its root emitter. The object itself stays at the origin.
 * @param self Particle object to load.
 * @param model_data Model file.
 * @param shape_data Shape file, or null.
 * @param binds_shape Passed on to the loader.
 * @return One, or zero when the model could not be loaded.
 */
s32 load_root_particle(Battle39DCD0Object* self, void* model_data, s32 shape_data, s32 binds_shape)
{
    if (!(load_model_effect((Battle3B3C00Object2*)self, model_data, shape_data, binds_shape) & 0xFF))
    {
        return 0;
    }

    FieldVec4A origin;
    clear_vector((LibVector4*)&origin);
    origin.w = 1.0f;
    self->unk60 = origin;
    self->unk224 = (s32)(self->unk50)->func_00473040((char*)D_3E4B60);
    return 1;
}

struct Battle39DD40Object3
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x134];
    Battle39DD40Object* unk220;
    u8 unk224[0x4];
    Battle39DD40Object2* unk228;
};

class Battle39DD40Object
{
public:
    virtual void func_slot08(s32 value0);

    u8 unk04[0x4];
    Battle39DD40Object* unk08;
};

class Battle39DD40Object2
{
public:
    virtual void func_slot08(s32 value0);

    u8 unk04[0x4];
    Battle39DD40Object2* unk08;
};

/** @brief Destroy the particle object with all its requests. */
BattleRootParticle::~BattleRootParticle()
{
    Battle39DD40Object3* self = (Battle39DD40Object3*)this;
    bool has_freed = false;

    for (Battle39DD40Object* request = self->unk220; request != 0;)
    {
        has_freed = true;
        Battle39DD40Object* next = request->unk08;

        if (request != 0)
        {
            request->func_slot08(1);
        }

        request = next;
    }

    self->unk220 = 0;

    for (Battle39DD40Object2* request = self->unk228; request != 0;)
    {
        has_freed = true;
        Battle39DD40Object2* next = request->unk08;

        if (request != 0)
        {
            request->func_slot08(1);
        }

        request = next;
    }

    self->unk228 = 0;

    if (has_freed)
    {
        FlushCache(0);
    }
}

struct Battle39DE90Object
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x134];
    s32 unk220;
    s32 unk224;
    s32 unk228;
    s32 unk22c;
    s32 unk230;
};

/**
 * @brief Create a particle effect without an emitter.
 * @param self Particle effect to set up.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0039DE90(Battle39DE90Object* self)
{
    construct_battle_model_object(self);
    func_003B60D0((Battle3B60D0Object2*)self->unkd0);
    self->unk00 = (s32)D_16F5E0;
    self->unke8 = (s32)D_16F600;
    self->unk00 = (s32)D_16E720;
    self->unke8 = (s32)D_16E740;
    self->unk224 = 0;
    self->unk220 = 0;
    self->unk228 = 0;
    self->unk22c = 0;
    self->unk230 = 0;
    return self;
}
