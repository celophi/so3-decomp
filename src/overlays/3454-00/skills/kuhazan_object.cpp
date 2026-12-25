#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/battle_field.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/skills/kuhazan.h"

/**
 * @brief Let the blade of air fade and stop it from hitting, the first time it is asked to fade.
 * @param self Effect to work on.
 */
void fade_out_kuhazan(BattleKuhazanEffect* self)
{
    if (self->fade_timer == 0.0f && self->state == 0)
    {
        self->timer = 20.0f;
        self->unk36d = 1;
    }

    self->fade_timer += g_frame_ticks;
}

struct Battle2E6550Object11;
struct Battle2E6550Object6;
struct Battle2E6550Object7;
struct Battle2E6A00Object;
struct Battle2E6A00Object3;
struct Battle3B3C00Object2;

extern u8 D_3E0EB0[];

struct Battle2E6550Object2
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x60];
    u8 unkd0[8];
    s32 unkd8;
    u8 unkdc[0x4];
    float unke0;
    u8 unke4;
    u8 unke5[0xB];
    u8 unkf0[52];
    Battle2E6550Object11* unk124;
    u8 unk128[0x10];
    Battle2E6550Object6* unk138;
    u8 unk13c[0x3C];
    void* unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x8];
    float unk1a8;
    u8 unk1ac;
    u8 unk1ad;
    u8 unk1ae[0x22];
    s32 unk1d0;
    float unk1d4;
    u8 unk1d8[0x48];
    u8 unk220[16];
    FieldVec4A unk230[1];
};

struct Battle2E6550Object6
{
    u8 unk00[0x22C];
    float unk22c;
};

struct Battle2E6550Object11
{
    Battle2E6550Object7* unk00[1];
};

struct Battle2E6550Object7
{
    u8 unk00[0x270];
    FieldVec4A unk270;
    u8 unk280[0x16C];
    float unk3ec;
};

struct Battle2E6550Object3
{
    u8 unk00[0x6A];
    s16 unk6a;
};

struct Battle2E6550Object4
{
    u8 unk00[0x6A];
    s16 unk6a;
};

class Battle2E6550Object5
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual s32 func_slot0C();
};

