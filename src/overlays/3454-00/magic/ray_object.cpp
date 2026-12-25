#include "overlays/3454-00/magic/ray_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_emitters.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/change_clut_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/laser_object.h"
#include "overlays/3454-00/effects/ring_object.h"
#include "overlays/3454-00/effects/sphere_object.h"
#include "overlays/3454-00/interface/effect_manager.h"

struct Battle382E70Object2;
class BattleActor;

struct FieldArgumentStore12;

class Battle3832B0Object;
struct Battle3832B0Object4;
struct Battle3A5C30Object2;
struct Battle3A5C30Object3;
struct Battle3A5C30Object4;
struct Battle3AC3F0Object5;
struct Battle3ADD30Object;
struct Battle3B5870Object;

extern u8 D_3E3F60[];
extern const u8 D_3E3FF8[];

u32 func_4737E0(u32 value, const void* data);

struct Battle382610Object9
{
    FieldVec4A unk00;
    u8 unk10[0x20];
    float unk30;
    float unk34;
    float unk38;
    u8 unk3c[0x4];
    float unk40;
    float unk44;
    float unk48;
    u8 unk4c[0x34];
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
    u8 unke4[0x4C];
};

class Battle382610Object2
{
public:
    u8 unk00[0xC];

    virtual void func_slot08();

    virtual s32 func_slot0C(Battle382610Object9* params);

    virtual void func_slot10(Battle382610Object9* params);
};

struct Battle382610Object5
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    u8 unk20[0x10];
    float unk30;
    float unk34;
    u8 unk38[0x8];
};

class Battle382610Object4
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

    virtual s32 func_slot108(void* value0, void* value1);

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    s32 unk828;
    s32 unk82c;
    u8 unk830[0x13C];
    s8 unk96c;
    u8 unk96d[0x3];
    Battle382610Object5 unk970;
    Battle382610Object5 unk9b0;
};

/**
 * @brief Burst the bullet in sparks and a shock wave.
 * @param self Bullet to work on.
 */
void create_ray_bullet_burst(BattleRayBullet* self)
{
    BattleTimedSparkEmitter* object = new (0) BattleTimedSparkEmitter;

    if (object != 0)
    {
        Battle382610Object9 settings;
        ((Battle382610Object2*)&object->model)->func_slot10(&settings);
        BattleState* battle = g_battle;
        settings.unk00 = self->position;
        settings.unk88 = 3;
        settings.unk8c = 50.0f;
        settings.unk90 = 25.0f;
        settings.unk94 = 3;
        settings.unk9c = 20.0f;
        settings.unk80 = get_effect_texture(battle->app->clut_changer);
        settings.unka0 = 0xD;
        settings.unka8 = 1.4f;
        settings.unk30 = 1000.0f;
        settings.unk34 = 1000.0f;
        settings.unk38 = 1000.0f;
        settings.unk40 = -700.0f;
        settings.unk44 = -700.0f;
        settings.unk48 = -700.0f;
        settings.unkb4 = -200.0f;
        settings.unkb8 = -350.0f;
        bool has_failed = true;
        settings.unkbc = 2.4f;
        settings.unkc0 = 2.4f;
        settings.unkd0 = 3;
        settings.unkd4 = 1.0f;
        settings.unkdc = 50;
        settings.unke0 = 3;
        object->lifetime = 1.0f;

        if (((Battle382610Object2*)&object->model)->func_slot0C(&settings) != 0)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), object, 1, 2);

            if (slot >= 0)
            {
                has_failed = false;
                object->pool = 2;
                object->slot = slot;
            }
        }

        if (has_failed)
        {
            object->destroy();
            func_00121FE0(0);
        }
    }

    void* allocated = (void*)func_00100AC0(0xAC0, 0);

    if (allocated != 0)
    {
        allocated = (void*)(s32)func_003977D0((Battle3977D0Object*)allocated);
    }

    object = (BattleTimedSparkEmitter*)allocated;

    if (((Battle382610Object4*)object) != 0)
    {
        set_shared_texture((Battle39B040Object2*)(((Battle382610Object4*)object)), 0x1C, -1);
        FieldVec4A wave_position = self->position;
        ((Battle382610Object4*)object)->func_slot20(&wave_position);
        set_ring_shape((Battle3AE210Object*)(((Battle382610Object4*)object)), 0x804060FF, 0x804060FF, 120.0f, 20.0f, 0.0f);
        ((Battle382610Object4*)object)->unk828 = 0;
        ((Battle382610Object4*)object)->unk82c = 0;
        FieldVec4A size;
        FieldVec4A growth;
        clear_vector((LibVector4*)&size);
        size.x = size.y = 1200.0f;
        clear_vector((LibVector4*)&growth);
        growth.x = growth.y = -800.0f;
        Battle382610Object5* start_shape = &((Battle382610Object4*)object)->unk970;
        ((Battle382610Object4*)object)->unk970.unk00 = size;
        vu0_scale_xyz(&start_shape->unk10, &growth, 0.5f);
        start_shape->unk30 = -200.0f;
        start_shape->unk34 = -350.0f;
        start_shape->unk34 *= 0.5f;
        size.x = size.y = 900.0f;
        growth.x = growth.y = -600.0f;
        Battle382610Object5* end_shape = &((Battle382610Object4*)object)->unk9b0;
        end_shape->unk00 = size;
        vu0_scale_xyz(&end_shape->unk10, &growth, 0.5f);
        end_shape->unk30 = -200.0f;
        end_shape->unk34 = -350.0f;
        end_shape->unk34 *= 0.5f;
        ((Battle382610Object4*)object)->unk96c = 0xC;
        bool was_added = false;

        if (((Battle382610Object4*)object)->func_slot108(end_shape, start_shape) != 0)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), ((Battle382610Object4*)object), 0, 2);

            if (slot >= 0)
            {
                was_added = true;
                ((Battle382610Object4*)object)->unk820 = 2;
                ((Battle382610Object4*)object)->unk824 = slot;
            }
        }

        if (!was_added)
        {
            ((Battle382610Object4*)object)->func_slot10();
            func_00121FE0(0);
        }
    }
}

