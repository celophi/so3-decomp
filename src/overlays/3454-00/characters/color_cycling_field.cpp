#include "overlays/3454-00/characters/color_cycling_field.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/characters/battle_field.h"
#include "overlays/3454-00/characters/rock_emitter.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/battle_effect_manager.h"

struct Battle2686C0Object3;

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
 * @param model Model data.
 * @param motion Motion data.
 * @param shape Collision shape data.
 * @param extra Passed on to the effect base.
 * @return 1 on success, otherwise 0.
 */
s32 BattleContactEffect::func_002686C0(void* model, s32 motion, s32 shape, s32 extra)
{
    if (!load_effect((Battle3B31B0Object2*)this, model, motion, shape, extra))
    {
        return 0;
    }

    s32 handle = g_battle->app->effects->add(this, 1, 2);

    if (handle < 0)
    {
        return 0;
    }

    pool = 2;
    slot = handle;
    radius = 1.1f * ((Battle2686C0Object2*)this->shape.data)->unk30->unk1c;
    hit_mode = 1;
    hit_interval = 30.0f;
    ends_itself = 0;
    return 1;
}

/**
 * @brief Let the color of the stage move from one enabled color to the next, with a rest in between.
 * @param self Stage with changing colors.
 */
void update_color_cycling_field(BattleColorCyclingStage* self)
{
    if (self->unk208 > 0 && self->is_ready != 0)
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
                    float start_value = D_3DD390[from][i];
                    float component = start_value + self->unk21c * (D_3DD390[to][i] - start_value) / 80.0f;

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

/** @brief Destroy the stage with changing colors. */
BattleColorCyclingStage::~BattleColorCyclingStage()
{
}

/** @brief Construct a stage whose color changes, with the colors that the battle setup enables. */
BattleColorCyclingStage::BattleColorCyclingStage()
{
    unk200 = 0;
    unk204 = 0;
    unk208 = 0;

    BattleStatus* status = g_battle->status;

    for (s32 i = 0; i < 4; i++)
    {
        if (status->setup_flags & (0x100 << i))
        {
            unk20c[unk208] = i;
            unk208++;
        }
    }

    unk21c = 0;
}

/**
 * @brief Advance the stage; it has nothing of its own to do.
 * @param self Stage.
 */
void func_00268A70(void* self)
{
    update_battle_field((Battle2651E0Object3*)self);
}

/** @brief Destroy the plain stage used for stage number 0. */
BattlePlainStage::~BattlePlainStage()
{
}

/** @brief Construct the plain stage used for stage number 0. */
BattlePlainStage::BattlePlainStage()
{
}
