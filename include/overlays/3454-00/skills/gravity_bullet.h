#ifndef SO3_OVERLAYS_3454_00_SKILLS_GRAVITY_BULLET_H
#define SO3_OVERLAYS_3454_00_SKILLS_GRAVITY_BULLET_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class Battle2D9570Object5;
struct Battle2D8E10Object;
struct Battle2D9510Object;

/** Battle object with vtable D_160E50 in main data. */
class BattleGravityBulletEffect : public BattleEffect
{
public:
    BattleGravityBulletEffect()
    {
        ground_effect = 0;
        speed = 2.413793f;
        has_ground_effect = 1;
    }

    virtual ~BattleGravityBulletEffect();

    virtual void update();

    virtual void fade_out();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    virtual void on_hit_actor();

    float speed;
    Battle2D8E10Object* ground_effect;
    s16 ground_effect_slot;
    s16 ground_effect_pool;
    s32 ground_effect_serial;
    u8 ground_effect_data[0x8];
    u8 has_ground_effect;
    u8 unk479[0x7];
};

void* func_002D9510(Battle2D9510Object* self);

/**
 * @brief Update Gravity Bullet: create the bullet in front of the gun and let it go at the marker of the motion.
 * @param self Maria.
 */
void update_gravity_bullet_skill(Battle2D9570Object5* self);

#endif
