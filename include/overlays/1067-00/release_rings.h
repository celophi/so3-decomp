#ifndef SO3_OVERLAYS_1067_00_RELEASE_RINGS_H
#define SO3_OVERLAYS_1067_00_RELEASE_RINGS_H

#include "types.h"
#include "overlays/1067-00/object_lists.h"

#ifdef __cplusplus
class FieldClass153590;
#else
typedef struct FieldClass153590 FieldClass153590;
#endif

#ifdef __cplusplus

/**
 * @brief Release and delete the queued objects: at most six in all when limited, otherwise every one, draining the
 *        resident release queues after each.
 * @param rings Release queue.
 * @param limited Nonzero stops after six objects.
 */
extern "C" void func_0024CC40(FieldClass153590* rings, s32 limited);

/**
 * Field context release queue: one ring of objects to delete and one ring of objects to release, each with 0x80 slots
 * and a write index that starts one ahead of the read index.
 */
/**
 * View of a release ring entry: FieldClass150F90's first virtual slots, with the slot 0x24 handler taking the word
 * the ring passes it.
 */
// TODO: The ring calls func_00204E40's slot with a zero word, but FieldClass150F90's overrides call their bases
// without one; I don't know the ring's real element type yet.
class FieldReleaseEntry
{
public:
    virtual ~FieldReleaseEntry();

    virtual s32 get_default_list_kind();

    virtual void func_001DD7B0();

    virtual void update();

    virtual void func_001DD410();

    virtual void func_00204210();

    virtual s32 func_00204A10(s32 key);

    /**
     * @brief Release the entry.
     * @param value Always zero from the ring.
     */
    virtual void func_00204E40(s32 value);
};

class FieldClass153590 : public FieldListObject
{
public:
    /** @brief Start both rings empty. */
    FieldClass153590();

    /** @brief Delete and release everything still queued, then destroy the queue. */
    virtual ~FieldClass153590();

    /**
     * @brief Report the queue's list kind.
     * @return Always 8.
     */
    virtual s32 get_default_list_kind();

    /** @brief Release or delete up to six queued objects. */
    virtual void update();

    s32 delete_write;
    s32 delete_read;
    s32 delete_count;
    FieldListObject* deletes[0x80];
    s32 release_write;
    s32 release_read;
    void* releases[0x80];
};

/**
 * @brief Step a ring index, wrapping at the ring size.
 * @param index Current index.
 * @return The next index.
 */
static inline s32 ring_next(s32 index)
{
    s32 next = index + 1;

    if (next >= 0x80)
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
static inline bool rings_pending(const FieldClass153590* rings)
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

#endif
