#include "overlays/lib/texture_scroll_channel.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_00137290.h"
#include "main/heap.h"
#include "main/dma_queue.h"
#include "overlays/lib/semaphore.h"
#include "sdk/main/libdma_0012B2C8.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "sdk/main/libkernl_00121940.h"
#include "main/stream_thread.h"
#include "overlays/lib/image_capture.h"
#include "overlays/lib/palette_blend_channel.h"
#include "overlays/lib/occluder.h"
#include "overlays/lib/ui_object.h"
#include "overlays/lib/image_animation.h"
#include "overlays/lib/scene_objects.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/matrix_vu0.h"
#include "vu0.h"
#include "overlays/lib/cull_vu0.h"
#include "overlays/lib/quaternion_vu0.h"
#include "overlays/lib/direction_vu0.h"
#include "overlays/lib/quaternion_inlines.h"
#include "ee.h"
#include "overlays/lib/scratchpad_texture_cache.h"
#include "clamp.h"
#include "main/resident_data.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "include_asm.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/render_channel.h"
#include "overlays/lib/model.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/palette_blend_vu0.h"
#include "overlays/lib/display_manager_inlines.h"

extern "C" void func_004D6C20(LibUpdateList* list, void** items, u32* offsets);

// TODO: The renderer's destructor inlines this member's destructor, so it's inline here; its out-of-line copy still
// comes from the vtable.
/** @brief Destroy the list. */
inline LibClass178B30::~LibClass178B30()
{
}

/**
 * @brief Remove the object from its owner and clear the owner pointer.
 * @param object Object whose owner receives the removal callback.
 */
extern "C" void lib_object_detach_owner(void* object)
{
    LibListObject* node = static_cast<LibListObject*>(object);

    if (node->owner)
    {
        node->owner->remove_node(object);
    }

    node->owner = 0;
}

/**
 * @brief Update the owner's kind counts, then store the node's list kind.
 * @param node Node whose list kind is changed.
 * @param kind Kind passed to the owner; its low halfword is stored in the node.
 */
extern "C" void lib_object_set_list_kind(LibListObject* node, s32 kind)
{
    if (node->owner)
    {
        lib_list_change_node_kind_counts(node->owner, node, kind);
    }

    node->list_kind = kind;
}

/**
 * @brief Release the owned node buffer when no node buffer is active.
 * @param owner List that owns the buffer.
 * @return One if the buffer was released, or zero while a buffer is active.
 */
extern "C" s32 lib_list_release_node_buffer(LibUpdateList* owner)
{
    if (owner->active_node_buffer)
    {
        return 0;
    }

    delete[] owner->owned_node_buffer;
    owner->owned_node_buffer = 0;
    owner->node_buffer_capacity = 0;
    return 1;
}

/**
 * @brief Allocate the owned node-pointer buffer and store its capacity.
 * @param owner List that owns the buffer.
 * @param node_count Number of node pointers to allocate.
 */
extern "C" void lib_list_allocate_node_buffer(LibUpdateList* owner, s32 node_count)
{
    owner->owned_node_buffer = new (0) void*[node_count];
    owner->node_buffer_capacity = node_count;
}

extern "C" void func_004D66F0(void* object)
{
}

/**
 * @brief Update one node of an update list.
 * @param list Update list that owns the node; unused.
 * @param node Node to update.
 */
void lib_update_list_update_node(void* list, void* node)
{
    static_cast<LibListObject*>(node)->update();
}

/**
 * @brief Update every node of this list and the lists chained after it: collect them into one buffer grouped by
 *        kind, then update each listed node in order. A node whose object_kind has bit 1 set is skipped, bit 2 clears
 *        its matrix state first, and bit 4 runs its update on the scratchpad stack.
 */
void LibUpdateList::update_nodes()
{
    ee_clear_breakpoints();
    active_node_count = node_count;

    if (next_list)
    {
        active_node_count += func_004D69A0(next_list);
    }

    if (active_node_count == 0)
    {
        return;
    }

    if (owned_node_buffer)
    {
        active_node_buffer = owned_node_buffer;
    }
    else
    {
        active_node_buffer = new (0) void*[active_node_count];
    }

    if (active_node_buffer == 0)
    {
        return;
    }

    lib_list_collect_nodes_by_kind(this, active_node_buffer);

    if (next_list)
    {
        func_004D68F0(next_list, this);
    }

    for (active_node_index = 0; active_node_index < active_node_count; active_node_index++)
    {
        LibListObject* node = static_cast<LibListObject*>(active_node_buffer[active_node_index]);

        if (node == 0 || !node->is_listed)
        {
            continue;
        }

        u8 kind = node->object_kind;

        if (kind)
        {
            if (kind & 2)
            {
                static_cast<LibTransformOwner*>(node)->matrix_ready = 0;
                static_cast<LibTransformOwner*>(node)->unk51 = 0;
            }

            if (kind & 1)
            {
                continue;
            }

            if (kind & 4)
            {
                ee_enter_scratchpad_stack();
                node->update();
                ee_leave_scratchpad_stack();
                continue;
            }
        }

        node->update();
    }

    active_node_index = -1;

    if (owned_node_buffer == 0)
    {
        delete[] active_node_buffer;
    }

    active_node_buffer = 0;

    if (next_list)
    {
        func_004D68F0(next_list, 0);
    }
}

