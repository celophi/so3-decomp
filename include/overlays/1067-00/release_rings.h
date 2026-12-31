#ifndef SO3_OVERLAYS_1067_00_RELEASE_RINGS_H
#define SO3_OVERLAYS_1067_00_RELEASE_RINGS_H

#include "types.h"
#include "overlays/1067-00/CharacterManager.h"

class FieldReleaseRings;

enum
{
    RELEASE_RING_SIZE = 128
};

/**
 * View of a release ring entry: FieldObject's first virtual slots, with the slot 0x24 handler taking the word
 * the ring passes it.
 */
// TODO: The ring calls unload's slot with a zero word, but FieldObject's overrides call their bases
// without one; I don't know the ring's real element type yet.
class FieldReleaseEntry
{
public:
    virtual ~FieldReleaseEntry();

    virtual s32 get_default_list_kind();

    virtual void release();

    virtual void update();

    virtual void reserved_slot_5();

    virtual void restore_visibility();

    virtual s32 load_resource(s32 key);

    /**
     * @brief Release the entry.
     * @param value Always zero from the ring.
     */
    virtual void unload(s32 value);
};

/**
 * Field context release queue: one ring of objects to delete and one ring of objects to release, each with
 * RELEASE_RING_SIZE slots and a write index that starts one ahead of the read index.
 */
class FieldReleaseRings : public FieldListObject
{
public:
    /** @brief Start both rings empty. */
    FieldReleaseRings();

    /** @brief Delete and release everything still queued, then destroy the queue. */
    virtual ~FieldReleaseRings();

    /**
     * @brief Report the queue's list kind.
     * @return Always 8.
     */
    virtual s32 get_default_list_kind();

    /** @brief Release or delete up to six queued objects. */
    virtual void update();

    /**
     * @brief Release and delete the queued objects: at most six in all when limited, otherwise every one, draining the
     *        resident release queues after each.
     * @param limited Nonzero stops after six objects.
     */
    void release_queued(s32 limited);

    /**
     * @brief Test whether either ring still holds queued objects.
     * @return Whether an entry remains.
     */
    bool has_pending() const
    {
        s32 next = delete_read + 1;

        if (next >= RELEASE_RING_SIZE)
        {
            next = 0;
        }

        if (delete_write != next)
        {
            return true;
        }

        next = release_read + 1;

        if (next >= RELEASE_RING_SIZE)
        {
            next = 0;
        }

        if (release_write != next)
        {
            return true;
        }

        return false;
    }

    s32 delete_write;
    s32 delete_read;
    s32 delete_count;
    FieldListObject* deletes[RELEASE_RING_SIZE];
    s32 release_write;
    s32 release_read;
    void* releases[RELEASE_RING_SIZE];
};

/**
 * @brief Step a ring index, wrapping at the ring size.
 * @param index Current index.
 * @return The next index.
 */
static inline s32 ring_next(s32 index)
{
    s32 next = index + 1;

    if (next >= RELEASE_RING_SIZE)
    {
        next = 0;
    }

    return next;
}

/**
 * @brief Test whether either ring holds an entry.
 * @param rings Queue to test.
 * @return True when the delete or the release ring is not empty.
 */
static inline bool rings_pending(const FieldReleaseRings* rings)
{
    if (rings->delete_write != ring_next(rings->delete_read))
    {
        return true;
    }

    if (rings->release_write != ring_next(rings->release_read))
    {
        return true;
    }

    return false;
}

#endif
