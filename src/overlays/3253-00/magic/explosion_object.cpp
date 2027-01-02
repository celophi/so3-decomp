#include "overlays/3253-00/magic/explosion_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_packets.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/multi_wave_object.h"
#include "overlays/3253-00/effects/ring_object.h"
#include "overlays/3253-00/effects/sphere_object.h"
#include "overlays/3253-00/interface/camera_motion.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/interface/screen_mask.h"
#include "overlays/lib/scene.h"

struct BattleMotionPlayer;

struct Battle38F8C0Object;
struct Battle38FA60Object2;

extern const char g_emitter05_text[];

u32 func_4A0820(u32 value, const void* data);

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
    u8 unk36d[0x117];
    Battle38F8C0Object* unk494;
    u8 unk498[0xE];
    s8 unk4a6;
};

struct Battle38F8C0Object
{
    u8 unk00[0x3EC];
    s32 unk3ec;
};

/**
 * @brief Stop the particles and the sounds and fade every node of the model out over 28 ticks. The effect skips to its last steps.
 * @param self Effect to work on.
 */
void fade_out_explosion(Battle38F8C0Object3* self)
{
    ((BattleEffectOwner*)self->unk290)->stop_effect_emitters();
    Battle38F8C0Object* emitter_node = self->unk494;

    if (emitter_node != 0)
    {
        emitter_node->unk3ec = 0;
    }

    if (self->unk364 == 0.0f)
    {
        ((BattleEffectOwner*)self->unk290)->BattleEffectOwner::fade_out();
        ((BattleModelObject*)self)->set_model_render_mode(2);

        if (self->unk36c <= 5)
        {
            self->unk36c = 6;
        }
    }

    self->unk364 += g_frame_ticks;
    float opacity = 1.0f - 0.035714287f * self->unk364;
    opacity = ee_max(opacity, 0.0f);
    void* model = (void*)self->unk50;
    LibModel* node = (LibModel*)lib_find_renderable_entry((LibEntryManager*)model, 0);

    while (node != 0)
    {
        const FieldVec4A* modulation = (const FieldVec4A*)&node->color_modulation;
        FieldVec4A color = *modulation;
        color.w *= opacity;
        *(FieldVec4A*)&node->color_modulation = color;
        vu0_multiply_xyzw(&node->combined_color_factor, &node->base_color_factor, &node->color_modulation);
        node = (LibModel*)lib_find_next_renderable_entry((LibEntryManager*)model, node);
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
    emitter_node = func_4A0820((u32)model, g_emitter05_text);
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
    u8 unk398[0xB8];
    Battle38FA60Object2* unk460[16];
    s32 unk4a0;
    u8 unk4a4;
    u8 unk4a5;
};

struct Battle38FA60Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x630];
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
        for (s32 index = 0; index < self->unk4a0; index++)
        {
            if (self->unk460[index] == target)
            {
                return;
            }
        }

        power = 0xC0;
    }

    FieldVec4A hit_position = target->unk60;
    hit_position.y -= 0.4f * target->unk698;

    if (self->unk338 == 0)
    {
        debug_report_error(520, g_explosion_object_cpp_name, 0x18A97, 0, 0, 0, 0);
    }

    if (self->unk358 == -1)
    {
        debug_report_error(521, g_explosion_object_cpp_name, 0x18A98, 0, 0, 0, 0);
    }

    if (self->unk35c == -1)
    {
        debug_report_error(522, g_explosion_object_cpp_name, 0x18A98, 0, 0, 0, 0);
    }

    battle_apply_attack_hit(self->unk338, target, &hit_position, self->unk358, self->unk35c, hit_shape, power, 0, 0);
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
    u8 unk36d[0x24];
    s8 unk39d;
    u8 unk39e[0xBE];
    s32 unk460[11];
    BattleScreenFade* unk48c;
    s16 unk490;
    s16 unk492;
    u8 unk494[0x4];
    BattleMultiWaveModel* unk498;
    float unk49c;
    s32 unk4a0;
    s8 unk4a4;
    s8 unk4a5;
    u8 unk4a6;
};

