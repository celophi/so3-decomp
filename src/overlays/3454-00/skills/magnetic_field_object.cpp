#include "overlays/3454-00/skills/magnetic_field_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/multi_wave_object.h"
#include "overlays/3454-00/effects/ring_object.h"
#include "overlays/3454-00/effects/sphere_object.h"
#include "overlays/3454-00/interface/effect_manager.h"

class BattleActor;

struct BattlePartSet;

class Battle2D5D20Object2;
class Battle2D5D20Object3;
struct Battle39FE30Object2;
struct Battle39FE80Object2;
struct Battle39FF00Object2;
struct Battle39FF50Object3;
struct Battle3A16D0Object3;
struct Battle3A4380Object;
struct ObjAAAA0;

u32 func_0010CF80();

struct Battle2D5D20Object14
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x180];
    u8 unk1f0[160];
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0x63];
    float unk308[11];
    BattleActor* unk334;
    void* unk338;
    u8 unk33c[0x14];
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x8];
    float unk368;
    u8 unk36c;
    u8 unk36d[0x23];
    s32 unk390;
    float unk394;
    u8 unk398[0x5];
    u8 unk39d;
    u8 unk39e[0xC2];
    Battle2D5D20Object3* unk460;
    Battle2D5D20Object2* unk464;
    float unk468;
    s8 unk46c;
};

class Battle2D5D20Object2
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
    u8 unk830[0x224];
    s8 unka54;
    u8 unka55[0x1];
    s8 unka56;
    s8 unka57;
};

class Battle2D5D20Object3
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
    u8 unk828[0x134];
    float unk95c;
    s32 unk960;
    s32 unk964;
    u8 unk968[0xC];
    s32 unk974;
    float unk978;
};

class Battle2D5D20Object4
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

class Battle2D5D20Object5
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

class Battle2D5D20Object6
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
    u8 unk830[0x140];
    FieldVec4A unk970;
    u8 unk980[0x30];
    FieldVec4A unk9b0;
};

struct Battle2D5D20Object7
{
    u8 unk00[0x10];
    u8 unk10[32];
    float unk30;
    float unk34;
};

class Battle2D5D20Object11
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual float func_slot0C();
};

struct Battle2D5D20Object12
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    u8 unk20[0x10];
    float unk30;
    float unk34;
    float unk38;
    u8 unk3c[0x8];
    s32 unk44;
    u8 unk48[0x8];
};

/**
 * @brief Gets the height of a target.
 * @param target The target.
 * @return The height.
 */
static inline float get_height(const BattleActor* target)
{
    return target->height;
}

/**
 * @brief Update the magnetic field.
 *
 * At frame 46 it spreads to 550 units and hits every opponent in reach. Until frame 263 it slows the opponents inside down and hits them again at random. Then
 * it fades out.
 *
 *
 * TODO: My guess is that the first of the three helper objects is the visible sphere of the field.
 */
