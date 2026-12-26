#include "overlays/3454-00/skills/gravity_bullet_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/ring_object.h"
#include "overlays/3454-00/effects/sphere_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/gravity_bullet.h"

/**
 * @brief Go to the end of the bullet's motion and stop the effect on the ground.
 */
void BattleGravityBulletEffect::fade_out_gravity_bullet()
{
    if (fade_timer == 0.0f)
    {
        battle_set_part_frame(&part_set, 168.0f);
        second_step = 2;
        BattleEffect* ground_effect = this->ground_effect.object;

        if (ground_effect != 0)
        {
            ground_effect->advances_motion = 0;
            has_ground_effect = 0;
        }
    }

    fade_timer += g_frame_ticks;
}

class BattleEffect;

struct BattlePartSet;

class Battle2D8E80Object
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

    virtual void func_slot100();

    virtual void func_slot104();

    virtual s32 func_slot108(s32 value0);

    u8 unk04[0xC];
    u8 unk10[32];
    float unk30;
    float unk34;
    u8 unk38[0x7E8];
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

/**
 * @brief Show two spreading rings where the gravity bullet starts, turned in the direction of its flight.
 * @param bullet Gravity bullet.
 */
void create_gravity_bullet_rings(BattleGravityBulletEffect* bullet)
{
    FieldVec4A direction;
    FieldVec4A ring_position;
    FieldVec4A ring_values;
    FieldVec4A ring_values2;
    void* memory = new (0) BattleShockWaveModel;

    Battle2D8E80Object* rings = (Battle2D8E80Object*)memory;

    if (rings != 0)
    {
        set_shared_texture((Battle39B040Object2*)rings, 0x12, 4);
        direction = bullet->direction;
        vu0_begin_move_along_xyz(&bullet->position, &direction, 60.0f);
        rings->unk910 = direction;
        vu0_end_move_against_xz(&ring_position);
        rings->func_slot20((s32)&ring_position);
        set_ring_shape((Battle3AE210Object*)rings, 0x80808080, 0x80808080, 60.0f, -40.0f, 0.0f);
        rings->unk828 = 0;
        rings->unk82c = 0.0f;
        clear_vector((LibVector4*)&ring_values);
        clear_vector((LibVector4*)&ring_values2);
        ring_values.x = ring_values.y = 100.0f;
        ring_values2.x = ring_values2.y = 800.0f;
        BattleWaveMotion* first_ring = (BattleWaveMotion*)&rings->unk970;

        first_ring->set(ring_values, ring_values2, -350.0f, -180.0f);
        BattleWaveMotion* second_ring = (BattleWaveMotion*)&rings->unk9b0;
        second_ring->set(ring_values, ring_values2, -350.0f, -180.0f);

        bool is_added = 0;

        if (rings->func_slot108((s32)second_ring) != 0)
        {
            s32 effect_slot = g_battle->app->effects->add(rings, 0, 2);

            if (effect_slot >= 0)
            {
                is_added = 1;
                rings->unk820 = 2;
                rings->unk824 = effect_slot;
            }
        }

        if (!is_added)
        {
            rings->func_slot10();
            FlushCache(0);
        }
    }
}

/**
 * @brief Update the bullet: it gets faster on its way and can hit until tick 145. An effect follows it on the ground while it is less than 250 units above it.
 */
void BattleGravityBulletEffect::update_gravity_bullet()
{
    FieldVec4A new_position;
    FieldVec4A ground_position;

    if (has_missing_bits(g_battle->status->pause_flags, effect_pause_mask) || g_battle->status->phase >= 9)
    {
        return;
    }

    func_003B2750((BattlePolygonFilter*)this);

    if (battle_part_is_finished((BattlePartSet*)&part_set) == 0)
    {
        if (second_step > 0)
        {
            vu0_begin_move_along_xyz(&position, &direction, speed);
            speed *= 1.005f;
            vu0_end_move_along_xyz(&new_position);
            position = new_position;

            if (has_ground_effect && (BattleEffect*)this->ground_effect.object != 0)
            {
                float ground_height = get_ground_height(&new_position);
                BattleEffect* ground_effect = (BattleEffect*)this->ground_effect.object;

                if (ground_height - new_position.y <= 250.0f)
                {
                    ground_position = new_position;
                    ground_position.y = ground_height;
                    ground_effect->position = ground_position;
                }
                else
                {
                    ground_effect->advances_motion = 0;
                    stop_effect_emitters(&ground_effect->pool);
                    has_ground_effect = 0;
                }
            }

            if (second_step == 1)
            {
                test_effect_hit((BattleEffectOwner*)&pool, &new_position, 0xF, 4);

                if (!(timer < 145.0f))
                {
                    second_step++;
                }
            }
        }
    }
    else
    {
        is_finished = 1;
    }

    timer += g_frame_ticks;

    if (is_finished != 0)
    {
        BattleEffect* ending_ground_effect = (BattleEffect*)this->ground_effect.object;
        bool is_done = 1;

        if (ending_ground_effect != 0)
        {
            bool is_loaded = g_battle->app->effects->is_loaded(this->ground_effect.pool, this->ground_effect.slot, this->ground_effect.serial);

            if (is_loaded)
            {
                stop_effect_emitters(&ending_ground_effect->pool);

                if (!((BattleEffectOwner*)&ending_ground_effect->pool)->has_live_particles())
                {
                    g_battle->app->effects->remove(this->ground_effect.pool, this->ground_effect.slot);
                    this->ground_effect.object = 0;
                }
                else
                {
                    is_done = 0;
                }
            }
            else
            {
                this->ground_effect.object = 0;
            }
        }

        if (is_done)
        {
            ((BattleEffectOwner*)&pool)->release();
        }
    }
}

struct Battle2D9350Object4
{
    u8 unk00[0x10];
};

/**
 * @brief Load the bullet and create the effect that follows it on the ground.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 BattleGravityBulletEffect::load_gravity_bullet(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{

    if (load_effect((Battle3B31B0Object2*)this, model_data, animation_data, shape_data, owns_shape_data) == 0)
    {
        return 0;
    }

    BattleEffectSettings settings;
    settings.data = 0;
    settings.model_entry = ground_effect_data[0];
    settings.animation_entry = ground_effect_data[1];
    FieldVec4A ground_position;
    ground_position = position;
    float ground_height = get_ground_height(&ground_position);
    settings.position = &ground_position;
    ground_position.y = ground_height;
    FieldVec4A angles;
    clear_vector((LibVector4*)&angles);
    lib_direction_angles_xz((LibVector4*)&angles, (const LibVector4*)&direction, 0.0f);
    Battle2D9350Object4 ground_rotation;
    lib_quaternion_from_euler((FieldVec4B*)&ground_rotation, (float*)&angles);
    settings.rotation = (FieldVec4A*)&ground_rotation;
    settings.attacker = (BattleActor*)attacker;
    settings.target = (BattleActor*)target;
    settings.loops = 1;
    BattleEffect* ground_effect = create_effect_from_settings(&settings);

    if (ground_effect != 0)
    {
        ground_effect->end_mode = 0;
        ground_effect->end_limit = 0;
        this->ground_effect.slot = settings.slot;
        this->ground_effect.pool = settings.pool;
        this->ground_effect.serial = settings.serial;
    }

    this->ground_effect.object = (BattleEffect*)ground_effect;
    hit_interval = 6.0f;
    hit_mode = 2;
    return 1;
}
