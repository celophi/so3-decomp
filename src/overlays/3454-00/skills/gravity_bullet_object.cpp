#include "overlays/3454-00/skills/gravity_bullet_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_body_parts.h"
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
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/gravity_bullet.h"

struct Battle2D8E10Object
{
    u8 unk00[0xEB];
    s8 unkeb;
};

/**
 * @brief Go to the end of the bullet's motion and stop the effect on the ground.
 * @param self Bullet.
 */
void fade_out_gravity_bullet(BattleGravityBulletEffect* self)
{
    if (self->fade_timer == 0.0f)
    {
        battle_set_part_frame(&self->part_set, 168.0f);
        self->unk36d = 2;
        Battle2D8E10Object* ground_effect = self->ground_effect.object;

        if (ground_effect != 0)
        {
            ground_effect->unkeb = 0;
            self->has_ground_effect = 0;
        }
    }

    self->fade_timer += g_frame_ticks;
}

class BattleEffect;

struct BattlePartSet;

struct Battle2D90D0Object2;
struct Battle3B5870Object;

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

struct Battle2D8E80Object4
{
    u8 unk00[0x60];
    u8 unk60[592];
    FieldVec4A unk2b0;
};

/**
 * @brief Show two spreading rings where the gravity bullet starts, turned in the direction of its flight.
 * @param bullet Gravity bullet.
 */
void create_gravity_bullet_rings(Battle2D8E80Object4* bullet)
{
    FieldVec4A direction;
    FieldVec4A ring_position;
    FieldVec4A ring_values;
    FieldVec4A ring_values2;
    void* memory = (void*)func_00100AC0(0xAC0, 0);

    if (memory != 0)
    {
        memory = (void*)(s32)func_003977D0((Battle3977D0Object*)memory);
    }

    Battle2D8E80Object* rings = (Battle2D8E80Object*)memory;

    if (rings != 0)
    {
        set_shared_texture((Battle39B040Object2*)rings, 0x12, 4);
        direction = bullet->unk2b0;
        vu0_begin_move_along_xyz(bullet->unk60, &direction, 60.0f);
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
        Battle2B8E30Object3* first_ring = (Battle2B8E30Object3*)&rings->unk970;

        first_ring->unk00 = ring_values;
        vu0_scale_xyz(first_ring->unk10, &ring_values2, 0.5f);
        first_ring->unk30 = -350.0f;
        first_ring->unk34 = -180.0f;
        first_ring->unk34 *= 0.5f;
        Battle2B8E30Object3* second_ring = (Battle2B8E30Object3*)&rings->unk9b0;
        second_ring->unk00 = ring_values;
        vu0_scale_xyz(second_ring->unk10, &ring_values2, 0.5f);
        second_ring->unk30 = -350.0f;
        second_ring->unk34 = -180.0f;
        second_ring->unk34 *= 0.5f;

        bool is_added = 0;

        if (rings->func_slot108((s32)second_ring) != 0)
        {
            s32 effect_slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), rings, 0, 2);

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
            func_00121FE0(0);
        }
    }
}

struct Battle2D90D0Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x180];
    u8 unk1f0[160];
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0xB];
    u8 unk2b0[184];
    float unk368;
    u8 unk36c[0x1];
    u8 unk36d;
    u8 unk36e[0x2F];
    u8 unk39d;
    u8 unk39e[0xC2];
    float unk460;
    Battle2D90D0Object2* unk464;
    s16 unk468;
    s16 unk46a;
    s32 unk46c;
    u8 unk470[0x8];
    u8 unk478;
};

struct Battle2D90D0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x7B];
    s8 unkeb;
    u8 unkec[0x1A4];
    u8 unk290[1];
};

class Battle2D90D0Object3
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

/**
 * @brief Update the bullet: it gets faster on its way and can hit until tick 145. An effect follows it on the ground while it is less than 250 units above it.
 * @param effect Bullet.
 */
