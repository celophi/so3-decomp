#ifndef SO3_OVERLAYS_LIB_UPDATE_LIST_H
#define SO3_OVERLAYS_LIB_UPDATE_LIST_H

#include "types.h"
#include "main/object.h"
#include "main/packet.h"
#include "main/dma_queue.h"
#include "gs.h"
#include "ee.h"
#include "main/microcode_loader.h"
#include "main/main.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "overlays/lib/counted_list.h"

#ifdef __cplusplus
class LibListObject;
class LibUpdateList;
#else
typedef struct LibListObject LibListObject;
typedef struct LibUpdateList LibUpdateList;
#endif

/** Partial list node; the leading bytes and full object extent are unknown. */
typedef struct LibListNode
{
    u8 unk00[8];
    struct LibListNode* next;
    s16 unk0c;
} LibListNode;
#ifdef __cplusplus

/**
 * @brief Detach an object from its owner.
 * @param object Intrusive receiver.
 */
extern "C" void lib_object_detach_owner(void* object);

/**
 * @brief Allocate the owned node-pointer buffer and store its capacity.
 * @param owner List that owns the buffer.
 * @param node_count Number of node pointers to allocate.
 */
extern "C" void lib_list_allocate_node_buffer(LibUpdateList* owner, s32 node_count);

/**
 * @brief Release the owned node buffer when no node buffer is active.
 * @param owner List that owns the buffer.
 * @return One if the buffer was released, or zero while a buffer is active.
 */
extern "C" s32 lib_list_release_node_buffer(LibUpdateList* owner);

/**
 * @brief Transfer one node count from the node's stored kind to a new kind.
 * @param owner List whose per-kind counts are updated.
 * @param node Node supplying the old kind.
 * @param new_kind Kind whose count is incremented.
 */
extern "C" void lib_list_change_node_kind_counts(LibUpdateList* owner, const LibListObject* node, s32 new_kind);

/**
 * @brief Update the owner's kind counts, then store the node's list kind.
 * @param node Node whose list kind is changed.
 * @param kind Kind passed to the owner; its low halfword is stored in the node.
 */
extern "C" void lib_object_set_list_kind(LibListObject* node, s32 kind);

/**
 * @brief Collect the list chain's nodes into an array grouped by list kind.
 * @param list First list whose nodes are collected.
 * @param items Array with room for every node in the chain.
 */
extern "C" void lib_list_collect_nodes_by_kind(LibUpdateList* list, void** items);

/**
 * @brief Give a list and every list chained after it the same active buffer owner.
 * @param list First list.
 * @param owner Owner of the active node buffer.
 */
extern "C" void func_004D68F0(LibUpdateList* list, LibUpdateList* owner);

/**
 * @brief Count the nodes of a list and every list chained after it.
 * @param list First list.
 * @return Total node count.
 */
extern "C" s32 func_004D69A0(LibUpdateList* list);

/**
 * @brief Add each list's per-kind prefix sums to the chain's kind offsets.
 * @param list First list whose counts are added.
 * @param offsets Array of NODE_KIND_COUNT offsets to update.
 */
extern "C" void lib_list_add_chain_kind_offsets(LibUpdateList* list, u32* offsets);
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Update one node of an update list.
 * @param list Update list that owns the node; unused.
 * @param node Node to update.
 */
void lib_update_list_update_node(void* list, void* node);

/**
 * @brief Detach the object from the owner stored at offset 0x10, then clear that pointer.
 * @param object Object to detach; the owner receives it through its virtual handler at vtable offset 0x1C.
 */
void lib_object_detach_owner(void* object);

/**
 * @brief Get the next node in a circular list traversal.
 * @param node Current node or list sentinel.
 * @return Next node, which may be the list sentinel.
 */
LibListNode* func_004D6DD0(const LibListNode* node);

/**
 * @brief Read the signed index used to select a node output counter.
 * @param node Current list node.
 * @return The sign-extended index value.
 */
s32 func_004D6DB0(const LibListNode* node);

/**
 * @brief Return the supplied object pointer.
 * @param object Object or subobject pointer.
 * @return The same pointer.
 */
void* func_004D6DE0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_004D66F0(void* object);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/** Partial list owner with resident vtable at 0x178DD0 and an owned node buffer. */
class LibUpdateList : public LibListReceiver
{
public:
    enum
    {
        DEFAULT_NODE_KIND = -1,
        NODE_KIND_COUNT = 17
    };

    /** @brief Initialize the list owner, kind counts, and node-buffer state. */
    LibUpdateList();

    /** @brief Release the owned node buffer and destroy the list base. */
    virtual ~LibUpdateList();

    /**
     * @brief Remove a registered node and clear its pending buffer entries.
     * @param object Node to remove.
     */
    virtual void remove_node(void* object);

    /**
     * @brief Run update handlers for registered nodes in list-kind order.
     *
     * Snapshot the list chain, skip null or detached nodes, and honor each
     * node's update flags. Derived lists can choose their own update order.
     */
    virtual void update_nodes();

    /**
     * @brief Register and append a node.
     * @param object Node to append.
     * @param kind List kind, or DEFAULT_NODE_KIND to use the node's virtual kind.
     */
    virtual void append_node(void* object, s32 kind);

    /**
     * @brief Register and prepend a node.
     * @param object Node to prepend.
     * @param kind List kind, or DEFAULT_NODE_KIND to use the node's virtual kind.
     */
    virtual void prepend_node(void* object, s32 kind);

    /**
     * @brief Register a node after a list position.
     * @param position Insertion position.
     * @param object Node to insert.
     * @param kind List kind, or DEFAULT_NODE_KIND to use the node's virtual kind.
     */
    virtual void insert_node_after(void* position, void* object, s32 kind);

    /**
     * @brief Set the next list in the chain.
     * @param attached List that follows this list.
     */
    virtual void set_next_list(void* attached)
    {
        next_list = static_cast<LibUpdateList*>(attached);
    }

    /** @brief Default handler that performs no work. */
    virtual void idle()
    {
    }

    u32 node_counts_by_kind[NODE_KIND_COUNT];
    u32 unk58;
    s32 active_node_index;
    s32 active_node_count;
    s32 node_buffer_capacity;
    void** owned_node_buffer;
    void** active_node_buffer;
    LibUpdateList* next_list;
    LibUpdateList* active_buffer_owner;
};
#endif

#endif
