#include "overlays/3454-00/skills/frozen_dagger_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/ring_object.h"
#include "overlays/3454-00/effects/sphere_object.h"
#include "overlays/3454-00/battle_effect_manager.h"

class Battle2B8B90Object3;
class BattleActor;

struct BattleMotionPlayer;

class Battle2B8E30Object12;
class Battle2B8E30Object6;
class Battle2B8B90Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

/** @brief Destroy the group of daggers and stop its sounds. */
BattleFrozenDaggers::~BattleFrozenDaggers()
{
    for (s32 i = 0; i < 4; i++)
    {
        if (unk6c[i] != 0)
        {
            resident_sound_stop(g_sound, unk7c[i], 0);
            unk6c[i]->func_slot10();
            unk6c[i] = 0;
        }
    }
}

/** @brief Create an empty group of daggers. */
BattleFrozenDaggers::BattleFrozenDaggers()
{
    unk34 = 0;
    unk3c = 0;
    unk44 = 0;
    unk4c = 0;
    unk54 = 0;
    unk5c = 0;
    unk64 = 0;
    unk6c[0] = 0;
    unk6c[1] = 0;
    unk6c[2] = 0;
    unk6c[3] = 0;
    unk90 = 0.0f;
    unk94 = 0;
    unk95 = 0;
}

/**
 * @brief Cancel the dagger. One that is already flying fades away, one that still waits bursts.
 */
void BattleFrozenDagger::fade_out_frozen_dagger()
{
    if (fade_timer == 0.0f)
    {
        is_canceled = 1;

        if (state >= 2)
        {
            state = 4;
        }
    }

    fade_timer += g_frame_ticks;
}

class Battle2B8E30Object12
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

    virtual void func_slot5C(void* value0, s32 value1);
};

class Battle2B8E30Object2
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
    u8 unk830[0xE0];
    FieldVec4A unk910;
    u8 unk920[0x50];
    FieldVec4A unk970;
    u8 unk980[0x30];
    FieldVec4A unk9b0;
};

struct Battle2B8E30Object8
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s8 unk0c;
    s8 unk0d;
    s8 unk0e;
    s8 unk0f;
    u8 unk10[0x1];
    s8 unk11;
    u8 unk12[0xE];
};

class Battle2B8E30Object6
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

    virtual float func_slot5C(void* value0, s32 value1);
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Update one dagger.
 *
 * It appears, floats until its turn comes and then flies at the target. It steers only for a short time and bursts on whatever it hits. A canceled or lost one
 * fades away.
 *
 */
