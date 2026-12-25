#include "overlays/3454-00/magic/explosion_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/multi_wave_object.h"
#include "overlays/3454-00/effects/ring_object.h"
#include "overlays/3454-00/effects/sphere_object.h"
#include "overlays/3454-00/interface/camera_motion.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/interface/screen_mask.h"

struct BattlePartSet;

struct Battle24FE90Object;
struct Battle24FFF0Object;
struct Battle270480Object4;
struct Battle38F8C0Object;
struct Battle38FA60Object2;
class Battle38FB60Object8;
class Battle38FB60Object9;
struct Battle3B5870Object;

extern const u8 D_3E41A8[];

u32 func_473040(u32 value, const void* data);

struct Battle38F8C0Object3
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0x97];
    s8 unkeb;
    u8 unkec[0x1A4];
    u8 unk290[212];
    float unk364;
    u8 unk368[0x4];
    u8 unk36c;
    u8 unk36d[0x127];
    Battle38F8C0Object* unk494;
    u8 unk498[0xE];
    s8 unk4a6;
};

struct Battle38F8C0Object
{
    u8 unk00[0x3EC];
    s32 unk3ec;
};

class Battle38F8C0Object2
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

    u8 unk04[0x56C];
    FieldVec4A unk570;
};

/**
 * @brief Stop the particles and the sounds and fade every node of the model out over 28 ticks. The effect skips to its last steps.
 * @param self Effect to work on.
 */
void fade_out_explosion(Battle38F8C0Object3* self)
{
    stop_effect_emitters(self->unk290);
    Battle38F8C0Object* emitter_node = self->unk494;

    if (emitter_node != 0)
    {
        emitter_node->unk3ec = 0;
    }

    if (self->unk364 == 0.0f)
    {
        ((BattleEffectOwner*)self->unk290)->BattleEffectOwner::fade_out();
        set_model_render_mode((Battle270480Object4*)self, 2);

        if (self->unk36c <= 5)
        {
            self->unk36c = 6;
        }
    }

    self->unk364 += g_frame_ticks;
    float opacity = 1.0f - 0.035714287f * self->unk364;
    opacity = ee_max(opacity, 0.0f);
    void* model = (void*)self->unk50;
    Battle38F8C0Object2* node = (Battle38F8C0Object2*)func_00473940(model, 0);

    while (node != 0)
    {
        FieldVec4A color = node->unk570;
        color.w *= opacity;
        node->unk570 = color;
        node->func_slot8C();
        node = (Battle38F8C0Object2*)lib_find_next_renderable_entry((LibEntryManager*)model, node);
    }

    if (opacity <= 0.0f)
    {
        self->unkeb = 0;
        self->unk36c = 7;
    }

    self->unk4a6 = 1;
}

/** @brief Find the node of the fifth emitter in the model; the fade out changes it. */
void BattleExplosionEffect::on_model_created()
{
    emitter_node = func_473040((u32)model, D_3E41A8);
}

struct Battle38FA60Object
{
    u8 unk00[0x338];
    void* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x34];
    float unk394;
    u8 unk398[0xC8];
    Battle38FA60Object2* unk460[16];
    s32 unk4a0;
    u8 unk4a4;
    u8 unk4a5;
};

struct Battle38FA60Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x628];
    float unk698;
};

/**
 * @brief Apply the spell to an actor. The fire before the blast has half the power. The blast has full power in its inner area and three quarters of it in the
 * outer area, for actors that the inner area did not reach.
 * @param self Effect to work on.
 * @param hit_shape Shape that touched the actor.
 * @param hit_object Not used.
 * @param target Actor that was touched.
 */
void hit_actor_with_explosion(Battle38FA60Object* self, void* hit_shape, s32 hit_object, Battle38FA60Object2* target)
{
    s32 power;

    if (self->unk4a5 != 0)
    {
        power = 0x80;
    }
    else if (self->unk4a4 != 0)
    {
        power = 0x100;
        self->unk460[self->unk4a0] = target;
        self->unk4a0++;
    }
    else
    {
        s32 hit_count = self->unk4a0;

        for (s32 index = 0; index < self->unk4a0; index++)
        {
            if (self->unk460[index] == target)
            {
                return;
            }
        }

        power = 0xC0;
    }

    s32 amount = (s32)(self->unk394 * power);
    FieldVec4A hit_position = target->unk60;
    hit_position.y -= 0.4f * target->unk698;
    battle_apply_attack_hit(self->unk338, target, &hit_position, self->unk358, self->unk35c, hit_shape, amount, 0, 0);
}

