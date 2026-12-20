#include "include_asm.h"
#include "overlays/1067-00/delayed_link_list.h"
#include "overlays/lib/link_system.h"

// TODO: Lib's destructor is out of line elsewhere but inlined here, so it is only inline in this unit.
/** @brief Destroy the array and release both buffers. */
inline LibLinkNodeArray::~LibLinkNodeArray()
{
    delete[] unk24;
    delete[] unk28;
    delete[] unk2c;
}

/** @brief Destroy the link list. */
FieldDelayedLinkList::~FieldDelayedLinkList()
{
}

// TODO: The field keeps its own copy of this destructor right after its first user.
/** @brief Release the buffer's allocation. */
inline LibLinkNode::~LibLinkNode()
{
    if (links)
    {
        ::operator delete[](reinterpret_cast<u8*>(links) - 0x10);
    }
}

/**
 * @brief Report the list kind.
 * @return Five.
 */
s32 FieldDelayedLinkList::get_default_list_kind()
{
    return 5;
}

/** @brief Count the start delay down, then update the links. */
void FieldDelayedLinkList::update()
{
    float previous = delay;

    if (elapsed())
    {
        if (previous > 0.0f)
        {
            LibLinkNodeArray::reset_links_from_transforms();
        }

        LibLinkNodeArray::update();
    }
}
