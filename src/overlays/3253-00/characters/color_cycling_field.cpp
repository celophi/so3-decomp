#include "overlays/3253-00/characters/color_cycling_field.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3253-00/characters/battle_field.h"
#include "overlays/3253-00/characters/rock_emitter.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/interface/effect_manager.h"

struct Battle2686C0Object2
{
    u8 unk00[0x30];
    Battle2686C0Object3* unk30;
};

struct Battle2686C0Object3
{
    u8 unk00[0x1C];
    float unk1c;
};

/**
 * @brief Create the model of the effect, register it and take its radius from its shape.
 * @param self Effect to set up.
 * @param model Model data.
 * @param motion Motion data.
 * @param shape Collision shape data.
 * @param extra Passed on to the effect base.
 * @return 1 on success, otherwise 0.
 */
s32 func_0026FF40(BattleClass15F0C0* self, void* model, s32 motion, s32 shape, s32 extra)
{
    if (!load_effect((Battle3B31B0Object2*)self, model, motion, shape, extra))
    {
        return 0;
    }

    s32 handle = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, self, 1, 2);

    if (handle < 0)
    {
        return 0;
    }

    self->unk290 = 2;
    self->unk294 = handle;
    self->radius = 1.1f * ((Battle2686C0Object2*)self->shape.data)->unk30->unk1c;
    self->hit_mode = 1;
    self->hit_interval = 30.0f;
    self->ends_itself = 0;
    return 1;
}

struct Battle268770Object4
{
    u8 unk00[0x4];
};

struct Battle268770Object3
{
    Battle268770Object4 unk00[116];
    float unk1d0;
    float unk1d4;
    float unk1d8;
    u8 unk1dc[0x14];
    u8 unk1f0;
    u8 unk1f1[0xF];
    s32 unk200;
    s32 unk204;
    s32 unk208;
    s32 unk20c[4];
    float unk21c;
};

/**
 * @brief Let the color of the stage move from one enabled color to the next, with a rest in between.
 * @param self Stage with changing colors.
 */
void update_color_cycling_field(Battle268770Object3* self)
{
    if (self->unk208 > 0 && self->unk1f0 != 0)
    {
        if (g_battle->status->phase <= 8 && !(g_battle->status->pause_flags & 0x3B))
        {
            if (self->unk200 == 0)
            {
                s32 index = self->unk204;
                s32 from = self->unk20c[index];
                s32 to;

                if (index + 1 >= self->unk208)
                {
                    to = self->unk20c[0];
                }
                else
                {
                    to = self->unk20c[index + 1];
                }

                for (s32 i = 0; i < 3; i++)
                {
                    float start_value = D_3DD9D0[from][i];
                    float component = start_value + self->unk21c * (D_3DD9D0[to][i] - start_value) / 80.0f;

                    if (i == 0)
                    {
                        self->unk1d0 = component;
                    }
                    else if (i == 1)
                    {
                        self->unk1d4 = component;
                    }
                    else
                    {
                        self->unk1d8 = component;
                    }
                }

                self->unk21c += g_battle->frame_step;

                if (!(self->unk21c <= 80.0f))
                {
                    self->unk21c = 0.0f;
                    self->unk200++;
                }
            }
            else
            {
                self->unk21c = g_battle->frame_step + self->unk21c;

                if (!(self->unk21c <= 160.0f))
                {
                    self->unk21c = 0.0f;
                    self->unk204++;

                    if (self->unk204 >= self->unk208)
                    {
                        self->unk204 = 0;
                    }

                    self->unk200--;
                }
            }
        }
    }

    update_battle_field((Battle2651E0Object3*)self);
}

struct Battle268940Object
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
    s32 unkd4;
};

/**
 * @brief Destroy the stage with changing colors.
 * @param self Stage, or null.
 * @param should_free Positive to free the object as well.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* destroy_color_cycling_field(Battle268940Object* self, s16 should_free)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15F130_old;
        self->unkd0 = (s32)D_15F150_old;
        self->unkd4 = (s32)D_15A79C;
        destroy_battle_field((Battle265F20Object4*)self, 0);

        if (should_free > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle2689C0Object2
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x128];
    s32 unk200;
    s32 unk204;
    s32 unk208;
    s32 unk20c[4];
    s32 unk21c;
};

/**
 * @brief Construct a stage whose color changes, with the colors that the battle setup enables.
 * @param self Stage to construct.
 * @return The stage.
 */
s32 construct_color_cycling_field(Battle2689C0Object2* self)
{
    construct_battle_height_grid((Battle266080Object2*)self);
    self->unk00 = (s32)D_15F130_old;
    self->unkd0 = (s32)D_15F150_old;
    self->unkd4 = (s32)D_15A79C;
    self->unk200 = 0;
    self->unk204 = 0;
    self->unk208 = 0;

    BattleStatus* status = g_battle->status;

    for (s32 i = 0; i < 4; i++)
    {
        if (status->setup_flags & (0x100 << i))
        {
            self->unk20c[self->unk208] = i;
            self->unk208++;
        }
    }

    self->unk21c = 0;
    return (s32)self;
}

/**
 * @brief Advance the stage; it has nothing of its own to do.
 * @param self Stage.
 */
void func_0026FFF0(void* self)
{
    update_battle_field((Battle2651E0Object3*)self);
}

struct Battle268A90Object
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
    s32 unkd4;
};

/**
 * @brief Destroy the plain stage used for stage number 0.
 * @param self Stage, or null.
 * @param should_free Positive to free the object as well.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00270010(Battle268A90Object* self, s16 should_free)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15A7C0;
        self->unkd0 = (s32)D_15A7E0;
        self->unkd4 = (s32)D_15A7EC;
        destroy_battle_field((Battle265F20Object4*)self, 0);

        if (should_free > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/**
 * @brief Construct the plain stage used for stage number 0.
 * @param self Stage to construct.
 * @return The stage.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00270090(Battle266080Object2* self)
{
    construct_battle_height_grid(self);
    self->unk00 = (s32)D_15A7C0;
    self->unkd0 = (s32)D_15A7E0;
    self->unkd4 = (s32)D_15A7EC;
    return self;
}
