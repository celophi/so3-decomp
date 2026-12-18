#ifndef SO3_OVERLAYS_1067_00_SCRIPT_LIST_WINDOW_H
#define SO3_OVERLAYS_1067_00_SCRIPT_LIST_WINDOW_H

#include "types.h"
#include "overlays/lib/widget_aggregate.h"
#include "overlays/1067-00/object_lists.h"

class FieldListWindowOpener;
class FieldListWindow;

/** Field list object that opens a FieldListWindow list window, with vtable D_157160 in main data. */
class FieldListWindowOpener : public FieldListObject
{
public:
    /** @brief Start with no window or resource slot, then open the window. */
    FieldListWindowOpener();

    /** @brief Release the window's resource slot and clear the context's reference. */
    virtual ~FieldListWindowOpener();

    /**
     * @brief Report this object's default list kind.
     * @return Always 3.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the object and queue it on the resident release queue. */
    virtual void release();

    /** @brief Run the list window and release this object once it has closed. */
    virtual void update();

    /**
     * @brief Load the window's resource slot, then create and open the two-line list window, widening it to its text.
     * @return One once the window exists, or zero when the resource or the window can't be created.
     */
    s32 open_list_window();

    FieldListWindow* window;
    s32 resource_slot;
    u8 unk1c;
};

/** Field list window over LibClass174F70, with vtables D_157180, D_15719C and D_157210 in main data. */
class FieldListWindow : public LibClass174F70
{
public:
    FieldListWindow()
    {
    }

    virtual ~FieldListWindow();

    /**
     * @brief Ignore the chosen item.
     * @param result Chosen item number; unused.
     */
    virtual void func_004662A0(s32 result);
};

#endif
