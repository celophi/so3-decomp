#ifndef SO3_OVERLAYS_3454_00_EFFECTS_BTL_ITEM_EFFECT_H
#define SO3_OVERLAYS_3454_00_EFFECTS_BTL_ITEM_EFFECT_H

#include "types.h"
#include "overlays/3454-00/battle_effect.h"

class LibLight;
class LibParticleCell;
class LibTransform;
class LibVector4;

#define ICE_SHOT_COUNT 3
#define THUNDER_SHOT_COUNT 5
#define LIGHT_BALL_COUNT 8
#define FIRE_SHOT_COUNT 3

#define SHOT_ENDS_NOW 100

/** What a ball of ice is doing. */
enum BattleIceShotState
{
    ICE_SHOT_DRIFTS = 0,
    ICE_SHOT_HOMES_IN = 1,
    ICE_SHOT_EXPLODES = 2,
    ICE_SHOT_FADES = 3
};

/** Where the cold mist around a ball of ice appears. */
enum BattleIceShotMist
{
    ICE_SHOT_NO_MIST = 0,
    ICE_SHOT_MIST_TRAIL = 1,
    ICE_SHOT_MIST_BLAST = 2
};

/** What a ball of lightning is doing. */
enum BattleThunderShotState
{
    THUNDER_SHOT_FALLS = 0,
    THUNDER_SHOT_LANDS = 1,
    THUNDER_SHOT_BURNS = 2,
    THUNDER_SHOT_FADES = 3
};

/** What a ball of light is doing. The balls of a counterattack only fly and fade. */
enum BattleLightBallState
{
    LIGHT_BALL_SPREADS = 0,
    LIGHT_BALL_WAITS = 1,
    LIGHT_BALL_HOMES_IN = 2,
    LIGHT_BALL_FADES = 3,
    COUNTER_BALL_FLIES = 0,
    COUNTER_BALL_FADES = 1
};

/** What a ball of fire is doing. */
enum BattleFireShotState
{
    FIRE_SHOT_RISES = 0,
    FIRE_SHOT_HOMES_IN = 1,
    FIRE_SHOT_FADES = 2
};

/** Which flames a ball of fire gives off. */
enum BattleFireShotFlames
{
    FIRE_SHOT_TRAIL = 0,
    FIRE_SHOT_BURST = 1,
    FIRE_SHOT_NO_FLAMES = 2
};

/** What the shock wave is doing. */
enum BattleShockWaveState
{
    SHOCK_WAVE_RISES = 0,
    SHOCK_WAVE_DIVES = 1,
    SHOCK_WAVE_ENDS = 2
};

/** What the star is doing. */
enum BattleStarState
{
    STAR_FALLS = 0,
    STAR_LIES = 1,
    STAR_SPINS = 2,
    STAR_ROLLS = 3,
    STAR_FADES = 4,
    STAR_HAS_HIT = 100
};

/** Models of the item attacks in the common battle file. */
enum BattleItemAttackModel
{
    STAR_MODEL = 0x35,
    FIRE_MODEL = 0x36,
    SHOCK_WAVE_MODEL = 0x37,
    LIGHT_BALL_MODEL = 0x38,
    THUNDER_MODEL = 0x39,
    ICE_BULLET_MODEL = 0x3A
};

/** One ball of ice. */
struct BattleIceShot
{
    FieldVec4A drift_target;
    FieldVec4A direction;
    LibLight* light;
    LibParticleCell* cell;
    BattleActor* target;
    float drift_time;
    float timer;
    u8 state;
    u8 is_active;
};

/** One ball of lightning. */
struct BattleThunderShot
{
    FieldVec4A position;
    FieldVec4A velocity;
    LibParticleCell* cell;
    float timer;
    float bolt_timer;
    float bolt_interval;
    float spark_timer;
    u8 state;
    u8 has_landed;
    u8 is_active;
};

/** One ball of light. */
struct BattleLightBall
{
    FieldVec4A direction;
    LibLight* light;
    LibParticleCell* cell;
    float timer;
    float wait_time;
    s32 tail_index;
    u8 state;
    u8 is_active;
};

/** One ball of fire. */
struct BattleFireShot
{
    FieldVec4A position;
    FieldVec4A direction;
    BattleActor* target;
    LibLight* light;
    float turn_speed;
    float max_turn_speed;
    float timer;
    u8 state;
    u8 is_flying;
    u8 is_active;
    u8 flames;
};

/** Three balls of ice from an item factor. They drift apart, home in on random enemies and explode. */
class BattleItemIceBullet : public BattleAddedAttackShot
{
public:
    BattleItemIceBullet();

    virtual ~BattleItemIceBullet();

    /** @brief Update the balls, and end the effect once all of them and their particles are gone. */
    virtual void update();

    /**
     * @brief Load the model and throw the balls out in a ring.
     * @param settings Who attacks whom, from where and how hard.
     * @return Whether the effect was started.
     */
    s32 start(const BattleAddedAttackSettings* settings);

    /**
     * @brief Update one ball.
     * @param shot The ball.
     * @param index Number of the ball, which is also the number of its particle.
     */
    void update_shot(BattleIceShot* shot, u32 index);