struct Battle38FB60Object15
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x180];
    u8 unk1f0[160];
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0xAB];
    float unk350;
    u8 unk354[0x14];
    float unk368;
    u8 unk36c;
    u8 unk36d[0x30];
    s8 unk39d;
    u8 unk39e[0xC2];
    s32 unk460[11];
    Battle38FB60Object8* unk48c;
    s16 unk490;
    s16 unk492;
    u8 unk494[0x4];
    Battle38FB60Object9* unk498;
    float unk49c;
    s32 unk4a0;
    s8 unk4a4;
    s8 unk4a5;
    u8 unk4a6;
};

struct Battle38FB60Motion
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    u8 unk20[0x10];
    float unk30;
    float unk34;
};

struct Battle38FB60Ring
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    u8 unk20[0x10];
    float unk30;
    float unk34;
    float unk38;
    float unk3c;
    u8 unk40[0x4];
    u32 unk44;
    u8 unk48[0x8];
};

class Battle38FB60Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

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

    virtual void func_slot100();

    virtual void func_slot104();

    virtual s32 func_slot108();

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    s32 unk828;
    s32 unk82c;
    u8 unk830[0x13C];
    s8 unk96c;
    u8 unk96d[0x3];
    Battle38FB60Motion unk970;
    Battle38FB60Motion unk9b0;
};

class Battle38FB60Object5
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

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

    virtual void func_slot100();

    virtual void func_slot104();

    virtual s32 func_slot108();

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    s32 unk828;
    float unk82c;
    u8 unk830[0x13C];
    s8 unk96c;
    u8 unk96d[0x3];
    Battle38FB60Motion unk970;
    Battle38FB60Motion unk9b0;
};

struct Battle38FB60Object8Bits126
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

class Battle38FB60Object8
{
public:
    virtual void func_slot08(s32 value0);

    u8 unk04[0x122];
    union
    {
    u8 unk126;
    Battle38FB60Object8Bits126 unk126_bits;
    };
};

struct Battle38FB60Object16
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s8 unk0c;
    u8 unk0d[0x3];
    s32 unk10;
    float unk14;
    float unk18;
    float unk1c;
    s32 unk20;
    u8 unk24[0xC];
};

class Battle38FB60Object9
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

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

    virtual void func_slot100();

    virtual void func_slot104();

    virtual s32 func_slot108();

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    s32 unk828;
    s32 unk82c;
    u8 unk830[0x108];
    s32 unk938;
    u8 unk93c[0x118];
    s8 unka54;
    u8 unka55[0x1];
    s8 unka56;
};

void* func_0024FFF0(Battle24FFF0Object* self);

static inline void set_speed_and_force(Battle38FB60Motion* motion, const FieldVec4A* start, const FieldVec4A* force, float speed, float pull)
{
    motion->unk00 = *start;
    vu0_scale_xyz(&motion->unk10, force, 0.5f);
    motion->unk30 = speed;
    motion->unk34 = pull;
    motion->unk34 *= 0.5f;
}

static inline FieldVec4A* make_scale(FieldVec4A* out, float scale)
{
    out->x = scale;
    out->y = scale;
    out->z = scale;
    out->w = 1.0f;
    return out;
}

static inline void add_flash(void* flashes, const FieldVec4A* place, float scale, float value, float value2)
{
    FieldVec4A size;
    start_battle_camera_shake((BattleCamera*)flashes, (Battle249480Object2*)(make_scale(&size, scale)), (Battle249480Object3*)((void*)place), value, value2);
}

/**
 * @brief Run the explosion. The camera shakes and the fire burns the targets, a wave of light closes in, a second one bursts out with a white flash, and rings
 * spread over the ground while the blast hits.
 */
