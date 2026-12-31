#ifndef SO3_OVERLAYS_1067_00_RESOURCE_LOADER_LIST_H
#define SO3_OVERLAYS_1067_00_RESOURCE_LOADER_LIST_H

#include "types.h"
#include "overlays/1067-00/object_lists.h"

class FieldResourceLoaderList;
struct LibUpdateList;

/**
 * @brief Coordinate resource loaders registered with the field context.
 *
 * The 140-byte owner has a Lib list base at offset 0x14. Loaders point back to
 * that list through their owner field. Updates snapshot its nodes by list
 * kind, let the first loader go on and make the later ones wait.
 */
class FieldResourceLoaderList : public FieldListObject, public LibUpdateList
{
public:
    FieldResourceLoaderList()
    {
    }

    /**
     * @brief Get the list's sentinel as the links the listed objects chain from.
     * @return List head; iteration ends when it comes back to it.
     */
    FieldListLinks* list_head()
    {
        return reinterpret_cast<FieldListLinks*>(&sentinel);
    }

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    /** @brief Dispatch the list's virtual update handler. */
    virtual void update();

    /**
     * @brief While the field permits it, let the first loader in the snapshot go on and make the later ones wait.
     * Null entries and nodes no longer registered with the list are skipped.
     */
    virtual void update_nodes();

    virtual ~FieldResourceLoaderList();

    /**
     * @brief Request removal of registered loaders with the selected load kind.
     * @param list Loader list.
     * @param load_kind Load kind's low byte, or -1 to include every loader.
     */
    void request_loader_removal(s16 load_kind);

    /**
     * @brief Prepend a node using its default list kind.
     * @param node Node to register.
     */
    void insert(void* node)
    {
        LibUpdateList& list = *this;
        void* self = &list;
        list.insert_node_after(self, node, LibUpdateList::DEFAULT_NODE_KIND);
    }
};

#endif
