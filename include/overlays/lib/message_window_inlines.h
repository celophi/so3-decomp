#ifndef SO3_OVERLAYS_LIB_MESSAGE_WINDOW_INLINES_H
#define SO3_OVERLAYS_LIB_MESSAGE_WINDOW_INLINES_H

#include "overlays/lib/message_window.h"

#ifdef __cplusplus
/** @brief Construct the window's widgets and give it type 0x6FF2. */
inline LibMessageWindow::LibMessageWindow()
{
    set_type_id(0x6FF2);
}
#endif

#endif