void BattleExplosionEffect::update()
{
    Battle38FB60Object15* self = (Battle38FB60Object15*)this;

    if (has_missing_bits(g_battle->status->pause_flags, self->unk2a4))
    {
        return;
    }

    func_003B2750((Battle3B2750Object11*)self);
    float time = self->unk368;

    switch (self->unk36c)
    {
    case 0:
        if (time >= 34.0f)
        {
            self->unk4a5 = 1;
            self->unk36c = 1;
            self->unk350 = 40.0f;
            FieldVec4A place = self->unk60;
            add_flash(g_battle->app->camera, &place, 3.5f, 255.0f, 0.0f);
        }

        break;
    case 1:
        if (self->unk4a6 == 0)
        {
            FieldVec4A place = self->unk60;
            test_effect_hit((Battle3B5870Object*)self->unk290, &place, 0xF, 4);
        }

        if (time >= 271.0f)
        {
            self->unk4a5 = 0;
            self->unk36c = 2;
        }

        break;
    case 2:
        if (self->unk4a6 == 0)
        {
            void* ring_memory = (void*)func_00100AC0(0xAC0, 0);

            if (ring_memory != 0)
            {
                ring_memory = (void*)(s32)func_003977D0((Battle3977D0Object*)ring_memory);
            }

            Battle38FB60Object2* ring = (Battle38FB60Object2*)ring_memory;

            if (ring != 0)
            {
                ring->unk96c = 0x24;
                FieldVec4A place = self->unk60;
                place.y -= 100.0f;
                ring->func_slot20(&place);
                set_ring_shape((Battle3AE210Object*)ring, 0x70FFFFFF, 0, 1200.0f, 700.0f, 0.0f);
                ring->unk828 = 0;
                ring->unk82c = 0;
                FieldVec4A speed;
                clear_vector((LibVector4*)&speed);
                speed.x = speed.y = -2800.0f;
                FieldVec4A force;
                clear_vector((LibVector4*)&force);
                force.x = force.y = -3200.0f;
                Battle38FB60Motion* first = &ring->unk970;
                set_speed_and_force(first, &speed, &force, -500.0f, -300.0f);
                bool started;
                Battle38FB60Motion* second = &ring->unk9b0;
                set_speed_and_force(second, &speed, &force, 0.0f, 0.0f);

                started = false;

                if (ring->func_slot108() != 0)
                {
                    s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, ring, 0, 2);

                    if (slot >= 0)
                    {
                        started = true;
                        ring->unk820 = 2;
                        ring->unk824 = slot;
                    }
                }

                if (!started)
                {
                    ring->func_slot10();
                    func_00121FE0(0);
                }
            }
        }

        self->unk36c = 3;
        break;
    case 3:
        if (time >= 289.0f)
        {
            if (self->unk4a6 == 0)
            {
                void* ring_memory = (void*)func_00100AC0(0xAC0, 0);

                if (ring_memory != 0)
                {
                    ring_memory = (void*)(s32)func_003977D0((Battle3977D0Object*)ring_memory);
                }

                Battle38FB60Object5* ring = (Battle38FB60Object5*)ring_memory;

                if (ring != 0)
                {
                    ring->unk96c = 0x24;
                    FieldVec4A place = self->unk60;
                    place.y -= 100.0f;
                    ring->func_slot20(&place);
                    set_ring_shape((Battle3AE210Object*)ring, 0x70FFFFFF, 0, 200.0f, 0.0f, 0.0f);
                    ring->unk828 = 0;
                    ring->unk82c = 0.0f;
                    FieldVec4A speed;
                    FieldVec4A force;
                    clear_vector((LibVector4*)&force);
                    clear_vector((LibVector4*)&speed);
                    speed.x = speed.y = 5000.0f;
                    force.x = force.y = 8000.0f;
                    Battle38FB60Motion* first = &ring->unk970;
                    set_speed_and_force(first, &speed, &force, -335.0f, -235.0f);
                    FieldVec4A none;
                    clear_vector((LibVector4*)&none);
                    Battle38FB60Motion* second = &ring->unk9b0;
                    set_speed_and_force(second, &none, &none, 0.0f, 0.0f);

                    bool started = false;

                    if (ring->func_slot108() != 0)
                    {
                        s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, ring, 0, 2);

                        if (slot >= 0)
                        {
                            started = true;
                            ring->unk820 = 2;
                            ring->unk824 = slot;
                        }
                    }

                    if (!started)
                    {
                        ring->func_slot10();
                        func_00121FE0(0);
                    }
                }

                void* flash_memory = (void*)func_00100AC0(0x130, 0);

                if (flash_memory != 0)
                {
                    flash_memory = (void*)(s32)func_0024FFF0((Battle24FFF0Object*)flash_memory);
                }

                Battle38FB60Object8* flash = (Battle38FB60Object8*)flash_memory;

                if (flash != 0)
                {
                    Battle38FB60Object16 fade_settings;
                    fade_settings.unk00 = 2;
                    fade_settings.unk04 = 0;
                    fade_settings.unk08 = 0x68FFFFFF;
                    bool started = false;
                    fade_settings.unk10 = 0;
                    fade_settings.unk14 = 2.0f;
                    fade_settings.unk20 = 0;
                    fade_settings.unk18 = 60.0f;
                    fade_settings.unk0c = 0;
                    fade_settings.unk1c = 10.0f;

                    if (set_up_screen_fade((Battle24FE90Object*)flash, &fade_settings, 0xFFEE6B, 3) != 0)
                    {
                        BattleEffectManager* tasks = g_battle->app->effects;
                        tasks->inserts_first = 1;
                        s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, flash, 0, 2);

                        if (slot >= 0)
                        {
                            self->unk490 = slot;
                            started = true;
                            self->unk492 = 2;
                        }

                        g_battle->app->effects->inserts_first = 0;
                    }

                    if (!started)
                    {
                        if (flash != 0)
                        {
                            flash->func_slot08(1);
                        }

                        flash = 0;
                        func_00121FE0(0);
                    }
                }

                self->unk48c = flash;
            }

            self->unk36c = 4;
            FieldVec4A place = self->unk60;
            BattleState* battle = g_battle;
            add_flash(battle->app->camera, &place, 15.0f, 202.0f, 0.92f);
        }

        break;
    case 4:
        if (308.0f <= time)
        {
            if (self->unk4a6 == 0)
            {
                void* grid_memory = (void*)func_00100AC0(0xA60, 0);

                if (grid_memory != 0)
                {
                    grid_memory = (void*)(s32)func_003A1AD0((BattleEffectBody*)grid_memory);
                }

                Battle38FB60Object9* grid = (Battle38FB60Object9*)grid_memory;

                if (grid != 0)
                {
                    grid->unka54 = 0x24;
                    bool started = false;

                    if (allocate_waves((Battle3A16D0Object3*)grid, 4) != 0)
                    {
                        grid->unk938 = 1;
                        set_shared_texture((Battle39B040Object2*)grid, 0x2C, 1);
                        FieldVec4A place = self->unk60;
                        place.y = -30.0f;
                        grid->func_slot20(&place);
                        grid->unk828 = 0;
                        grid->unk82c = 0;

                        if (grid->func_slot108() != 0)
                        {
                            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, grid, 0, 2);

                            if (slot >= 0)
                            {
                                started = true;
                                grid->unk820 = 2;
                                grid->unk824 = slot;
                            }
                        }
                    }

                    if (!started)
                    {
                        grid->func_slot10();
                        grid = 0;
                        func_00121FE0(0);
                    }
                }

                self->unk498 = grid;
            }

            self->unk36c = 5;
            self->unk49c = 15.0f;
            self->unk350 = 30.0f;
        }

        break;
    case 5:
        if (self->unk4a6 == 0)
        {
            self->unk4a0 = 0;

            for (s32 actor_index = 0; actor_index < 11; actor_index++)
            {
                self->unk460[actor_index] = 0;
            }

            self->unk4a4 = 1;
            FieldVec4A place = self->unk60;
            test_effect_hit((Battle3B5870Object*)self->unk290, &place, 0xF, 8);
            self->unk4a4 = 0;
            test_effect_hit((Battle3B5870Object*)self->unk290, &place, 0xF, 0x10);
            self->unk49c += D_1B6688;

            if (self->unk49c >= 15.0f)
            {
                self->unk49c -= 15.0f;
                Battle38FB60Object9* grid = self->unk498;

                if (grid != 0)
                {
                    s32 index = find_free_wave((Battle39FF00Object2*)grid);

                    if (index >= 0)
                    {
                        (s32) reset_wave((Battle39FE30Object2*)grid, index);
                        Battle38FB60Ring* inner = (Battle38FB60Ring*)(s32)reset_wave_ring((Battle39FE80Object2*)grid, index);
                        Battle38FB60Ring* outer = inner;
                        outer++;
                        inner->unk30 = -500.0f;
                        inner->unk34 = -300.0f;
                        inner->unk38 = 1300.0f;
                        inner->unk44 = 0x60808080;
                        outer->unk30 = -500.0f;
                        outer->unk34 = -300.0f;
                        outer->unk38 = 700.0f;
                        outer->unk44 = 0x60808080;
                        FieldVec4A speed;
                        FieldVec4A force;
                        clear_vector((LibVector4*)&speed);
                        clear_vector((LibVector4*)&force);
                        speed.x = speed.y = 3000.0f;
                        force.x = force.y = 5000.0f;
                        inner->unk00 = speed;
                        inner->unk10 = force;
                        outer->unk00 = speed;
                        force.x = force.y = 2200.0f;
                        outer->unk10 = force;
                        start_wave((Battle39FF50Object3*)grid, index);
                    }

                    index = find_free_wave((Battle39FF00Object2*)grid);

                    if (index >= 0)
                    {
                        (s32) reset_wave((Battle39FE30Object2*)grid, index);
                        Battle38FB60Ring* inner = (Battle38FB60Ring*)(s32)reset_wave_ring((Battle39FE80Object2*)grid, index);
                        Battle38FB60Ring* outer = inner;
                        outer++;
                        inner->unk30 = -500.0f;
                        inner->unk34 = -300.0f;
                        inner->unk38 = 1200.0f;
                        inner->unk3c = 400.0f;
                        inner->unk44 = 0x60808080;
                        outer->unk30 = -500.0f;
                        outer->unk34 = -300.0f;
                        outer->unk38 = 900.0f;
                        outer->unk3c = -200.0f;
                        FieldVec4A speed;
                        FieldVec4A force;
                        clear_vector((LibVector4*)&speed);
                        clear_vector((LibVector4*)&force);
                        speed.x = speed.y = 3000.0f;
                        speed.z = -2000.0f;
                        force.x = force.y = 5000.0f;
                        inner->unk00 = speed;
                        inner->unk10 = force;
                        speed.z = 0.0f;
                        outer->unk00 = speed;
                        force.x = force.y = 2200.0f;
                        outer->unk10 = force;
                        start_wave((Battle39FF50Object3*)grid, index);
                    }
                }
            }
        }

        if (450.0f <= time)
        {
            self->unk36c = 6;
        }

        break;
    case 6:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            Battle38FB60Object9* grid = self->unk498;

            if (grid != 0)
            {
                grid->unka56 = 1;
                self->unk498 = 0;
            }

            self->unk36c = 7;
        }

        break;
    case 7:
        if (!has_live_particles((Battle3B5CC0Object7*)self->unk290))
        {
            self->unk39d = 1;
        }

        break;
    }

    self->unk368 += D_1B6688;

    if (self->unk48c != 0 && self->unk48c->unk126_bits.bit2 != 0)
    {
        battle_remove_effect((Battle2440D0Object3*)g_battle->app->effects, self->unk492, self->unk490);
        self->unk48c = 0;
    }
}

// TODO: the listed objects made in this file only match with an inline depth of 6; I haven't worked out what the original did.
#pragma inline_depth(6)

void fade_out_acid_rain(void* object);

struct WordNonzeroOwnertext_003906F0
{
    u8 unk00[0x14];
    u32 unk14;
};

struct FieldArgumentStore12
{
    u32 unk00;
    u32 unk04;
    u8 unk08;
    u8 pad09[3];
    void* unk0c;
};

struct AllocationOwner00394B70
{
    u8 unk00[0x30];
    void* allocation;
    u8 unk34[0x10];
    void* vtable;
};

struct Battle3906F0ObjectBase
{
    u8 unk00[0x18];
};

class Battle3906F0Object : public Battle3906F0ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

/** @brief Let go of the rings on the ground and take a white flash that is still running off the screen. */
BattleExplosionEffect::~BattleExplosionEffect()
{
    void* value498 = ground_rings;

    if (value498 != 0)
    {
        ((Battle3906F0Object*)((u8*)value498 + 0x820))->func_slot0C();
    }

    if (flash != 0)
    {
        battle_remove_effect((Battle2440D0Object3*)g_battle->app->effects, flash_pool, flash_slot);
        flash = 0;
    }
}
