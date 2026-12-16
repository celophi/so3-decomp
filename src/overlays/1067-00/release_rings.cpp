#include "include_asm.h"
#include "types.h"
#include "overlays/1067-00/release_rings.h"
#include "main/resident_data.h"
#include "main/release_queue.h"
#include "sdk/main/libkernl_00121940.h"

extern "C" {

/** @brief Release or delete up to six queued objects. */
void FieldClass153590::update()
{
    func_0024CC40(this, 1);
}

/**
 * @brief Report the queue's list kind.
 * @return Always 8.
 */
s32 FieldClass153590::get_default_list_kind()
{
    return 8;
}

/**
 * @brief Release and delete the queued objects: at most six in all when limited, otherwise every one, draining the
 *        resident release queues after each.
 * @param rings Release queue.
 * @param limited Nonzero stops after six objects.
 */
void func_0024CC40(FieldClass153590* rings, s32 limited)
{
    s8 count = 0;

    if (rings_pending(rings))
    {
        FlushCache(0);
    }

    for (;;)
    {
        s32 next = ring_next(rings->release_read);

        if (next == rings->release_write)
        {
            break;
        }

        void** slot = &rings->releases[next];
        static_cast<FieldReleaseEntry*>(*slot)->func_00204E40(0);
        *slot = 0;
        rings->release_read = next;

        if (limited)
        {
            if (++count >= 6)
            {
                return;
            }
        }
        else
        {
            resident_drain_release_queues(g_resident_release_queues);
        }
    }

    for (;;)
    {
        s32 next = ring_next(rings->delete_read);

        if (next == rings->delete_write)
        {
            break;
        }

        FieldListObject** slot = &rings->deletes[next];
        delete *slot;

        *slot = 0;
        rings->delete_read = next;
        rings->delete_count--;

        if (limited)
        {
            if (++count >= 6)
            {
                return;
            }
        }
        else
        {
            resident_drain_release_queues(g_resident_release_queues);
        }
    }
}

/**
 * @brief Test whether the release ring is full.
 * @param rings Queue to test.
 * @return True when the write index has caught up with the read index.
 */
static inline bool release_full(const FieldClass153590* rings)
{
    return rings->release_read == rings->release_write;
}

/**
 * @brief Test whether the delete ring is full.
 * @param rings Queue to test.
 * @return True when the write index has caught up with the read index.
 */
static inline bool delete_full(const FieldClass153590* rings)
{
    return rings->delete_read == rings->delete_write;
}

/**
 * @brief Queue an object to be released.
 * @param queue Release queue.
 * @param object Object to queue; null succeeds without queueing.
 * @return One when queued or null, zero when the ring is full.
 */
s32 func_0024CE10(void* queue, void* object)
{
    FieldClass153590* rings = static_cast<FieldClass153590*>(queue);

    if (object == 0)
    {
        return 1;
    }

    if (release_full(rings))
    {
        return 0;
    }

    rings->releases[rings->release_write++] = object;

    if (rings->release_write >= 0x80)
    {
        rings->release_write = 0;
    }

    return 1;
}

/**
 * @brief Queue an object to be deleted.
 * @param queue Release queue.
 * @param object Object to queue; null succeeds without queueing.
 * @return One when queued or null, zero when the ring is full.
 */
s32 func_0024CE80(void* queue, void* object)
{
    FieldClass153590* rings = static_cast<FieldClass153590*>(queue);

    if (object == 0)
    {
        return 1;
    }

    if (delete_full(rings))
    {
        return 0;
    }

    rings->deletes[rings->delete_write++] = static_cast<FieldListObject*>(object);

    if (rings->delete_write >= 0x80)
    {
        rings->delete_write = 0;
    }

    rings->delete_count++;
    return 1;
}

/** @brief Delete and release everything still queued, then destroy the queue. */
FieldClass153590::~FieldClass153590()
{
    func_0024CC40(this, 0);
}

/** @brief Start both rings empty. */
FieldClass153590::FieldClass153590()
{
    delete_write = 1;
    delete_read = 0;
    release_write = 1;
    release_read = 0;
    delete_count = 0;
}
}
