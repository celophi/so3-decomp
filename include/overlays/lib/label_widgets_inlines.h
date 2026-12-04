#ifndef SO3_OVERLAYS_LIB_LABEL_WIDGETS_INLINES_H
#define SO3_OVERLAYS_LIB_LABEL_WIDGETS_INLINES_H

#include "overlays/lib/label_widgets.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/text_widget.h"

#ifdef __cplusplus
inline ItemCreationClass1746A0::~ItemCreationClass1746A0()
{
}

// TODO: The selection cursor's destructor inlines LibCallbackTransform's but not LibClass172000's, so this
// destructor is only inline in the units that include this header; the rest keep an out-of-line copy.
inline LibCallbackTransform::~LibCallbackTransform()
{
}
#endif

#endif
