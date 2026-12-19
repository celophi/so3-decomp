#include "include_asm.h"
#include "overlays/1067-00/transform_list.h"
#include "main/resident_data.h"

/** Field camera viewed for the centre its range is measured from. */
struct FieldContextObject14
{
    u8 unk00[0x260];
    LibVector4 center;
};

// TODO: The search inlines these accessors and itself twice before calling them out of line, which only
// auto-inlining to depth two reproduces.
#pragma push
#pragma auto_inline on

#pragma inline_depth(2)
#pragma pop

/**
 * @brief Return the list's bounding sphere.
 * @return The sphere at offset 0x120.
 */
const LibVector4* FieldTransformList::get_bounding_sphere()
{
    return &bounding_sphere;
}

/** @brief Remove every object from the list. */
FieldTransformList::~FieldTransformList()
{
    LibListNode* current;
    LibListNode* node = reinterpret_cast<LibListNode*>(LibUpdateList::sentinel.next);

    for (;;)
    {
        current = node;

        if (node == 0 || reinterpret_cast<LibListNode*>(&(LibUpdateList::sentinel)) == node)
        {
            break;
        }

        node = node->next;
        remove_node(current);
    }
}

/** @brief Centre the bounding sphere on the context object's position, then update the list. */
void FieldTransformList::update()
{
    copy_vector(&bounding_sphere, &static_cast<FieldContextObject14*>(g_field_context_ref->context->camera)->center);
    bounding_sphere.w = 100000.0f;
    LibClass178FC0::update();
}
