#ifndef SO3_OVERLAYS_1067_00_TEXT_002636B0_H
#define SO3_OVERLAYS_1067_00_TEXT_002636B0_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif


/** Partial field object with two object pointers and a signed state byte. */
typedef struct FieldObject153E20
{
    u8 unk00[0x20];
    void* unk20;
    void* unk24;
    s8 unk28;
} FieldObject153E20;

/** @brief Store the object pointer at offset 0x20. */
void func_00263C70(FieldObject153E20* object, void* value);

/** @brief Store the object pointer at offset 0x24. */
void func_00263C80(FieldObject153E20* object, void* value);

/** @brief Read the object pointer at offset 0x24. */
void* func_00263C90(const FieldObject153E20* object);

/** @brief Store the signed state byte at offset 0x28. */
void func_00263CA0(FieldObject153E20* object, s8 value);

/** @brief Read the signed state byte at offset 0x28. */
s8 func_00263CB0(const FieldObject153E20* object);

/** Partial shared field base object used by the D_15AE70 vtable family. */
typedef struct FieldObject15AE70
{
    void* vtable;
    void* unk04;
    u8 unk08;
    u8 unk09;
    u16 unk0A;
    u8 unk0C;
    u8 unk0D;
    u8 unk0E[2];
    void* unk10;
    u8 unk14[0x84];
    void* unk98;
    void* unk9C;
} FieldObject15AE70;


/** Partial field object using the D_15AD40 vtable. */
typedef struct FieldObject15AD40
{
    u8 unk00[0x12C];
    u8 unk12C;
} FieldObject15AD40;

/** @brief Store the unsigned byte at offset 0x12C. */
void func_00265490(FieldObject15AD40* object, u8 value);

void func_0026E170(void* object);


/**
 * @brief Follow count list links from the object's first node.
 * @return The node reached, or null if traversal ends early.
 */
void* func_0026EB20(void* object, s32 count);

/**
 * @brief Follow count list links from the object's first node.
 * @return The node reached, or null if traversal ends early.
 */
void* func_0026EBF0(void* object, s32 count);

/**
 * @brief Step a list iterator and return its next object.
 * @param list List and iterator state.
 * @param item Receives the next object.
 * @return Nonzero while an object was returned.
 */
s32 func_0026E5F0(void* list, struct FieldListObject** item);

/**
 * @brief Reset a list.
 * @param list List to reset.
 */
void func_0026E570(void* list);

/**
 * @brief Delete every node after the head node and reset the count.
 * @param list List to clear.
 */
void func_0026E760(void* list);

/**
 * @brief Step a list iterator and return its next object.
 * @param list List and iterator state.
 * @param item Receives the next object.
 * @return Nonzero while an object was returned.
 */
s32 func_0026E7E0(void* list, struct FieldListObject** item);


