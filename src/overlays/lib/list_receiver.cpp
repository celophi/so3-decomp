#include "angle.h"
#include "ee.h"
#include "gs.h"
#include "include_asm.h"
#include "overlays/lib/scratchpad_texture_cache.h"
#include "overlays/lib/segment_vu0.h"
#include "overlays/lib/box_cull_vu0.h"
#include "overlays/lib/counted_list.h"
#include "overlays/lib/quaternion_vu0.h"
#include "overlays/lib/quaternion_inlines.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/trig_vu0.h"
#include "overlays/lib/vector_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene_objects.h"
#include "overlays/lib/light_vu0.h"
#include "overlays/lib/render_channel.h"
#include "overlays/lib/scene.h"
#include "main/resident_data.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "clamp.h"
#include "overlays/lib/vector_inlines.h"
#include "main/system.h"
#include "main/utility.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/counted_list_inlines.h"
#include "overlays/lib/label_widgets_inlines.h"
#include "overlays/lib/text_widget_inlines.h"
#include "overlays/lib/look_at_transform_inlines.h"

/**
 * @brief Detach a node and clear its links, ignoring the list sentinel and null.
 * @param node Intrusive node to detach.
 */
void LibListReceiver::unlink(void* node)
{
    LibListSentinel* removed = static_cast<LibListSentinel*>(node);

    if (removed == &sentinel)
    {
        return;
    }

    if (removed == 0)
    {
        return;
    }

    LibListSentinel* previous = removed->previous;
    LibListSentinel* next = removed->next;

    if (previous)
    {
        previous->next = next;
    }

    if (next)
    {
        next->previous = previous;
    }

    if (node_count != 0)
    {
        --node_count;
    }

    removed->previous = 0;
    removed->next = 0;
}

/**
 * @brief Insert a node after a list position and increment the node count.
 * @param position List position preceding the inserted node.
 * @param node Intrusive node to insert.
 */
void LibListReceiver::insert_after(void* position, void* node)
{
    LibListSentinel* after = static_cast<LibListSentinel*>(position);
    LibListSentinel* inserted = static_cast<LibListSentinel*>(node);
    LibListSentinel* next = after->next;
    inserted->previous = after;
    inserted->next = next;
    after->next = inserted;

    if (next)
    {
        next->previous = inserted;
    }

    ++node_count;
}

/**
 * @brief Prepend a node to the beginning of the list and increment its count.
 * @param node Intrusive node to prepend.
 */
void LibListReceiver::prepend(void* node)
{
    LibListSentinel* inserted = static_cast<LibListSentinel*>(node);
    LibListSentinel* first = sentinel.next;
    inserted->previous = &sentinel;
    inserted->next = first;
    sentinel.next = inserted;
    first->previous = inserted;
    ++node_count;
}

/**
 * @brief Append a node to the end of the list and increment its count.
 * @param node Intrusive node to append.
 */
void LibListReceiver::append(void* node)
{
    LibListSentinel* inserted = static_cast<LibListSentinel*>(node);
    LibListSentinel* last = sentinel.previous;
    inserted->previous = last;
    inserted->next = &sentinel;
    sentinel.previous = inserted;
    last->next = inserted;
    ++node_count;
}

/** @brief Initialize an empty intrusive list whose sentinel links point to itself. */
LibListReceiver::LibListReceiver()
{
    node_count = 0;
    sentinel.previous = &sentinel;
    sentinel.next = &sentinel;
}
