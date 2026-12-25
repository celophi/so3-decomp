#include "overlays/3454-00/skills/might_discharge_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/faint_light_object.h"
#include "overlays/3454-00/effects/multi_wave_object.h"
#include "overlays/3454-00/effects/ring_object.h"
#include "overlays/3454-00/effects/sphere_object.h"
#include "overlays/3454-00/interface/effect_manager.h"

class Battle2B2050Object;
class LibTransform;

struct BattlePartSet;

struct Battle2DD310Object7;
class Battle2DD690Object3;
class Battle2DD690Object4;
struct Battle2DD690Object7;
class Battle2DDC90Object4;
struct Battle39FAD0Object6;
struct Battle3B5870Object;
union BattleQuaternionView;
struct BattleVector4View;

extern float D_1B6148[2];

float func_004CCBE0(void* object0, void* object1);

struct Battle2DD200Object
{
    u8 unk00[0x50];
    LibEntryManager* unk50;
    u8 unk54[0x97];
    s8 unkeb;
    u8 unkec[0x1A4];
    u8 unk290[212];
    float unk364;
    float unk368;
    u8 unk36c;
    u8 unk36d[0x1];
    u8 unk36e;
    u8 unk36f[0x2E];
    u8 unk39d;
    u8 unk39e[0xD2];
    s32 unk470;
};

/**
 * @brief Fade out the effect. The charge stops at once, and the wave fades if it is already visible.
 * @param self Effect to work on.
 */
void fade_out_might_discharge(Battle2DD200Object* self)
{
    if (self->unk364 == 0.0f)
    {
        u8 state = self->unk36c;

        if (state == 0)
        {
            if (state == 0)
            {
                self->unk36e = 1;
                self->unkeb = 0;
                stop_effect_emitters(self->unk290);

                if (!(self->unk368 < 14.0f))
                {
                    self->unk470 = (s32)lib_find_named_entry(self->unk50, (char*)D_3E0D28);
                }

                self->unk368 = 0.0f;
            }
        }
        else if (self->unk368 < 58.0f)
        {
            self->unk36e = 1;
            self->unk368 = 0.0f;

            if (!(self->unk368 < 14.0f))
            {
                self->unk470 = (s32)lib_find_named_entry(self->unk50, (char*)D_3E0D28);
            }
        }

        self->unk364 = 1.0f;
    }

    if (self->unk36c != 0 && self->unk36e != 0)
    {
        fade_out_effect((Battle3B24E0Object6*)self);

        if (self->unk39d != 0)
        {
            self->unkeb = 0;
        }
    }
}

class Battle2DD310Object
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
    u8 unk828[0xE8];
    FieldVec4A unk910;
    u8 unk920[0x50];
    FieldVec4A unk970;
    u8 unk980[0x30];
    FieldVec4A unk9b0;
};

struct Battle2DD310Object7
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[1];
};

struct Battle2DD310Object5
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    u8 unk20[0x10];
    float unk30;
    float unk34;
    float unk38;
    s32 unk3c;
    u8 unk40[0x4];
    u32 unk44;
    u8 unk48[0x8];
};

struct Battle2DD310Object6
{
    Battle2DD310Object5 unk00[2];
    FieldVec4A unka0;
    s32 unkb0;
    s16 unkb4;
    s16 unkb6;
    s32 unkb8;
    s32 unkbc;
};

/**
 * @brief Create one part of the shock wave.
 * @param self Effect to work on.
 * @param part Zero for the ring in front of the actor, one for the two waves on the ground.
 */
