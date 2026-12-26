#ifndef SO3_OVERLAYS_3454_00_SKILLS_MAKOUSEN_OBJECT_H
#define SO3_OVERLAYS_3454_00_SKILLS_MAKOUSEN_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class BattleMakousenEffect;
class Battle2E5E60Object;
class BattleAlbelActor;

/** Battle object with vtable D_161470 in main data. */
class BattleMakousenEffect : public BattleEffect
{
public:
    BattleMakousenEffect()
    {
        state = 0;
        unk4cc = 0;
        unk4c8 = 0;
        scroll_phase = 0;
        second_scroll_phase = 0;
    }

    virtual ~BattleMakousenEffect();

    virtual void update();

    virtual void on_model_created();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    s32 breath_node;
    s32 second_breath_node;
    s32 scroll_phase;
    s32 second_scroll_phase;
    FieldVec4A particle_position;
    Battle2E5E60Object* emitter;
    void* victims;
    float unk488;
    u8 unk48c[0x38];
    s32 victim_count;
    s32 unk4c8;
    s32 unk4cc;
};

/** Vector whose constructor leaves the values alone. */
struct BattlePoint
{
    BattlePoint()
    {
    }

    float values[4];
};

/**
 * @brief Create the particle emitter of the effect. It also shows what is drained from the victims.
 * @param self Effect to work on.
 */
void create_makousen_particles(BattleMakousenEffect* self);

/**
 * @brief Stop Makousen early and fade out its effect.
 * @param self Actor to work on.
 */
void stop_albel_makousen(BattleAlbelActor* self);

#endif