/**
 * @brief Fill a vector with one scale for all three axes.
 * @param out Vector to fill.
 * @param scale Scale.
 * @return The filled vector.
 */
static inline FieldVec4A* make_scale(FieldVec4A* out, float scale)
{
    out->x = scale;
    out->y = scale;
    out->z = scale;
    out->w = 1.0f;
    return out;
}

/**
 * @brief Shake the camera from a place, equally strong on all axes.
 * @param flashes Camera to shake.
 * @param place Place of the blast.
 * @param scale Strength of the shake.
 * @param value Second value of the shake.
 * @param value2 Third value of the shake.
 */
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
    Battle38FB60Object15* self = (Battle38FB60Object15*)this;

    if (has_missing_bits(g_battle->status->pause_flags, self->unk2a4))
    {
        return;
    }

    ((BattleEffect*)self)->BattleEffect::update();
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
            ((BattleEffectOwner*)self->unk290)->test_effect_hit(&place, HITS_ANYTHING, FIRST_HIT_SHAPE);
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
            BattleShockWaveModel* ring = new (163, g_explosion_object_cpp_name) BattleShockWaveModel;

            if (ring != 0)
            {
                ring->segment_count = 0x24;
                FieldVec4A place = self->unk60;
                place.y -= 100.0f;
                ring->set_translation_vector((LibVector4*)&place);
                set_ring_shape((BattleRingModel*)ring, 0x70FFFFFF, 0, 1200.0f, 700.0f, 0.0f);
                ring->end_mode = 0;
                ring->end_limit = 0;
                FieldVec4A speed;
                clear_vector((LibVector4*)&speed);
                speed.x = speed.y = -2800.0f;
                FieldVec4A force;
                clear_vector((LibVector4*)&force);
                force.x = force.y = -3200.0f;
                BattleWaveMotion* first = &ring->outer;
                first->set(speed, force, -500.0f, -300.0f);
                bool started;
                BattleWaveMotion* second = &ring->inner;
                second->set(speed, force, 0.0f, 0.0f);
                started = false;

                if (ring->owner_slot08())
                {
                    s32 slot = g_battle->app->effects->add(ring, 0, 2);

                    if (slot >= 0)
                    {
                        started = true;
                        ring->pool = 2;
                        ring->slot = slot;
                    }
                }

                if (!started)
                {
                    ring->destroy();
                    ring = 0;
                    FlushCache(0);
                }
            }

            if (ring == 0)
            {
                battle_show_debug_text(new (198, g_explosion_object_cpp_name) BattleDebugText, g_explosion_contrace_wave_text);
            }
        }

        self->unk36c = 3;
        break;
    case 3:
        if (time >= 289.0f)
        {
            if (self->unk4a6 == 0)
            {
                BattleShockWaveModel* ring = new (208, g_explosion_object_cpp_name) BattleShockWaveModel;

                if (ring != 0)
                {
                    ring->segment_count = 0x24;
                    FieldVec4A place = self->unk60;
                    place.y -= 100.0f;
                    ring->set_translation_vector((LibVector4*)&place);
                    set_ring_shape((BattleRingModel*)ring, 0x70FFFFFF, 0, 200.0f, 0.0f, 0.0f);
                    ring->end_mode = 0;
                    ring->end_limit = 0.0f;
                    FieldVec4A speed;
                    FieldVec4A force;
                    clear_vector((LibVector4*)&force);
                    clear_vector((LibVector4*)&speed);
                    speed.x = speed.y = 5000.0f;
                    force.x = force.y = 8000.0f;
                    BattleWaveMotion* first = &ring->outer;
                    first->set(speed, force, -335.0f, -235.0f);
                    FieldVec4A none;
                    clear_vector((LibVector4*)&none);
                    BattleWaveMotion* second = &ring->inner;
                    second->set(none, none, 0.0f, 0.0f);

                    bool started = false;

                    if (ring->owner_slot08())
                    {
                        s32 slot = g_battle->app->effects->add(ring, 0, 2);

                        if (slot >= 0)
                        {
                            started = true;
                            ring->pool = 2;
                            ring->slot = slot;
                        }
                    }

                    if (!started)
                    {
                        ring->destroy();
                        ring = 0;
                        FlushCache(0);
                    }
                }

                if (ring == 0)
                {
                    battle_show_debug_text(new (247, g_explosion_object_cpp_name) BattleDebugText, g_explosion_expansion_wave_text);
                }

                BattleScreenFade* flash = new (249, g_explosion_object_cpp_name) BattleScreenFade;

                if (flash != 0)
                {
                    BattleScreenFadeSettings fade_settings;
                    fade_settings.blend_mode = 2;
                    fade_settings.start_color = 0;
                    fade_settings.end_color = 0x68FFFFFF;
                    fade_settings.start_delay = 0;
                    fade_settings.fade_in_time = 2.0f;
                    fade_settings.fade_out_time = 60.0f;
                    fade_settings.hold_time = 10.0f;
                    fade_settings.end_delay = 0;
                    fade_settings.skips_fade_in = 0;
                    bool started = false;

                    if (flash->start(&fade_settings, 0xFFEE6B, 2) != 0)
                    {
                        BattleEffectManager* tasks = g_battle->app->effects;
                        tasks->inserts_first = 1;
                        s32 slot = g_battle->app->effects->add(flash, 0, 2);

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
                        delete flash;
                        flash = 0;
                        FlushCache(0);
                    }
                }

                if (flash == 0)
                {
                    battle_show_debug_text(new (279, g_explosion_object_cpp_name) BattleDebugText, g_explosion_flush_text_2);
                }

                self->unk48c = (BattleScreenFade*)flash;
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
                BattleMultiWaveModel* grid = new (299, g_explosion_object_cpp_name) BattleMultiWaveModel;

                if (grid != 0)
                {
                    grid->segment_count = 0x24;
                    bool started = false;

                    if (grid->allocate_waves(4) != 0)
                    {
                        grid->blend_mode = 1;
                        set_shared_texture((BattleBufferedModel*)grid, 0x2C, 1);
                        FieldVec4A place = self->unk60;
                        place.y = -30.0f;
                        grid->set_translation_vector((LibVector4*)&place);
                        grid->end_mode = 0;
                        grid->end_limit = 0;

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

                self->unk498 = (BattleMultiWaveModel*)grid;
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
            ((BattleEffectOwner*)self->unk290)->test_effect_hit(&place, HITS_ANYTHING, SECOND_HIT_SHAPE);
            self->unk4a4 = 0;
            ((BattleEffectOwner*)self->unk290)->test_effect_hit(&place, HITS_ANYTHING, THIRD_HIT_SHAPE);
            self->unk49c += g_frame_ticks;

            if (self->unk49c >= 15.0f)
            {
                self->unk49c -= 15.0f;
                BattleMultiWaveModel* grid = self->unk498;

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
            self->unk36c = 6;
        }

        break;
    case 6:
        if (((BattleEffectBody*)self)->motion_player.is_finished())
        {
            BattleMultiWaveModel* grid = self->unk498;

            if (grid != 0)
            {
                grid->ends_when_idle = 1;
                self->unk498 = 0;
            }

            self->unk36c = 7;
        }

        break;
    case 7:
        if (!((BattleEffectOwner*)self->unk290)->has_live_particles())
        {
            self->unk39d = 1;
        }

        break;
    }

    self->unk368 += g_frame_ticks;

    if (self->unk48c != 0 && self->unk48c->is_finished != 0)
    {
        g_battle->app->effects->remove(self->unk492, self->unk490);
        self->unk48c = 0;
    }
}

// TODO: the listed objects made in this file only match with an inline depth of 6; I haven't worked out what the original did.
#pragma inline_depth(6)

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