void update_gravity_bullet(s32 effect)
{
    FieldVec4A new_position;
    FieldVec4A ground_position;
    Battle2D90D0Object4* self = (Battle2D90D0Object4*)effect;

    if (has_missing_bits(g_battle->status->pause_flags, self->unk2a4) || g_battle->status->phase >= 9)
    {
        return;
    }

    func_003B2750((Battle3B2750Object11*)self);

    if (battle_part_is_finished((BattlePartSet*)self->unk1f0) == 0)
    {
        if (self->unk36d > 0)
        {
            vu0_begin_move_along_xyz(&self->unk60, self->unk2b0, self->unk460);
            self->unk460 *= 1.005f;
            vu0_end_move_along_xyz(&new_position);
            self->unk60 = new_position;

            if (self->unk478 && self->unk464 != 0)
            {
                float ground_height = get_ground_height(&new_position);
                Battle2D90D0Object2* ground_effect = self->unk464;

                if (ground_height - new_position.y <= 250.0f)
                {
                    ground_position = new_position;
                    ground_position.y = ground_height;
                    ground_effect->unk60 = ground_position;
                }
                else
                {
                    ground_effect->unkeb = 0;
                    stop_effect_emitters(ground_effect->unk290);
                    self->unk478 = 0;
                }
            }

            if (self->unk36d == 1)
            {
                test_effect_hit((Battle3B5870Object*)self->unk290, &new_position, 0xF, 4);

                if (!(self->unk368 < 145.0f))
                {
                    self->unk36d++;
                }
            }
        }
    }
    else
    {
        self->unk39d = 1;
    }

    self->unk368 += g_frame_ticks;

    if (self->unk39d != 0)
    {
        Battle2D90D0Object2* ending_ground_effect = self->unk464;
        bool is_done = 1;

        if (ending_ground_effect != 0)
        {
            bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk46a, self->unk468, self->unk46c);

            if (is_loaded)
            {
                stop_effect_emitters(ending_ground_effect->unk290);

                if (!has_live_particles((Battle3B5CC0Object7*)ending_ground_effect->unk290))
                {
                    battle_remove_effect((Battle2440D0Object3*)g_battle->app->effects, self->unk46a, self->unk468);
                    self->unk464 = 0;
                }
                else
                {
                    is_done = 0;
                }
            }
            else
            {
                self->unk464 = 0;
            }
        }

        if (is_done)
        {
            ((Battle2D90D0Object3*)self->unk290)->func_slot0C();
        }
    }
}

struct Battle2D9350Object3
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
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0xF];
};

struct Battle2D9350Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x240];
    u8 unk2b0[132];
    s32 unk334;
    s32 unk338;
    u8 unk33c[0x14];
    float unk350;
    u8 unk354[0x46];
    s8 unk39a;
    u8 unk39b[0xC9];
    BattleEffect* unk464;
    s16 unk468;
    s16 unk46a;
    s32 unk46c;
    s32 unk470;
    s32 unk474;
};

struct Battle2D9350Object4
{
    u8 unk00[0x10];
};

/**
 * @brief Load the bullet and create the effect that follows it on the ground.
 * @param self Bullet.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 load_gravity_bullet(Battle2D9350Object2* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    Battle2D9350Object3 settings;
    FieldVec4A ground_position;
    FieldVec4A angles;
    Battle2D9350Object4 ground_rotation;

    if (load_effect((Battle3B31B0Object2*)self, model_data, animation_data, shape_data, owns_shape_data) == 0)
    {
        return 0;
    }

    settings.unk1c = 0;
    settings.unk18 = 0;
    settings.unk10 = 0;
    settings.unk14 = 0;
    settings.unk30 = 0;
    settings.unk00 = 0;
    settings.unk04 = self->unk470;
    settings.unk08 = self->unk474;
    ground_position = self->unk60;
    float ground_height = get_ground_height(&ground_position);
    settings.unk0c = (s32)&ground_position;
    ground_position.y = ground_height;
    clear_vector((LibVector4*)&angles);
    func_004CEE30(&angles, self->unk2b0, 0.0f);
    lib_quaternion_from_euler((FieldVec4B*)&ground_rotation, (float*)&angles);
    settings.unk14 = (s32)&ground_rotation;
    settings.unk20 = self->unk338;
    settings.unk24 = self->unk334;
    settings.unk30 = 1;
    BattleEffect* ground_effect = (BattleEffect*)create_effect_from_settings((Battle3AC3F0Object5*)&settings);

    if (ground_effect != 0)
    {
        ground_effect->unk298 = 0;
        ground_effect->unk29c = 0;
        self->unk468 = settings.unk28;
        self->unk46a = settings.unk2a;
        self->unk46c = settings.unk2c;
    }

    self->unk464 = ground_effect;
    self->unk350 = 6.0f;
    self->unk39a = 2;
    return 1;
}