void create_might_discharge_wave(Battle2DD310Object7* self, u8 part)
{
    FieldVec4A direction;
    FieldVec4A position;
    FieldVec4A start_size;
    FieldVec4A end_size;
    FieldVec4A wave_start_size;
    FieldVec4A wave_end_size;

    if (part == 0)
    {
        void* ring_memory = (void*)func_00100AC0(0xAC0, 0);

        if (ring_memory != 0)
        {
            ring_memory = (void*)(s32)func_003977D0((Battle3977D0Object*)ring_memory);
        }

        Battle2DD310Object* ring = (Battle2DD310Object*)ring_memory;

        if (ring != 0)
        {
            set_shared_texture((Battle39B040Object2*)ring, 0x12, 4);
            set_ring_shape((Battle3AE210Object*)ring, 0x80808080, 0x80808080, 100.0f, -50.0f, 0.0f);
            func_004CCBE0(self->unk90, &direction);
            direction.y = -1.5f;
            ring->unk910 = direction;
            position = self->unk60;
            position.x += 60.0f * direction.x;
            position.y -= 180.0f;
            position.z += 60.0f * direction.z;
            ring->func_slot20(&position);
            start_size.x = 500.0f;
            start_size.y = 500.0f;
            start_size.z = 0.0f;
            start_size.w = 1.0f;
            end_size.x = 300.0f;
            end_size.y = 300.0f;
            end_size.z = 0.0f;
            end_size.w = 1.0f;
            Battle2D5D20Object7* first_growth = (Battle2D5D20Object7*)&ring->unk970;
            ring->unk970 = start_size;

            vu0_scale_xyz(first_growth->unk10, &end_size, 0.5f);

            first_growth->unk30 = -400.0f;
            first_growth->unk34 = -100.0f;
            first_growth->unk34 *= 0.5f;
            Battle2B8E30Object3* second_growth = (Battle2B8E30Object3*)&ring->unk9b0;
            second_growth->unk00 = start_size;

            vu0_scale_xyz(second_growth->unk10, &end_size, 0.5f);
            second_growth->unk30 = -400.0f;
            second_growth->unk34 = -100.0f;
            second_growth->unk34 *= 0.5f;
            bool is_added = 0;

            if (ring->func_slot108(second_growth, first_growth) != 0)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), ring, 0, 2);

                if (slot >= 0)
                {
                    is_added = 1;
                    ring->unk820 = 2;
                    ring->unk824 = slot;
                }
            }

            if (!is_added)
            {
                ring->func_slot10();
                func_00121FE0(0);
            }
        }
    }
    else
    {
        clear_vector((LibVector4*)&wave_start_size);
        clear_vector((LibVector4*)&wave_end_size);
        wave_start_size.y = 800.0f;
        wave_start_size.x = 800.0f;
        wave_end_size.y = 1500.0f;
        wave_end_size.x = 1500.0f;
        Battle2DD310Object6 waves;
        Battle2DD310Object5* layer = waves.unk00;
        layer->unk30 = -400.0f;
        layer->unk34 = -100.0f;
        layer->unk38 = 250.0f;
        layer->unk3c = 0;
        layer->unk44 = 0x80808080;
        layer->unk00 = wave_start_size;
        layer->unk10 = wave_end_size;
        layer++;
        layer->unk30 = -400.0f;
        layer->unk34 = -100.0f;
        layer->unk38 = -50.0f;
        layer->unk3c = 0;
        layer->unk44 = 0x80808080;
        wave_end_size.y = 700.0f;
        wave_end_size.x = 700.0f;
        layer->unk00 = wave_start_size;
        layer->unk10 = wave_end_size;
        waves.unka0 = self->unk60;
        waves.unka0.y = -15.0f;
        waves.unkb0 = 0x18;
        waves.unkb4 = 0x12;
        waves.unkb6 = 4;
        waves.unkb8 = 0;
        waves.unkbc = 0;

        (s32) battle_create_multi_wave((Battle39FAD0Object6*)&waves, 1, 0);
    }
}

struct Battle2DD690Object8
{
    u8 unk00[0x1F0];
    u8 unk1f0[160];
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0xAB];
    float unk350;
    u8 unk354[0x14];
    float unk368;
    u8 unk36c;
    u8 unk36d;
    u8 unk36e;
    u8 unk36f[0x2B];
    s8 unk39a;
    u8 unk39b[0x2];
    s8 unk39d;
    u8 unk39e[0xC2];
    Battle2C4690Object3* unk460;
    Battle2DD690Object3* unk464[2];
    Battle2DD690Object4* unk46c;
    Battle2DD690Object7* unk470;
};

class Battle2DD690Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

    u8 unk04[0x81C];
    u8 unk820[1];
};

class Battle2DD690Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual float func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual float func_slot20(void* value0);

    u8 unk04[0x228];
    float unk22c;
};

class Battle2DD690Object5
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

class Battle2DD690Object6
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

struct Battle2DD690Object7
{
    u8 unk00[0x28C];
    s32 unk28c;
};

