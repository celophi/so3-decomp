#ifndef SO3_OVERLAYS_LIB_WIDGET_AGGREGATE_INLINES_H
#define SO3_OVERLAYS_LIB_WIDGET_AGGREGATE_INLINES_H

#include "overlays/lib/widget_aggregate.h"

inline LibAggregateFrame::~LibAggregateFrame()
{
}

// TODO: the list's destructor inlines LibAggregateContainer's but calls LibWidgetAggregate's, and LibAggregateContainer's own copy
// inlines LibWidgetAggregate's but calls the widgets', so I've scoped the inline depth to one around these two.
#pragma push
#pragma inline_depth(1)

inline LibAggregateContainer::~LibAggregateContainer()
{
}
#pragma pop

#endif