// TODO: The target unrolls the recursion eight calls deep, which only happens with auto inlining and an inline depth
// of eight around it.
#pragma push
#pragma auto_inline on
#pragma inline_depth(8)

/**
 * @brief Give a list and every list chained after it the same active buffer owner.
 * @param list First list.
 * @param owner Owner of the active node buffer.
 */
extern "C" void func_004D68F0(LibUpdateList* list, LibUpdateList* owner)
{
    list->active_buffer_owner = owner;

    if (list->next_list)
    {
        func_004D68F0(list->next_list, owner);
    }
}

/**
 * @brief Return how many nodes the list holds.
 * @return Node count.
 */
inline u32 LibListReceiver::get_node_count() const
{
    return node_count;
}

/**
 * @brief Count the nodes of a list and every list chained after it.
 * @param list First list.
 * @return Total node count.
 */
extern "C" s32 func_004D69A0(LibUpdateList* list)
{
    s32 count = list->get_node_count();

    if (list->next_list)
    {
        count += func_004D69A0(list->next_list);
    }

    return count;
}
#pragma pop

/**
 * @brief Collect the list chain's nodes into an array grouped by list kind.
 * @param list First list whose nodes are collected.
 * @param items Array with room for every node in the chain.
 */
extern "C" void lib_list_collect_nodes_by_kind(LibUpdateList* list, void** items)
{
    u32 offsets[LibUpdateList::NODE_KIND_COUNT];
    u32 count = 0;

    for (s32 kind = 0; kind < LibUpdateList::NODE_KIND_COUNT; ++kind)
    {
        offsets[kind] = count;
        count += list->node_counts_by_kind[kind];
    }

    if (list->next_list)
    {
        lib_list_add_chain_kind_offsets(list->next_list, offsets);
    }

    LibListSentinel* link = &list->sentinel;

    for (;;)
    {
        link = link->next;

        if (&list->sentinel == link)
        {
            break;
        }

        LibListObject* node = reinterpret_cast<LibListObject*>(link);
        items[offsets[node->list_kind]++] = node;
    }

    if (list->next_list)
    {
        func_004D6C20(list->next_list, items, offsets);
    }
}

// TODO: The target inlines the recursion three levels deep and calls the traversal helpers' out-of-line copies at the
// last level, so the helpers are inline here and auto inlining runs at depth three.
#pragma push
#pragma auto_inline on
#pragma inline_depth(3)

/**
 * @brief Read the signed index used to select a node output counter.
 * @param node Current list node.
 * @return The sign-extended index value.
 */
extern "C" inline s32 func_004D6DB0(const LibListNode* node)
{
    return node->unk0c;
}

/**
 * @brief Test whether a list traversal has reached its sentinel.
 * @param sentinel List sentinel.
 * @param node Current node.
 * @return True if node is the sentinel.
 */
extern "C" inline bool func_004D6DC0(const void* sentinel, const void* node)
{
    return sentinel == node;
}

/**
 * @brief Get the next node in a circular list traversal.
 * @param node Current node or list sentinel.
 * @return Next node, which may be the list sentinel.
 */
extern "C" inline LibListNode* func_004D6DD0(const LibListNode* node)
{
    return node->next;
}

/**
 * @brief Return the supplied object pointer.
 * @param object Object or subobject pointer.
 * @return The same pointer.
 */
extern "C" inline void* func_004D6DE0(void* object)
{
    return object;
}

/**
 * @brief Put the nodes of a list and every list chained after it into an array grouped by list kind.
 * @param list First list.
 * @param items Array with room for every node in the chain.
 * @param offsets Next free position for each list kind; advanced past each node placed.
 */
extern "C" void func_004D6C20(LibUpdateList* list, void** items, u32* offsets)
{
    LibListNode* node = static_cast<LibListNode*>(func_004D6DE0(list));

    for (;;)
    {
        node = func_004D6DD0(node);

        if (func_004D6DC0(list, node))
        {
            break;
        }

        items[offsets[func_004D6DB0(node)]++] = node;
    }

    if (list->next_list)
    {
        func_004D6C20(list->next_list, items, offsets);
    }
}
#pragma pop

/**
 * @brief Add each list's per-kind prefix sums to the chain's kind offsets.
 * @param list First list whose counts are added.
 * @param offsets Array of NODE_KIND_COUNT offsets to update.
 */
