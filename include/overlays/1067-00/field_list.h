#ifndef SO3_OVERLAYS_1067_00_FIELD_LIST_H
#define SO3_OVERLAYS_1067_00_FIELD_LIST_H

#include "overlays/lib/update_list.h"

class FieldListLinks;

/**
 * Lib list class with vtable D_1502A0 in main data. It adds no data to
 * LibUpdateList; its sentinel is the list's first 12 bytes (unk00).
 */
class FieldUpdateList : public LibUpdateList
{
public:
    virtual ~FieldUpdateList()
    {
    }

    /** @brief Detach and delete every listed object; traversal stops on return to the sentinel or at a null link. */
    virtual void release_nodes();

    /**
     * @brief Get the list's sentinel as the links the listed objects chain from.
     * @return List head; iteration ends when it comes back to it.
     */
    FieldListLinks* list_head()
    {
        return reinterpret_cast<FieldListLinks*>(&sentinel);
    }
};

#endif