    BattleIceShot shots[ICE_SHOT_COUNT];
};

/** Five balls of lightning from an item factor. They fly off in random arcs and burn where they land. */
class BattleItemThunder : public BattleAddedAttackShot
{
public:
    BattleItemThunder();

    virtual ~BattleItemThunder();

    /** @brief Update the balls, and end the effect once all of them and their particles are gone. */
    virtual void update();

    /**
     * @brief Load the model and throw the balls into the air.
     * @param settings Who attacks whom, from where and how hard.
     * @return Whether the effect was started.
     */
    s32 start(const BattleAddedAttackSettings* settings);

    /**
     * @brief Hit every enemy inside an upright cylinder. The same enemy is only hit again after a pause.
     * @param center Center of the cylinder.
     * @param radius Radius.
     * @param height Greatest distance above or below the center.
     */
    void hit_actors_in_cylinder(FieldVec4A* center, float radius, float height);

    /**
     * @brief Update one ball.
     * @param shot The ball.
     * @param index Number of the ball. The first one also moves the light and makes the sounds.
     */
    void update_shot(BattleThunderShot* shot, u32 index);

    /**
     * @brief Draw the particle of a ball no longer.
     * @param shot The ball.
     * @param index Number of the ball, which is also the number of its particle.
     */
    void remove_cell(BattleThunderShot* shot, u32 index);

    /**
     * @brief Get one of the emitters of the effect.
     * @param index Emitter.
     * @return The emitter, or null.
     */
    LibParticleEmitter* get_emitter(s32 index) const;

    BattleThunderShot shots[THUNDER_SHOT_COUNT];
    LibLight* light;
};

/** Ring of balls of light from an item factor. They home in on the target, or fly straight when they answer a hit. */
class BattleItemLightBall : public BattleAddedAttackShot
{
public:
    BattleItemLightBall();

    virtual ~BattleItemLightBall();

    /** @brief Update the balls, and end the effect once all of them are gone. */
    virtual void update();

    /**
     * @brief Load the model and send the balls off in a ring.
     * @param settings Who attacks whom, from where and how hard.
     * @param count Number of balls, at most LIGHT_BALL_COUNT.
     * @param counters One for a counterattack, whose balls start around the attacker and fly straight.
     * @return Whether the effect was started.
     */
    s32 start(const BattleAddedAttackSettings* settings, s32 count, u8 counters);

    /**
     * @brief Update one ball that flies out, waits, and homes in on the target.
     * @param shot The ball.
     * @param index Number of the ball, which is also the number of its particle.
     */
    void update_shot(BattleLightBall* shot, u32 index);

    /**
     * @brief Update one ball of a counterattack. It flies straight and hits the first enemy it meets.
     * @param shot The ball.
     * @param index Number of the ball, which is also the number of its particle.
     */
    void update_counter_shot(BattleLightBall* shot, u32 index);

    BattleLightBall shots[LIGHT_BALL_COUNT];
    s32 shot_count;
    u8 is_counter;
};

/** Up to three balls of fire from an item factor. They rise, then turn to the target faster and faster. */
class BattleItemFire : public BattleAddedAttackShot
{
public:
    BattleItemFire();

    virtual ~BattleItemFire();

    /** @brief Update the balls, and end the effect once all of them and their particles are gone. */
    virtual void update();

    /**
     * @brief Load the model and send the balls up.
     * @param settings Who attacks whom, from where and how hard.
     * @param count Number of balls, at most FIRE_SHOT_COUNT.
     * @return Whether the effect was started.
     */
    s32 start(const BattleAddedAttackSettings* settings, s32 count);

    BattleFireShot shots[FIRE_SHOT_COUNT];
    s32 shot_count;
};

/** Shock wave from an item factor. It rises above the target and dives at it. */
class BattleItemShockWave : public BattleAddedAttackShot
{
public:
    BattleItemShockWave()
    {
        unk250 = 0;
    }

    virtual ~BattleItemShockWave();

    /** @brief Fly to a point above the target, then dive until the wave hits something. */
    virtual void update();

    /**
     * @brief Load the model and choose a random point above the target.
     * @param settings Who attacks whom, from where and how hard.
     * @return Whether the effect was started.
     */
    s32 start(const BattleAddedAttackSettings* settings);

    /** @brief Stop the shock wave at once: no new particles, and the living ones are removed. */
    void end();

    FieldVec4A dive_start;
    s32 unk250;
};

/** Star from an item factor, called a ball of light in the menu. It drops to the ground and rolls at the target. */
class BattleItemStar : public BattleAddedAttackShot
{
public:
    virtual ~BattleItemStar();

    /** @brief Let the star fall, spin up and roll at the target until it hits. */
    virtual void update();

    /**
     * @brief Load the model and throw the star away from the target.
     * @param settings Who attacks whom, from where and how hard.
     * @return Whether the effect was started.
     */
    s32 start(const BattleAddedAttackSettings* settings);

    /**
     * @brief Turn the star around its axis by one step.
     * @param orientation Orientation of its node.
     * @param angles Receives the new orientation as angles.
     */
    void spin(LibVector4* orientation, LibVector4* angles);

    LibTransform* star_node;
    float spin_speed;
};

#endif
