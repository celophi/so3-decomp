#ifndef SO3_OVERLAYS_3253_00_SKILLS_GRAVITY_BULLET_H
#define SO3_OVERLAYS_3253_00_SKILLS_GRAVITY_BULLET_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class BattleMariaActor;

struct Battle2D9510Object;

/** Battle object with vtable D_15C450 in main data. */
class BattleGravityBulletEffect : public BattleEffect
{
public:
    BattleGravityBulletEffect()
    {
        speed = 2.413793f;
        has_ground_effect = 1;
    }

    virtual ~BattleGravityBulletEffect();

    virtual void update();

    virtual void fade_out();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    virtual void on_hit_actor();

    /**
     * @brief Choose the files of the smoke that follows the bullet on the ground.
     * @param model_data Model file.
     * @param particle_data Particle file.
     */
    void set_smoke_data(s32 model_data, s32 particle_data)
    {
        smoke_model_data = model_data;
        smoke_particle_data = particle_data;
    }

    float speed;
    BattleEffect* ground_effect;
    s16 ground_effect_slot;
    s16 ground_effect_pool;
    s32 smoke_model_data;
    s32 smoke_particle_data;
    u8 has_ground_effect;
    u8 unk479[0xB];
};

/**
 * @brief Update Gravity Bullet: create the bullet in front of the gun and let it go at the marker of the motion.
 * @param self Maria.
 */
void update_gravity_bullet_skill(BattleMariaActor* self);

#endif