extern "C" inline void lib_list_add_chain_kind_offsets(LibUpdateList* list, u32* offsets)
{
    u32 count = 0;

    for (s32 kind = 0; kind < LibUpdateList::NODE_KIND_COUNT; ++kind)
    {
        offsets[kind] += count;
        count += list->node_counts_by_kind[kind];
    }

    if (list->next_list)
    {
        lib_list_add_chain_kind_offsets(list->next_list, offsets);
    }
}

/**
 * @brief Remove a registered node and clear its pending buffer entries.
 * @param object Node to remove.
 */
void LibUpdateList::remove_node(void* object)
{
    LibListObject* node = static_cast<LibListObject*>(object);
    --node_counts_by_kind[node->list_kind];
    node->is_listed = 0;
    node->owner = 0;
    void** buffer = active_node_buffer;

    if (buffer)
    {
        s32 count = active_node_count;
        s32 i = active_node_index + 1;

        for (; i < count; ++i)
        {
            if (buffer[i] == object)
            {
                buffer[i] = 0;
            }
        }
    }
    else if (active_buffer_owner)
    {
        s32 count = active_buffer_owner->active_node_count;
        void** owner_buffer = active_buffer_owner->active_node_buffer;
        s32 i = active_buffer_owner->active_node_index + 1;

        for (; i < count; ++i)
        {
            if (owner_buffer[i] == object)
            {
                owner_buffer[i] = 0;
            }
        }
    }

    LibListReceiver::unlink(object);
}

/**
 * @brief Transfer one node count from the node's stored kind to a new kind.
 * @param owner List whose per-kind counts are updated.
 * @param node Node supplying the old kind.
 * @param new_kind Kind whose count is incremented.
 */
extern "C" void lib_list_change_node_kind_counts(LibUpdateList* owner, const LibListObject* node, s32 new_kind)
{
    --owner->node_counts_by_kind[node->list_kind];
    ++owner->node_counts_by_kind[new_kind];
}

/**
 * @brief Register a node after a list position.
 * @param position Insertion position.
 * @param object Node to insert.
 * @param kind List kind, or DEFAULT_NODE_KIND to use the node's virtual kind.
 */
void LibUpdateList::insert_node_after(void* position, void* object, s32 kind)
{
    LibListObject* node = static_cast<LibListObject*>(object);

    if (kind < NODE_KIND_COUNT)
    {
        if (node->owner == 0)
        {
            node->owner = this;
            kind = kind == DEFAULT_NODE_KIND ? (s16)node->get_default_list_kind() : kind;
            node->list_kind = kind;
            node->is_listed = 1;
            node_counts_by_kind[kind]++;
            LibListReceiver::insert_after(position, node);
        }
    }
}

/**
 * @brief Register and prepend a node.
 * @param object Node to prepend.
 * @param kind List kind, or DEFAULT_NODE_KIND to use the node's virtual kind.
 */
void LibUpdateList::prepend_node(void* object, s32 kind)
{
    LibListObject* node = static_cast<LibListObject*>(object);

    if (kind < NODE_KIND_COUNT)
    {
        if (node->owner == 0)
        {
            node->owner = this;
            kind = kind == DEFAULT_NODE_KIND ? (s16)node->get_default_list_kind() : kind;
            node->list_kind = kind;
            node->is_listed = 1;
            node_counts_by_kind[kind]++;
            LibListReceiver::prepend(node);
        }
    }
}

/**
 * @brief Register and append a node.
 * @param object Node to append.
 * @param kind List kind, or DEFAULT_NODE_KIND to use the node's virtual kind.
 */
void LibUpdateList::append_node(void* object, s32 kind)
{
    LibListObject* node = static_cast<LibListObject*>(object);

    if (kind < NODE_KIND_COUNT)
    {
        if (node->owner == 0)
        {
            node->owner = this;
            kind = kind == DEFAULT_NODE_KIND ? (s16)node->get_default_list_kind() : kind;
            node->list_kind = kind;
            node->is_listed = 1;
            node_counts_by_kind[kind]++;
            LibListReceiver::append(node);
        }
    }
}

/** @brief Destroy the list receiver and its sentinel. */
inline LibListReceiver::~LibListReceiver()
{
}

/** @brief Release the owned node buffer and destroy the list base. */
LibUpdateList::~LibUpdateList()
{
    delete[] owned_node_buffer;
}

/** @brief Initialize the inherited list, kind counts, and node-buffer state. */
LibUpdateList::LibUpdateList()
{
    for (s32 i = 0; i < NODE_KIND_COUNT; ++i)
    {
        node_counts_by_kind[i] = 0;
    }

    active_node_buffer = 0;
    next_list = 0;
    active_node_count = 0;
    unk58 = 0;
    active_node_index = -1;
    node_buffer_capacity = 0;
    owned_node_buffer = 0;
    active_buffer_owner = 0;
}
