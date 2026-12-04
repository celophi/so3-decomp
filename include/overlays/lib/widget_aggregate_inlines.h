#ifndef SO3_OVERLAYS_LIB_WIDGET_AGGREGATE_INLINES_H
#define SO3_OVERLAYS_LIB_WIDGET_AGGREGATE_INLINES_H

#include "overlays/lib/widget_aggregate.h"

#ifdef __cplusplus
inline LibClass1722E0::~LibClass1722E0()
{
}

// TODO: the list's destructor inlines LibClass172320's but calls LibClass1723F0's, and LibClass172320's own copy
// inlines LibClass1723F0's but calls the widgets', so I've scoped the inline depth to one around these two.
#pragma push
#pragma inline_depth(1)

inline LibClass172320::~LibClass172320()
{
}
#pragma pop
#endif

#endif
