#ifndef SO3_OVERLAYS_3454_00_BATTLE_LASER_H
#define SO3_OVERLAYS_3454_00_BATTLE_LASER_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

struct Battle36FC70Object;

class FieldVec4A;

/** Battle object with vtable D_1700F0 in main data. */
class BattleGeneralLaser : public BattleModelEffect
{
public:
    BattleGeneralLaser();

    virtual ~BattleGeneralLaser();

    virtual void update();

    virtual void on_model_created();

    virtual void fade_out();

    virtual u8 load(void* value0, s32 value1, s32 value2);

    virtual void release();

    virtual void on_hit_ground();

    /**
     * @brief Show a shock wave in the color of the element where the laser meets the ground, and hit the enemies near it.
     * @param point Place on the ground.
     */
    void explode_laser_on_ground(FieldVec4A* point);

    /** @brief Begin to fade the laser out. */
    void func_003C66D0();

    /** @brief Release the laser and stop using its trail. This happens only once. */
    void release_laser();

    FieldVec4A start_position;
    FieldVec4A hit_point;
    void* light;
    void* glow;
    Battle36FC70Object* trail;
    void* beam_node;
    void* front_node;
    void* rear_node;
    float speed;
#ifdef SO3_BATTLE_3253
    float range;
    float ray_radius;
#else
    float unk25c;
    float unk260;
#endif
    float max_length;
    float inverse_max_length;
    float hit_radius;
    s32 step_count;
    u8 unk274;
    u8 unk275;
    u8 stretches;
    u8 has_fixed_start;
    u8 pierces;
    u8 explodes_on_ground;
    u8 unk27a[0x6];
};

#endif
