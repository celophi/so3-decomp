#ifndef SO3_OVERLAYS_3454_00_BATTLE_ITEM_EFFECTS_H
#define SO3_OVERLAYS_3454_00_BATTLE_ITEM_EFFECTS_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

/** Second base of BattleItemEffect, starts with both of its flags set. */
struct BattleItemEffectPart
{
    BattleItemEffectPart()
    {
        scales_to_actor = 1;
        has_light = 1;
    }

    u8 unk460[0x18];
    u8 scales_to_actor;
    u8 has_light;
    u8 unk47a[0x6];
};

/** Battle object with vtable D_16BE80 in main data. */
class BattleItemEffect : public BattleEffect, public BattleItemEffectPart
{
public:
    virtual ~BattleItemEffect()
    {
    }

    virtual void update();

    virtual void start_on_actor();

    virtual void set_colors();

    /** @brief Update the item effect and let its light follow the first emitter until the effect fades. */
    void update_item_effect();
};

struct Battle26CCE0Object2;

/** Battle object with vtable D_15F370 in main data. */
class BattleCommonModelEffect : public BattleItemEffect
{
public:
    virtual ~BattleCommonModelEffect();

#ifdef SO3_BATTLE_3253
    virtual s32 start_at(const FieldVec4A* position, s32 index);
#else
    virtual void start_at();
#endif

    /**
     * @brief Show one of the common effect models at a position.
     * @param position Where to show it.
     * @param index Entry of the common models; the next entry is its motion.
     * @return 1 on success, otherwise 0.
     */
    s32 set_up_common_model_effect(Battle26CCE0Object2* position, s32 index);
};

/** Battle object with vtable D_16BEF0 in main data. */
class BattleItemEffectModel : public BattleModelEffect, public BattleItemEffectPart
{
public:
    virtual ~BattleItemEffectModel()
    {
    }

    virtual void update();

    virtual void start_on_actor();

    virtual void set_colors();

    virtual void func_slot44();
};

/** Battle object with vtable D_16BDA0 in main data. */
class BattleItemFadingEffect : public BattleItemEffectModel
{
public:
    virtual ~BattleItemFadingEffect();

    virtual void update();

    virtual void start_fading();

    float fading_color;
    float emitter_strength;
    u8 unk248[0x8];
};

/** Battle object with vtable D_16BE10 in main data. */
class BattleItemTimedEffect : public BattleItemEffectModel
{
public:
    virtual ~BattleItemTimedEffect();

    virtual void start_on_actor();
};

#endif
