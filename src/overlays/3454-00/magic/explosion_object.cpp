#include "overlays/3454-00/magic/explosion_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_packets.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/multi_wave_object.h"
#include "overlays/3454-00/effects/ring_object.h"
#include "overlays/3454-00/effects/sphere_object.h"
#include "overlays/3454-00/interface/camera_motion.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/interface/screen_mask.h"

struct BattlePartSet;

struct Battle38F8C0Object;
struct Battle38FA60Object2;
extern const u8 D_3E41A8[];

u32 func_473040(u32 value, const void* data);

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
void fade_out_explosion(BattleExplosionEffect* self)
{
    stop_effect_emitters(&self->pool);
    Battle38F8C0Object* emitter_node = (Battle38F8C0Object*)self->emitter_node;

    if (emitter_node != 0)
    {
        emitter_node->unk3ec = 0;
    }

    if (self->fade_timer == 0.0f)
    {
        ((BattleEffectOwner*)&self->pool)->BattleEffectOwner::fade_out();
        ((BattleModelObject*)self)->set_model_render_mode(2);

        if (self->state <= 5)
        {
            self->state = 6;
        }
    }

    self->fade_timer += g_frame_ticks;
    float opacity = 1.0f - 0.035714287f * self->fade_timer;
    opacity = ee_max(opacity, 0.0f);
    void* model = (void*)(s32)self->model;
    Battle38F8C0Object2* node = (Battle38F8C0Object2*)lib_find_renderable_entry((LibEntryManager*)model, 0);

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
        self->advances_motion = 0;
        self->state = 7;
    }

    self->is_cut_short = 1;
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
    BattleWaveMotion unk970;
    BattleWaveMotion unk9b0;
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
    BattleWaveMotion unk970;
    BattleWaveMotion unk9b0;
};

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
    ((BattleCamera*)flashes)->start_battle_camera_shake((make_scale(&size, scale)), (FieldVec4A*)((void*)place), value, value2);
}

/**
 * @brief Run the explosion. The camera shakes and the fire burns the targets, a wave of light closes in, a second one bursts out with a white flash, and rings
 * spread over the ground while the blast hits.
 */
