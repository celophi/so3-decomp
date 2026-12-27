#include "overlays/3454-00/characters/color_cycling_field.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3253-00/characters/battle_field.h"
#include "overlays/3253-00/characters/rock_emitter.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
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
s32 BattleContactEffect::func_0026FF40(void* model, s32 motion, s32 shape, s32 extra)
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

/** @brief Advance the stage; it has nothing of its own to do. */
void BattlePlainStage::update()
{
    BattleStage::update();
}

/** @brief Destroy the plain stage used for stage number 0. */
BattlePlainStage::~BattlePlainStage()
{
}

/** @brief Construct the plain stage used for stage number 0. */
BattlePlainStage::BattlePlainStage()
{
}
