#ifndef SO3_OVERLAYS_3454_00_BATTLE_VOICE_QUEUE_H
#define SO3_OVERLAYS_3454_00_BATTLE_VOICE_QUEUE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"

class BattleActor;

/**
 * Base of the queues that play up to four voice lines one after the other, each after a delay, with vtable D_15BF40 in
 * main data. The queue deletes itself once every line has finished.
 */
class BattleVoiceQueue : public LibListObject
{
public:
    /** @brief Start with an empty queue and count it as running. */
    BattleVoiceQueue();

    /** @brief Take the queue off the count of running ones. */
    virtual ~BattleVoiceQueue();

    /** @brief Start the lines whose turn it is, and delete the queue when all have finished. */
    virtual void update();

    /**
     * @brief Start one line and keep its voice.
     * @param index Which line.
     */
    virtual void start_line(s32 index) = 0;

    s32 line_count;
    s32 is_started;
    s32 finished_count;
    s32 turn;
    float delay_scale;
    s32 files[4];
    s32 data[4];
    BattleActor* actors[4];
    s32 states[4];
    s32 voices[4];
    float delays[4];
    u8 has_length[4];
};

/** Voice line queue with vtable D_15BF00 in main data. */
class BattleEndVoiceQueue : public BattleVoiceQueue
{
public:
    /** @brief Wait 0.18 of each line's length before the next. */
    BattleEndVoiceQueue()
    {
        delay_scale = 0.18f;
    }

    virtual ~BattleEndVoiceQueue();

    virtual void start_line(s32 index);
};

/** Voice line queue with vtable D_15BF20 in main data. */
class BattleStartVoiceQueue : public BattleVoiceQueue
{
public:
    /** @brief Wait three quarters of each line's length before the next. */
    BattleStartVoiceQueue()
    {
        delay_scale = 0.75f;
    }

    virtual ~BattleStartVoiceQueue();

    virtual void start_line(s32 index);
};

#endif