void BattleFrozenDagger::update()
{
    if (has_missing_bits(g_battle->status->pause_flags, effect_pause_mask) || g_battle->status->phase >= 9)
    {
        return;
    }

    BattleEffect::update();
    u8 state;
    bool blink = ((s32)timer & 1) != 0;
    state = this->state;

    if (blink && state != 3 && state != 4 && (Battle2B8E30Object12*)mist_particles != 0)
    {
        FieldVec4A spark;
        vu0_begin_move_along_xyz(&position, &this->direction, -50.0f + 100.0f * battle_random_unit());
        vu0_end_move_along_xz(&spark);
        ((Battle2B8E30Object12*)mist_particles)->func_slot5C(&spark, 1);
    }

    switch (state)
    {
    case 3:
    {
        const FieldVec4A* source = &model_scale;
        FieldVec4A scale = *source;
        float size = scale.x;
        size += 0.01f;
        size = ee_max(size, 1.1f);
        scale.x = size;
        scale.y = size;
        scale.z = size;
        scale.w = size;
        model_scale = scale;

        if (size >= 1.1f)
        {
            FieldVec4A place = position;
            target_position = place;
            place.y = 10000.0f;
            position = place;
            is_finished = 1;
            has_burst = 1;
            has_quiet_burst = 1;
        }

        break;
    }
    case 4:
    {
        const FieldVec4A* source = &this->color;
        FieldVec4A color = *source;
        float alpha = color.w - 0.1f * g_frame_ticks;
        alpha = ee_max(alpha, 0.0f);
        vu0_store_ones_xyz(&color);
        color.w = alpha;
        battle_effect_body_set_color((BattleModelObject*)this, &color);
        FieldVec4A place;

        if (!(alpha <= 0.0f))
        {
            vu0_move_along_xyz(&place, &position, &this->direction, speed * g_frame_ticks);
        }
        else
        {
            place = position;
            place.y = 10000.0f;
            is_finished = 1;
        }

        position = place;
        break;
    }
    case 0:
        if (light != 0)
        {
            float level = light->color.w;
            level += 0.026666667f * g_frame_ticks;
            level = ee_min(level, 0.8f);
            light->color.w = level;
        }

        if (is_canceled == 0)
        {
            float frame;
            motion_player.get_marker(&frame);

            if (frame >= 1.0f)
            {
                motion_player.set_repeat(1);
                this->state = 1;
            }
        }
        else
        {
            this->state = 3;
        }

        break;
    case 1:
        if (is_canceled == 0)
        {
            if (timer < launch_time)
            {
                float angle = float_angle;
                float base;
                float height = 10.0f * lib_sine_degree9(angle);
                FieldVec4A place = position;
                angle += 0.10471976f;
                base = base_height;
                place.y = base + height;
                position = place;

                if (angle >= 6.2831855f)
                {
                    angle -= 6.2831855f;
                }

                float_angle = angle;

                if (timer >= launch_time - 10.0f)
                {
                    motion_player.set_repeat(0);
                }
            }
            else
            {
                launch_position = position;
                target_position = ((BattleActor*)target)->position;
                float height = ((BattleActor*)target)->height;
                target_position.y -= 0.5f * height;
                this->state = 2;
                timer = 0.0f;
                void* memory = new (0) BattleShockWaveModel;

                Battle2B8E30Object2* effect = (Battle2B8E30Object2*)memory;

                if (effect != 0)
                {
                    set_shared_texture((BattleBufferedModel*)effect, 0x12, -1);
                    FieldVec4A direction = this->direction;
                    FieldVec4A place;
                    vu0_begin_move_along_xyz(&position, &direction, 60.0f);
                    effect->unk910 = direction;
                    vu0_end_move_against_xz(&place);
                    effect->func_slot20(&place);
                    set_ring_shape((BattleRingModel*)effect, 0x80FF8060, 0x80FF8060, 40.0f, 10.0f, 0.0f);
                    effect->unk828 = 0;
                    effect->unk82c = 0.0f;
                    FieldVec4A size;
                    FieldVec4A growth;
                    clear_vector((LibVector4*)&size);
                    clear_vector((LibVector4*)&growth);
                    size.x = size.y = 200.0f;
                    growth.x = growth.y = 50.0f;
                    BattleWaveMotion* first = (BattleWaveMotion*)&effect->unk970;
                    first->set(size, growth, -500.0f, -300.0f);
                    bool registered;
                    BattleWaveMotion* second = (BattleWaveMotion*)&effect->unk9b0;
                    second->set(size, growth, -500.0f, -300.0f);
                    registered = false;

                    if (effect->func_slot108() != 0)
                    {
                        s32 index = g_battle->app->effects->add(effect, 0, 2);

                        if (index >= 0)
                        {
                            registered = true;
                            effect->unk820 = 2;
                            effect->unk824 = index;
                        }
                    }

                    if (!registered)
                    {
                        effect->func_slot10();
                        FlushCache(0);
                    }
                }
            }
        }
        else
        {
            this->state = 3;
        }

        break;
    case 2:
    {
        if (second_step == 0)
        {
            float frame;
            motion_player.get_marker(&frame);

            if (frame >= 3.0f)
            {
                motion_player.set_repeat(1);
                second_step = 1;
            }
        }

        FieldVec4A place = position;
        FieldVec4A direction = this->direction;

        if (is_steering != 0)
        {
            turn_direction_by_yaw_pitch(&place, &target_position, (FieldVec4A*)&direction, 0.05235988f * g_frame_ticks, 0.08726646f * g_frame_ticks);
            FieldVec4A angles;
            clear_vector((LibVector4*)&angles);
            lib_direction_angles_xz((LibVector4*)&angles, (const LibVector4*)&direction, 0.0f);
            lib_quaternion_from_euler((FieldVec4B*)&rotation, (const float*)&angles);
            this->direction = direction;
            u32 steps = (u32)g_frame_ticks;
            steer_time = steer_time + steps;

            if (steer_time >= 7)
            {
                is_steering = 0;
            }
        }

        vu0_move_along_xyz(&place, &place, &direction, speed * g_frame_ticks);
        FieldVec4A distance;
        vu0_load_vf2(&launch_position);
        speed += 0.8f;
        vu0_store_distance_vf1_vf2(&distance);

        if (distance.x >= 1200.0f)
        {
            const FieldVec4A* source = &this->color;
            FieldVec4A color = *source;
            float alpha = color.w - 0.1f * g_frame_ticks;
            vu0_store_ones_xyz(&color);
            color.w = alpha;
            battle_effect_body_set_color((BattleModelObject*)this, &color);

            if (color.w <= 0.5f)
            {
                this->state = 4;
            }
        }

        void* hit;
        Battle2B8E30Object8 test;
        test.unk11 = 4;
        test.unk0c = 1;
        test.unk00 = (s32)&place;
        test.unk0d = 1;
        test.unk04 = (s32)&target_position;
        test.unk0e = 1;
        test.unk08 = (s32)&hit;
        test.unk0f = 1;

        switch (find_effect_hit((BattleEffectOwner*)&pool, &test))
        {
        case 0:
            g_battle->app->hit_marks->requests_light = 0;
            battle_apply_attack_hit(attacker, hit, &target_position, attack_kind, attack_index, &place, (s32)(power_rate * power), 0, 0);
            place.y = 10000.0f;
            has_burst = 1;
            is_finished = 1;
            this->state = 100;
            break;
        case 1:
        case 2:
            place.y = 10000.0f;
            has_burst = 1;
            is_finished = 1;
            this->state = 100;
            break;
        case 3:
            is_finished = 1;
            this->state = 100;
            break;
        }

        position = place;

        if (light != 0)
        {
            light->set_translation_vector((const LibVector4*)&place);
        }

        if (blink && (Battle2B8E30Object6*)trail_particles != 0)
        {
            ((Battle2B8E30Object6*)trail_particles)->func_slot5C(&place, 1);
        }

        break;
    }
    default:
        is_finished = 1;
        break;
    }

    timer += g_frame_ticks;
}
#pragma pop

/**
 * @brief Load the dagger and place it at its first floating height.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 BattleFrozenDagger::load_frozen_dagger(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    if (!(load_effect((Battle3B31B0Object2*)this, model_data, animation_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    FieldVec4A position = this->position;
    base_height = position.y;
    float sine = lib_sine_degree9(float_angle);
    position.y += 10.0f * sine;
    this->position = position;
    ((BattleEffectOwner*)(&pool))->allocate_sound_slots(1);
    return 1;
}

/** @brief Destroy the dagger and its light. */
BattleFrozenDagger::~BattleFrozenDagger()
{
    LibLight* light = this->light;

    if (light != 0)
    {
        light->destroy();
        this->light = 0;
    }
}