/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00263CC0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00263CD0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00263CE0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00263CF0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00263D00(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00263D10(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00263D20(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00263D30(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00263D40(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00263D50(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00263D60(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00263D70(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00263E80(void* object);

























/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_0026E390(void* object);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
#include "overlays/1067-00/text_002CD390.h"
#include "overlays/1067-00/text_001DD3C0.h"
#include "overlays/1067-00/text_001E1590.h"
#include "overlays/lib/message_window.h"

class FieldClass1531D0;
class FieldClass154AD0;
class FieldClass1545D0;
class FieldClass1540B0;
class FieldClass1542D0;
class FieldClass1546D0;
class FieldClass1547D0;
class FieldClass1548D0;
class FieldClass153ED0;
class ItemCreationClass1746A0;
class ItemCreationOptionResourceDisplay;
struct FieldRuntimeValues;
struct FieldObject23B950;

/** Field list window with vtable D_1541B0 in main data. Partial. */
class FieldClass1541B0 : public FieldClass15AD40
{
public:
    /**
     * @brief Create the list window for a menu controller.
     * @param owner Controller that owns the window.
     */
    FieldClass1541B0(FieldClass154AD0* owner);

    /** @brief Destroy the list window. */
    virtual ~FieldClass1541B0();

    virtual void func_slot5c();

    virtual u8 func_slotb0();

    virtual u8 func_slotb4();

    virtual s32 func_slot104(u32 associated);

    virtual void func_slot108(u8 category);

    virtual void func_slot10c(u32 value, u32 alternate);

    /**
     * @brief Fill the visible rows from the controller's item codes, dimming unflagged items.
     * @param start First item index.
     */
    virtual void refresh_rows(s32 start);

    /**
     * @brief Position the rows.
     * @param start Vertical offset.
     */
    virtual void set_scroll_position(float start);

    FieldClass154AD0* controller;
    LibWidget* panel;
    LibTextWidget* values[15];
    float name_x;
    FieldRuntimeValues* runtime_values;
    u16 row_count;
    u16 category;
    s32 saved_start[5];
    s32 saved_selected[5];
};

/** Field message window with vtable D_153FD0 in main data, notifying an attached window when its text ends. */
class FieldClass153FD0 : public LibMessageWindow
{
public:
    /**
     * @brief Create the window attached to another window.
     * @param attached Window notified when the text ends.
     */
    FieldClass153FD0(FieldClass15AE70* attached);

    /** @brief Destroy the window. */
    virtual ~FieldClass153FD0();

    /** @brief Play the menu sound and notify the attached window when the text ends. */
    virtual void func_00461970();

    /** @brief Queue the window for release through its callback-transform base. */
    virtual void destroy();

    FieldClass15AE70* window;
};

/** Pointer list with vtable D_154B90 in main data. */
class FieldClass154B90 : public FieldCountedList
{
public:
    /** @brief Allocate the head node and initialize the empty list. */
    FieldClass154B90();

    /** @brief Release the list nodes and head node storage. */
    virtual ~FieldClass154B90();
};

/**
 * @brief Release every child the receiver holds.
 * @param receiver Callback receiver.
 * @return Always one.
 */
extern "C" s32 func_00264010(FieldClass153E30* receiver);

/** Field menu controller created for menu 1, with vtables D_154AD0 and D_154AE0 in main data. Partial. */
class FieldClass154AD0 : public FieldClass1DD400, public FieldClass153E30
{
    public:
        /** @brief Initialize both bases and clear the controller state. */
        FieldClass154AD0();

        /** @brief Destroy the controller and its bases. */
        virtual ~FieldClass154AD0();

        /**
         * @brief Allocate and initialize the controller's record selection.
         * @return One when initialization succeeds; otherwise zero.
         */
        virtual u8 func_00264110();

        /**
         * @brief Report whether window setup finished.
         * @return Setup flag.
         */
        virtual u8 windows_ready();

        /**
         * @brief Load the completed menu resource and create the windows.
         * @param buffer Completed resource buffer.
         * @return Window creation result.
         */
        virtual s32 on_resource_loaded(void* buffer);

        /**
         * @brief Create the menu windows.
         * @return One after setup.
         */
        virtual s32 init_windows();

        /**
         * @brief Return the loaded resource slot.
         * @return Resource slot.
         */
        virtual u32 get_resource_slot();

        /** @brief Release the controller's resources and dispatch its release handler. */
        virtual void func_slot5c();

        /** @brief Submit the controller to the resident object queue. */
        virtual void func_001DD7B0();

        u32 resource_slot;
        u8 windows_ready_flag;
        u8 unk3d[3];
        u32 unk40;
        u8 unk44;
        u8 unk45[3];
        FieldClass1542D0* unk48;
        u32 unk4c;
        FieldClass1541B0* unk50;
        FieldClass1540B0* unk54;
        u16 unk58[200];
        FieldClass1547D0* unk1e8;
        FieldClass1548D0* unk1ec;
        FieldClass1546D0* unk1f0;
        FieldClass153ED0* unk1f4;
        FieldListObject* unk1f8;
        u8 unk1fc;
        u8 unk1fd;
        s16 unk1fe;
};

/** Partial Field window with vtable D_1547D0 in main data and an object list at offset 0xFC. */
class FieldClass1547D0 : public FieldClass15AE70
{
public:
    /** @brief Clear the window state. */
    FieldClass1547D0();

    /** @brief Destroy the window. */
    virtual ~FieldClass1547D0();

    /** @brief Delete the listed objects, reset the list, then run the base handler. */
    virtual void func_slot0c();

    virtual void func_slot5c();

    /** @brief Step the selection down unless a step is already running. */
    virtual void func_slot68();

    /** @brief Step the selection up unless a step is already running. */
    virtual void func_slot6c();

    /**
     * @brief Confirm the selected entry and switch state by mode.
     * @return Zero while stepping, three for a disabled entry, otherwise one.
     */
    virtual u8 func_slotb0();

    /**
     * @brief Cancel the window, remembering the selection.
     * @return Zero while stepping, otherwise two.
     */
    virtual u8 func_slotb4();

    /**
     * @brief Find the character records and collect the ids of the filled party slots.
     * @return One when both resident record blocks exist; otherwise zero.
     */
    u8 load_characters();

    virtual s32 func_slotf4(u32 slot);

    LibCharacterRecord* records;
    void* record_inputs;
    u8 character_count;
    u8 unkb1[3];
    s32 character_ids[8];
    FieldClass1531D0* stepper;
    float step;
    float unkdc;
    s16 selected;
    s16 selected_index;
    s16 mode;
    s16 mode_flags;
    float velocity;
    u8 stepping;
    u8 unked;
    u16 unkee;
    ItemCreationClass1746A0* unkf0;
    FieldClass1545D0* unkf4;
    s8 position;
    u8 unkf9[3];
    FieldClass154BA0 objects;
    s16 unk108;
    u8 unk10a[8];
    u8 unk112[2];
    ItemCreationOptionResourceDisplay* unk114[24];
    float unk174;
    u8 unk178;
    u8 unk179[7];
};

/** Partial marker object attached to a FieldClass1548D0 window. */
struct FieldWindowMarker
{
    u8 unk00[0x3C];
    u8 active;
    u8 unk3d[0x13];
    LibPoint2 position;
    u8 unk58[0x18];
    float value;
    u8 unk74;
    u8 ready;
};

/** Partial Field window with vtable D_1548D0 in main data and an object list at offset 0xB8. */
class FieldClass1548D0 : public FieldClass15AE70
{
public:
    /**
     * @brief Create the window for a menu controller.
     * @param owner Controller that owns the window.
     */
    FieldClass1548D0(FieldClass154AD0* owner);

    /** @brief Destroy the window. */
    virtual ~FieldClass1548D0();

    /** @brief Run the base handler, then delete the listed objects. */
    virtual void func_slot0c();

    virtual void func_slot5c();

    /** @brief Snap the attached marker to full brightness and mark it active. */
    virtual void func_slot64();

    /** @brief Run the shared slot handler with its flag clear. */
    virtual void func_slot68();

    /** @brief Run the shared slot handler with its flag set. */
    virtual void func_slot6c();

    virtual u8 func_slotb0();

    /**
     * @brief Set state 0xFF with flag 0x80.
     * @return Always 2.
     */
    virtual u8 func_slotb4();

    /** @brief Placeholder for vtable slot 0xF4. */
    /**
     * @brief Create the panel, the ten rows with their displays, the selector and the row marker.
     * @param slot Resource slot for the text.
     * @return One after creating the displays, or zero when a row allocation fails.
     */
    virtual s32 func_slotf4(u32 slot);

    /**
     * @brief Run the base list handler on every list.
     * @param flag Flag passed to the handler.
     */
    virtual void func_slotf8(u32 flag);

    /**
     * @brief Highlight the selected row and dim the others, skipping row 8 in modes 2 and 3.
     * @param selected Selected row index.
     */
    void highlight_row(s32 selected);

    /**
     * @brief Move the selection, jumping between rows 7 and 9 when row 8 is unavailable.
     * @param direction Zero moves back, one moves forward.
     */
    void move_selection(u16 direction);

    /**
     * @brief Create the resource display for one row, plus its extra display on rows six, seven and nine.
     * @param row Row index.
     * @param x Horizontal position.
     * @param y Row position.
     * @return One after creating the display, or zero when the allocation fails.
     */
    s32 create_row_display(s16 row, float x, float y);

    s8 unka8;
    s8 unka9;
    u8 unkaa[2];
    u32 unkac;
    float selected_width;
    u8 unkb4[4];
    FieldClass154B90 objects;
    s16 unkc4;
    u8 unkc6;
    u8 unkc7;
    FieldClass154AD0* controller;
    FieldClass1542D0* category_window;
    FieldClass153ED0* unkd0;
    FieldWindowMarker* marker;
    FieldObject23B950* row_marker;
    u8 unkdc;
};
#endif

#endif
