#ifndef SO3_OVERLAYS_LIB_OCCLUDER_INLINES_H
#define SO3_OVERLAYS_LIB_OCCLUDER_INLINES_H

#include "overlays/lib/occluder.h"

// TODO: The renderer's destructor inlines this member's destructor, so it's inline here; its out-of-line copy still
// comes from the vtable.
inline LibOccluderList::~LibOccluderList()
{
}

#endif