/** @brief Update the blade of air: move it, test it for hits and let it fade. */
void BattleKuhazanEffect::update()
{
    Battle2E6550Object2* self = (Battle2E6550Object2*)this;
    float color_scale;
    float time;
    float light_scale;
    float fade;
    s32 hit_kind;
    Battle2E6550Object6* flying_light;
    Battle2E6550Object3* tube;
    Battle2E6550Object4* tube2;
    Battle2E6550Object6* fading_light;
    bool has_faded;
    s32 index;
    u8 state;
    Battle2E6550Object6* ending_light;
    Battle2E6550Object7* model_part;
    void* hit_actor;
    FieldVec4A color;
    FieldVec4A ground_position;
    FieldVec4A part_color;
    FieldVec4A position;
    Battle2B8E30Object8 hit_test;

    if (has_missing_bits(g_battle->status->pause_flags, self->unke4) || g_battle->status->phase >= 9)
    {
        return;
    }

    func_003B3710((Battle3B3710Object4*)self);
    state = self->unk1ac;
    time = self->unk1a8;

    switch (state)
    {
    case 2:
        ending_light = self->unk138;
        has_faded = 0;

        if (ending_light != 0)
        {
            fade = 1.0f - 0.083333336f * time;

            if (fade <= 0.0f)
            {
                fade = 0.0f;
                has_faded = 1;
            }

            ending_light->unk22c = fade;
        }
        else
        {
            has_faded = 1;
        }

        if (has_faded && has_live_particles((Battle3B5CC0Object7*)self->unkd0) == 0)
        {
            self->unk1ac = 4;
        }

        break;
    case 3:
        if (!(time < 56.0f))
        {
            self->unk1ac = 4;
        }

        color_scale = 1.0f - 0.055555556f * time;
        color_scale = ee_max(color_scale, 0.0f);
        color.x = color_scale;
        color.y = color_scale;
        color.z = color_scale;
        color.w = color_scale;
        battle_effect_body_set_color((Battle270810Object6*)self, &color);
        fading_light = self->unk138;

        if (fading_light != 0)
        {
            fading_light->unk22c = color_scale;
        }

        const void* point = &self->unk60;
        const void* direction = self->unkf0;
        vu0_move_along_xyz_scale_first(&ground_position, point, direction, 50.0f * D_1B6688);
        battle_sample_ground_height(g_battle->app->stage_holder->stage, &ground_position, (Battle265660Object3*)&ground_position.y);
        self->unk60 = ground_position;
        break;
    case 0:
        if (!(time < 20.0f))
        {
            light_scale = 1.0f - 0.16666667f * (time - 20.0f);

            if (light_scale <= 0.0f)
            {
                light_scale = 0.0f;
                self->unk1ac = 3;
            }

            flying_light = self->unk138;

            if (flying_light != 0)
            {
                flying_light->unk22c = light_scale;
            }

            index = 0;

            while (index < 3)
            {
                model_part = self->unk124->unk00[index];

                if (model_part != 0)
                {
                    part_color = self->unk230[index];
                    part_color.w *= light_scale;
                    model_part->unk270 = part_color;

                    if (light_scale == 0.0f)
                    {
                        model_part->unk3ec = 0.0f;
                    }
                }

                index++;
            }
        }

        const void* point2 = &self->unk60;
        const void* direction2 = self->unkf0;
        vu0_move_along_xyz_scale_first(&position, point2, direction2, 50.0f * D_1B6688);

        if (self->unk1ad == 0)
        {
            u8 one = 1;
            hit_test.unk0c = one;
            hit_test.unk0f = one;
            hit_test.unk11 = 4;
            hit_test.unk00 = (s32)&position;
            hit_test.unk04 = (s32)self->unk220;
            hit_test.unk08 = (s32)&hit_actor;
            hit_test.unk0d = 0;
            hit_test.unk0e = 0;
            hit_kind = find_effect_hit((Battle3B5210Object*)self->unkd0, &hit_test);
        }
        else
        {
            hit_kind = -1;
        }

        if (hit_kind == 0)
        {
            battle_apply_attack_hit(self->unk178, hit_actor, self->unk220, self->unk198, self->unk19c, &position, (s32)(self->unk1d4 * self->unk1d0), 0, 0);
            tube = (Battle2E6550Object3*)func_00473940(self->unk50, (const char*)D_3E0EB0);

            if (tube != 0)
            {
                tube->unk6a = 1;
            }

            stop_effect_emitters(self->unkd0);
            time = 0.0f;
            self->unk1ac = 2;
        }
        else if (hit_kind == 3)
        {
            self->unk1ac = 4;
        }
        else if (!(time < self->unke0))
        {
            if (self->unkd8 == 0)
            {
                tube2 = (Battle2E6550Object4*)func_00473940(self->unk50, (const char*)D_3E0EB0);

                if (tube2 != 0)
                {
                    tube2->unk6a = 1;
                }

                stop_effect_emitters(self->unkd0);
                time = 0.0f;
                self->unk1ac = 2;
            }
            else
            {
                self->unk1ac = 3;
                time = 0.0f;
            }
        }

        self->unk60 = position;
        break;
    case 4:
    default:
        ((Battle2E6550Object5*)self->unkd0)->func_slot0C();
        break;
    }

    time += D_1B6688;
    self->unk1a8 = time;
}

struct Battle2E6A00Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x68];
    s32 unkd8;
    u8 unkdc[0x4];
    float unke0;
    u8 unke4[0xC];
    u8 unkf0[52];
    Battle2E6A00Object3* unk124;
    u8 unk128[0xF8];
    u8 unk220[16];
    FieldVec4A unk230[1];
};

struct Battle2E6A00Object3
{
    Battle2E6A00Object* unk00[1];
};

struct Battle2E6A00Object
{
    u8 unk00[0x270];
    FieldVec4A unk270;
};

/**
 * @brief Load the blade of air, work out how far it can fly, and keep the colors of its parts for the fade.
 * @param self Effect to work on.
 * @param model_data Model file.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 load_kuhazan_effect(Battle2E6A00Object2* self, void* model_data, s32 shape_data, s32 owns_shape_data)
{
    if (!(load_model_effect((Battle3B3C00Object2*)self, model_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    FieldVec4A start = self->unk60;
    start.y -= 25.0f;
    float distance = cast_battle_ray(&start, self->unkf0, self->unk220, 0, 0, 1, 1300.0f, 100.0f);

    if (!(distance < 0.0f))
    {
        self->unke0 = 0.02f * distance;
        self->unkd8 = 0;
    }
    else
    {
        self->unke0 = 26.0f;
        self->unkd8 = 1;
    }

    for (s32 i = 0; i < 3; i++)
    {
        Battle2E6A00Object* model_part = self->unk124->unk00[i];

        if (model_part != 0)
        {
            self->unk230[i] = model_part->unk270;
        }
    }

    return 1;
}