/** @brief Update the effect: charge a glow, hit for a while, then let the glow and the light fade. */
void BattleMightDischargeEffect::update()
{
    Battle2DD690Object8* self = (Battle2DD690Object8*)this;
    FieldVec4A charge_position;
    FieldVec4A hit_position;

    if (has_missing_bits(g_battle->status->pause_flags, self->unk2a4) || g_battle->status->phase >= 9)
    {
        return;
    }

    func_003B2750((Battle3B2750Object11*)self);
    float time = self->unk368;

    if (self->unk36e == 0)
    {
        u8 state = self->unk36c;

        switch (state)
        {
        case 0:
            if (!(time < 31.0f))
            {
                self->unk36c = 1;
            }

            break;
        case 1:
            Battle2C4690Object3* charge_node = self->unk460;

            if (charge_node->unk61 == 0)
            {
                charge_node->func_slot60();
            }

            Battle2C4690Object3* charge_source = self->unk460;
            charge_position.x = charge_source->unk9c;
            charge_position.y = charge_source->unkac;
            charge_position.z = charge_source->unkbc;
            charge_position.w = 1.0f;
            float strength = 39.0f - time;
            strength = 1.0f - 0.125f * strength;
            strength = ee_min(strength, 1.0f);
            s32 glow_index = 0;

            while (glow_index < 2)
            {
                Battle2DD690Object3* glow = self->unk464[glow_index];

                if (glow != 0)
                {
                    glow->func_slot20(&charge_position);
                    set_faint_light_radius((u8*)glow, strength * D_1B6148[glow_index]);
                    u8 alpha = (u32)(128.0f * strength);
                    set_faint_light_color((u8*)glow, alpha << 24, 0x81);
                }

                glow_index++;
            }

            Battle2DD690Object4* light = self->unk46c;

            if (light != 0)
            {
                light->func_slot20(&charge_position);
                self->unk46c->unk22c = strength;
            }

            if (strength == 1.0f)
            {
                self->unk36c = 2;
                self->unk350 = 15.0f;
                self->unk39a = 2;
            }

            break;
        case 2:
            Battle2C4690Object3* hit_node = self->unk460;

            if (hit_node->unk61 == 0)
            {
                hit_node->func_slot60();
            }

            Battle2C4690Object3* hit_source = self->unk460;
            hit_position.x = hit_source->unk9c;
            hit_position.y = hit_source->unkac;
            hit_position.z = hit_source->unkbc;
            hit_position.w = 1.0f;
            test_effect_hit((Battle3B5870Object*)self->unk290, &hit_position, 0xF, 4);

            if (!(time < 86.0f))
            {
                self->unk36c = 3;
            }

            break;
        case 3:
            float time_left = 106.0f - time;
            time_left *= 0.05f;
            float fade = time_left;
            fade = ee_max(fade, 0.0f);
            s32 fade_index = 0;

            while (fade_index < 2)
            {
                Battle2DD690Object3* fading_glow = self->unk464[fade_index];

                if (fading_glow != 0)
                {
                    u8 alpha = (u32)(128.0f * fade);
                    set_faint_light_color((u8*)fading_glow, alpha << 24, 0x81);
                }

                fade_index++;
            }

            Battle2DD690Object4* fading_light = self->unk46c;

            if (fading_light != 0)
            {
                fading_light->unk22c = fade;
            }

            if (fade == 0.0f)
            {
                s32 release_index = 0;

                while (release_index < 2)
                {
                    Battle2DD690Object3* released_glow = self->unk464[release_index];

                    if (released_glow != 0)
                    {
                        ((Battle2DD690Object5*)released_glow->unk820)->func_slot0C();
                        self->unk464[release_index] = 0;
                    }

                    release_index++;
                }

                Battle2DD690Object4* released_light = self->unk46c;

                if (released_light != 0 && released_light != 0)
                {
                    released_light->func_slot10();
                    self->unk46c = 0;
                }

                self->unk36c = 4;
            }

            break;
        case 4:
            if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
            {
                self->unk39d = 1;
                ((Battle2DD690Object6*)self->unk290)->func_slot0C();
            }

            break;
        }

        switch (self->unk36d)
        {
        case 0:
            if (!(time < 32.0f))
            {
                create_might_discharge_wave((Battle2DD310Object7*)self, 0);
                self->unk36d++;
            }

            break;
        case 1:
            if (!(time < 34.0f))
            {
                create_might_discharge_wave((Battle2DD310Object7*)self, 1);
                self->unk36d++;
            }

            break;
        }
    }
    else
    {
        bool has_faded = 1;

        if (self->unk470 != 0)
        {
            float wave_fade = 0.1f * (10.0f - time);
            wave_fade = ee_max(wave_fade, 0.0f);
            Battle2DD690Object7* wave_filter = self->unk470;
            s32 alpha = (s32)(128.0f * wave_fade) << 0x18;
            wave_filter->unk28c = (wave_filter->unk28c & 0xFFFFFF) | alpha;

            if (!(wave_fade <= 0.0f))
            {
                has_faded = 0;
            }
        }

        if (has_faded && !has_live_particles((Battle3B5CC0Object7*)self->unk290))
        {
            self->unk39d = 1;
            ((Battle2DD690Object6*)self->unk290)->func_slot0C();
        }
    }

    time += D_1B6688;
    self->unk368 = time;
}

struct Battle2DDC90Object6
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x40C];
    Battle2B2050Object* unk460;
    Battle2DA6B0Object6* unk464[2];
    Battle2DDC90Object4* unk46c;
};

class Battle2DDC90Object4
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
    float unk220;
    s32 unk224;
    float unk228;
    s32 unk22c;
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
    float unk284;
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

