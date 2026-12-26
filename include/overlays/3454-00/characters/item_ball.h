#ifndef SO3_OVERLAYS_3454_00_CHARACTERS_ITEM_BALL_H
#define SO3_OVERLAYS_3454_00_CHARACTERS_ITEM_BALL_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/characters/rock_emitter.h"

class Battle26B270Object2;
class Battle26BD50Object;
struct Battle26CB40Object2;
class FieldVec4A;

/** Battle effect with vtable D_15F2F0 in main data. */
class BattleAttackBall : public BattleContactEffect
{
public:
    BattleAttackBall();

    /** @brief Free the owned array and leave the global table of these effects. */
    virtual ~BattleAttackBall();

    virtual void update();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    virtual void func_slot10();

    virtual void on_hit_obstacle();

    virtual void on_hit_ball();

    /** @brief Turn a ball by its spin. */
    void spin_ball();

    /** @brief Move and spin a ball, then hit the actors it touches. */
    void step_ball();

    FieldVec4A spin;
    float pad4e0;
    s32 unk4e4;
    u8* shape_buffer;
    u8 unk4ec[0x4];
    float unk4f0;
    float bounce_sound_delay;
    s32 unk4f8;
    void* unk4fc;
};

/** Battle effect with vtable D_15F270 in main data. */
class BattleItemBall : public BattleAttackBall
{
public:
    BattleItemBall()
    {
        unk4f0 = -1.0f;
        bounce_sound_delay = -1.0f;
        unk4f8 = 0;
    }

    virtual ~BattleItemBall();

    virtual void update();

    virtual s32 func_slot0C();

    virtual void func_slot10();

    virtual void on_hit_obstacle();

    virtual void on_hit_ball();

    virtual void set_up();

    /**
     * @brief Launch an item ball with a random turn.
     * @param position Start position.
     * @param velocity Start velocity.
     * @param speed Speed of the spin in radians per second.
     */
    void launch_item_ball(const FieldVec4A* position, const FieldVec4A* velocity, float speed);

    /**
     * @brief Play the sound of an item ball that hits another ball, and award a trophy after five hits on falling rocks.
     * @param where Position of the item ball.
     * @param ball_kind Kind of the other ball: 1 for a rock, 2 for an item ball.
     */
    void on_item_ball_hit_ball(void* where, s32 ball_kind);

    /** @brief Play the bounce sound of an item ball that lands hard enough. */
    void on_item_ball_hit_ground();
};

/**
 * @brief Let a ball bounce off the first other ball it touches.
 *
 * Both balls get new speeds along the line between them, according to their masses.
 *
 * @param self Ball that moves.
 * @param where Position the ball moves to.
 */
void bounce_off_other_ball(Battle26B270Object2* self, FieldVec4A* where);

/**
 * @brief Compute the slope of the ground around a position.
 * @param unused Unused.
 * @param position Position on the ground.
 * @return Normal of the ground, in a shared buffer.
 */
void* get_ground_normal(void* unused, void* position);

/**
 * @brief Move a ball for one frame, with gravity and with bounces off obstacles, the ground and other balls.
 *
 * A ball that rests or stays stuck starts to fade out.
 *
 * @param self Ball.
 */
void move_ball(Battle26BD50Object* self);

/**
 * @brief Run the ball's step with its stack in the scratchpad.
 * @param self Ball.
 */
void step_ball_on_scratchpad(void* self);

/**
 * @brief Create the model of a ball, register it and compute its circumference.
 * @param self Ball to set up.
 * @param model Model data.
 * @param motion Motion data.
 * @param shape Collision shape data.
 * @param extra Passed on to the effect base.
 * @return 1 on success, otherwise 0.
 */
s32 set_up_attack_ball(Battle26CB40Object2* self, void* model, s32 motion, s32 shape, s32 extra);

/** @brief Forget the balls of the previous battle. */
void clear_ball_table();

#endif
