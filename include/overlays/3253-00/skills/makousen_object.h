#ifndef SO3_OVERLAYS_3253_00_SKILLS_MAKOUSEN_OBJECT_H
#define SO3_OVERLAYS_3253_00_SKILLS_MAKOUSEN_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_emitters.h"
#include "overlays/lib/vector.h"

class BattleActor;
class BattleAlbelActor;

/** Part of the breath model that a phase scrolls. */
struct MakousenBreath
{
    u8 unk00[0x7D4];
    float scroll_phase;
};

/** Actor that Makousen can drain, with the ticks until it can be drained again. */
struct MakousenVictim
{
    BattleActor* actor;
    float delay;
};

/** Battle object with vtable D_15CA50 in main data. */
class BattleMakousenEffect : public BattleEffect
{
public:
    BattleMakousenEffect()
    {
        state = 0;
        unk4cc = 0;
        unk4c8 = 0;
        scroll_phases[0] = 0.0f;
        scroll_phases[1] = 0.0f;
    }

    virtual ~BattleMakousenEffect();

    virtual void update();

    virtual void on_model_created();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    MakousenBreath* breath_nodes[2];
    float scroll_phases[2];
    FieldVec4A particle_position;
    BattleSparkEmitter* emitter;
    MakousenVictim victims[8];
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
