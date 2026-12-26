#ifndef SO3_OVERLAYS_3454_00_CHARACTERS_VIBRATION_SOUND_SEQUENCER_H
#define SO3_OVERLAYS_3454_00_CHARACTERS_VIBRATION_SOUND_SEQUENCER_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/lib/clip_region.h"

struct Battle262920Object;
struct Battle2631D0Object2;
struct Battle2631D0Object3;
struct Battle263400Object4;
class BattleSequencer;

/** Runs the sound and vibration sequences of the actors, with vtable D_15ECE0 in main data. */
class BattleSequencerManager : public LibListObject
{
public:
    BattleSequencerManager();

    virtual ~BattleSequencerManager();

    /** Run every sequencer for one frame and delete the ones whose release time has come. */
    virtual void update();

    u8 unk14[0x120];
};

/**
 * @brief Clear a sequencer so that it plays nothing.
 * @param self Sequencer to clear.
 */
void clear_sequencer(Battle263400Object4* self);

/**
 * @brief Construct an empty sequencer.
 * @param sequencer Sequencer to construct.
 * @return The sequencer.
 */
void* construct_battle_sequencer(void* sequencer);

/**
 * @brief Delete a running sequencer once a number of ticks has passed.
 * @param manager Sequencer manager that holds it.
 * @param sequencer Sequencer to delete, or null.
 * @param delay Ticks to wait; zero and less count as one.
 */
void schedule_sequencer_release(void* manager, void* sequencer, s32 delay);

/**
 * @brief Add a sequencer to the ones that are updated each frame.
 * @param self Sequencer manager.
 * @param sequencer Sequencer to add.
 * @return 1 if there was a free slot, otherwise 0.
 */
s32 add_sequencer(Battle262920Object* self, BattleSequencer* sequencer);

/**
 * @brief Advance a sequencer and run the entries whose conditions are met.
 *
 * An entry waits for its time, for one of eight signals, or for several of these together. Each entry runs once.
 * Entries start or stop pad vibration, play voices, start, fade or stop sounds, or go to the virtual handler for
 * other commands.
 *
 * @param sequencer Sequencer to advance.
 */
void update_sequencer(void* sequencer);

/**
 * @brief Give a sequencer its data and count the conditions of each entry.
 * @param self Sequencer to set up.
 * @param data Data that starts with the tag TSQf, or null.
 */
void set_sequencer_data(Battle2631D0Object2* self, Battle2631D0Object3* data);

#endif
