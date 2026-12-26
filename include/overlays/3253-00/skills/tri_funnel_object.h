#ifndef SO3_OVERLAYS_3253_00_SKILLS_TRI_FUNNEL_OBJECT_H
#define SO3_OVERLAYS_3253_00_SKILLS_TRI_FUNNEL_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect.h"

class BattleTriFunnelBomb;
struct Battle2C2A70Params;

/** Battle object with vtable D_15B6E0 in main data. */
class BattleTriFunnelBee : public BattleEffect, public BattleTriFunnelState
{
public:
    BattleTriFunnelBee()
    {
        state = 0;
        attack_timer = 35.0f;
    }

    virtual ~BattleTriFunnelBee();

    virtual void update();

    virtual void on_model_created();

    virtual void fade_out();

    u8 unk488[0x8];
};

/** Battle object with vtable D_15B760 in main data. */
class BattleTriFunnelBall : public BattleEffect, public BattleTriFunnelState
{
public:
    BattleTriFunnelBall()
    {
        state = 0;
        first_bomb = 0;
    }

    virtual ~BattleTriFunnelBall();

    virtual void update();

    virtual void on_model_created();

    virtual void fade_out();

    u8 unk488[0x8];
    FieldVec4A base_position;
    BattleTriFunnelBomb* first_bomb;
    u8 unk4a4[0xC];
};

/** Battle object with vtable D_15B7D0 in main data. */
class BattleTriFunnelFish : public BattleModelEffect, public BattleTriFunnelState
{
public:
    BattleTriFunnelFish()
    {
        state = 0;
        turn_timer = 0;
        is_chasing = 0;
    }

    virtual ~BattleTriFunnelFish();

    virtual void update();

    virtual void on_model_created();

    virtual void fade_out();

    u8 unk248[0x8];
    float turn_timer;
    u8 is_chasing;
    u8 unk255[0xB];
};

/** Battle list node holding one model effect, with vtable D_15B750 in main data. */
class BattleTriFunnelBomb : public LibListSentinel
{
public:
    BattleTriFunnelBomb()
    {
        model = 0;
        fall_time = 0;
    }

    /** @brief Delete the held effect. */
    virtual ~BattleTriFunnelBomb();

    FieldVec4A position;
    FieldVec4A direction;
    BattleActor* target;
    BattleModelEffect* model;
    float fall_time;
    s32 model_data;
};

/**
 * @brief Shoot a laser from the bee at an actor.
 * @param self Bee.
 * @param target Actor to shoot at.
 */
void shoot_tri_funnel_laser(BattleTriFunnelBee* self, BattleActor* target);

/**
 * @brief Let a bomb of the ball fall.
 * @param self Bomb.
 * @return Zero once it has reached the ground, nonzero while it falls or has no model.
 */
s32 update_tri_funnel_bomb(BattleTriFunnelBomb* self);

/**
 * @brief Give a bomb its model, at a third of its size.
 * @param self Bomb.
 * @return Nonzero if the model could be made.
 */
s32 load_tri_funnel_bomb_model(BattleTriFunnelBomb* self);

/**
 * @brief Shoot from the fish at an actor.
 * @param self Fish.
 * @param target Actor to shoot at.
 *
 * TODO: My guess is that the shot is a moving wall of light, drawn as two layers.
 */
void shoot_tri_funnel_wave(BattleTriFunnelFish* self, BattleActor* target);

/**
 * @brief Copy the settings of one layer of a shot.
 * @param self Layer to fill.
 * @param source Layer to copy.
 * @return The filled layer.
 */
void* copy_wave_layer(Battle2C2A70Params* self, Battle2C2A70Params* source);

/**
 * @brief Get a point far behind an object and above it.
 * @param out Output point.
 * @param effect_owner Part of the effect whose direction is used.
 * @param position Position of the object.
 * @param distance Distance behind it.
 * @param height Height above it.
 */
void get_departure_point(void* out, const BattleEffectOwner* effect_owner, const FieldVec4A* position, float distance, float height);

#endif
