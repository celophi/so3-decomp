#ifndef SO3_OVERLAY_3454_BATTLE_SEQUENCER_MANAGER_H
#define SO3_OVERLAY_3454_BATTLE_SEQUENCER_MANAGER_H

#include "types.h"
#include "overlays/lib/clip_region.h"
#include "overlays/3454-00/battle_sequencer.h"

/** Runs the sound and vibration sequences of the actors, with vtable D_15ECE0 in main data. */
class BattleSequencerManager : public LibListObject
{
public:
    enum
    {
        SEQUENCER_COUNT = 36
    };

    /** @brief Start without sequencers. */
    BattleSequencerManager();

    virtual ~BattleSequencerManager();

    /** @brief Run every sequencer for one frame and delete the ones whose release time has come. */
    virtual void update();

    /**
     * @brief Delete a running sequencer once a number of ticks has passed.
     * @param sequencer Sequencer to delete, or null.
     * @param delay Ticks to wait; zero and less count as one.
     */
    void schedule_release(BattleSequencer* sequencer, s32 delay);

    /**
     * @brief Add a sequencer to the ones that are updated each frame.
     * @param sequencer Sequencer to add, or null.
     * @return One if there was a free slot, otherwise zero.
     */
    s32 add(BattleSequencer* sequencer);

    /**
     * @brief Put a sequencer into the first free slot.
     * @param sequencer Sequencer to add, or null.
     * @return Whether there was a free slot.
     */
    // TODO: My guess is this and add were one inline function; the boss dying effect needs the bool result.
    inline bool add_to_free_slot(BattleSequencer* sequencer)
    {
        if (sequencer == 0)
        {
            return false;
        }

        BattleSequencer** entry = sequencers;

        for (s32 slot = 0; slot < SEQUENCER_COUNT; slot++, entry++)
        {
            if (*entry == 0)
            {
                sequencer->slot = slot;
                *entry = sequencer;
                return true;
            }
        }

        return false;
    }

    BattleSequencer* sequencers[SEQUENCER_COUNT];
    s32 release_ticks[SEQUENCER_COUNT];
};

#endif
