#ifndef SO3_OVERLAYS_3454_00_SKILLS_GRAVITY_BULLET_H
#define SO3_OVERLAYS_3454_00_SKILLS_GRAVITY_BULLET_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_object_ref.h"
#include "overlays/3454-00/battle_effect.h"

class BattleEffect;
struct Battle2D9510Object;

/** Battle object with vtable D_160E50 in main data. */
class BattleGravityBulletEffect : public BattleEffect
{
public:
    BattleGravityBulletEffect()
    {
        ground_effect.object = 0;
        speed = 2.413793f;
        has_ground_effect = 1;
    }

    virtual ~BattleGravityBulletEffect();

    virtual void update();

    virtual void fade_out();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    /** @brief Go to the end of the bullet's motion and stop the effect on the ground. */
    void fade_out_gravity_bullet();

    /**
     * @brief Update the bullet: it gets faster on its way and can hit until tick 145. An effect follows it on the ground while it is less than 250 units above it.
     */
    void update_gravity_bullet();

    /**
     * @brief Load the bullet and create the effect that follows it on the ground.
     * @param model_data Model file.
     * @param animation_data Animation file, or zero.
     * @param shape_data Hit shape file, or zero.
     * @param owns_shape_data Nonzero to free the shape file with the effect.
     * @return Whether loading worked.
     */
    s32 load_gravity_bullet(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data);

    float speed;
    BattleEffectHandle<BattleEffect> ground_effect;
    s32 ground_effect_data[2];
    u8 has_ground_effect;
    u8 unk479[0x7];
};

void* func_002D9510(Battle2D9510Object* self);

#endif
