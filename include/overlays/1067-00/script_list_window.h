#ifndef SO3_OVERLAYS_1067_00_SCRIPT_LIST_WINDOW_H
#define SO3_OVERLAYS_1067_00_SCRIPT_LIST_WINDOW_H

#include "types.h"
#include "overlays/lib/widget_aggregate.h"
#include "overlays/1067-00/object_lists.h"

#ifdef __cplusplus
class FieldClass157160;
class FieldClass157180;
#else
typedef struct FieldClass157160 FieldClass157160;
typedef struct FieldClass157180 FieldClass157180;
#endif

#ifdef __cplusplus

/**
 * @brief Load the window's resource slot, then create and open the two-line list window, widening it to its text.
 * @param object Owner of the window.
 * @return One once the window exists, or zero when the resource or the window can't be created.
 */
extern "C" s32 func_00291450(FieldClass157160* object);

/** Field list object that opens a FieldClass157180 list window, with vtable D_157160 in main data. */
class FieldClass157160 : public FieldListObject
{
public:
    /** @brief Start with no window or resource slot, then open the window. */
    FieldClass157160();

    /** @brief Release the window's resource slot and clear the context's reference. */
    virtual ~FieldClass157160();

    /**
     * @brief Report this object's default list kind.
     * @return Always 3.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the object and queue it on the resident release queue. */
    virtual void func_001DD7B0();

    /** @brief Run the list window and release this object once it has closed. */
    virtual void update();

    FieldClass157180* window;
    s32 resource_slot;
    u8 unk1c;
};

/** Field list window over LibClass174F70, with vtables D_157180, D_15719C and D_157210 in main data. */
class FieldClass157180 : public LibClass174F70
{
public:
    FieldClass157180()
    {
    }

    virtual ~FieldClass157180();

    /**
     * @brief Ignore the chosen item.
     * @param result Chosen item number; unused.
     */
    virtual void func_004662A0(s32 result);
};
#endif

#endif
