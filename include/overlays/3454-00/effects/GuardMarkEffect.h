#ifndef SO3_OVERLAYS_3454_00_EFFECTS_GUARDMARKEFFECT_H
#define SO3_OVERLAYS_3454_00_EFFECTS_GUARDMARKEFFECT_H

#include "types.h"
#include "overlays/lib/light.h"
#include "overlays/3454-00/battle_emitters.h"
#include "overlays/3454-00/battle_models.h"

class BattleActor;

/** Waves, sparks and light in front of an actor who guards, with vtable D_16EDF0 in main data. */
class BattleGuardMark : public BattlePooledEffect
{
public:
    enum Step
    {
        STEP_START,
        STEP_SECOND_WAVE,
        STEP_THIRD_WAVE,
        STEP_WAIT_FOR_SPARKS
    };

    BattleGuardMark(BattleActor* target, const FieldVec4A* hit_point);

    virtual ~BattleGuardMark();

    /** Send three waves shortly after each other, let the light fade, and end once the sparks are gone. */
    virtual void update();

    /** Create the waves, the sparks and the light. */
    virtual s32 create();

    /**
     * @brief Create the model of the waves.
     * @return The model, or null.
     */
    BattleMultiWaveModel* create_waves();

    /**
     * @brief Create the sparks that fly off the mark.
     * @param texture Texture with the image of a spark.
     */
    void create_sparks(s32 texture);

    /** @brief Create a white light at the mark. */
    void create_light();

    /** @brief Start the next wave. */
    void add_wave();

    /** @brief Let the waves end on their own. */
    void release_waves()
    {
        if (waves != 0)
        {
            waves->ends_when_idle = 1;
            waves = 0;
        }
    }

    /** @brief Remove the light. */
    void destroy_light()
    {
        if (light != 0)
        {
            light->destroy();
            light = 0;
        }
    }

    FieldVec4A position;
    FieldVec4A direction;
    BattleMultiWaveModel* waves;
    BattleSparkEmitter* spark_emitter;
    LibLight* light;
    float time;
    u8 step;
};

#endif
