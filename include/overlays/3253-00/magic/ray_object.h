#ifndef SO3_OVERLAYS_3253_00_MAGIC_RAY_OBJECT_H
#define SO3_OVERLAYS_3253_00_MAGIC_RAY_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class BattleLaserEmitter;
class BattleMultiWaveModel;
class BattleSphereModel;
class BattleRayBullet;
struct Battle382E70Object2;

/** Battle object with vtable D_165F10 in main data. */
class BattleRayBullet : public BattleEffect
{
public:
    BattleRayBullet()
    {
        state = 0;
        turn_speed = 0.017453292f;
        skips_burst = 0;
    }

    virtual ~BattleRayBullet();

    virtual void update();

    virtual void fade_out();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    /** @brief Burst the bullet in sparks and a shock wave. */
    void create_ray_bullet_burst();

    /** @brief Fade the bullet out without a burst. */
    void fade_out_ray_bullet();

    /**
     * @brief Load the bullet and work out a speed from the way to the place above its target.
     * @param model_data Model file.
     * @param animation_data Animation file.
     * @param shape_data Hit shape file, or zero.
     * @param owns_shape_data Nonzero if the bullet frees the hit shape.
     * @return One if the bullet was loaded, zero otherwise.
     */
    s32 load_ray_bullet(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data);

    FieldVec4A goal;
    float turn_speed;
    float speed;
    u8 skips_burst;
    u8 unk479[0x7];
};

class BattleActor;

/** Battle object with vtable D_165F70 in main data. */
class BattleRaySkyCircle : public BattleEffect
{
public:
    BattleRaySkyCircle()
    {
        state = 0;
        dark_light = 0;
        lasers = 0;

        for (s32 index = 0; index < 6; index++)
        {
            spheres[index] = 0;
        }

        are_spheres_gone = 1;
        explosion_timer = 0.0f;
    }

    virtual ~BattleRaySkyCircle();

    virtual void update();

    virtual void on_model_created();

    virtual void fade_out();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    /**
     * @brief Read where the circle is.
     * @return Position of the circle.
     */
    const FieldVec4A& get_position() const
    {
        return position;
    }

    /** @brief Skip to the fading state and stop the motion once the animation is over. */
    void fade_out_ray_sky_circle();

    /**
     * @brief Hit an actor at three quarters of its height.
     * @param origin Place where the hit comes from.
     * @param emitter Not used.
     * @param target Actor that was hit.
     */
    void hit_actor_with_ray(void* origin, s32 emitter, BattleActor* target);

    /**
     * @brief Load the circle 1200 above its target and make the objects that draw its lasers and its waves.
     * @param model_data Model file.
     * @param animation_data Animation file.
     * @param shape_data Hit shape file, or zero.
     * @param owns_shape_data Nonzero if the effect frees the hit shape.
     * @return One if the effect was loaded, zero otherwise.
     */
    s32 load_ray_sky_circle(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data);

    /** @brief Let spheres burst on the ground below the circle, one for every tick that has passed, and start a wave with each. */
    void start_ray_explosions();

    Battle382E70Object2* dark_light;
    BattleMultiWaveModel* waves;
    BattleLaserEmitter* lasers;
    s32 laser_texture;
    BattleSphereModel* spheres[6];
    float explosion_timer;
    u8 pattern_index;
    u8 are_spheres_gone;
};

#endif