// TODO: this one only matches with loop-invariant motion off; I haven't worked out what the original did.
#pragma push
#pragma opt_loop_invariants off
/**
 * @brief Load the effect, and make its two glows and its light.
 * @param self Effect to work on.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 load_might_discharge_effect(Battle2DDC90Object6* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    s32 i;
    bool is_added;
    Battle2DA6B0Object6* glow;
    FieldVec4A position;

    if (load_effect((Battle3B31B0Object2*)self, model_data, animation_data, shape_data, owns_shape_data) == 0)
    {
        return 0;
    }

    self->unk460 = (Battle2B2050Object*)func_00473390(self->unk50, D_3E06E0);
    LibTransform* transform = (LibTransform*)self->unk460;

    if (!transform->matrix_ready)
    {
        transform->update_transform_matrix();
    }

    Battle2B2050Object* node = self->unk460;
    position.x = node->unk9c;
    position.y = node->unkac;
    position.z = node->unkbc;
    position.w = 1.0f;

    for (i = 0; i < 2; i++)
    {
        glow = (Battle2DA6B0Object6*)func_00100AC0(0x960, 0);

        if (glow != 0)
        {
            glow = (Battle2DA6B0Object6*)func_003AAC80((Battle3AAC80Object2*)glow);
        }

        if (glow != 0)
        {
            glow->func_slot20(&position);
            s32 color = i == 0 ? 0x60A0 : 0xFFFFFF;
            glow->unk950 = D_1B6148[i];
            glow->unk954 = color;
            glow->unk958 = 0;
            glow->unk938 = 1;

            is_added = 0;

            if (glow->func_slot108() != 0)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), glow, 0, 2);

                if (slot >= 0)
                {
                    self->unk464[i] = glow;
                    glow->unk820 = 2;
                    is_added = 1;
                    glow->unk824 = slot;
                }
            }

            if (!is_added)
            {
                glow->func_slot10();
                func_00121FE0(0);
            }
        }
    }

    Battle2DDC90Object4* light = (Battle2DDC90Object4*)new (0) LibLight;

    if (light != 0)
    {
        self->unk46c = light;
        light->func_slot20(&position);
        light->unk294 = 5;
        light->unk28b = 2;

        switch (light->unk28b)
        {
        case 0:
        case 1:
            light->unk280 = light->unk268 / light->unk27c;
            break;
        case 2:
            float far_distance = light->unk27c;
            float near_distance = light->unk268;
            light->unk280 = near_distance * near_distance / (far_distance * far_distance);
            break;
        }

        light->unk220 = 1.0f;
        light->unk224 = 0x3F333333;
        light->unk228 = 0.5f;
        light->unk22c = 0;
        light->unk268 = 400.0f;

        switch (light->unk28b)
        {
        case 0:
        case 1:
            light->unk280 = light->unk268 / light->unk27c;
            break;
        case 2:
            float far_distance2 = light->unk27c;
            float near_distance2 = light->unk268;
            light->unk280 = near_distance2 * near_distance2 / (far_distance2 * far_distance2);
            break;
        }

        light->unk298 = 3;
        light->unk289 = 1;
        light->unk288 = 1;
        light->unk28e = 1;
        light->unk28d = 1;
        light->unk27c = 1000.0f;

        switch (light->unk28b)
        {
        case 0:
        case 1:
            light->unk280 = light->unk268 / light->unk27c;
            break;
        case 2:
            float far_distance3 = light->unk27c;
            float near_distance3 = light->unk268;
            light->unk280 = near_distance3 * near_distance3 / (far_distance3 * far_distance3);
            break;
        }

        light->unk284 = 1.0f;
        g_light_list->append_node(light, -1);
    }

    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/** @brief Destroy the look-at transform and its transform base. */
LibLookAtTransform::~LibLookAtTransform()
{
}
#pragma pop

/** Packed four-component value initialized to the identity quaternion. */
union BattleQuaternionView
{
    unsigned __int128 packed;
    u32 components[4];
};

/**
 * @brief Set a quaternion to no rotation.
 * @param quaternion Quaternion to write.
 */
void set_identity_quaternion(BattleQuaternionView* quaternion)
{
    quaternion->packed = 0;
    quaternion->components[3] = 0x3F800000;
}

struct BattleVector4View
{
    float x;
    float y;
    float z;
    float w;
};

/**
 * @brief Set all four components of a vector to one value.
 * @param vector Vector to write.
 * @param component Value for every component.
 * @return The same vector.
 */
BattleVector4View* fill_vector(BattleVector4View* vector, float component)
{
    vector->x = component;
    vector->y = component;
    vector->z = component;
    vector->w = component;
    return vector;
}

#pragma push
#pragma optimization_level 4
/** @brief Construct the look-at transform. */
LibLookAtTransform::LibLookAtTransform()
{
    look_at_target = 0;
    roll_angle = 0.0f;
}
#pragma pop