/**
 * @brief Fade the bullet out without a burst.
 * @param self Bullet to work on.
 */
void fade_out_ray_bullet(BattleRayBullet* self)
{
    self->skips_burst = 1;
    fade_out_effect((Battle3B24E0Object6*)self);
}

void turn_direction_toward(void* self, void* object, Battle3ADD30Object* object2, float amount, s32 value);

/** @brief Turn the bullet toward its goal, faster every tick, and move it on. It bursts within 150 of the goal. */
void BattleRayBullet::update()
{
    FieldVec4A position;
    FieldVec4A direction;

    if (!!has_missing_bits(g_battle->status->pause_flags, unk2a4) || g_battle->status->phase >= 9)
    {
        return;
    }

    func_003B2750((Battle3B2750Object11*)this);
    position = this->position;
    direction = this->direction;

    if (vector_distance(&position, ((u8*)&goal)) <= 150.0f)
    {
        is_finished = 1;
    }

    turn_direction_toward(&position, ((u8*)&goal), (Battle3ADD30Object*)&direction, turn_speed * g_frame_ticks, 0);
    turn_speed += 0.004363323f * g_frame_ticks;
    turn_speed = ee_min(turn_speed, 0.34906584f);
    this->direction = direction;
    const void* start = &position;
    const void* heading = &direction;
    vu0_move_along_xyz(&position, start, heading, 35.0f * g_frame_ticks);
    this->position = position;

    if (!!is_finished && skips_burst == 0 && g_battle->status->phase <= 4)
    {
        create_ray_bullet_burst(this);
    }
}

/**
 * @brief Load the bullet and work out a speed from the way to the place above its target.
 * @param self Bullet to work on.
 * @param model_data Model file.
 * @param animation_data Animation file.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero if the bullet frees the hit shape.
 * @return One if the bullet was loaded, zero otherwise.
 */
s32 load_ray_bullet(BattleRayBullet* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    FieldVec4A position;
    FieldVec4A goal;

    if (load_effect((Battle3B31B0Object2*)self, model_data, animation_data, shape_data, owns_shape_data) == 0)
    {
        return 0;
    }

    position = self->position;
    goal = ((BattleActor*)self->target)->position;
    goal.y = -1200.0f;
    self->speed = 0.02f * vector_distance(&position, &goal);
    return 1;
}

/** @brief Destroy the object. */
BattleRayBullet::~BattleRayBullet()
{
}

