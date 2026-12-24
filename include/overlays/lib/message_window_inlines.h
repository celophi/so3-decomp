#ifndef SO3_OVERLAYS_LIB_MESSAGE_WINDOW_INLINES_H
#define SO3_OVERLAYS_LIB_MESSAGE_WINDOW_INLINES_H

#include "overlays/lib/message_window.h"

/** @brief Construct the window's widgets and give it type 0x6FF2 (the older Field build, 1070-00, gives it none). */
inline LibMessageWindow::LibMessageWindow()
{
#ifndef SO3_FIELD_1070
    set_type_id(0x6FF2);
#endif
}

#endif
