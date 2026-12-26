#ifndef SO3_OVERLAYS_3253_00_EFFECTS_BREATH_OBJECT_H
#define SO3_OVERLAYS_3253_00_EFFECTS_BREATH_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_emitters.h"
#include "overlays/3454-00/battle_models.h"

class BattleSequencer;
class LibLight;
class LibTransform;

/** Object that battle_create_breath creates and registers, with vtable D_16F680. */
class BattleBreathObject : public BattleTimedEmitter, public BattleImageModelOwner
{
public:
    BattleBreathObject()
    {
        node = 0;
        sequencer = 0;
        light = 0;
        is_ending = 0;
        uses_vertical_axis = 0;
    }

    virtual ~BattleBreathObject();

    /** @brief Advance the object. */
    virtual void update();

    virtual s32 create_model(const void* settings);

    virtual void set_default_settings(void* settings);

    /** @brief Make the model emit its next particles. */
    virtual void emit()
    {
        ((BattleBreathModel*)model)->update_emission();
    }

    /**
     * @brief Tell whether the last particle of the model is gone.
     * @return Whether it is.
     */
    virtual bool has_finished()
    {
        return !has_live_cells();
    }

    virtual void stop();

    /**
     * @brief Start a sequence at the node the breath comes from.
     * @param data Sequence data.
     */
    void start_breath_sequencer(void* data);

    /**
     * @brief Give up the sequencer and let it run a little longer.
     * @param delay Ticks after which it is deleted.
     */
    inline void release_sequencer(s32 delay)
    {
        if (sequencer != 0)
        {
            g_battle->app->sequencers->schedule_release(sequencer, delay);
            sequencer = 0;
        }
    }

    BattleSequencer* sequencer;
    LibTransform* node;
    LibLight* light;
    float light_intensity;
    float light_fade_in_rate;
    float light_fade_out_rate;
    float light_time;
    u8 light_phase;
    u8 uses_vertical_axis;
    u8 unk5e[0x2];
};

BattleBreathObject* battle_create_breath(void* owner, void* settings, s32 node, u8 start_mode, u16 uses_vertical_axis, float distance);

#endif