/**
 * @brief Skip to the fading state and stop the motion once the animation is over.
 * @param self Effect to work on.
 */
void fade_out_ray_sky_circle(BattleRaySkyCircle* self)
{
    self->state = 2;

    if (battle_part_is_finished(&self->part_set))
    {
        self->advances_motion = 0;
    }
}

struct Battle382DB0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x628];
    float unk698;
};

/**
 * @brief Hit an actor at three quarters of its height.
 * @param self Effect to work on.
 * @param origin Place where the hit comes from.
 * @param emitter Not used.
 * @param target Actor that was hit.
 */
void hit_actor_with_ray(BattleRaySkyCircle* self, void* origin, s32 emitter, Battle382DB0Object2* target)
{
    FieldVec4A hit_position = target->unk60;
    hit_position.y -= 0.75f * target->unk698;
    battle_apply_attack_hit(self->unk338, target, &hit_position, self->attack_kind, self->attack_index, origin, self->power_rate * self->power, 0, 0);
}

/** @brief Find the light in the model of the effect. */
void BattleRaySkyCircle::on_model_created()
{
    dark_light = (Battle382E70Object2*)func_4737E0((u32)model, D_3E3FF8);
}

struct Battle382E70Object5
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
    u8 unk28[0x8];
    s8 unk30;
    u8 unk31[0xF];
};

struct Battle382E70Object
{
    float unk00;
    float unk04;
};

class Battle382E70Object3
{
public:
    Battle3A5C30Object2* unk00;
    u8 unk04[0x8];

    virtual void func_slot08(s32 value0);
};

struct Battle382E70Object2
{
    u8 unk00[0x22C];
    float unk22c;
};

void test_effect_hit(Battle3B5870Object* self, void* object, u8 value, s8 value2);

/**
 * @brief Update the circle in the sky. When it is open it rains lasers on the ground and hits for 120 ticks, then it fades out.
 */
void BattleRaySkyCircle::update()
{
    FieldVec4A ground_position;
    FieldVec4A start;
    FieldVec4A end;
    FieldVec4A color;
    Battle382E70Object5 settings;
    FieldVec4A explosion_position;

    if (!has_missing_bits(g_battle->status->pause_flags, unk2a4))
    {
        func_003B2750((Battle3B2750Object11*)this);
        u8 state = this->state;
        float time = timer;

        switch (state)
        {
        case 0:
            if (battle_part_is_finished(&part_set))
            {
                advances_motion = 0;
                this->state = 1;
                this->pattern_index = 0;
                hit_interval = 30.0f;
                settings.unk1c = 0;
                settings.unk18 = 0;
                settings.unk10 = 0;
                settings.unk14 = 0;
                settings.unk30 = 0;
                settings.unk00 = file_index;
                settings.unk04 = 7;
                settings.unk08 = 8;
                explosion_position = position;
                explosion_position.y = get_ground_height(&explosion_position) - 35.0f;
                settings.unk0c = (s32)&explosion_position;
                settings.unk20 = (s32)unk338;
                settings.unk24 = (s32)this->target;
                create_effect_from_settings((Battle3AC3F0Object5*)&settings);
            }

            return;
        case 1:
            ground_position = position;
            ground_position.y = 0.0f;
            test_effect_hit((Battle3B5870Object*)&unk290, &ground_position, 0xF, 4);

            if (this->lasers != 0)
            {
                u8 pattern_index = this->pattern_index;
                s32 line_count = 3.0f * g_frame_ticks;
                s32 index = 0;

                while (index < line_count)
                {
                    Battle382E70Object* offset = (Battle382E70Object*)((s32)D_3E3F60 + (pattern_index & 0xFF) * 8);
                    pattern_index++;

                    if (pattern_index >= 10)
                    {
                        pattern_index = 0;
                    }

                    clear_vector((LibVector4*)&start);
                    start.x = offset->unk00;
                    start.z = offset->unk04;
                    end = start;
                    end.x += 200.0f - 400.0f * battle_random_fraction();
                    end.y = 1000.0f;
                    end.z += 200.0f - 400.0f * battle_random_fraction();
                    emit_laser_trail((this->lasers)->unk00, (Battle3A5C30Object3*)&start, (Battle3A5C30Object4*)&end);
                    index++;
                }

                this->pattern_index = pattern_index;
            }

            if (!(time < 120.0f))
            {
                time = 0.0f;
                this->state = 2;
            }

            break;
        case 2:
            color = this->scale;
            float opacity = color.x * (1.0f - 0.025f * time);
            opacity = ee_max(opacity, 0.0f);
            color.w = opacity;
            battle_effect_body_set_color((Battle270810Object6*)this, &color);
            Battle382E70Object2* light = dark_light;

            if (light != 0)
            {
                light->unk22c *= opacity;
            }

            if (opacity == 0.0f)
            {
                this->state++;
                is_finished = 1;
                Battle382E70Object3* lasers = this->lasers;

                if (lasers != 0)
                {
                    lasers->func_slot08(1);
                }

                this->lasers = 0;
                FlushCache(0);
            }

            break;
        default:
            is_finished = 1;
            break;
        }

        time += g_frame_ticks;
        timer = time;
    }
}