void BattleMagneticFieldEffect::update()
{
    Battle2D5D20Object14* self = (Battle2D5D20Object14*)this;
    FieldVec4A center;
    FieldVec4A ring_values;
    FieldVec4A ring_values2;
    FieldVec4A hit_position;
    FieldVec4A field_center;
    FieldVec4A later_hit_position;
    FieldVec4A wave_values;
    FieldVec4A wave_values2;

    if (!has_missing_bits(g_battle->status->pause_flags, self->unk2a4))
    {
        func_003B2750((Battle3B2750Object11*)self);

        if (self->unk39d == 0)
        {
            if (g_battle->status->phase >= 7)
            {
                goto block_8;
            }

            goto block_15;
        }

    block_8:
        Battle2D5D20Object2* old_waves = self->unk464;

        if (old_waves != 0)
        {
            old_waves->unka56 = 1;
            self->unk464 = 0;
        }

        Battle2D5D20Object3* old_sphere = self->unk460;

        if (old_sphere != 0)
        {
            ((Battle2D5D20Object4*)&old_sphere->unk820)->func_slot0C();
            self->unk460 = 0;
        }

        if (self->unk39d != 0)
        {
            ((Battle2D5D20Object5*)self->unk290)->func_slot0C();
            return;
        }

    block_15:

        switch (self->unk36c)
        {
        case 0:
            if (g_battle->status->phase >= 6)
            {
                self->unk36c = 3;
            }
            else if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 46.0f))
            {
                self->unk36c = 1;
                self->unk368 = 0.0f;
                self->unk46c = 1;
                center = self->unk60;
                void* sphere_memory = (void*)func_00100AC0(0x980, 0);

                if (sphere_memory != 0)
                {
                    sphere_memory = func_003A4380((Battle3A4380Object*)sphere_memory);
                }

                Battle2D5D20Object3* sphere = (Battle2D5D20Object3*)sphere_memory;

                if (sphere != 0)
                {
                    sphere->func_slot20(&center);
                    sphere->unk974 = 2;
                    sphere->unk964 = 8;
                    sphere->unk95c = 55.0f;
                    sphere->unk960 = 0x20000000;
                    sphere->unk978 = 7.0f;
                    set_shared_texture((Battle39B040Object2*)sphere, (s16)20, -1);
                    bool is_sphere_added = 0;

                    if (sphere->func_slot108() != 0)
                    {
                        s32 sphere_slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, sphere, (s32)0, (s32)2);

                        if (sphere_slot >= 0)
                        {
                            is_sphere_added = 1;
                            sphere->unk820 = 2;
                            sphere->unk824 = sphere_slot;
                            self->unk460 = sphere;
                        }
                    }

                    if (!is_sphere_added)
                    {
                        sphere->func_slot10();
                        func_00121FE0(0);
                    }
                }

                void* waves_memory = (void*)func_00100AC0(0xA60, 0);

                if (waves_memory != 0)
                {
                    waves_memory = func_003A1AD0((BattleEffectBody*)waves_memory);
                }

                Battle2D5D20Object2* waves = (Battle2D5D20Object2*)waves_memory;

                if (waves != 0)
                {
                    waves->unka54 = 0x18;
                    bool are_waves_added = 0;

                    if (allocate_waves((Battle3A16D0Object3*)waves, 2) != 0)
                    {
                        set_shared_texture((Battle39B040Object2*)waves, (s16)0x2C, (s32)1);
                        center.y = -15.0f;
                        waves->func_slot20(&center);
                        waves->unk828 = 0;
                        waves->unk82c = 0;
                        waves->unka57 = 1;

                        if (waves->func_slot108() != 0)
                        {
                            s32 waves_slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, waves, (s32)0, (s32)2);

                            if (waves_slot >= 0)
                            {
                                waves->unk820 = 2;
                                waves->unk824 = waves_slot;
                                self->unk464 = waves;
                                self->unk468 = 12.0f;
                                are_waves_added = 1;
                            }
                        }
                    }

                    if (!are_waves_added)
                    {
                        waves->func_slot10();
                        func_00121FE0(0);
                    }
                }

                void* rings_memory = (void*)func_00100AC0(0xAC0, 0);

                if (rings_memory != 0)
                {
                    rings_memory = func_003977D0((Battle3977D0Object*)rings_memory);
                }

                Battle2D5D20Object6* rings = (Battle2D5D20Object6*)rings_memory;

                if (rings != 0)
                {
                    set_shared_texture((Battle39B040Object2*)rings, (s16)0x1C, (s32)0xB);
                    center.y -= 30.0f;
                    rings->func_slot20(&center);
                    set_ring_shape((Battle3AE210Object*)rings, (u32)0x80606060, (u32)0x80606060, (float)120.0f, (float)20.0f, (float)0.0f);
                    rings->unk828 = 0;
                    rings->unk82c = 0;
                    clear_vector((LibVector4*)&ring_values);
                    ring_values.x = ring_values.y = 1500.0f;
                    Battle2D5D20Object7* first_ring = (Battle2D5D20Object7*)&rings->unk970;
                    clear_vector((LibVector4*)&ring_values2);
                    ring_values2.x = ring_values2.y = 400.0f;
                    rings->unk970 = ring_values;
                    vu0_scale_xyz(first_ring->unk10, &ring_values2, 0.5f);

                    first_ring->unk30 = -200.0f;
                    first_ring->unk34 = -350.0f;
                    first_ring->unk34 *= 0.5f;
                    ring_values.x = ring_values.y = 1200.0f;
                    ring_values2.x = ring_values2.y = 300.0f;
                    Battle2B8E30Object3* second_ring = (Battle2B8E30Object3*)&rings->unk9b0;
                    second_ring->unk00 = ring_values;
                    vu0_scale_xyz(second_ring->unk10, &ring_values2, 0.5f);
                    second_ring->unk30 = -200.0f;
                    second_ring->unk34 = -350.0f;
                    second_ring->unk34 *= 0.5f;
                    bool are_rings_added = 0;

                    if (rings->func_slot108(second_ring, first_ring) != 0)
                    {
                        s32 rings_slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, rings, (s32)0, (s32)2);

                        if (rings_slot >= 0)
                        {
                            are_rings_added = 1;
                            rings->unk820 = 2;
                            rings->unk824 = rings_slot;
                        }
                    }

                    if (!are_rings_added)
                    {
                        rings->func_slot10();
                        func_00121FE0(0);
                    }
                }

                s32 side = battle_get_side(self->unk334, self->unk338) & 0xFF;
                BattleCharacterManager* characters = g_battle->app->characters;
                s32 index = 0;

                while (index < 0xB)
                {
                    BattleActor* actor = characters->actors[index];

                    if (actor != 0 && (side & 0xFF) == (battle_get_side(actor, self->unk338) & 0xFF) && !battle_actor_is_down(actor) &&
                        !is_out_of_battle((const BattleObjectB84*)actor) && is_actor_in_range(&center, actor, 550.0f))
                    {
                        const FieldVec4A* position = &actor->position;
                        hit_position = *position;
                        hit_position.y -= 0.5f * get_height(actor);
                        float dx = center.x - hit_position.x;
                        float dz = center.z - hit_position.z;
                        float inverse = ee_rsqrt(1.0f, dx * dx + dz * dz);
                        float actor_radius = actor->radius;
                        dx *= inverse;
                        dz *= inverse;
                        hit_position.x += dx * actor_radius;
                        hit_position.z += dz * actor_radius;
                        battle_apply_attack_hit(self->unk338, actor, &hit_position, self->unk358, self->unk35c, &center, (s32)(self->unk394 * self->unk390), 0,
                                                0);
                    }

                    index++;
                }
            }

            break;
        case 1:
            Battle2D5D20Object3* growing_sphere = self->unk460;

            if (growing_sphere != 0)
            {
                float growth_time = self->unk368 + D_1B6688;

                if (!(growth_time < 4.0f))
                {
                    self->unk36c = 2;
                    growth_time = 4.0f;
                }

                self->unk368 = growth_time;
                float growth = 0.25f * growth_time;
                growing_sphere->unk95c = 550.0f * growth;
                u8 alpha = (u32)(128.0f * growth);
                growing_sphere->unk960 = alpha << 0x18;
            }
            else
            {
                self->unk36c = 2;
            }

            break;
        case 2:
            field_center = self->unk60;
            s32 field_side = battle_get_side(self->unk334, self->unk338) & 0xFF;
            float* hit_timer = self->unk308;
            BattleCharacterManager* field_characters = g_battle->app->characters;
            s32 field_index = 0;

            while (field_index < 0xB)
            {
                BattleActor* field_actor = field_characters->actors[field_index];

                if (field_actor != 0 && (field_side & 0xFF) == (battle_get_side(field_actor, self->unk338) & 0xFF) && !battle_actor_is_down(field_actor) &&
                    !is_out_of_battle((const BattleObjectB84*)field_actor) && is_actor_in_range(&field_center, field_actor, 550.0f))
                {
                    extend_slow_time((ObjAAAA0*)field_actor, 10.0f);

                    if (*hit_timer <= 0.0f && ((u8)func_0010CF80() & 0xFF) < 0x13u)
                    {
                        *hit_timer = self->unk350 + 25.0f * func_0010C8E0();
                        const FieldVec4A* field_actor_position = &field_actor->position;
                        later_hit_position = *field_actor_position;
                        later_hit_position.y -= 0.5f * get_height(field_actor);
                        float field_dx = field_center.x - later_hit_position.x;
                        float field_dz = field_center.z - later_hit_position.z;
                        float field_inverse = ee_rsqrt(1.0f, field_dx * field_dx + field_dz * field_dz);
                        float field_actor_radius = field_actor->radius;
                        field_dx *= field_inverse;
                        field_dz *= field_inverse;
                        later_hit_position.x += field_dx * field_actor_radius;
                        later_hit_position.z += field_dz * field_actor_radius;
                        battle_apply_attack_hit(self->unk338, field_actor, &later_hit_position, self->unk358, self->unk35c, &field_center,
                                                (s32)(self->unk394 * (32.0f + 32.0f * func_0010C8E0())), 0, 0);
                    }
                }

                hit_timer++;
                field_index++;
            }

            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 263.0f))
            {
                self->unk36c = 3;
                self->unk368 = 0.0f;
                Battle2D5D20Object2* ended_waves = self->unk464;

                if (ended_waves != 0)
                {
                    ended_waves->unka56 = 1;
                    self->unk464 = 0;
                }
            }

            break;
        case 3:
            Battle2D5D20Object3* fading_sphere = self->unk460;

            if (fading_sphere != 0)
            {
                float fade_time = self->unk368 + D_1B6688;

                if (!(fade_time < 37.0f))
                {
                    self->unk36c = 4;
                    fade_time = 37.0f;
                    ((Battle2D5D20Object11*)&fading_sphere->unk820)->func_slot0C();
                    self->unk460 = 0;
                }

                float fade = 0.027027028f * fade_time;
                self->unk368 = fade_time;
                fading_sphere->unk95c = 550.0f + 200.0f * fade;
                fade = 1.0f - fade;
                u8 fading_alpha = (u32)(128.0f * fade);
                fading_sphere->unk960 = fading_alpha << 0x18;
            }
            else if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
            {
                self->unk36c = 4;
            }

            break;
        default:
            if (!has_live_particles((Battle3B5CC0Object7*)self->unk290))
            {
                ((Battle2D5D20Object5*)self->unk290)->func_slot0C();
            }

            break;
        }

        if (self->unk464 != 0)
        {
            float wave_time = self->unk468 + D_1B6688;
            self->unk468 = wave_time;

            if (!(wave_time < 12.0f))
            {
                self->unk468 = wave_time - 12.0f;
                Battle2D5D20Object2* wave_object = self->unk464;
                s32 wave_index = find_free_wave((Battle39FF00Object2*)wave_object);

                if (wave_index >= 0)
                {
                    reset_wave((Battle39FE30Object2*)wave_object, wave_index);
                    Battle2D5D20Object12* wave_ring = (Battle2D5D20Object12*)reset_wave_ring((Battle39FE80Object2*)wave_object, wave_index);
                    Battle2D5D20Object12* layer = wave_ring;
                    layer++;
                    wave_ring->unk30 = -500.0f;
                    wave_ring->unk34 = -300.0f;
                    wave_ring->unk38 = 550.0f;
                    wave_ring->unk44 = 0x40606080;
                    layer->unk30 = -500.0f;
                    layer->unk34 = -300.0f;
                    layer->unk38 = 250.0f;
                    layer->unk44 = 0x40606080;
                    clear_vector((LibVector4*)&wave_values);
                    clear_vector((LibVector4*)&wave_values2);
                    wave_values.x = wave_values.y = 1000.0f;
                    wave_values2.x = wave_values2.y = 20000.0f;
                    wave_ring->unk00 = wave_values;
                    wave_ring->unk10 = wave_values2;
                    layer->unk00 = wave_values;
                    wave_values2.x = wave_values2.y = 700.0f;
                    layer->unk10 = wave_values2;

                    start_wave((Battle39FF50Object3*)wave_object, wave_index);
                }
            }
        }
    }
}
