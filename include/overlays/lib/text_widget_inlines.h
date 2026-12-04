#ifndef SO3_OVERLAYS_LIB_TEXT_WIDGET_INLINES_H
#define SO3_OVERLAYS_LIB_TEXT_WIDGET_INLINES_H

#include "overlays/lib/text_widget.h"

#ifdef __cplusplus
/** @brief Delete the attached list object, then destroy the drawing widget. */
inline LibTextWidget::~LibTextWidget()
{
    if (unkfc != 0)
    {
        delete unkfc;
        unkfc = 0;
    }
}
#endif

#endif
