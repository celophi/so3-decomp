#ifndef SO3_OVERLAYS_LIB_COUNTED_LIST_H
#define SO3_OVERLAYS_LIB_COUNTED_LIST_H

#include "types.h"
#include "main/object.h"
#include "main/packet.h"

#ifdef __cplusplus

/** Virtual intrusive-link root. */
class LibLink
{
public:
    virtual ~LibLink()
    {
    }
};
/** Intrusive list sentinel initialized by the resident list constructor. */
class LibListSentinel : public LibLink
{
public:
    /** @brief Clear the intrusive links before a sentinel owner installs itself. */
    LibListSentinel() : previous(0), next(0)
    {
    }

    virtual ~LibListSentinel()
    {
    }

    LibListSentinel* previous;
    LibListSentinel* next;
};
/** 0x14-byte list receiver with the virtual pointer after its sentinel and count. */
class LibListReceiver
{
public:
    LibListSentinel sentinel;
    u32 node_count;

    /** @brief Initialize the list receiver. */
    LibListReceiver();

    virtual ~LibListReceiver();

    /**
     * @brief Append a node to the end of the list.
     * @param node Node to append.
     */
    virtual void append(void* node);

    /**
     * @brief Prepend a node to the beginning of the list.
     * @param node Node to prepend.
     */
    virtual void prepend(void* node);

    /**
     * @brief Link a node after a list position.
     * @param position Insertion position.
     * @param node Node to insert.
     */
    virtual void insert_after(void* position, void* node);

    /**
     * @brief Unlink a node and clear its list links.
     * @param node Node to remove.
     */
    virtual void unlink(void* node);

    /**
     * @brief Return how many nodes the list holds.
     * @return Node count.
     */
    u32 get_node_count() const;
};

/**
 * @brief Test whether a list walk has come back to the list.
 * @param list List sentinel.
 * @param node Current node.
 * @return Whether node is the sentinel.
 */
static inline bool at_list_end(const LibListSentinel* list, const LibListSentinel* node)
{
    if (list == node)
    {
        return true;
    }

    return false;
}
#endif

#endif