struct Battle3832B0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x2C4];
    Battle3832B0Object4* unk334;
    u8 unk338[0x130];
    Battle3832B0Object* unk468;
    s32 unk46c;
};

struct Battle3832B0Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

class Battle3832B0Object
{
public:
    u8 unk00[0xC];

    virtual void func_slot08(s32 value0);

    virtual s32 func_slot0C(void* value0);

    virtual void func_slot10(void* value0);
};

struct Battle3832B0Object3
{
    u8 unk00[0x4];
    float unk04;
    u8 unk08[0x18];
    s32 unk20;
    s32 unk24;
    u8 unk28[0x4];
    float unk2c;
    u8 unk30[0x4];
    s32 unk34;
    u8 unk38[0xC];
    s32 unk44;
    float unk48;
    s32 unk4c;
    s32 unk50;
    float unk54;
    float unk58;
    s32 unk5c;
    float unk60;
    s32 unk64;
    float unk68;
    s32 unk6c;
    s32 unk70;
    s32 unk74;
    u8 unk78[0x8];
};

/**
 * @brief Load the circle 1200 above its target and make the object that draws its lasers.
 * @param self Effect to work on.
 * @param model_data Model file.
 * @param animation_data Animation file.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero if the effect frees the hit shape.
 * @return One if the effect was loaded, zero otherwise.
 */
s32 load_ray_sky_circle(Battle3832B0Object2* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    FieldVec4A position;
    Battle3832B0Object3 settings;
    FieldVec4A settings_position;

    if (load_effect((Battle3B31B0Object2*)self, model_data, animation_data, shape_data, owns_shape_data) == 0)
    {
        return 0;
    }

    position = self->unk334->unk60;
    position.y = -1200.0f;
    self->unk60 = position;
    Battle3832B0Object* lasers = (Battle3832B0Object*)operator new(0x10, 0);

    if (lasers != 0)
    {
        lasers = (Battle3832B0Object*)func_003A4C10((FieldArgumentStore12*)lasers);
    }

    if (lasers != 0)
    {
        lasers->func_slot10(&settings_position);
        settings_position = self->unk60;
        settings.unk04 = 1.0f;
        func_004CF5E0(&settings);
        settings.unk44 = 0x3F860A92;
        settings.unk68 = 3.0f;
        settings.unk20 = self->unk46c;
        settings.unk2c = 1.0f;
        settings.unk34 = 1;
        settings.unk48 = 600.0f;
        settings.unk50 = 0xC51C4000;
        settings.unk54 = -3200.0f;
        settings.unk58 = 12.0f;
        settings.unk6c = 0x3F1C61AA;
        settings.unk64 = 0x44BB8000;
        settings.unk5c = 2;
        settings.unk60 = 0.25f;
        settings.unk70 = 0x24;
        settings.unk74 = 0xF;
        settings.unk24 = 0;
        settings.unk4c = 0;

        if (lasers->func_slot0C(&settings_position) != 0)
        {
            self->unk468 = lasers;
        }
        else
        {
            if (lasers != 0)
            {
                lasers->func_slot08(1);
            }

            FlushCache(0);
        }
    }

    return 1;
}

/** @brief Delete the lasers that the circle still has. */
BattleRaySkyCircle::~BattleRaySkyCircle()
{
    Battle382E70Object3* target = lasers;

    if (target != 0)
    {
        if (target != 0)
        {
            target->func_slot08(1);
        }

        lasers = 0;
        FlushCache(0);
    }
}