void BattleExplosionEffect::update()
{
    BattleExplosionEffect* self = (BattleExplosionEffect*)this;

    if (has_missing_bits(g_battle->status->pause_flags, self->effect_pause_mask))
    {
        return;
    }

    ((BattleEffect*)self)->BattleEffect::update();
    float time = self->timer;

    switch (self->state)
    {
    case 0:
        if (time >= 34.0f)
        {
            self->is_burning = 1;
            self->state = 1;
            self->hit_interval = 40.0f;
            FieldVec4A place = self->position;
            add_flash(g_battle->app->camera, &place, 3.5f, 255.0f, 0.0f);
        }

        break;
    case 1:
        if (self->is_cut_short == 0)
        {
            FieldVec4A place = self->position;
            test_effect_hit((BattleEffectOwner*)&self->pool, &place, 0xF, 4);
        }

        if (time >= 271.0f)
        {
            self->is_burning = 0;
            self->state = 2;
        }

        break;
    case 2:
        if (self->is_cut_short == 0)
        {
            void* ring_memory = new (0) BattleShockWaveModel;

            Battle38FB60Object2* ring = (Battle38FB60Object2*)ring_memory;

            if (ring != 0)
            {
                ring->unk96c = 0x24;
                FieldVec4A place = self->position;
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
                BattleWaveMotion* first = &ring->unk970;
                first->set(speed, force, -500.0f, -300.0f);
                bool started;
                BattleWaveMotion* second = &ring->unk9b0;
                second->set(speed, force, 0.0f, 0.0f);

                started = false;

                if (ring->func_slot108() != 0)
                {
                    s32 slot = g_battle->app->effects->add(ring, 0, 2);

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
                    FlushCache(0);
                }
            }
        }

        self->state = 3;
        break;
    case 3:
        if (time >= 289.0f)
        {
            if (self->is_cut_short == 0)
            {
                void* ring_memory = new (0) BattleShockWaveModel;

                Battle38FB60Object5* ring = (Battle38FB60Object5*)ring_memory;

                if (ring != 0)
                {
                    ring->unk96c = 0x24;
                    FieldVec4A place = self->position;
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
                    BattleWaveMotion* first = &ring->unk970;
                    first->set(speed, force, -335.0f, -235.0f);
                    FieldVec4A none;
                    clear_vector((LibVector4*)&none);
                    BattleWaveMotion* second = &ring->unk9b0;
                    second->set(none, none, 0.0f, 0.0f);

                    bool started = false;

                    if (ring->func_slot108() != 0)
                    {
                        s32 slot = g_battle->app->effects->add(ring, 0, 2);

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
                        FlushCache(0);
                    }
                }

                BattleScreenFade* flash = new (0) BattleScreenFade();

                if (flash != 0)
                {
                    BattleScreenFadeSettings fade_settings;
                    fade_settings.blend_mode = 2;
                    fade_settings.start_color = 0;
                    fade_settings.end_color = 0x68FFFFFF;
                    bool started = false;
                    fade_settings.start_delay = 0;
                    fade_settings.fade_in_time = 2.0f;
                    fade_settings.end_delay = 0;
                    fade_settings.fade_out_time = 60.0f;
                    fade_settings.skips_fade_in = 0;
                    fade_settings.hold_time = 10.0f;

                    if (flash->start(&fade_settings, 0xFFEE6B, 3) != 0)
                    {
                        BattleEffectManager* tasks = g_battle->app->effects;
                        tasks->inserts_first = 1;
                        s32 slot = g_battle->app->effects->add(flash, 0, 2);

                        if (slot >= 0)
                        {
                            self->flash_slot = slot;
                            started = true;
                            self->flash_pool = 2;
                        }

                        g_battle->app->effects->inserts_first = 0;
                    }

                    if (!started)
                    {
                        delete flash;

                        flash = 0;
                        FlushCache(0);
                    }
                }

                self->flash = flash;
            }

            self->state = 4;
            FieldVec4A place = self->position;
            BattleState* battle = g_battle;
            add_flash(battle->app->camera, &place, 15.0f, 202.0f, 0.92f);
        }

        break;
    case 4:
        if (308.0f <= time)
        {
            if (self->is_cut_short == 0)
            {
                void* grid_memory = operator new(0xA60, 0);

                if (grid_memory != 0)
                {
                    grid_memory = (void*)(s32)func_003A1AD0((BattleEffectBody*)grid_memory);
                }

                BattleMultiWaveModel* grid = (BattleMultiWaveModel*)grid_memory;

                if (grid != 0)
                {
                    grid->segment_count = 0x24;
                    bool started = false;

                    if (grid->allocate_waves(4) != 0)
                    {
                        grid->blend_mode = 1;
                        set_shared_texture((Battle39B040Object2*)grid, 0x2C, 1);
                        FieldVec4A place = self->position;
                        place.y = -30.0f;
                        grid->set_translation_vector((const LibVector4*)&place);
                        grid->end_mode = 0;
                        grid->end_limit = 0.0f;

                        if (grid->owner_slot08())
                        {
                            s32 slot = g_battle->app->effects->add(grid, 0, 2);

                            if (slot >= 0)
                            {
                                started = true;
                                grid->pool = 2;
                                grid->slot = slot;
                            }
                        }
                    }

                    if (!started)
                    {
                        grid->destroy();
                        grid = 0;
                        FlushCache(0);
                    }
                }

                self->ground_rings = (void*)grid;
            }

            self->state = 5;
            self->ring_timer = 15.0f;
            self->hit_interval = 30.0f;
        }

        break;
    case 5:
        if (self->is_cut_short == 0)
        {
            self->hit_count = 0;

            for (s32 actor_index = 0; actor_index < 11; actor_index++)
            {
                self->hit_actors[actor_index] = 0;
            }

            self->is_inner_hit = 1;
            FieldVec4A place = self->position;
            test_effect_hit((BattleEffectOwner*)&self->pool, &place, 0xF, 8);
            self->is_inner_hit = 0;
            test_effect_hit((BattleEffectOwner*)&self->pool, &place, 0xF, 0x10);
            self->ring_timer += g_frame_ticks;

            if (self->ring_timer >= 15.0f)
            {
                self->ring_timer -= 15.0f;
                BattleMultiWaveModel* grid = (BattleMultiWaveModel*)self->ground_rings;

                if (grid != 0)
                {
                    s32 index = grid->find_free_wave();

                    if (index >= 0)
                    {
                        (s32) grid->reset_wave(index);
                        BattleWaveRing* inner = grid->reset_wave_ring(index);
                        BattleWaveRing* outer = inner;
                        outer++;
                        inner->alpha_speed = -500.0f;
                        inner->alpha_acceleration = -300.0f;
                        inner->radius = 1300.0f;
                        inner->color = 0x60808080;
                        outer->alpha_speed = -500.0f;
                        outer->alpha_acceleration = -300.0f;
                        outer->radius = 700.0f;
                        outer->color = 0x60808080;
                        FieldVec4A speed;
                        FieldVec4A force;
                        clear_vector((LibVector4*)&speed);
                        clear_vector((LibVector4*)&force);
                        speed.x = speed.y = 3000.0f;
                        force.x = force.y = 5000.0f;
                        inner->velocity = speed;
                        inner->acceleration = force;
                        outer->velocity = speed;
                        force.x = force.y = 2200.0f;
                        outer->acceleration = force;
                        grid->start_wave(index);
                    }

                    index = grid->find_free_wave();

                    if (index >= 0)
                    {
                        (s32) grid->reset_wave(index);
                        BattleWaveRing* inner = grid->reset_wave_ring(index);
                        BattleWaveRing* outer = inner;
                        outer++;
                        inner->alpha_speed = -500.0f;
                        inner->alpha_acceleration = -300.0f;
                        inner->radius = 1200.0f;
                        inner->height = 400.0f;
                        inner->color = 0x60808080;
                        outer->alpha_speed = -500.0f;
                        outer->alpha_acceleration = -300.0f;
                        outer->radius = 900.0f;
                        outer->height = -200.0f;
                        FieldVec4A speed;
                        FieldVec4A force;
                        clear_vector((LibVector4*)&speed);
                        clear_vector((LibVector4*)&force);
                        speed.x = speed.y = 3000.0f;
                        speed.z = -2000.0f;
                        force.x = force.y = 5000.0f;
                        inner->velocity = speed;
                        inner->acceleration = force;
                        speed.z = 0.0f;
                        outer->velocity = speed;
                        force.x = force.y = 2200.0f;
                        outer->acceleration = force;
                        grid->start_wave(index);
                    }
                }
            }
        }

        if (450.0f <= time)
        {
            self->state = 6;
        }

        break;
    case 6:
        if (battle_part_is_finished((BattlePartSet*)&self->part_set))
        {
            BattleMultiWaveModel* grid = (BattleMultiWaveModel*)self->ground_rings;

            if (grid != 0)
            {
                grid->ends_when_idle = 1;
                self->ground_rings = 0;
            }

            self->state = 7;
        }

        break;
    case 7:
        if (!((BattleEffectOwner*)&self->pool)->has_live_particles())
        {
            self->is_finished = 1;
        }

        break;
    }

    self->timer += g_frame_ticks;

    if (self->flash != 0 && self->flash->is_finished != 0)
    {
        g_battle->app->effects->remove(self->flash_pool, self->flash_slot);
        self->flash = 0;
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
        g_battle->app->effects->remove(flash_pool, flash_slot);
        flash = 0;
    }
}
