#ifndef SO3_OVERLAYS_3454_00_MAGIC_RAY_OBJECT_H
#define SO3_OVERLAYS_3454_00_MAGIC_RAY_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class Battle382E70Object3;
class BattleRayBullet;
struct Battle382E70Object2;

/** Battle object with vtable D_16C130 in main data. */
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

    FieldVec4A goal;
    float turn_speed;
    float speed;
    u8 skips_burst;
    u8 unk479[0x7];
};

/** Battle object with vtable D_16C190 in main data. */
class BattleRaySkyCircle : public BattleEffect
{
public:
    BattleRaySkyCircle()
    {
        state = 0;
        dark_light = 0;
        lasers = 0;
    }

    virtual ~BattleRaySkyCircle();

    virtual void update();

    virtual void on_model_created();

    virtual void fade_out();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    virtual void on_hit_actor();

    s32 file_index;
    Battle382E70Object2* dark_light;
    Battle382E70Object3* lasers;
    u8 laser_texture[0x4];
    u8 pattern_index;
    u8 unk471[0xF];
};

/**
 * @brief Burst the bullet in sparks and a shock wave.
 * @param self Bullet to work on.
 */
void create_ray_bullet_burst(BattleRayBullet* self);

#endif
