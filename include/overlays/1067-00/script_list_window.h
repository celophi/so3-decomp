#ifndef SO3_OVERLAYS_1067_00_SCRIPT_LIST_WINDOW_H
#define SO3_OVERLAYS_1067_00_SCRIPT_LIST_WINDOW_H

#include "types.h"
#include "overlays/lib/widget_aggregate.h"
#include "overlays/1067-00/CharacterManager.h"

class FieldEventSkipPrompt;
class FieldEventSkipWindow;

/**
 * Event-skip prompt: opens a two-item FieldEventSkipWindow from the SYS texts and stores whether the first item was
 * picked as the script's list window result. Vtable D_157160 in main data.
 */
class FieldEventSkipPrompt : public FieldListObject
{
public:
    /** @brief Start with no window or resource slot, then open the window. */
    FieldEventSkipPrompt();

    /** @brief Release the window's resource slot and clear the context's reference. */
    virtual ~FieldEventSkipPrompt();

    /**
     * @brief Report this object's default list kind.
     * @return Always 3.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the object and queue it on the resident release queue. */
    virtual void release();

    /**
     * @brief Wait for a choice, store one for the first item and zero otherwise as the script's list window result,
     *        then release this object once the window has closed.
     */
    virtual void update();

    /**
     * @brief Load the SYS text resource slot, then create and open the two-item list window, widening it to its text.
     * @return One once the window exists, or zero when the resource or the window can't be created.
     */
    s32 open_list_window();

#ifdef SO3_FIELD_1070
    LibTextLinesContainer* window;
#else
    FieldEventSkipWindow* window;
#endif
    s32 resource_slot;
    u8 state;
};

// The older Field build (1070-00) uses LibTextLinesContainer itself.
#ifndef SO3_FIELD_1070
/** The event-skip prompt's list window over LibTextLinesContainer, with vtables D_157180, D_15719C and D_157210 in main data. */
class FieldEventSkipWindow : public LibTextLinesContainer
{
public:
    FieldEventSkipWindow()
    {
    }

    virtual ~FieldEventSkipWindow();

    /**
     * @brief Ignore the chosen item.
     * @param result Chosen item number; unused.
     */
    virtual void on_list_closed(s32 result);
};
#endif

#endif
