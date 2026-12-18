#ifndef SO3_OVERLAYS_1067_00_TIMED_COMMAND_LIST_H
#define SO3_OVERLAYS_1067_00_TIMED_COMMAND_LIST_H

#include "types.h"
#include "overlays/1067-00/field_list.h"
#include "overlays/1067-00/object_lists.h"

/**
 * Partial class derived from FieldListObject, with vtable D_150440 in main
 * data. Its storage is released through the Lib heap.
 */
class FieldCommandNode : public FieldListObject
{
public:
    /** @brief Initialize the command word. */
    FieldCommandNode()
    {
        unk18 = 0;
    }

    /**
     * @brief Set the command word.
     * @param code Command word.
     */
    void set_code(u32 code)
    {
        unk18 = code;
    }

    u8 unk14[4];
    u32 unk18;

    /**
     * @brief Allocate storage from the Lib heap.
     * @param size Requested byte count.
     * @return Allocated storage, or null.
     */
    static void* operator new(u32 size);

    virtual ~FieldCommandNode()
    {
    }

    /** @brief Detach the command node and add it to the resident queue. */
    virtual void release()
    {
        lib_object_detach_owner(this);
        resident_enqueue_object(g_resident_release_queues, this);
    }

    /**
     * @brief Run the command for this frame.
     * @return Nonzero once the command has finished and can be removed.
     */
    virtual s32 execute() = 0;

    /**
     * @brief Release the object's storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);
};

/** Counted command list with a timer. */
class FieldCommandList : public FieldUpdateList
{
public:
    FieldCommandList()
    {
        unk78 = 0;
    }

    /** @brief Destroy the command list. */
    virtual ~FieldCommandList();

    /**
     * @brief Test the timer and remaining node count.
     * @return One when the timer is active or nodes remain.
     */
    virtual s32 is_finished();

    /** @brief Wait out the delay, then run the queued commands in order, removing each one that finishes. */
    virtual void update_nodes();

    float unk78;
};

/**
 * @brief Report whether a list traversal has reached a null link.
 * @param node Traversal link to inspect.
 * @return True when the link is null.
 */
static inline bool null_node(const FieldListLinks* node)
{
    if (node)
    {
        return false;
    }

    return true;
}

#endif
