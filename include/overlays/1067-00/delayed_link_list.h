#ifndef SO3_OVERLAYS_1067_00_DELAYED_LINK_LIST_H
#define SO3_OVERLAYS_1067_00_DELAYED_LINK_LIST_H

#include "types.h"
#include "overlays/1067-00/scene_particles.h"

/** Link system list with a start delay, with vtable D_157400 in main data. */
class FieldDelayedLinkList : public LibLinkNodeArray, public FieldListDelay
{
public:
    virtual ~FieldDelayedLinkList();

    /**
     * @brief Report the list kind.
     * @return Five.
     */
    virtual s32 get_default_list_kind();

    /** @brief Count the start delay down, then update the links. */
    virtual void update();

    u8 unk58[8];
};

#endif
