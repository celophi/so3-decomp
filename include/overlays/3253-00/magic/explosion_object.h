#ifndef SO3_OVERLAYS_3253_00_MAGIC_EXPLOSION_OBJECT_H
#define SO3_OVERLAYS_3253_00_MAGIC_EXPLOSION_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class BattleScreenFade;

/** Battle object with vtable D_166500 in main data. */
class BattleExplosionEffect : public BattleEffect
{
public:
    virtual ~BattleExplosionEffect();

    virtual void update();

    virtual void on_model_created();

    virtual void fade_out();

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    u8 hit_actors[0x2C];
    BattleScreenFade* flash;
    s16 flash_slot;
    s16 flash_pool;
    s32 emitter_node;
    void* ground_rings;
    float ring_timer;
    s32 hit_count;
    u8 is_inner_hit;
    u8 is_burning;
    u8 is_cut_short;
    u8 unk4a7[0x9];
};

#endif
