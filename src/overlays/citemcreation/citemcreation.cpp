#include "overlays/lib/render_channels.h"
#include "overlays/lib/code_widgets.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/widget_aggregate.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/save_data.h"
#include "overlays/1067-00/grid_marker.h"
#include "main/resident_data.h"
#include "include_asm.h"
#include "clamp.h"
#include "overlays/citemcreation/citemcreation.h"
#include "overlays/citemcreation/item_creation_windows.h"
#include "overlays/citemcreation/item_creation_state.h"
#include "main/utility.h"
#include "main/heap.h"
#include "overlays/1067-00/window_model.h"
#include "overlays/1067-00/workshop.h"
#include "overlays/1067-00/screen_transitions.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/field_loader.h"

/** Consecutive label keys: COOK, ALCH, CRFT, CMPD, SMTH, WRIT, ENG, SYTH. */
enum ItemCreationMessageKey
{
    ITEM_CREATION_SKILL_LABEL_BASE = 0x3458
};

/** Installed creation-facility bits in saved workshop records. */
enum ItemCreationFacilityFlag
{
    ITEM_CREATION_FACILITY_COOK = 0x1,
    ITEM_CREATION_FACILITY_ALCH = 0x2,
    ITEM_CREATION_FACILITY_CRFT = 0x4,
    ITEM_CREATION_FACILITY_CMPD = 0x8,
    ITEM_CREATION_FACILITY_SMTH = 0x10,
    ITEM_CREATION_FACILITY_WRIT = 0x20,
    ITEM_CREATION_FACILITY_ENG = 0x40,
    ITEM_CREATION_FACILITY_SYTH = 0x80
};

extern LibWidgetColors4C5590 D_0036F600;

/** @brief Initialize the option container transform code. */
inline LibRowContainer::LibRowContainer()
{
    func_003527C0(&static_cast<LibCallbackTransform&>(*this), 0x6FF6);
}

/** Inventor status list with up to 32 row widgets. */
class InventorStatusList : public LibRowContainer
{
public:
    /** @brief Initialize the option container and clear its own state. */
    InventorStatusList();

    /** @brief Destroy the option container and its collection base. */
    virtual ~InventorStatusList();

    /** @brief Update row values. */
    virtual void update_state();

    /**
     * @brief Create an option row.
     * @param index Row index.
     * @return Created row.
     */
    virtual void* create_row(s32 index);

    /**
     * @brief Notify the selected index.
     * @param index Selected index.
     */
    virtual void notify_index(s32 index);

    /** @brief Notify cancellation. */
    virtual void notify_cancel();

    /**
     * @brief Fill the visible option rows from a scroll row on.
     * @param index First option row shown.
     */
    virtual void refresh_rows(s32 index);

    /**
     * @brief Arrange the option rows at successive heights.
     * @param value Height of the first row.
     */
    virtual void arrange_rows(float value);

    u32 unk4b0;
    u32 text_source;
    u8 unk4b8;
    u8 unk4b9[3];
};

/**
 * @brief Read the aggregate flag.
 * @param aggregate Aggregate owner.
 * @return Current flag.
 */
u8 func_4135D0(LibWidgetAggregate* aggregate);

/**
 * @brief Read the aggregate index.
 * @param aggregate Aggregate owner.
 * @return Current index.
 */
s32 func_413460(LibWidgetAggregate* aggregate);

/**
 * @brief Refresh the aggregate.
 * @param aggregate Aggregate owner.
 */
void func_413750(LibWidgetAggregate* aggregate);

/**
 * @brief Configure the aggregate grid and its visible row dimensions.
 * @param object Widget aggregate.
 * @param count Number of selectable entries.
 * @param columns Entries per row.
 * @param rows Number of visible rows.
 * @param width Horizontal grid extent.
 * @param row_height Height of each row.
 * @param timing Movement timing value.
 */
void func_413C00(LibWidgetAggregate* object, s32 count, s32 columns, s32 rows, float width, float row_height, float timing);

/**
 * @brief Set the aggregate selection and refresh its widgets.
 * @param object Widget aggregate.
 * @param first First displayed row.
 * @param second Selected entry within the visible grid.
 * @param count Number of selectable entries.
 */
void func_4138E0(LibWidgetAggregate* object, s32 first, s32 second, s32 count);

/**
 * @brief Set the frame widget rectangle.
 * @param object Frame widget.
 * @param x Horizontal coordinate.
 * @param y Vertical coordinate.
 * @param width Rectangle width.
 * @param height Rectangle height.
 * @return Initialization status.
 */
/**
 * @brief Set the frame widget color.
 * @param object Frame widget.
 * @param color Packed color.
 */
void func_420D20(LibMarker* object, u32 color);

/** Packed sixteen-byte allocation record checked before displaying its value. */
typedef struct ItemCreationAllocationRecord
{
    union
    {
        u16 raw;
        struct
        {
            u16 value : 10;
            u16 other : 6;
        } bits;
    } unk00;
    u16 unk02;
    u16 unk04;
    u16 unk06;
    u16 unk08;
    u16 unk0a;
    u8 unk0c;
    u8 unk0d_low : 3;
    u8 checksum_shift : 2;
    u8 unk0d_high : 2;
    u8 new_item : 1;
    u16 checksum;
} ItemCreationAllocationRecord;

enum
{
    ITEM_CREATION_COLOR_DIM = 0x505050,
    ITEM_CREATION_COLOR_BRIGHT = 0x808080,
    ITEM_CREATION_COLOR_SELECTED = 0x288080,
    ITEM_CREATION_COLOR_ASSIGNED = 0x1E8CFF
};

/** One development line with three inventor IDs and its creation skill. */
typedef struct ItemCreationLineRecord
{
    u8 inventors[3];
    u8 skill_id;
    u8 unk04[0xC];
} ItemCreationLineRecord;

/** Saved workshop with three development lines, facilities and a line count. */
struct ItemCreationWorkshopRecord
{
    ItemCreationLineRecord lines[3];
    u16 facility_mask;
    u8 workshop_id;
    u8 line_count;
};

/** Twelve-byte inventor record with contract and work status. */
typedef struct ItemCreationInventorRecord
{
    u8 unk00[6];
    u8 inventor_id;
    u8 unk07;
    u8 contract_status;
    u8 unk09;
    u8 working;
    u8 unk0b;
} ItemCreationInventorRecord;

typedef struct ItemCreationRuntimeData
{
    ItemCreationAllocationRecord records[3000];
    u8 unkbb80[0x2EE0];
    ItemCreationCategoryRecord item_types[750];
    ItemCreationInventorRecord inventors[38];
    ItemCreationWorkshopRecord workshops[12];
} ItemCreationRuntimeData;

/** Partial holder of the current Field callback receiver. */
typedef struct ItemCreationWindowCallbacks
{
    u8 unk00[0x14];
    FieldMenuController* unk14;
    u8 unk18[2];
    u16 unk1a;
} ItemCreationWindowCallbacks;

struct ItemCreationControlState;
typedef struct ItemCreationRuntime643C
{
    ResidentCheckedRecord* unk00;
    u8 unk04[8];
    ItemCreationControlState* unk0c;
    ItemCreationWindowCallbacks* unk10;
    u8 unk14[0xC];
    FieldBufferSlots* unk20;
} ItemCreationRuntime643C;

/**
 * @brief Set horizontal glyph spacing and mark the widget for redraw.
 * @param object Text widget.
 * @param value Spacing added between glyphs before horizontal scaling.
 */
static inline void set_text_spacing(LibDrawWidget* object, float value)
{
    object->unk88 = value;
    object->needs_redraw = 1;
}

/**
 * @brief Set horizontal text scale and mark the widget for redraw.
 * @param object Text widget.
 * @param value Horizontal scale factor.
 */
static inline void set_text_horizontal_scale(LibDrawWidget* object, float value)
{
    object->draw_scale = value;
    object->needs_redraw = 1;
}

void func_00351510(InventorStatusWindow* object, u8 mode);

void func_003565A0(ItemCreationClass186770* object, u16 direction);

// These external interfaces are scoped here because their owning code is in other overlays.
extern ItemCreationRuntimeData* g_game_state;
extern ItemCreationRuntime643C* g_menu_runtime;

/** @brief Return the map position for a one-based workshop ID, or null if invalid. */
static inline const float* workshop_map_position(ItemCreationSelection* selection, s32 workshop_id);

/**
 * @brief Read the raw selection flag for a one-based workshop ID.
 * @param selection Workshop selection containing the flags.
 * @param workshop_id One-based workshop ID.
 * @return Stored workshop selection flag.
 */
static inline u8 workshop_selection_flag(ItemCreationSelection* selection, u8 workshop_id);

/** @brief Set the transfer display position and mark it for refresh. */
static inline void set_transfer_position(LibMovingWidget* display, float x, float y);

/**
 * @brief Read the low byte of the selected grid index.
 * @param display Six-slot index display.
 * @return The byte-sized selected index.
 */
static inline u8 selected_option_index(FieldGridSelector* display);

/**
 * @brief Read an inventor option code from either transfer list.
 * @param state State containing the source and destination transfer lists.
 * @param list List selector, one or two.
 * @param index Selected list position.
 * @return Stored option code, or zero when the list or index check fails.
 */
static inline u32 transfer_inventor_option_code(ItemCreationSelectedDisplayState* state, u8 list, s32 index);

/**
 * @brief Convert an inventor option code to an inventor ID.
 * @param value Inventor option code, or zero for an empty entry.
 * @return Inventor ID, or zero for an empty entry.
 */
static inline u32 option_list_index(u8 value);

/**
 * @brief Store the selected inventor ID for a transfer list.
 * @param object Inventor transfer window.
 * @param list One selects the source list; two selects the destination list.
 * @param inventor_id Inventor ID to store.
 */
static inline void set_transfer_inventor_id(InventorTransferWindow* object, u8 list, u8 inventor_id);

/**
 * @brief Offset one displayed coordinate from its origin.
 * @param origin Base coordinate.
 * @param offset Coordinate displacement.
 * @return Coordinate after applying the displacement.
 */
static inline float shifted_position(float origin, float offset);

/**
 * @brief Test whether the selector is still moving.
 * @param object Selection widget to test.
 * @return One until movement completes, or zero afterward.
 */
static inline bool selector_moving(FieldSelectionWidget* object);

/**
 * @brief Convert an inventor option code to its resource slot.
 * @param inventor_option_code Inventor option code, or zero for an empty entry.
 * @return Resource slot corresponding to the option code.
 */
static inline u32 inventor_resource_index(u8 inventor_option_code);

/**
 * @brief Read the selected creation skill for a development line.
 * @param state Current selection state.
 * @param line_index Development-line index, zero through two.
 * @return Selected skill ID, or zero when none is selected.
 */
static inline u8 line_skill_id(const ItemCreationSelectedDisplayState* state, u16 line_index);

/**
 * @brief Store the selected creation skill for a development line.
 * @param state Current selection state.
 * @param line_index Development-line index, zero through two.
 * @param skill_id Selected skill ID, or zero to clear it.
 */
static inline void set_line_skill_id(ItemCreationSelectedDisplayState* state, u8 line_index, u8 skill_id);

/**
 * @brief Read the stored plan mode for a development line.
 * @param state Current selection state.
 * @param line_index Development-line index, zero through two.
 * @return Stored plan mode, or zero when no plan is selected.
 */
static inline u8 line_plan_mode(const ItemCreationSelectedDisplayState* state, u16 line_index);

/**
 * @brief Store the plan mode for a development line.
 * @param state Current selection state.
 * @param line_index Development-line index, zero through two.
 * @param mode Plan mode to store, or zero to clear it.
 */
static inline void set_line_plan_mode(ItemCreationSelectedDisplayState* state, u8 line_index, u8 mode);

/**
 * @brief Encode a workshop ID as an inventor location code.
 * @param workshop_id Workshop ID, or zero for no workshop.
 * @return Zero for no workshop, otherwise the workshop ID plus one.
 */
static inline s32 workshop_location_code(u16 workshop_id);

/**
 * @brief Read the stored Fol after validating its checksum.
 * @param record Checked resident record containing the encoded amount.
 * @return Decoded Fol, or zero when the checksum is invalid.
 */
static inline u32 checked_fol(ResidentCheckedRecord* record);

/**
 * @brief Find an allocation record by its one-based index.
 * @param allocation_index Index narrowed to a signed halfword before validation.
 * @return Record, or null when the narrowed index is outside one through three thousand.
 */
static inline ItemCreationAllocationRecord* allocation_record(s32 allocation_index);

/**
 * @brief Test the signed one-based allocation index.
 * @param index Allocation index.
 * @return True for indices from one through three thousand.
 */
static inline bool valid_allocation_index(s16 index);

/**
 * @brief Test whether the packed allocation checksum differs.
 * @param record Allocation record to validate.
 * @return True when the stored checksum differs.
 */
static inline bool allocation_invalid(ItemCreationAllocationRecord* record);

/**
 * @brief Read the ten-bit allocation value from a valid record.
 * @param record Allocation record to validate.
 * @return Packed value, or zero when the checksum differs.
 */
static inline u16 allocation_value(ItemCreationAllocationRecord* record);

static inline float shifted_position(float origin, float offset)
{
    return origin + offset;
}

static inline bool selector_moving(FieldSelectionWidget* object)
{
    if (object->arrived)
    {
        return 0;
    }

    return 1;
}

static inline u32 inventor_resource_index(u8 inventor_option_code)
{
    if (inventor_option_code == 0)
    {
        return 0;
    }

    return inventor_option_code - 11;
}

/**
 * @brief Lock or unlock the window's input.
 * @param value Nonzero to lock.
 */
void FieldMenuWindow::set_input_locked(u8 value)
{
    input_locked = value;
}

/**
 * @brief Return whether the window's input is locked.
 * @return Nonzero while locked (a menu switch is pending).
 */
u8 FieldMenuWindow::is_input_locked()
{
    return input_locked;
}

/**
 * @brief Store the menu to switch to.
 * @param value FieldMenuId, or zero for none.
 */
void FieldMenuWindow::set_next_menu(u8 value)
{
    next_menu = value;
}

/**
 * @brief Return the menu the window asks to switch to.
 * @return FieldMenuId, or zero for none.
 */
u8 FieldMenuWindow::get_next_menu()
{
    return next_menu;
}

/**
 * @brief Store the argument for the next menu.
 * @param value Menu argument.
 */
void FieldMenuWindow::set_menu_argument(u16 value)
{
    menu_argument = value;
}

/**
 * @brief Return the argument for the next menu.
 * @return Menu argument, or a FieldMenuArgument value.
 */
u16 FieldMenuWindow::get_menu_argument()
{
    return menu_argument;
}

/**
 * @brief Store the next window.
 * @param window Next window.
 */
void FieldMenuWindow::set_next_window(void* window)
{
    next_window = window;
}

/**
 * @brief Return the next window.
 * @return Next window, or null.
 */
void* FieldMenuWindow::get_next_window()
{
    return next_window;
}

/**
 * @brief Store the resource slot the window's widgets are created from.
 * @param value Resource slot.
 */
void FieldMenuWindow::set_resource_slot(u32 value)
{
    resource_slot = value;
}

/**
 * @brief Return the resource slot the window's widgets are created from.
 * @return Resource slot.
 */
u32 FieldMenuWindow::get_resource_slot()
{
    return resource_slot;
}

/**
 * @brief Return the window's container.
 * @return Container holding the window's widgets.
 */
LibContainer* FieldMenuWindow::get_container()
{
    return window_container;
}

/**
 * @brief Show a help line; the base window does nothing.
 * @param text_key Message key or relative index.
 */
void FieldMenuWindow::show_help(s32 text_key)
{
}

/** @brief React to a child window handing the input back; the base window does nothing. */
void FieldMenuWindow::on_focus_returned()
{
}

/** @brief Handle up on the pad, repeating while held; the base window ignores it. */
void FieldMenuWindow::on_up_repeat()
{
}

/** @brief Handle down on the pad, repeating while held; the base window ignores it. */
void FieldMenuWindow::on_down_repeat()
{
}

/** @brief Handle the configured confirm button while it is held; the base window ignores it. */
void FieldMenuWindow::on_confirm_held()
{
}

/** @brief Handle the configured cancel button while it is held; the base window ignores it. */
void FieldMenuWindow::on_cancel_held()
{
}

/** @brief Handle the button bound to triangle by default while it is held; the base window ignores it. */
void FieldMenuWindow::on_triangle_held()
{
}

/** @brief Handle the button bound to square by default while it is held; the base window ignores it. */
void FieldMenuWindow::on_square_held()
{
}

/** @brief Handle the button bound to L1 by default while it is held; the base window ignores it. */
void FieldMenuWindow::on_l1_held()
{
}

/** @brief Handle the button bound to R1 by default while it is held; the base window ignores it. */
void FieldMenuWindow::on_r1_held()
{
}

/** @brief Handle the button bound to L2 by default while it is held; the base window ignores it. */
void FieldMenuWindow::on_l2_held()
{
}

/** @brief Handle the button bound to R2 by default while it is held; the base window ignores it. */
void FieldMenuWindow::on_r2_held()
{
}

/** @brief Handle Start while it is held; the base window ignores it. */
void FieldMenuWindow::on_start_held()
{
}

/** @brief Handle Select while it is held; the base window ignores it. */
void FieldMenuWindow::on_select_held()
{
}

/** @brief Handle a single up press when the window takes direction presses; the base window ignores it. */
void FieldMenuWindow::on_up()
{
}

/** @brief Handle a single down press when the window takes direction presses; the base window ignores it. */
void FieldMenuWindow::on_down()
{
}

/** @brief Handle a single left press when the window takes direction presses; the base window ignores it. */
void FieldMenuWindow::on_left()
{
}

/** @brief Handle a single right press when the window takes direction presses; the base window ignores it. */
void FieldMenuWindow::on_right()
{
}

/**
 * @brief Handle a press of the button bound to triangle by default.
 * @return One to three to play that menu sound, four for the cursor sound, or zero for none; the base window
 * returns zero.
 */
u8 FieldMenuWindow::on_triangle()
{
    return 0;
}

/**
 * @brief Handle a press of the button bound to square by default.
 * @return One to three to play that menu sound, four for the cursor sound, or zero for none; the base window
 * returns zero.
 */
u8 FieldMenuWindow::on_square()
{
    return 0;
}

/**
 * @brief Handle a press of the button bound to L1 by default.
 * @return One to three to play that menu sound, four for the cursor sound, or zero for none; the base window
 * returns zero.
 */
s32 FieldMenuWindow::on_l1()
{
    return 0;
}

/**
 * @brief Handle a press of the button bound to R1 by default.
 * @return One to three to play that menu sound, four for the cursor sound, or zero for none; the base window
 * returns zero.
 */
s32 FieldMenuWindow::on_r1()
{
    return 0;
}

/**
 * @brief Handle a press of the button bound to L2 by default.
 * @return One to three to play that menu sound, four for the cursor sound, or zero for none; the base window
 * returns zero.
 */
s32 FieldMenuWindow::on_l2()
{
    return 0;
}

/**
 * @brief Handle a press of the button bound to R2 by default.
 * @return One to three to play that menu sound, four for the cursor sound, or zero for none; the base window
 * returns zero.
 */
s32 FieldMenuWindow::on_r2()
{
    return 0;
}

/**
 * @brief Handle the button bound to L1 by default, repeating while held.
 * @return A sound result as for a press, or zero to keep checking the other buttons; the base window returns
 * zero.
 */
s32 FieldMenuWindow::on_l1_repeat()
{
    return 0;
}

/**
 * @brief Handle the button bound to R1 by default, repeating while held.
 * @return A sound result as for a press, or zero to keep checking the other buttons; the base window returns
 * zero.
 */
s32 FieldMenuWindow::on_r1_repeat()
{
    return 0;
}

/**
 * @brief Handle the button bound to L2 by default, repeating while held.
 * @return A sound result as for a press, or zero to keep checking the other buttons; the base window returns
 * zero.
 */
s32 FieldMenuWindow::on_l2_repeat()
{
    return 0;
}

/**
 * @brief Handle the button bound to R2 by default, repeating while held.
 * @return A sound result as for a press, or zero to keep checking the other buttons; the base window returns
 * zero.
 */
s32 FieldMenuWindow::on_r2_repeat()
{
    return 0;
}

/** @brief Handle a press of Start; the base window ignores it. */
void FieldMenuWindow::on_start()
{
}

/** @brief Handle a press of Select; the base window ignores it. */
void FieldMenuWindow::on_select()
{
}

/**
 * @brief Report whether single direction presses go to the on_up to on_right handlers.
 * @return Nonzero when they do.
 */
u8 FieldMenuWindow::uses_direction_presses()
{
    return direction_presses;
}

/**
 * @brief Choose whether single direction presses go to the on_up to on_right handlers.
 * @param value Nonzero to send them there.
 */
void FieldMenuWindow::set_direction_presses(u8 value)
{
    direction_presses = value;
}

/** @brief Unused hook; no window overrides or calls it. */
void FieldMenuWindow::reserved_slot()
{
}

/**
 * @brief Read the selection state's associated pointer.
 * @return Stored pointer.
 */
void* ItemCreationSelectedDisplayState::get_focus_window()
{
    return focus;
}

/**
 * @brief Store the selection state's associated pointer.
 * @param value Pointer to store.
 */
void ItemCreationSelectedDisplayState::set_focus_window(void* value)
{
    focus = value;
}

/**
 * @brief Restore the parent window and switch the active Field receiver.
 * @return Two for returning.
 */
u8 WorkshopFullDialog::on_cancel()
{
    set_visible(0);
    WorkshopSelectionWindow* parent = static_cast<WorkshopSelectionWindow*>(get_parent_window());
    func_0034A670(parent, 1);
    g_menu_runtime->unk10->unk14->set_focus_window(parent);
    return 2;
}

/**
 * @brief Restore the parent window and switch the active Field receiver.
 * @return One for confirmation.
 */
u8 WorkshopFullDialog::on_confirm()
{
    set_visible(0);
    WorkshopSelectionWindow* parent = static_cast<WorkshopSelectionWindow*>(get_parent_window());
    func_0034A670(parent, 1);
    g_menu_runtime->unk10->unk14->set_focus_window(parent);
    return 1;
}

/**
 * @brief Create the confirmation window panels and text displays.
 * @param associated Full resource source word.
 * @return Always one.
 */
s32 WorkshopFullDialog::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 60.0f, 160.0f, 14);
    LibPanel* panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 368.0f, 190.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    LibWidgetColors4C5590 colors = D_0036F600;
    LibPanel* heading_panel = new (0) LibPanel;
    lib_panel_init_rectangle(heading_panel, 0, 0.0f, 0.0f, 368.0f, 48.0f, 88.0f);
    lib_panel_set_colors(heading_panel, &colors);
    lib_container_attach_widget(window_container, heading_panel);
    LibTextWidget* heading = new (0) LibTextWidget;
    heading->init_resource_rectangle(0.0f, 0.0f, 368.0f, 48.0f, (s32)associated, 0x15FA0, 0);
    heading->set_horizontal_align(1);
    heading->set_vertical_align(1);
    lib_container_attach_widget(window_container, heading);
    LibTextWidget* first = new (0) LibTextWidget;
    first->init_resource_rectangle(48.0f, 72.0f, 0.0f, 0.0f, (s32)associated, 0x15FA1, 0);
    lib_container_attach_widget(window_container, first);
    LibTextWidget* second = new (0) LibTextWidget;
    second->init_resource_rectangle(240.0f, 150.0f, 0.0f, 0.0f, (s32)associated, 0x15FA2, 0);
    lib_container_attach_widget(window_container, second);
    return 1;
}

/**
 * @brief Destroy the window through its Field base.
 */
WorkshopFullDialog::~WorkshopFullDialog()
{
}

/**
 * @brief Refresh the assignment confirmation Yes and No colors from the grid selection.
 * @param object Assignment confirmation dialog.
 */
static inline void update_assignment_choice_colors(AssignInventorDialog* object)
{
    if (object->unka8 != 0)
    {
        if (object->unka8->selected == 0)
        {
            object->unkbc->set_tint(ITEM_CREATION_COLOR_SELECTED);
            object->unkc0->set_tint(ITEM_CREATION_COLOR_BRIGHT);
        }
        else
        {
            object->unkbc->set_tint(ITEM_CREATION_COLOR_BRIGHT);
            object->unkc0->set_tint(ITEM_CREATION_COLOR_SELECTED);
        }
    }
}

/**
 * @brief Set the option window mode and refresh its selection colors.
 * @param object Option window.
 * @param mode Zero resets the selection; one activates it.
 */
void func_00348B60(AssignInventorDialog* object, u16 mode)
{
    switch (mode)
    {
    case 1:
        object->set_visible(1);

        if (object->unka8 != 0)
        {
            set_grid_visible(object->unka8, 1);
            update_assignment_choice_colors(object);
        }

        break;
    case 0:
        object->set_visible(0);

        if (object->unka8 != 0)
        {
            select_grid_cell(object->unka8, 1);
            set_grid_visible(object->unka8, 0);
            update_assignment_choice_colors(object);
        }

        break;
    }
}

/**
 * @brief Move the grid selection in direction two and refresh its colors.
 */
void AssignInventorDialog::on_right_repeat()
{
    if (unka8 != 0)
    {
        if (unka8->process_direction(2) != 1)
        {
            update_assignment_choice_colors(this);
        }
    }
}

/**
 * @brief Move the grid selection in direction three and refresh its colors.
 */
void AssignInventorDialog::on_left_repeat()
{
    if (unka8 != 0)
    {
        if (unka8->process_direction(3) != 1)
        {
            update_assignment_choice_colors(this);
        }
    }
}

/**
 * @brief Reset this window and restore its associated Field receiver.
 * @return Always two.
 */
u8 AssignInventorDialog::on_cancel()
{
    func_00348B60(this, 0);
    WorkshopSelectionWindow* parent = static_cast<WorkshopSelectionWindow*>(get_parent_window());
    func_0034A670(parent, 1);
    g_menu_runtime->unk10->unk14->set_focus_window(parent);
    return 2;
}

/**
 * @brief Store an inventor's location code when the option table is present.
 * @param state Selection state with its optional option table.
 * @param inventor_option_code Inventor slot in the option table.
 * @param location_code Location code to store.
 */
static inline void store_inventor_location_code(ItemCreationSelectedDisplayState* state, u8 inventor_option_code, u8 location_code)
{
    if (state->unk40 != 0)
    {
        state->unk40->variables[inventor_option_code] = location_code;
    }
}

/**
 * @brief Apply the chosen option code or return to the associated window.
 * @return Zero without a grid, one after applying the code, or the return callback result.
 */
u8 AssignInventorDialog::on_confirm()
{
    if (unka8 == 0)
    {
        return 0;
    }

    if (unka8->selected == 0)
    {
        ItemCreationSelectedDisplayState* state = static_cast<ItemCreationSelectedDisplayState*>(g_menu_runtime->unk10->unk14);
        u8 code = unkc5 == 0 ? 0 : unkc5 + 1;
        u8 index = unkc4 == 0 ? 0 : unkc4 + 31;
        store_inventor_location_code(state, index, code);
        set_state(0xFF, 0x80);
    }
    else
    {
        return on_cancel();
    }

    return 1;
}

/**
 * @brief Create the selected option resource, text displays, and two-column grid.
 * @param associated Full resource source word.
 * @return Zero without an option code, or one after setup.
 */
s32 AssignInventorDialog::create_widgets(u32 associated)
{
    if (unkc4 == 0)
    {
        return 0;
    }

    FieldMenuWindow::create_container(associated, 60.0f, 190.0f, 14);
    LibPanel* panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 368.0f, 165.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    u16 resource_index = unkc4 + 20;
    unkac = new (0) ItemCreationOptionResourceDisplay;
    void* payload = field_get_aligned_allocation(g_menu_runtime->unk20, (u8)resource_index);
    FieldResourceRecord* record = field_find_resource_record(g_menu_runtime->unk20, 81);
    unkac->image_buffer = payload;
    unkac->image_slot = resource_index;
    unkac->init_image_display(18.5f, 18.5f, record);
    ItemCreationOptionResourceDisplay* display = unkac;
    display->animation.scale_y = 2.0f;
    display->animation.scale_x = 2.0f;
    display->needs_redraw = 1;
    lib_container_attach_widget(window_container, unkac);
    unkb0 = new (0) LibTextWidget;
    unkb0->init_resource_rectangle(152.0f, 18.5f, 0.0f, 0.0f, (s32)associated, unkc4 + 0x3584, 0);
    unkb0->set_tint(0x808050);
    lib_container_attach_widget(window_container, unkb0);
    unkb4 = new (0) LibTextWidget;
    unkb4->init_resource_rectangle(152.0f, 44.5f, 0.0f, 0.0f, (s32)associated, 0x3584, 0);
    lib_container_attach_widget(window_container, unkb4);
    unkb8 = new (0) LibTextWidget;
    unkb8->init_resource_rectangle(152.0f, 70.5f, 0.0f, 0.0f, (s32)associated, 0x15F9D, 0);
    lib_container_attach_widget(window_container, unkb8);
    unkbc = new (0) LibTextWidget;
    unkbc->init_resource_rectangle(178.5f, 124.5f, 0.0f, 0.0f, (s32)associated, 0x15F9E, 0);
    lib_container_attach_widget(window_container, unkbc);
    unkc0 = new (0) LibTextWidget;
    unkc0->init_resource_rectangle(238.5f, 124.5f, 0.0f, 0.0f, (s32)associated, 0x15F9F, 0);
    lib_container_attach_widget(window_container, unkc0);
    unka8 = new (0) FieldGridSelector;
    unka8->set_grid_dimensions(2, 1);
    unka8->set_grid_spacing(60.0f, 0.0f);
    unka8->layout = 0;
    unka8->wrap = 1;
    unka8->position_grid(1, 238.5f, 314.5f);
    set_grid_visible(unka8, 0);
    func_0036F040(&grids, unka8);
    update_assignment_choice_colors(this);
    return 1;
}

/** @brief Release the widget storage and destroy its base. */
LibImageWidget::~LibImageWidget()
{
}

/**
 * @brief Destroy the window through its Field base.
 */
AssignInventorDialog::~AssignInventorDialog()
{
}

/**
 * @brief Destroy the window through its Field base.
 */
PendingInventorSummary::~PendingInventorSummary()
{
}

/**
 * @brief Read an inventor's normalized placement code from the option table.
 * @param table Option table, or null.
 * @param inventor_option_code Inventor option code selecting the table entry.
 * @return Placement code from one through thirteen, or zero otherwise.
 */
static inline u16 inventor_location_code(FieldRuntimeValues* table, u8 inventor_option_code)
{
    if (table == 0)
    {
        return 0;
    }

    u16 code = table->variables[inventor_option_code];

    switch (code)
    {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        break;
    default:
        code = 0;
        break;
    }

    return code;
}

/**
 * @brief Convert an inventor option code to an inventor ID.
 * @param inventor_option_code Option code, or zero.
 * @return Inventor ID, or zero.
 */
static inline u32 inventor_id_from_option_code(s32 inventor_option_code)
{
    if (inventor_option_code == 0)
    {
        return 0;
    }

    return inventor_option_code - 31;
}

/**
 * @brief Reset both display scale values and mark drawing state dirty.
 * @param display Resource display.
 */
static inline void reset_display_scale(ItemCreationOptionResourceDisplay* display)
{
    display->animation.scale_y = 1.0f;
    display->animation.scale_x = 1.0f;
    display->needs_redraw = 1;
}

/**
 * @brief Refresh the NPC inventors assigned to a workshop.
 * @param object Workshop inventor strip.
 * @param workshop_id Workshop ID stored as a byte; zero selects unassigned inventors.
 */
void func_00349DE0(WorkshopInventorStrip* object, u32 workshop_id)
{
    if (object->selection_state != 0)
    {
        for (s32 index = 0; index < 6; index++)
        {
            object->portrait_indices[index] = 0;
            object->inventor_ids[index] = 0;
        }

        object->workshop_id = workshop_id;
        u8 location_code = object->workshop_id + 1;
        object->inventor_count = 0;

        for (s32 inventor_option_code = 32; inventor_option_code <= 59; inventor_option_code++)
        {
            if (location_code == (u8)inventor_location_code(object->selection_state->unk40, (u8)inventor_option_code))
            {
                u16 portrait_index = inventor_option_code - 11;
                u16 inventor_id = inventor_id_from_option_code(inventor_option_code);
                object->portrait_indices[object->inventor_count] = portrait_index;
                object->inventor_ids[object->inventor_count] = inventor_id;
                object->inventor_count++;
            }

            if (object->inventor_count >= 7)
            {
                break;
            }
        }

        for (s32 index = 0; index < 6; index++)
        {
            void* allocation = field_get_aligned_allocation(g_menu_runtime->unk20, 0);
            FieldResourceRecord* record = field_find_resource_record(g_menu_runtime->unk20, 16);
            reset_display_scale(object->inventor_portraits[index]);
            object->inventor_portraits[index]->replace_image(allocation, record, 0);
        }

        for (s32 index = 0; index < 6; index++)
        {
            s32 raw_portrait_index = object->portrait_indices[index];

            if (raw_portrait_index != 0)
            {
                u8 portrait_index = raw_portrait_index;
                void* allocation = field_get_aligned_allocation(g_menu_runtime->unk20, portrait_index);
                FieldResourceRecord* record = field_find_resource_record(g_menu_runtime->unk20, 81);
                object->inventor_portraits[index]->image_slot = portrait_index;
                object->inventor_portraits[index]->replace_image(allocation, record, 0);
                object->inventor_portraits[index]->visible = 1;
                reset_display_scale(object->inventor_portraits[index]);
            }
        }
    }
}

/**
 * @brief Update the talent display for the selected inventor.
 * @param object Workshop inventor strip.
 * @param enabled Whether to show the selected inventor or clear the talent display.
 */
static inline void update_selected_inventor_talents(WorkshopInventorStrip* object, bool enabled)
{
    if (object->inventor_grid != 0)
    {
        object->selected_inventor_index = object->inventor_grid->selected;
        InventorTalentsWindow* child = static_cast<InventorTalentsWindow*>(object->get_next_window());
        u8 code = enabled ? object->inventor_ids[object->selected_inventor_index] : 0;

        if (child != 0)
        {
            child->selected_inventor_id = code;
            func_0034B970(child);
        }
    }
}

/**
 * @brief Move the grid in direction two and refresh the alternate display.
 */
void WorkshopInventorStrip::on_right_repeat()
{
    if (inventor_grid != 0)
    {
        if (inventor_grid->process_direction(2) != 1)
        {
            update_selected_inventor_talents(this, true);
        }
    }
}

/**
 * @brief Move the grid in direction three and refresh the alternate display.
 */
void WorkshopInventorStrip::on_left_repeat()
{
    if (inventor_grid != 0)
    {
        if (inventor_grid->process_direction(3) != 1)
        {
            update_selected_inventor_talents(this, true);
        }
    }
}

/**
 * @brief Reset the grid and restore its associated window.
 * @return Zero without an associated window, or one after restoring it.
 */
u8 WorkshopInventorStrip::on_cancel()
{
    func_0034A1E0(this, 0);
    WorkshopSelectionWindow* parent = static_cast<WorkshopSelectionWindow*>(get_parent_window());

    if (parent == 0)
    {
        return 0;
    }

    func_0034A670(parent, 1);
    g_menu_runtime->unk10->unk14->set_focus_window(parent);
    return 1;
}

/**
 * @brief Enable or disable inventor selection and refresh the talent display.
 * @param object Workshop inventor strip.
 * @param mode Zero resets the grid; one activates it.
 */
void func_0034A1E0(WorkshopInventorStrip* object, u16 mode)
{
    switch (mode)
    {
    case 1:
        if (object->inventor_grid != 0)
        {
            object->inventor_grid->draws_enabled = 1;
            update_selected_inventor_talents(object, true);
        }

        break;
    case 0:
        if (object->inventor_grid != 0)
        {
            object->inventor_grid->draws_enabled = 0;
            update_selected_inventor_talents(object, false);
        }

        break;
    }
}

/**
 * @brief Destroy the window through its Field base.
 */
WorkshopInventorStrip::~WorkshopInventorStrip()
{
}

void func_0034A670(WorkshopSelectionWindow* object, u8 mode)
{
    LibWidget* nested;

    switch (mode)
    {
    case 1:
    {
        nested = object->register_button;

        if (nested != 0)
        {
            nested->visible = 1;
        }

        nested = object->view_button;

        if (nested != 0)
        {
            nested->visible = 1;
        }

        nested = object->register_label;

        if (nested != 0)
        {
            nested->visible = 1;
        }

        nested = object->view_label;

        if (nested != 0)
        {
            nested->visible = 1;
        }

        nested = object->back_button;

        if (nested != 0)
        {
            nested->visible = 0;
        }

        nested = object->back_label;

        if (nested != 0)
        {
            nested->visible = 0;
        }

        LibMovingWidget* workshop_display = object->workshop_selection_display;

        if (workshop_display != 0)
        {
            workshop_display->alpha = 128.0f;
            workshop_display->needs_redraw = 1;
        }

        break;
    }
    case 0:
    {
        nested = object->register_button;

        if (nested != 0)
        {
            nested->visible = 0;
        }

        nested = object->view_button;

        if (nested != 0)
        {
            nested->visible = 0;
        }

        nested = object->register_label;

        if (nested != 0)
        {
            nested->visible = 0;
        }

        nested = object->view_label;

        if (nested != 0)
        {
            nested->visible = 0;
        }

        nested = object->back_button;

        if (nested != 0)
        {
            nested->visible = 1;
        }

        nested = object->back_label;

        if (nested != 0)
        {
            nested->visible = 1;
        }

        LibMovingWidget* workshop_display = object->workshop_selection_display;

        if (workshop_display != 0)
        {
            workshop_display->alpha = 64.0f;
            workshop_display->needs_redraw = 1;
        }

        break;
    }
    }
}

void func_0034A7A0(WorkshopSelectionWindow* object, u8 selected)
{
    ItemCreationRuntimeData* state;
    ItemCreationWorkshopRecord* record;
    s32 index;
    u16 flags;
    u8 enabled;

    for (index = 0; index < 8; index++)
    {
        LibTextWidget* display = object->facility_labels[index];

        if (display != 0)
        {
            display->set_tint(ITEM_CREATION_COLOR_DIM);
        }
    }

    if (object->facility_labels[8] != 0)
    {
        object->facility_labels[8]->visible = 0;
    }

    state = g_game_state;
    enabled = 0;

    if (selected > 0 && selected < 13)
    {
        enabled = 1;
    }

    if (enabled)
    {
        record = &state->workshops[selected - 1];
    }
    else
    {
        record = 0;
    }

    if (record != 0)
    {
        flags = record->facility_mask;

        if (flags & ITEM_CREATION_FACILITY_COOK)
        {
            LibTextWidget* display = object->facility_labels[0];
            display->set_tint(ITEM_CREATION_COLOR_BRIGHT);
        }

        if (flags & ITEM_CREATION_FACILITY_ALCH)
        {
            LibTextWidget* display = object->facility_labels[1];
            display->set_tint(ITEM_CREATION_COLOR_BRIGHT);
        }

        if (flags & ITEM_CREATION_FACILITY_CRFT)
        {
            LibTextWidget* display = object->facility_labels[2];
            display->set_tint(ITEM_CREATION_COLOR_BRIGHT);
        }

        if (flags & ITEM_CREATION_FACILITY_CMPD)
        {
            LibTextWidget* display = object->facility_labels[3];
            display->set_tint(ITEM_CREATION_COLOR_BRIGHT);
        }

        if (flags & ITEM_CREATION_FACILITY_SMTH)
        {
            LibTextWidget* display = object->facility_labels[4];
            display->set_tint(ITEM_CREATION_COLOR_BRIGHT);
        }

        if (flags & ITEM_CREATION_FACILITY_WRIT)
        {
            LibTextWidget* display = object->facility_labels[5];
            display->set_tint(ITEM_CREATION_COLOR_BRIGHT);
        }

        if (flags & ITEM_CREATION_FACILITY_ENG)
        {
            LibTextWidget* display = object->facility_labels[6];
            display->set_tint(ITEM_CREATION_COLOR_BRIGHT);
        }

        if (flags & ITEM_CREATION_FACILITY_SYTH)
        {
            LibTextWidget* display = object->facility_labels[7];
            display->set_tint(ITEM_CREATION_COLOR_BRIGHT);
        }
    }
}

/**
 * @brief Activate the workshop inventor strip and its talent display.
 * @return Always one.
 */
u8 WorkshopSelectionWindow::on_square()
{
    func_0034A670(this, 0);
    WorkshopInventorStrip* alternate = static_cast<WorkshopInventorStrip*>(this->get_next_window());
    func_0034A1E0(alternate, 1);
    g_menu_runtime->unk10->unk14->set_focus_window(alternate);
    return 1;
}

/**
 * @brief Set the display opacity and mark it for drawing.
 * @param display Drawing display.
 * @param opacity Opacity value.
 */
static inline void set_display_opacity(LibMovingWidget* display, float opacity)
{
    display->alpha = opacity;
    display->needs_redraw = 1;
}

/**
 * @brief Confirm inventor assignment or show the workshop-full warning.
 * @return Zero without required windows, three for a full workshop, or one when requesting confirmation.
 */
u8 WorkshopSelectionWindow::on_confirm()
{
    WorkshopInventorStrip* alternate = static_cast<WorkshopInventorStrip*>(this->get_next_window());

    if (alternate == 0)
    {
        return 0;
    }

    AssignInventorDialog* parent = static_cast<AssignInventorDialog*>(this->get_parent_window());

    if (parent == 0)
    {
        return 0;
    }

    if (this->workshop_full_dialog == 0)
    {
        return 0;
    }

    u8 inventor_count = alternate->inventor_count;
    set_display_opacity(this->workshop_selection_display, 64.0f);

    if (inventor_count >= 6)
    {
        this->workshop_full_dialog->set_visible(1);
        g_menu_runtime->unk10->unk14->set_focus_window(this->workshop_full_dialog);
        return 3;
    }

    func_00348B60(parent, 1);
    g_menu_runtime->unk10->unk14->set_focus_window(parent);
    return 1;
}

/**
 * @brief Move the selection and refresh the associated detail windows.
 * @param direction Direction code.
 */
void WorkshopSelectionWindow::func_slotf8(u16 direction)
{
    AssignInventorDialog* parent;
    ItemCreationSelection* selection;
    const float* position;
    s32 index;
    u8 selected;

    if (this->workshop_selection_display != 0 && this->workshop_selection_display->arrived != 0)
    {
        selection = &this->unkdc;
        index = func_003696B0(selection, direction);

        if (index <= 0)
        {
            position = 0;
        }
        else if (index > 12)
        {
            position = 0;
        }
        else
        {
            position = selection->workshop_map_positions[index - 1].unk00;
        }

        this->workshop_selection_display->set_move_target(position[0], position[1], 0.05f);
        field_play_menu_sound(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), 0);
    }

    selected = this->workshop_selection->selected_workshop_id;

    if (this->workshop_name != 0)
    {
        lib_text_set_resource(this->workshop_name, this->get_resource_slot(), selected + 0x3520, 0);
    }

    func_0034A7A0(this, selected);
    WorkshopInventorStrip* alternate = static_cast<WorkshopInventorStrip*>(this->get_next_window());

    if (alternate != 0)
    {
        func_00349DE0(alternate, selected);
    }

    parent = static_cast<AssignInventorDialog*>(this->get_parent_window());

    if (parent != 0)
    {
        parent->unkc5 = selected;
        u32 key = parent->unkc5 + 0x3520;

        if (parent->unkb4 != 0)
        {
            lib_text_set_resource(parent->unkb4, parent->get_resource_slot(), key, 0);
        }
    }
}

/**
 * @brief Forward direction 2 to the window.
 */
void WorkshopSelectionWindow::on_right_repeat()
{
    func_slotf8(2);
}

/**
 * @brief Forward direction 4 to the window.
 */
void WorkshopSelectionWindow::on_left_repeat()
{
    func_slotf8(4);
}

/**
 * @brief Forward direction 3 to the window.
 */
void WorkshopSelectionWindow::on_down_repeat()
{
    func_slotf8(3);
}

/**
 * @brief Forward direction 1 to the window.
 */
void WorkshopSelectionWindow::on_up_repeat()
{
    func_slotf8(1);
}

/** @brief Destroy the selection window through its base. */
WorkshopSelectionWindow::~WorkshopSelectionWindow()
{
}

/** @brief Initialize the selection window and its display pointers. */
WorkshopSelectionWindow::WorkshopSelectionWindow()
{
    workshop_selection = 0;
    workshop_selection = &unkdc;
    workshop_name = 0;

    for (s32 index = 0; index < 9; index++)
    {
        facility_labels[index] = 0;
    }

    register_button = 0;
    back_button = 0;
    view_button = 0;
    register_label = 0;
    back_label = 0;
    view_label = 0;
    workshop_full_dialog = 0;
}

/** Six-byte inventor record containing a talent value and its one-based skill. */
struct ItemCreationInventorTalent
{
    u8 unk00[2];
    u8 talent;
    u8 skill;
    u8 unk04[2];
};

/** NPC inventor talents, indexed by inventor ID minus one. */
extern const ItemCreationInventorTalent D_501DA0[];

/**
 * @brief Test whether an inventor is a party member.
 * @param inventor_id Inventor ID.
 * @return One for party-member inventor IDs, otherwise zero.
 */
static inline u8 is_party_inventor(u8 inventor_id)
{
    return inventor_id >= 29;
}

/** Thirteen-byte party record containing its eight creation-skill talents. */
struct ItemCreationPartyTalents
{
    u8 talents[8];
    u8 unk08[5];
};
/** Party-member talents, indexed by inventor ID minus twenty-nine. */
extern const ItemCreationPartyTalents D_501E50[];

/**
 * @brief Find a party member's creation talents.
 * @param index Party-member index within the table.
 * @return Talent record at that index.
 */
static inline const ItemCreationPartyTalents* party_talent_record(s32 index)
{
    return &D_501E50[index];
}

/**
 * @brief Find an NPC inventor's talent record.
 * @param index Inventor ID minus one.
 * @return Record at that index.
 */
static inline const ItemCreationInventorTalent* inventor_talent_record(s32 index)
{
    return &D_501DA0[index];
}

/**
 * @brief Read an inventor's talent in a creation skill.
 * @param inventor_id Inventor ID.
 * @param skill_index Creation skill index from zero through seven.
 * @return Talent value, or zero for an unassigned skill.
 */
static inline u8 inventor_talent(u8 inventor_id, s32 skill_index)
{
    u8 talent = 0;

    if (is_party_inventor(inventor_id))
    {
        talent = party_talent_record(inventor_id - 29)->talents[skill_index];
    }
    else
    {
        const ItemCreationInventorTalent* record = inventor_talent_record(inventor_id - 1);

        if (record->skill == skill_index + 1)
        {
            talent = record->talent;
        }
    }

    return talent;
}

/**
 * @brief Convert an inventor ID to its option-table code.
 * @param inventor_id Inventor ID, or zero.
 * @return Zero for no inventor, otherwise its ID plus thirty-one.
 */
static inline u32 inventor_option_code_from_id(u8 inventor_id)
{
    if (inventor_id == 0)
    {
        return 0;
    }

    return inventor_id + 31;
}

/**
 * @brief Find a runtime inventor record by its one-based index.
 * @param state State containing the runtime inventor records.
 * @param record_index One-based inventor record index.
 * @return Selected inventor record, or null for an index outside one through thirty-eight.
 */
static inline ItemCreationInventorRecord* runtime_inventor_record(ItemCreationRuntimeData* state, u8 record_index)
{
    u8 valid = record_index >= 1 && record_index < 39;

    if (valid)
    {
        return &state->inventors[record_index - 1];
    }

    return 0;
}

/**
 * @brief Show a talent value on a number widget.
 * @param display Number widget.
 * @param talent Talent value.
 */
static inline void set_talent_value(LibNumberWidget* display, u32 talent)
{
    display->numeric_value = talent;
    display->needs_redraw = 1;
}

/**
 * @brief Show an inventor's talent for one skill.
 * @param object Inventor talents window.
 * @param record Selected inventor record.
 * @param index Skill index from zero through seven.
 */
static inline void show_inventor_skill(InventorTalentsWindow* object, ItemCreationInventorRecord* record, u8 index)
{
    object->skill_labels[index]->set_tint(0x808080);
    u8 talent = inventor_talent(record->inventor_id, index);
    LibNumberWidget* value_display = object->skill_values[index];
    set_talent_value(value_display, talent);
    object->skill_values[index]->enabled = 1;
}

void func_0034B970(InventorTalentsWindow* object)
{
    object->inventor_name->visible = 0;

    for (s32 index = 0; index < 8; index++)
    {
        object->skill_labels[index]->set_tint(0x505050);
        object->skill_values[index]->enabled = 0;
    }

    u8 code = object->selected_inventor_id;

    if (code != 0)
    {
        ItemCreationInventorRecord* record = runtime_inventor_record(g_game_state, code);

        if (code > 0)
        {
            lib_text_set_resource(object->inventor_name, object->get_resource_slot(), code + 0x3584, 0);
            object->inventor_name->visible = 1;

            if (object->selection_state != 0)
            {
                u16 flags = item_creation_inventor_skill_mask(object->selection_state, inventor_option_code_from_id(object->selected_inventor_id));

                if (flags & 0x1)
                {
                    show_inventor_skill(object, record, 0);
                }

                if (flags & 0x2)
                {
                    show_inventor_skill(object, record, 1);
                }

                if (flags & 0x4)
                {
                    show_inventor_skill(object, record, 2);
                }

                if (flags & 0x8)
                {
                    show_inventor_skill(object, record, 3);
                }

                if (flags & 0x10)
                {
                    show_inventor_skill(object, record, 4);
                }

                if (flags & 0x20)
                {
                    show_inventor_skill(object, record, 5);
                }

                if (flags & 0x40)
                {
                    show_inventor_skill(object, record, 6);
                }

                if (flags & 0x80)
                {
                    show_inventor_skill(object, record, 7);
                }
            }
        }
    }
}

/**
 * @brief Create the inventor title, skill labels and numeric talent displays.
 * @param associated Full resource source word.
 * @return One after setup completes.
 */
s32 InventorTalentsWindow::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 464.0f, 296.0f, 17);
    LibPanel* panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 160.0f, 172.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    inventor_name = new (0) LibTextWidget;
    inventor_name->init_resource_rectangle(0.0f, 8.0f, 160.0f, 19.2f, (s32)associated, 0x3584, 1);
    inventor_name->set_scale(0.8f, 0.8f);
    inventor_name->set_horizontal_align(1);
    inventor_name->visible = 0;
    lib_container_attach_widget(window_container, inventor_name);
    float row_y = 34.0f;

    for (s32 index = 0; index < 8; index++)
    {
        if (index != 0 && index % 3 == 0)
        {
            row_y += 4.0f;
        }

        skill_labels[index] = new (0) LibTextWidget;
        skill_values[index] = new (0) LibNumberWidget;
        float y = row_y + 42.0f * (index / 3);
        float x = 10.0f + 50.0f * (index % 3);
        skill_labels[index]->init_resource_rectangle(x, y, 0.0f, 0.0f, (s32)associated, index + ITEM_CREATION_SKILL_LABEL_BASE, 1);
        skill_values[index]->init_numeric_resource_rectangle(x, y + 21.0f, 38.4f, 19.2f, 99, (s32)associated, 1);
        skill_values[index]->set_horizontal_align(1);
        set_text_horizontal_scale(skill_labels[index], 0.6f);
        skill_values[index]->set_scale(0.8f, 0.8f);
        lib_container_attach_widget(window_container, skill_labels[index]);
        lib_container_attach_widget(window_container, skill_values[index]);
    }

    if (skill_labels[8] != 0)
    {
        skill_labels[8]->visible = 0;
    }

    if (skill_values[8] != 0)
    {
        skill_values[8]->visible = 0;
    }

    func_0034B970(this);
    return 1;
}

/**
 * @brief Destroy the window through its Field base.
 */
InventorTalentsWindow::~InventorTalentsWindow()
{
}

static inline u8 selected_option_index(FieldGridSelector* display)
{
    return display->selected;
}

static inline u32 transfer_inventor_option_code(ItemCreationSelectedDisplayState* state, u8 list, s32 index)
{
    if (index < 0)
    {
        return 0;
    }

    if (index > 6)
    {
        return 0;
    }

    switch (list)
    {
    case 1:
        return state->source_transfer_inventor_option_codes[index];
    case 2:
        return state->destination_transfer_inventor_option_codes[index];
    default:
        return 0;
    }
}

static inline u32 option_list_index(u8 value)
{
    if (value == 0)
    {
        return 0;
    }

    return value - 31;
}

static inline void set_transfer_inventor_id(InventorTransferWindow* object, u8 list, u8 inventor_id)
{
    switch (list)
    {
    case 1:
        object->source_inventor_id = inventor_id;
        break;
    case 2:
        object->destination_inventor_id = inventor_id;
        break;
    }
}

/**
 * @brief Dispatch a grid direction and refresh the selected option markers.
 * @param direction Direction code.
 */
void DestinationInventorStrip::func_slotf8(s32 direction)
{
    if (unkc8 != 0 && unkc8->process_direction(direction) != 1)
    {
        InventorTransferWindow* target = unkcc;
        ItemCreationSelectedDisplayState* state;

        if (target != 0 && (state = unkc4) != 0)
        {
            u8 list = unka8;
            u32 value = transfer_inventor_option_code(state, list, selected_option_index(unkc8));
            u8 result = value;

            if (value != 0)
            {
                result = option_list_index(value);
            }

            set_transfer_inventor_id(target, list, result);
            func_0034DB00(target, 0xFF);
        }
    }
}

/**
 * @brief Reset the option and restore its associated selection display.
 * @return Always two.
 */
u8 DestinationInventorStrip::on_cancel()
{
    if (unkc4 != 0)
    {
        item_creation_advance_inventor_transfer(unkc4, -1);
    }

    if (unkc8 != 0)
    {
        set_grid_visible(unkc8, 0);
    }

    if (unkcc != 0)
    {
        g_menu_runtime->unk10->unk14->set_focus_window(unkcc);
    }

    unkc4->inventor_transfer_stage = 2;
    InventorTransferWindow* target = static_cast<InventorTransferWindow*>(get_parent_window());

    if (target != 0)
    {
        switch (target->selection_state->inventor_transfer_stage)
        {
        case 0:
            target->unk16c->visible = 0;
            target->workshop_selection_display->visible = 1;
            break;
        case 1:
            break;
        case 2:
            target->workshop_selection_display->visible = 1;
            break;
        case 3:
            break;
        }

        func_0034DB00(target, 0xFF);
    }

    return 2;
}

/**
 * @brief Select the active view and apply its selected option.
 * @return Always one.
 */
u8 DestinationInventorStrip::on_confirm()
{
    if (unkcc != 0)
    {
        g_menu_runtime->unk10->unk14->set_focus_window(unkcc);
    }

    if (unkc8 != 0 && unkc4 != 0)
    {
        u8 list = unka8;
        u8 value = transfer_inventor_option_code(unkc4, list, selected_option_index(unkc8));
        item_creation_advance_inventor_transfer(unkc4, value);
    }

    return 1;
}

/**
 * @brief Set up the option window and recover its associated display.
 * @param associated Full resource source word.
 * @return Zero when no option state is attached, or one after setup.
 */
s32 DestinationInventorStrip::create_widgets(u32 associated)
{
    if (unkc4 == 0)
    {
        return 0;
    }

    FieldMenuWindow::create_container(associated, 16.0f, 384.0f, 17);
    TransferInventorStrip::create_widgets(associated);
    unkcc = static_cast<InventorTransferWindow*>(get_parent_window());
    return 1;
}

/**
 * @brief Destroy the option window and its base.
 */
DestinationInventorStrip::~DestinationInventorStrip()
{
}

/**
 * @brief Dispatch a grid direction and refresh the selected option markers.
 * @param direction Direction code.
 */
void SourceInventorStrip::func_slotf8(s32 direction)
{
    if (unkc8 != 0 && unkc8->process_direction(direction) != 1)
    {
        InventorTransferWindow* target = unkcc;
        ItemCreationSelectedDisplayState* state;

        if (target != 0 && (state = unkc4) != 0)
        {
            u8 list = unka8;
            u32 value = transfer_inventor_option_code(state, list, selected_option_index(unkc8));
            u8 result = value;

            if (value != 0)
            {
                result = option_list_index(value);
            }

            set_transfer_inventor_id(target, list, result);
            func_0034DB00(target, 0xFF);
        }
    }
}

/**
 * @brief Read the raw selection flag for a one-based workshop ID.
 * @param selection Workshop selection containing the flags.
 * @param workshop_id One-based workshop ID.
 * @return Stored workshop selection flag.
 */
static inline u8 workshop_selection_flag(ItemCreationSelection* selection, u8 workshop_id)
{
    return selection->workshop_selection_flags[workshop_id - 1];
}

/**
 * @brief Find the map position for a one-based workshop ID.
 * @param selection Workshop selection containing twelve map positions.
 * @param workshop_id Workshop ID from one through twelve.
 * @return Position, or null for an invalid workshop ID.
 */
static inline const float* workshop_map_position(ItemCreationSelection* selection, s32 workshop_id)
{
    if (workshop_id <= 0)
    {
        return 0;
    }

    if (workshop_id > 12)
    {
        return 0;
    }

    return selection->workshop_map_positions[workshop_id - 1].unk00;
}

/**
 * @brief Set the transfer display position and mark it for refresh.
 * @param display Display to position.
 * @param x Horizontal coordinate.
 * @param y Vertical coordinate.
 */
static inline void set_transfer_position(LibMovingWidget* display, float x, float y)
{
    display->position.x = x;
    display->position.y = y;
    display->arrived = 1;
    display->needs_redraw = 1;
}

/**
 * @brief Reset the option and restore its associated selection display.
 * @return Always two.
 */
u8 SourceInventorStrip::on_cancel()
{
    if (unkc4 != 0)
    {
        item_creation_advance_inventor_transfer(unkc4, -1);
    }

    if (unkc8 != 0)
    {
        set_grid_visible(unkc8, 0);
    }

    if (unkcc != 0)
    {
        g_menu_runtime->unk10->unk14->set_focus_window(unkcc);
    }

    unkc4->inventor_transfer_stage = 0;
    InventorTransferWindow* target = static_cast<InventorTransferWindow*>(get_parent_window());

    if (target != 0)
    {
        u8 selected = unka9;
        target->workshop_selection->selected_workshop_id = selected;
        const float* position = workshop_map_position(target->workshop_selection, selected);
        set_transfer_position(target->workshop_selection_display, position[0], position[1]);

        switch (target->selection_state->inventor_transfer_stage)
        {
        case 0:
            target->unk16c->visible = 0;
            target->workshop_selection_display->visible = 1;
            break;
        case 1:
            break;
        case 2:
            target->workshop_selection_display->visible = 1;
            break;
        case 3:
            break;
        }

        func_0034DB00(target, 0xFF);
    }

    return 2;
}

/**
 * @brief Apply the selected option and refresh its associated window.
 * @return Always one.
 */
u8 SourceInventorStrip::on_confirm()
{
    if (unkcc != 0)
    {
        g_menu_runtime->unk10->unk14->set_focus_window(unkcc);
    }

    if (unkc8 != 0 && unkc4 != 0)
    {
        u8 value = transfer_inventor_option_code(unkc4, unka8, selected_option_index(unkc8));
        item_creation_advance_inventor_transfer(unkc4, value);
    }

    InventorTransferWindow* target = static_cast<InventorTransferWindow*>(get_parent_window());

    if (target != 0)
    {
        switch (target->selection_state->inventor_transfer_stage)
        {
        case 0:
            target->unk16c->visible = 0;
            target->workshop_selection_display->visible = 1;
            break;
        case 1:
            break;
        case 2:
            target->workshop_selection_display->visible = 1;
            break;
        case 3:
            break;
        }

        func_0034DB00(target, 0xFF);
        func_0034D980(target, 0xFF);
    }

    return 1;
}

/**
 * @brief Set up the option window and recover its associated display.
 * @param associated Full resource source word.
 * @return Zero when no option state is attached, or one after setup.
 */
s32 SourceInventorStrip::create_widgets(u32 associated)
{
    if (unkc4 == 0)
    {
        return 0;
    }

    FieldMenuWindow::create_container(associated, 16.0f, 300.0f, 17);
    TransferInventorStrip::create_widgets(associated);
    unkcc = static_cast<InventorTransferWindow*>(get_parent_window());
    return 1;
}

/**
 * @brief Destroy the option window and its base.
 */
SourceInventorStrip::~SourceInventorStrip()
{
}

/**
 * @brief Transfer the selected option into its list display and refresh the option markers.
 */
void TransferInventorStrip::update()
{
    InventorTransferWindow* target = unkcc;
    ItemCreationSelectedDisplayState* state;
    u8 status;
    u8 list;
    u32 value;
    u8 result;

    if (target != 0 && (state = unkc4) != 0)
    {
        list = unka8;
        status = state->inventor_transfer_stage;

        if (list == 1)
        {
            switch (status)
            {
        case 1:
        case 2:
        case 3:
                value = transfer_inventor_option_code(state, list, selected_option_index(unkc8));
                result = value;

                if (value != 0)
                {
                    result = option_list_index(value);
                }

                set_transfer_inventor_id(target, list, result);
                func_0034DB00(target, 0xFF);
            break;
            }
        }

        list = unka8;

        if (list == 2)
        {
            switch (status)
            {
        case 3:
                value = transfer_inventor_option_code(unkc4, list, selected_option_index(unkc8));
                result = value;

                if (value != 0)
                {
                    result = option_list_index(value);
                }

                target = unkcc;
                set_transfer_inventor_id(target, list, result);
                func_0034DB00(target, 0xFF);
            break;
            }
        }
    }
}

/**
 * @brief Dispatch a grid direction and refresh the selected option markers.
 * @param direction Direction code.
 */
void TransferInventorStrip::func_slotf8(s32 direction)
{
    if (unkc8 != 0 && unkc8->process_direction(direction) != 1)
    {
        InventorTransferWindow* target = unkcc;
        ItemCreationSelectedDisplayState* state;

        if (target != 0 && (state = unkc4) != 0)
        {
            u8 list = unka8;
            u32 value = transfer_inventor_option_code(state, list, selected_option_index(unkc8));
            u8 result = value;

            if (value != 0)
            {
                result = option_list_index(value);
            }

            set_transfer_inventor_id(target, list, result);
            func_0034DB00(target, 0xFF);
        }
    }
}

/**
 * @brief Forward direction 2 to the window.
 */
void TransferInventorStrip::on_right_repeat()
{
    func_slotf8(2);
}

/**
 * @brief Forward direction 3 to the window.
 */
void TransferInventorStrip::on_left_repeat()
{
    func_slotf8(3);
}

/**
 * @brief Clear the selected option and restore the active view.
 * @return Always two.
 */
u8 TransferInventorStrip::on_cancel()
{
    if (unkc4 != 0)
    {
        item_creation_advance_inventor_transfer(unkc4, -1);
    }

    if (unkc8 != 0)
    {
        set_grid_visible(unkc8, 0);
    }

    if (unkcc != 0)
    {
        g_menu_runtime->unk10->unk14->set_focus_window(unkcc);
    }

    return 2;
}

/**
 * @brief Select the active view and apply its selected option.
 * @return Always one.
 */
u8 TransferInventorStrip::on_confirm()
{
    if (unkcc != 0)
    {
        g_menu_runtime->unk10->unk14->set_focus_window(unkcc);
    }

    if (unkc8 != 0 && unkc4 != 0)
    {
        u8 list = unka8;
        u8 value = transfer_inventor_option_code(unkc4, list, selected_option_index(unkc8));
        item_creation_advance_inventor_transfer(unkc4, value);
    }

    return 1;
}

/**
 * @brief Refresh the six resource displays from their current option list.
 * @param object Option display to refresh.
 */
void func_0034D340(TransferInventorStrip* object)
{
    if (object->unkc4 != 0)
    {
        u16 slot;
        u8 count;
        void* allocation;
        s32 index;
        u8 selected;
        u8 status;

        if (object->unka8 == 1)
        {
            count = object->unkc4->source_transfer_workshop_id;
        }
        else
        {
            count = object->unkc4->destination_transfer_workshop_id;
        }

        object->unka9 = count;
        slot = 0;
        selected = object->unkc4->source_transfer_workshop_id;
        status = object->unkc4->inventor_transfer_stage;

        for (index = 0; index < 6; index++)
        {
            u8 list = object->unka8;
            FieldResourceRecord* record;

            if (list == 2 && (status < 2 || selected == object->unka9))
            {
                allocation = field_get_aligned_allocation(g_menu_runtime->unk20, 0);
                record = field_find_resource_record(g_menu_runtime->unk20, 16);
            }
            else
            {
                u8 value = transfer_inventor_option_code(object->unkc4, list, (u16)index);

                if (value == 0)
                {
                    allocation = field_get_aligned_allocation(g_menu_runtime->unk20, 0);
                    record = field_find_resource_record(g_menu_runtime->unk20, 16);
                }
                else
                {
                    u32 resource_index = inventor_resource_index(value);
                    slot = resource_index;
                    allocation = field_get_aligned_allocation(g_menu_runtime->unk20, (u8)resource_index);
                    record = field_find_resource_record(g_menu_runtime->unk20, 81);
                }
            }

            object->unkac[index]->image_slot = slot;
            object->unkac[index]->replace_image(allocation, record, 0);
        }
    }
}

void func_0034D980(InventorTransferWindow* object, u8 option)
{
    if (object->selection_state != 0)
    {
        if (option == 0xFF)
        {
            option = object->workshop_selection->selected_workshop_id;
        }

        switch (object->selection_state->inventor_transfer_stage)
        {
        case 0:
        case 1:
            item_creation_build_transfer_inventor_list(object->selection_state, option, 1);
            item_creation_refresh_team_and_transfer_windows(object->selection_state, 6);
            break;
        case 2:
        case 3:
            item_creation_build_transfer_inventor_list(object->selection_state, option, 2);
            item_creation_refresh_team_and_transfer_windows(object->selection_state, 7);
            break;
        }
    }
}

void func_0034DA30(InventorTransferWindow* object)
{
    object->source_workshop_name->visible = 0;

    for (s32 index = 0; index < 8; index++)
    {
        object->source_facility_labels[index]->visible = 0;
    }

    for (s32 index = 0; index < 3; index++)
    {
        object->source_inventor_widgets[index]->visible = 0;
    }

    object->destination_workshop_name->visible = 0;

    for (s32 index = 0; index < 8; index++)
    {
        object->destination_facility_labels[index]->visible = 0;
    }

    for (s32 index = 0; index < 3; index++)
    {
        object->destination_inventor_widgets[index]->visible = 0;
    }
}

/**
 * @brief Read a workshop's installed-facility mask.
 * @param state Selection state.
 * @param workshop_id Valid one-based workshop ID from one through twelve.
 * @return Installed creation-facility mask.
 */
static inline u16 workshop_facility_mask(ItemCreationSelectedDisplayState* state, u8 workshop_id)
{
    return state->workshop_facility_masks[workshop_id - 1];
}

/**
 * @brief Read the source or destination workshop ID.
 * @param object Inventor transfer window.
 * @param group Zero for the source workshop, one for the destination.
 * @return Workshop ID.
 */
static inline u8 transfer_workshop_id(InventorTransferWindow* object, s32 group)
{
    return group == 0 ? object->source_workshop_id : object->destination_workshop_id;
}

/**
 * @brief Store the source or destination workshop ID.
 * @param object Inventor transfer window.
 * @param group Zero for the source workshop, one for the destination.
 * @param value Workshop ID.
 */
static inline void set_transfer_workshop_id(InventorTransferWindow* object, s32 group, u8 value)
{
    if (group == 0)
    {
        object->source_workshop_id = value;
    }
    else
    {
        object->destination_workshop_id = value;
    }
}

/**
 * @brief Return the source or destination workshop title.
 * @param object Inventor transfer window.
 * @param group Zero for the source workshop, one for the destination.
 * @return Title widget.
 */
static inline LibTextWidget* transfer_workshop_title(InventorTransferWindow* object, s32 group)
{
    return group == 0 ? object->source_workshop_name : object->destination_workshop_name;
}

/**
 * @brief Return one of a workshop's facility labels.
 * @param object Inventor transfer window.
 * @param group Zero for the source workshop, one for the destination.
 * @param index Label index.
 * @return Label widget.
 */
static inline LibTextWidget* transfer_facility_label(InventorTransferWindow* object, s32 group, s32 index)
{
    return group == 0 ? object->source_facility_labels[index] : object->destination_facility_labels[index];
}

/**
 * @brief Show a facility label, bright when that facility is installed.
 * @param object Option window.
 * @param group Zero for the source workshop, one for the destination.
 * @param index Label index.
 * @param flags Enabled-label mask.
 */
static inline void show_transfer_facility(InventorTransferWindow* object, s32 group, s32 index, u16 flags)
{
    transfer_facility_label(object, group, index)->visible = 1;

    if (flags & (1 << index))
    {
        transfer_facility_label(object, group, index)->set_tint(ITEM_CREATION_COLOR_BRIGHT);
    }
    else
    {
        transfer_facility_label(object, group, index)->set_tint(ITEM_CREATION_COLOR_DIM);
    }
}

/**
 * @brief Refresh a transfer workshop's title and installed-facility labels.
 * @param object Option window.
 * @param stage Current selection stage.
 * @param group Zero for the source workshop, one for the destination.
 * @param selected Workshop ID to store at the group's selection stage, or zero.
 */
static inline void update_transfer_workshop(InventorTransferWindow* object, s32 stage, s32 group, u8 selected)
{
    if (stage >= 2 * group)
    {
        if (selected && stage == 2 * group)
        {
            set_transfer_workshop_id(object, group, selected);
        }

        u32 associated = object->get_resource_slot();
        lib_text_set_resource(transfer_workshop_title(object, group), associated, transfer_workshop_id(object, group) + 0x3520, 0);
        transfer_workshop_title(object, group)->visible = 1;
        u16 flags = workshop_facility_mask(object->selection_state, transfer_workshop_id(object, group));
        show_transfer_facility(object, group, 0, flags);
        show_transfer_facility(object, group, 1, flags);
        show_transfer_facility(object, group, 2, flags);
        show_transfer_facility(object, group, 3, flags);
        show_transfer_facility(object, group, 4, flags);
        show_transfer_facility(object, group, 5, flags);
        show_transfer_facility(object, group, 6, flags);
        show_transfer_facility(object, group, 7, flags);
    }
}

/**
 * @brief Test the accepted one-based skill-code range.
 * @param skill_code Skill code.
 * @return Whether it is one through nine.
 */
static inline u8 skill_code_in_range(u8 skill_code)
{
    return skill_code > 0 && skill_code < 10;
}

/**
 * @brief Read the source or destination inventor ID.
 * @param object Inventor transfer window.
 * @param group Zero for the source workshop, one for the destination.
 * @return Inventor ID.
 */
static inline u8 transfer_inventor_id(InventorTransferWindow* object, s32 group)
{
    return group == 0 ? object->source_inventor_id : object->destination_inventor_id;
}

/**
 * @brief Return an inventor name, skill label, or talent widget.
 * @param object Inventor transfer window.
 * @param group Zero for the source workshop, one for the destination.
 * @param index Display index.
 * @return Display widget.
 */
static inline LibDrawWidget* transfer_inventor_widget(InventorTransferWindow* object, s32 group, s32 index)
{
    return group == 0 ? object->source_inventor_widgets[index] : object->destination_inventor_widgets[index];
}

/**
 * @brief Read the selected inventor's specialty talent.
 * @param state Selection state.
 * @param selected_inventor_id Inventor ID.
 * @return Specialty talent, or zero without a specialty.
 */
static inline u8 selected_inventor_talent(ItemCreationSelectedDisplayState* state, u8 selected_inventor_id)
{
    u8 result = 0;

    if (g_game_state != 0)
    {
        ItemCreationInventorRecord* record = runtime_inventor_record(g_game_state, selected_inventor_id);

        if (record != 0)
        {
            u8 skill_code = item_creation_inventor_skill_message(state, inventor_option_code_from_id(selected_inventor_id)) - 0x3457;
            u8 talent = 0;

            if (skill_code_in_range(skill_code))
            {
                u8 inventor_id = record->inventor_id;

                if (is_party_inventor(inventor_id))
                {
                    talent = party_talent_record(inventor_id - 29)->talents[skill_code - 1];
                }
                else
                {
                    const ItemCreationInventorTalent* single = inventor_talent_record(inventor_id - 1);

                    if (skill_code == single->skill)
                    {
                        talent = single->talent;
                    }
                }
            }

            result = talent;
        }
    }

    return result;
}

/**
 * @brief Refresh an inventor's name, skill and talent once its selection stage is reached.
 * @param object Option window.
 * @param stage Current selection stage.
 * @param group Zero for the source workshop, one for the destination.
 */
static inline void update_transfer_inventor(InventorTransferWindow* object, s32 stage, s32 group)
{
    if (stage >= 2 * group + 1)
    {
        s32 raw_code = transfer_inventor_id(object, group);

        if (raw_code != 0)
        {
            u8 code = raw_code;
            u32 associated = object->get_resource_slot();
            lib_text_set_resource(static_cast<LibTextWidget*>(transfer_inventor_widget(object, group, 0)), associated, code + 0x3584, 0);
            transfer_inventor_widget(object, group, 0)->visible = 1;
        }
        else
        {
            transfer_inventor_widget(object, group, 0)->visible = 0;
        }

        s32 raw_detail = transfer_inventor_id(object, group);

        if (raw_detail != 0)
        {
            u8 code = raw_detail;
            u16 text = item_creation_inventor_skill_message(object->selection_state, inventor_option_code_from_id(code));
            u32 associated = object->get_resource_slot();
            lib_text_set_resource(static_cast<LibTextWidget*>(transfer_inventor_widget(object, group, 1)), associated, text, 0);
            transfer_inventor_widget(object, group, 1)->visible = 1;
            s32 raw_inventor = transfer_inventor_id(object, group);
            u8 talent = selected_inventor_talent(object->selection_state, raw_inventor);
            set_talent_value(static_cast<LibNumberWidget*>(transfer_inventor_widget(object, group, 2)), talent);
            transfer_inventor_widget(object, group, 2)->visible = 1;
        }
    }
}

/**
 * @brief Refresh the source and destination workshops and inventor details.
 * @param object Inventor transfer window.
 * @param option Workshop ID to store, or 0xFF for the current selection.
 */
void func_0034DB00(InventorTransferWindow* object, u8 option)
{
    func_0034DA30(object);

    if (option == 0xFF)
    {
        option = object->workshop_selection->selected_workshop_id;
    }

    u32 stage = object->selection_state->inventor_transfer_stage;
    update_transfer_workshop(object, stage, 0, option);
    update_transfer_inventor(object, stage, 0);
    update_transfer_workshop(object, stage, 1, option);
    update_transfer_inventor(object, stage, 1);

    if (option == 0xFF)
    {
        func_0034D980(object, option);
    }
}

/**
 * @brief Move the transfer selector and refresh both workshop details.
 * @param direction Direction code.
 */
void InventorTransferWindow::func_slotf8(u16 direction)
{
    ItemCreationSelection* selection;
    const float* position;
    s32 index;
    u8 selected;

    if (workshop_selection_display != 0 && workshop_selection_display->arrived != 0)
    {
        selection = &unkdc;
        index = func_003696B0(selection, direction);
        position = workshop_map_position(selection, index);
        workshop_selection_display->set_move_target(position[0], position[1], 0.05f);
        field_play_menu_sound(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), 0);
    }

    selected = workshop_selection->selected_workshop_id;
    func_0034DB00(this, selected);
    func_0034D980(this, selected);
}

/**
 * @brief Forward direction 2 to the window.
 */
void InventorTransferWindow::on_right_repeat()
{
    func_slotf8(2);
}

/**
 * @brief Forward direction 4 to the window.
 */
void InventorTransferWindow::on_left_repeat()
{
    func_slotf8(4);
}

/**
 * @brief Forward direction 3 to the window.
 */
void InventorTransferWindow::on_down_repeat()
{
    func_slotf8(3);
}

/**
 * @brief Forward direction 1 to the window.
 */
void InventorTransferWindow::on_up_repeat()
{
    func_slotf8(1);
}

/**
 * @brief Reset the option transfer or return to the primary option window.
 * @return Zero without a selection state, or two otherwise.
 */
u8 InventorTransferWindow::on_cancel()
{
    ItemCreationSelectedDisplayState* state = selection_state;

    if (state == 0)
    {
        return 0;
    }

    switch (state->inventor_transfer_stage)
    {
    case 0:
    {
        item_creation_restore_workshop_assignments(state);
        ItemCreationSelectedDisplayState* count_state = selection_state;

        for (s32 index = 1; index < 28; index++)
        {
            ItemCreationInventorRecord* record = runtime_inventor_record(g_game_state, index);

            if (record != 0 && record->contract_status == 2)
            {
                count_state->contracted_inventor_tally++;
            }
        }

        item_creation_advance_inventor_transfer(selection_state, -1);
        state = selection_state;
        state->requested_window_group = 0;
        switch_music_track(g_field_context_ref->context->sounds, state->unk1f0, 0, 0);
        state = selection_state;
        state->set_focus_window(state->main_menu);
        break;
    }
    case 1:
        break;
    case 2:
    {
        state->inventor_transfer_stage = 1;
        TransferInventorStrip* window = static_cast<TransferInventorStrip*>(get_parent_window());

        if (window->unkc8 != 0)
        {
            set_grid_visible(window->unkc8, 1);
        }

        g_menu_runtime->unk10->unk14->set_focus_window(window);
        item_creation_refresh_team_and_transfer_windows(selection_state, 7);
        workshop_selection_display->visible = 0;
        break;
    }
    case 3:
        break;
    }

    return 2;
}

/**
 * @brief Apply the selected option and enable the corresponding option window.
 * @return Zero without a state, three for an unchanged alternate selection, or one otherwise.
 */
u8 InventorTransferWindow::on_confirm()
{
    if (selection_state == 0)
    {
        return 0;
    }

    switch (selection_state->inventor_transfer_stage)
    {
    case 0:
    {
        ItemCreationSelection* selection = workshop_selection;
        const float* position = selection->workshop_map_positions[selection->selected_workshop_id - 1].unk00;
        set_transfer_position(unk16c, position[0], position[1]);
        unk16c->visible = 1;
        workshop_selection_display->visible = 0;
        TransferInventorStrip* window = static_cast<TransferInventorStrip*>(get_parent_window());

        if (window->unkc8 != 0)
        {
            set_grid_visible(window->unkc8, 1);
        }

        g_menu_runtime->unk10->unk14->set_focus_window(window);
        item_creation_advance_inventor_transfer(selection_state, source_workshop_id);
        break;
    }
    case 1:
        break;
    case 2:
    {
        if (destination_workshop_id == selection_state->pending_transfer_source_workshop_id)
        {
            return 3;
        }

        TransferInventorStrip* window = static_cast<TransferInventorStrip*>(get_next_window());

        if (window->unkc8 != 0)
        {
            set_grid_visible(window->unkc8, 1);
        }

        g_menu_runtime->unk10->unk14->set_focus_window(window);
        item_creation_advance_inventor_transfer(selection_state, destination_workshop_id);
        break;
    }
    case 3:
        break;
    }

    return 1;
}

/** @brief Destroy the selection window through its base. */
InventorTransferWindow::~InventorTransferWindow()
{
}

/** @brief Initialize the selection window and its display pointers. */
InventorTransferWindow::InventorTransferWindow()
{
    workshop_selection = 0;
    workshop_selection = &unkdc;
    selection_state = 0;
    current_workshop_id = 0;
    destination_workshop_id = 0;
    unk16c = 0;
    current_workshop_name = 0;
    source_workshop_id = 0;
    source_inventor_id = 0;
    source_workshop_name = 0;
    source_inventor_widgets[0] = 0;
    source_inventor_widgets[1] = 0;
    source_inventor_widgets[2] = 0;
    destination_workshop_id = 0;
    destination_inventor_id = 0;
    destination_workshop_name = 0;
    destination_inventor_widgets[0] = 0;
    destination_inventor_widgets[1] = 0;
    destination_inventor_widgets[2] = 0;

    for (s32 index = 0; index < 9; index++)
    {
        source_facility_labels[index] = 0;
        destination_facility_labels[index] = 0;
    }
}

/**
 * @brief Move the optional workshop selection display.
 * @param direction Direction code.
 */
void ItemCreationClass185A60::func_slotf8(u16 direction)
{
    ItemCreationSelection* selection;
    const float* position;
    s32 index;

    if (workshop_selection_display != 0 && workshop_selection_display->arrived != 0)
    {
        selection = &unkdc;
        index = func_003696B0(selection, direction);
        position = workshop_map_position(selection, index);
        workshop_selection_display->set_move_target(position[0], position[1], 0.05f);
        field_play_menu_sound(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), 0);
    }
}

/**
 * @brief Create the resource displays for the twelve-option selection grid.
 * @param object Window owning the selection and resource displays.
 * @return Always one.
 */
s32 func_0034FA70(ItemCreationClass185A60* object)
{
    func_00369510(&object->unkdc);
    void* allocation = field_get_aligned_allocation(g_menu_runtime->unk20, 13);
    FieldResourceRecord* record = field_find_resource_record(g_menu_runtime->unk20, 2);

    if (allocation != 0 && record != 0)
    {
        ItemCreationOptionResourceDisplay* const display = new (0) ItemCreationOptionResourceDisplay;
        display->image_buffer = allocation;
        display->image_slot = 13;
        display->init_image_display(0.0f, 0.0f, record);
        display->animation.scale_y = 0.85f;
        display->animation.scale_x = 0.85f;
        display->needs_redraw = 1;
        display->depth_offset = 3;
        lib_container_attach_widget(object->window_container, display);
    }

    allocation = field_get_aligned_allocation(g_menu_runtime->unk20, 0);

    for (s32 index = 0; index < 12; index++)
    {
        ItemCreationOptionResourceDisplay* const display = new (0) ItemCreationOptionResourceDisplay;
        u8 code = index + 1;
        u8 enabled = workshop_selection_flag(&object->unkdc, code);
        const float* position = workshop_map_position(&object->unkdc, code);

        switch (code)
        {
        case 1:
        case 2:
        case 5:
            record = field_find_resource_record(g_menu_runtime->unk20, 42);
            break;
        case 3:
        case 4:
            record = field_find_resource_record(g_menu_runtime->unk20, 43);
            break;
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
            record = field_find_resource_record(g_menu_runtime->unk20, 44);
            break;
        }

        display->image_buffer = allocation;
        display->image_slot = 0;
        display->init_image_display(position[0], position[1] - 6.0f, record);
        display->depth_offset = 3;
        lib_container_attach_widget(object->window_container, display);

        if (enabled == 0)
        {
            display->visible = 0;
        }
    }

    return 1;
}

/**
 * @brief Initialize the base selection window at its fixed coordinates.
 * @param associated Full resource source word.
 * @return Always one.
 */
s32 ItemCreationClass185A60::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 16.0f, 72.0f, 17);
    return 1;
}

/**
 * @brief Test whether any line's stopped flag is clear for the current run.
 * @param state Selection state.
 * @return Whether at least one line's stopped flag is clear.
 */
static inline bool any_line_not_stopped(const ItemCreationSelectedDisplayState* state)
{
    if (state->line_stopped[0] != 0 && state->line_stopped[1] != 0 && state->line_stopped[2] != 0)
    {
        return false;
    }

    return true;
}

/**
 * @brief Restore the associated window and dispatch the result state.
 * @return Always one.
 */
u8 InadequateLineDialog::on_cancel()
{
    set_visible(0);
    void* associated = get_parent_window();

    if (associated != 0)
    {
        g_menu_runtime->unk10->unk14->set_focus_window(associated);
    }

    ItemCreationSelectedDisplayState* state = selection_state;

    if (state != 0)
    {
        if (any_line_not_stopped(state) == false)
        {
            DevelopmentCompleteDialog* window = new (0) DevelopmentCompleteDialog;
            state = selection_state;
            window->create_widgets(state->get_resource_slot());
            state = selection_state;
            state->add_child(window);
            state = selection_state;
            state->set_focus_window(window);
            resident_sound_play(g_sound, 8, 0, 0, 127, 64, 0);
        }
        else
        {
            state->development_processing_enabled = 1;
        }
    }

    return 1;
}

/**
 * @brief Return the selection state's resource source word.
 * @param object Selection state.
 * @return Stored word.
 */
u32 func_0034FF60(ItemCreationSelectedDisplayState* object)
{
    return object->unk34;
}

/**
 * @brief Restore the associated window and dispatch the result state.
 * @return Always one.
 */
u8 InadequateLineDialog::on_confirm()
{
    set_visible(0);
    void* associated = get_parent_window();

    if (associated != 0)
    {
        g_menu_runtime->unk10->unk14->set_focus_window(associated);
    }

    ItemCreationSelectedDisplayState* state = selection_state;

    if (state != 0)
    {
        if (any_line_not_stopped(state) == false)
        {
            DevelopmentCompleteDialog* window = new (0) DevelopmentCompleteDialog;
            state = selection_state;
            window->create_widgets(state->get_resource_slot());
            state = selection_state;
            state->add_child(window);
            state = selection_state;
            state->set_focus_window(window);
            resident_sound_play(g_sound, 8, 0, 0, 127, 64, 0);
        }
        else
        {
            state->development_processing_enabled = 1;
        }
    }

    return 1;
}

/**
 * @brief Select the result window's text resource for its mode.
 * @param object Result window.
 * @param mode Mode to store; zero through two select a resource.
 */
void func_003500D0(InadequateLineDialog* object, u8 mode)
{
    if (object->line_label != 0)
    {
        object->line_index = mode;

        switch (object->line_index)
        {
        case 0:
            lib_text_set_resource(object->line_label, object->get_resource_slot(), 0x15FD7, 0);
            break;
        case 1:
            lib_text_set_resource(object->line_label, object->get_resource_slot(), 0x15FD8, 0);
            break;
        case 2:
            lib_text_set_resource(object->line_label, object->get_resource_slot(), 0x15FD9, 0);
            break;
        }
    }
}

/**
 * @brief Destroy the window through its Field base.
 */
InadequateLineDialog::~InadequateLineDialog()
{
}

/**
 * @brief Destroy the window through its Field base.
 */
DevelopmentControlPanel::~DevelopmentControlPanel()
{
}

/**
 * @brief Restore the third action row and associated resource window.
 * @return Always two.
 */
u8 AbortDevelopmentDialog::on_cancel()
{
    set_visible(0);

    if (choice_selector != 0)
    {
        choice_selector->set_selection(2);

        if (choice_selector != 0)
        {
            for (s32 index = 0; index < 3; index++)
            {
                LibTextWidget* display = static_cast<LibTextWidget*>(
                    func_0036F230(&texts, index)->value);

                if (index == 2)
                {
                    display->set_tint(ITEM_CREATION_COLOR_SELECTED);
                    selection_marker->set_underline_target(display);
                }
                else
                {
                    display->set_tint(ITEM_CREATION_COLOR_BRIGHT);
                }
            }
        }
    }

    ItemCreationSelectedDisplayState* state = static_cast<ItemCreationSelectedDisplayState*>(g_menu_runtime->unk10->unk14);
    ItemCreationNineResourceView* parent = state->development_lines_window;
    FieldGridSelector* marker = parent->unk10c;

    if (marker != 0)
    {
        marker->LibMovementState::alpha = 128.0f;
        marker->geometry_dirty = 1;
        parent->unka8->development_processing_enabled = 1;
    }

    g_menu_runtime->unk10->unk14->set_focus_window(parent);
    return 2;
}

/**
 * @brief Read the stored plan mode for a development line.
 * @param state Current selection state.
 * @param line_index Development-line index, zero through two.
 * @return Stored plan mode, or zero when no plan is selected.
 */
static inline u8 line_plan_mode(const ItemCreationSelectedDisplayState* state, u16 line_index)
{
    return state->line_plan_modes[line_index];
}

/**
 * @brief Read the selected creation skill for a development line.
 * @param state Current selection state.
 * @param line_index Development-line index, zero through two.
 * @return Selected skill ID, or zero when none is selected.
 */
static inline u8 line_skill_id(const ItemCreationSelectedDisplayState* state, u16 line_index)
{
    return state->line_skill_ids[line_index];
}

/**
 * @brief Store the plan mode for a development line.
 * @param state Current selection state.
 * @param line_index Development-line index, zero through two.
 * @param mode Plan mode to store, or zero to clear it.
 */
static inline void set_line_plan_mode(ItemCreationSelectedDisplayState* state, u8 line_index, u8 mode)
{
    state->line_plan_modes[line_index] = mode;
}

/**
 * @brief Store the selected creation skill for a development line.
 * @param state Current selection state.
 * @param line_index Development-line index, zero through two.
 * @param skill_id Selected skill ID, or zero to clear it.
 */
static inline void set_line_skill_id(ItemCreationSelectedDisplayState* state, u8 line_index, u8 skill_id)
{
    state->line_skill_ids[line_index] = skill_id;
}

/**
 * @brief Apply the selected abort choice.
 * @return Callback result selected by the current action.
 */
u8 AbortDevelopmentDialog::on_confirm()
{
    if (choice_selector == 0)
    {
        return 0;
    }

    switch (choice_selector->get_selection())
    {
    case 0:
        set_visible(0);

        if (choice_selector != 0)
        {
            choice_selector->set_selection(2);

            if (choice_selector != 0)
            {
                for (s32 index = 0; index < 3; index++)
                {
                    LibTextWidget* display = static_cast<LibTextWidget*>(
                        func_0036F230(&texts, index)->value);

                    if (index == 2)
                    {
                        display->set_tint(ITEM_CREATION_COLOR_SELECTED);
                        selection_marker->set_underline_target(display);
                    }
                    else
                    {
                        display->set_tint(ITEM_CREATION_COLOR_BRIGHT);
                    }
                }
            }
        }

        for (s32 slot = 0; slot < 3; slot++)
        {
            ItemCreationSelectedDisplayState* state = selection_state;
            state->line_stopped[(u8)slot] = 1;
            FieldDevelopmentTarget* target = state->line_targets[(u8)slot];

            if (target != 0)
            {
                target->stop();
            }

            if (any_line_not_stopped(selection_state) == false)
            {
                for (s32 group = 0; group < 3; group++)
                {
                    selection_state->line_item_ids[(u16)group][0] = 0;
                    selection_state->line_item_ids[(u16)group][1] = 0;

                    if (line_plan_mode(selection_state, group) != 0)
                    {
                        set_line_plan_mode(selection_state, group, 1);
                    }

                    if (line_skill_id(selection_state, group) == 8)
                    {
                        set_line_skill_id(selection_state, group, 0);
                        set_line_plan_mode(selection_state, group, 0);
                    }
                }

                state = selection_state;
                state->requested_window_group = 1;
                switch_music_track(g_field_context_ref->context->sounds, state->unk1f0, 0, 0);

                if (selection_state->line_targets[0] != 0)
                {
                    item_creation_rebuild_line_target(selection_state, 0);
                }

                if (selection_state->line_targets[1] != 0)
                {
                    item_creation_rebuild_line_target(selection_state, 1);
                }

                if (selection_state->line_targets[2] != 0)
                {
                    item_creation_rebuild_line_target(selection_state, 2);
                }

                selection_state->development_processing_enabled = 0;
            }
        }

        break;
    case 1:
    {
        ItemCreationSelectedDisplayState* state = selection_state;
        u8 selected_slot = state->dialog_line_index;

        if (selected_slot != 0xFF)
        {
            state->line_stopped[selected_slot] = 1;
            FieldDevelopmentTarget* target = state->line_targets[selected_slot];

            if (target != 0)
            {
                target->stop();
            }

            selection_state->dialog_line_index = 0xFF;
            set_visible(0);

            if (choice_selector != 0)
            {
                choice_selector->set_selection(2);

                if (choice_selector != 0)
                {
                    for (s32 index = 0; index < 3; index++)
                    {
                        LibTextWidget* display = static_cast<LibTextWidget*>(
                            func_0036F230(&texts, index)->value);

                        if (index == 2)
                        {
                            display->set_tint(ITEM_CREATION_COLOR_SELECTED);
                            selection_marker->set_underline_target(display);
                        }
                        else
                        {
                            display->set_tint(ITEM_CREATION_COLOR_BRIGHT);
                        }
                    }
                }
            }

            if (any_line_not_stopped(selection_state) == false)
            {
                DevelopmentCompleteDialog* window = new (0) DevelopmentCompleteDialog;
                window->create_widgets(selection_state->get_resource_slot());
                selection_state->add_child(window);
                selection_state->set_focus_window(window);
                resident_sound_play(g_sound, 8, 0, 0, 127, 64, 0);
                return 0;
            }

            state = static_cast<ItemCreationSelectedDisplayState*>(g_menu_runtime->unk10->unk14);
            ItemCreationNineResourceView* parent = state->development_lines_window;
            FieldGridSelector* marker = parent->unk10c;

            if (marker != 0)
            {
                marker->LibMovementState::alpha = 128.0f;
                marker->geometry_dirty = 1;
                parent->unka8->development_processing_enabled = 1;
            }

            g_menu_runtime->unk10->unk14->set_focus_window(parent);
        }

        break;
    }
    case 2:
        selection_state->dialog_line_index = 0xFF;
        on_cancel();
        return 1;
    default:
        return 0;
    }

    return 1;
}

void func_00350DE0(void* object)
{
}

void func_00350DF0(void* object)
{
}

/** @brief Advance the dialog choices and refresh their colors and target. */
void AbortDevelopmentDialog::on_down_repeat()
{
    if (choice_selector != 0 && choice_selector->move_selection(1) != 1)
    {
        u16 selected = choice_selector->get_selection();

        if (choice_selector != 0)
        {
            s32 index;

            for (index = 0; index < 3; index++)
            {
                LibTextWidget* display = static_cast<LibTextWidget*>(func_0036F230(&texts, index)->value);

                if (index == selected)
                {
                    display->set_tint(ITEM_CREATION_COLOR_SELECTED);
                    selection_marker->set_underline_target(display);
                }
                else
                {
                    display->set_tint(ITEM_CREATION_COLOR_BRIGHT);
                }
            }
        }
    }
}

/** @brief Move backward through the dialog choices and refresh their colors and target. */
void AbortDevelopmentDialog::on_up_repeat()
{
    if (choice_selector != 0 && choice_selector->move_selection(0) != 1)
    {
        u16 selected = choice_selector->get_selection();

        if (choice_selector != 0)
        {
            s32 index;

            for (index = 0; index < 3; index++)
            {
                LibTextWidget* display = static_cast<LibTextWidget*>(func_0036F230(&texts, index)->value);

                if (index == selected)
                {
                    display->set_tint(ITEM_CREATION_COLOR_SELECTED);
                    selection_marker->set_underline_target(display);
                }
                else
                {
                    display->set_tint(ITEM_CREATION_COLOR_BRIGHT);
                }
            }
        }
    }
}

/**
 * @brief Destroy the window through its Field base.
 */
AbortDevelopmentDialog::~AbortDevelopmentDialog()
{
}

/**
 * @brief Test whether the inventor status list has no pending action.
 * @param container Inventor status list.
 * @return One when the inherited action mode is zero.
 */
static inline u8 inventor_status_list_idle(InventorStatusList* container)
{
    return container->unk4a4 == 0;
}

/** @brief Finish or cancel the inventor status list's pending action while this window is current. */
void InventorStatusWindow::update()
{
    if (g_menu_runtime->unk10->unk14->get_focus_window() != this)
    {
        return;
    }

    InventorStatusList* child = status_list;

    if (child == 0)
    {
        return;
    }

    switch (unkbc)
    {
    case 0:
        break;
    case 1:
        if (inventor_status_list_idle(child))
        {
            if (child->chosen_entry > 0)
            {
                child->unk4a4 = 3;
                child->chosen_entry = -1;
                child->selected_entry = -1;
                child->chosen_button = -1;
            }
            else
            {
                child->destroy();
                status_list = 0;
                set_visible(0);
                ItemCreationClass186770* window = static_cast<ItemCreationSelectedDisplayState*>(g_menu_runtime->unk10->unk14)->development_lines_window;
                FieldGridSelector* grid = window->unk10c;

                if (grid != 0)
                {
                    grid->LibMovementState::alpha = 128.0f;
                    grid->geometry_dirty = 1;
                    window->unka8->development_processing_enabled = 1;
                }

                g_menu_runtime->unk10->unk14->set_focus_window(window);
                unkbc = 0;
            }
        }

        break;
    case 2:
        break;
    }
}

/**
 * @brief Create and queue the inventor status list, or reset its active flag.
 * @param object Inventor status window receiving the list.
 * @param mode One creates the list when absent and inactive; zero resets the flag.
 */
void func_00351510(InventorStatusWindow* object, u8 mode)
{
    s32 count = 0;

    switch (mode)
    {
    case 1:
        if (object->status_list == 0 && object->unkbc == 0)
        {
            InventorStatusList* container = new (0) InventorStatusList;
            object->status_list = container;

            for (s32 index = 0; index < 28; index++)
            {
                if (runtime_inventor_record(g_game_state, static_cast<u8>(index + 1))->contract_status != 0)
                {
                    count++;
                }
            }

            func_00352020(object->status_list, object->get_resource_slot(), count);
            lib_queue_display_object(g_field_runtime, object->status_list);
            object->unkbc = 1;
        }

        break;
    case 0:
        object->unkbc = 0;
        break;
    }
}

/** @brief Initialize the container and its widget aggregate. */
ItemCreationClass184F60::ItemCreationClass184F60()
{
}

#include "overlays/citemcreation/item_display_inlines.h"

/**
 * @brief Create the row displays and selection grid.
 * @param associated Full resource source word.
 * @return One after setup completes.
 */
s32 WorkshopInventorStrip::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 16.0f, 300.0f, 17);

    for (s32 index = 0; index < 4; index++)
    {
        LibMarker* frame = new (0) LibMarker;

        switch (index)
        {
        case 0:
            lib_marker_init_rectangle(frame, 0.0f, 0.0f, 440.0f, 3.0f);
            break;
        case 1:
            lib_marker_init_rectangle(frame, 0.0f, 80.0f, 440.0f, 3.0f);
            break;
        case 2:
            lib_marker_init_rectangle(frame, 0.0f, 0.0f, 3.0f, 80.0f);
            break;
        case 3:
            lib_marker_init_rectangle(frame, 439.0f, 0.0f, 3.0f, 82.0f);
            break;
        }

        func_420D20(frame, 0x808050);
        lib_container_attach_widget(window_container, frame);
    }

    void* payload = field_get_aligned_allocation(g_menu_runtime->unk20, 0);
    float x = 0.0f;

    for (s32 index = 0; index < 6; index++)
    {
        x += 8.0f;
        ItemCreationOptionResourceDisplay* display = new (0) ItemCreationOptionResourceDisplay;
        FieldResourceRecord* record = field_find_resource_record(g_menu_runtime->unk20, 16);
        display->image_buffer = payload;
        display->image_slot = 0;
        display->init_image_display(x + 64.0f * (index % 6), 8.0f, record);
        lib_container_attach_widget(window_container, display);
        inventor_portraits[index] = display;
    }

    inventor_grid = new (0) FieldGridSelector;
    inventor_grid->set_grid_dimensions(6, 1);
    inventor_grid->set_grid_spacing(72.0f, 0.0f);
    inventor_grid->layout = 0;
    inventor_grid->wrap = 1;
    inventor_grid->position_grid(0, 36.0f, 320.0f);
    set_grid_visible(inventor_grid, 0);
    func_0036F040(&grids, inventor_grid);
    func_0034A1E0(this, 0);
    return 1;
}

/**
 * @brief Create the action panel and its frame widgets.
 * @param associated Full resource source word.
 * @return Always one.
 */
s32 DevelopmentControlPanel::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 0.0f, 60.0f, 18);
    LibScissorWidget* frame = new (0) LibScissorWidget(16.0f, 12.0f, 440.0f, 208.0f);
    lib_container_attach_widget(window_container, frame);
    LibPanel* panel = new (0) LibPanel(0, 0.0f, 0.0f, 472.0f, 220.0f, 16.0f);
    LibWidgetColors4C5590 colors = {0};
    colors.values[0] = 0xF8C4B4;
    colors.values[1] = 0xF8C4B4;
    colors.values[2] = 0xF8C4B4;
    colors.values[3] = 0xF8C4B4;
    lib_panel_set_colors(panel, &colors);
    lib_container_attach_widget(window_container, panel);
    frame = new (0) LibScissorWidget(1);
    lib_container_attach_widget(window_container, frame);
    return 1;
}

/**
 * @brief Create the abort confirmation and its three choices.
 * @param associated Full resource source word.
 * @return Always one.
 */
s32 AbortDevelopmentDialog::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 64.0f, 150.0f, 15);
    LibPanel* panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 512.0f, 188.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    LibTextWidget* heading = new (0) LibTextWidget;
    heading->init_resource_rectangle(0.0f, 12.0f, 512.0f, 24.0f, (s32)associated, 0x15FBD, 1);
    heading->horizontal_align = 1;
    heading->needs_redraw = 1;
    lib_container_attach_widget(window_container, heading);
    LibMarker* frame = new (0) LibMarker;
    lib_marker_init_rectangle(frame, 12.0f, 66.0f, 488.0f, 3.0f);
    func_420D20(frame, ITEM_CREATION_COLOR_BRIGHT);
    lib_container_attach_widget(window_container, frame);

    for (s32 index = 0; index < 3; index++)
    {
        LibTextWidget* display = new (0) LibTextWidget;
        display->init_resource_rectangle(164.0f, 82.0f + 30.0f * index, 0.0f, 0.0f, (s32)associated, 0x15FBA + index, 0);
        lib_container_attach_widget(window_container, display);
        func_0036F1A0(&texts, display);
    }

    choice_selector = new (0) FieldSelectionWidget;
    choice_selector->setup_selection_grid(1, 3, 1, 2, 1, 164.0f, 94.0f, 0.0f, 30.0f);
    lib_container_attach_widget(window_container, choice_selector);
    LibTextWidget* target = static_cast<LibTextWidget*>(func_0036F230(&texts, 2)->value);
    selection_marker = new (0) FieldTextUnderline;
    selection_marker->init_text_underline(target, ITEM_CREATION_COLOR_SELECTED);
    lib_container_attach_widget(window_container, selection_marker);
    choice_selector->set_selection(2);

    if (choice_selector != 0)
    {
        for (s32 index = 0; index < 3; index++)
        {
            LibTextWidget* display = static_cast<LibTextWidget*>(
                func_0036F230(&texts, index)->value);

            if (index == 2)
            {
                display->set_tint(ITEM_CREATION_COLOR_SELECTED);
                selection_marker->set_underline_target(display);
            }
            else
            {
                display->set_tint(ITEM_CREATION_COLOR_BRIGHT);
            }
        }
    }

    return 1;
}

/**
 * @brief Create and attach the inventor status window panel, headings, and frame.
 * @param associated Full resource source word.
 * @return Always one.
 */
s32 InventorStatusWindow::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 64.0f, 84.0f, 15);
    LibPanel* panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 520.0f, 372.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    LibTextWidget* text0 = new (0) LibTextWidget;
    text0->init_resource_rectangle(12.0f, 12.0f, 0.0f, 0.0f, static_cast<s32>(associated), 0x15FB2, 1);
    set_text_spacing(text0, -1.0f);
    set_text_horizontal_scale(text0, 0.9f);
    text0->set_tint(ITEM_CREATION_COLOR_ASSIGNED);
    lib_container_attach_widget(window_container, text0);
    LibTextWidget* text1 = new (0) LibTextWidget;
    text1->init_resource_rectangle(225.0f, 12.0f, 0.0f, 0.0f, static_cast<s32>(associated), 0x15FB5, 1);
    set_text_spacing(text1, -1.0f);
    set_text_horizontal_scale(text1, 0.9f);
    text1->set_tint(ITEM_CREATION_COLOR_ASSIGNED);
    lib_container_attach_widget(window_container, text1);
    LibTextWidget* text2 = new (0) LibTextWidget;
    text2->init_resource_rectangle(340.0f, 12.0f, 0.0f, 0.0f, static_cast<s32>(associated), 0x15FB3, 1);
    set_text_spacing(text2, -1.0f);
    set_text_horizontal_scale(text2, 0.9f);
    text2->set_tint(ITEM_CREATION_COLOR_ASSIGNED);
    lib_container_attach_widget(window_container, text2);
    LibTextWidget* text3 = new (0) LibTextWidget;
    text3->init_resource_rectangle(413.0f, 12.0f, 0.0f, 0.0f, static_cast<s32>(associated), 0x15FB4, 1);
    set_text_spacing(text3, -1.0f);
    set_text_horizontal_scale(text3, 0.9f);
    text3->set_tint(ITEM_CREATION_COLOR_ASSIGNED);
    lib_container_attach_widget(window_container, text3);
    LibMarker* frame = new (0) LibMarker;
    lib_marker_init_rectangle(frame, 12.0f, 40.0f, 496.0f, 3.0f);
    func_420D20(frame, ITEM_CREATION_COLOR_DIM);
    lib_container_attach_widget(window_container, frame);
    return 1;
}

/**
 * @brief Destroy the window through its Field base.
 */
InventorStatusWindow::~InventorStatusWindow()
{
}

/** @brief Update the option container and dispatch its completed action. */
void InventorStatusList::update_state()
{
    if (unk4a4 != 0)
    {
        if (func_4135D0(&static_cast<LibWidgetAggregate&>(*this)))
        {
            s32 result = func_413460(&static_cast<LibWidgetAggregate&>(*this));

            if (result > 0)
            {
                notify_index(chosen_entry);
            }
            else if (result < 0)
            {
                resident_sound_play(g_sound, 2, 0, 0, 127, 64, 0);
                notify_cancel();
            }

            if (result != 0)
            {
                unk4a4 = 0;
                return;
            }

            handle_list_input();
            unk4b8 = 1;
        }
        else
        {
            unk4b8 = 0;
        }

        func_413750(&static_cast<LibWidgetAggregate&>(*this));
        return;
    }

    if (unk318 != 0)
    {
        refresh_rows(top_row);
        unk318 = 0;
    }
}

void func_00351C30(void* object)
{
}

void func_00351C40(void* object)
{
}

/**
 * @brief Arrange the option rows at successive heights.
 * @param y Height of the first row.
 */
void InventorStatusList::arrange_rows(float y)
{
    for (s32 i = 0; i < unk4a0; i++)
    {
        static_cast<ItemCreationClass185030*>(rows[i])->func_slot14(this, 0.0f, y);
        y += 27.0f;
    }
}

/**
 * @brief Refresh the visible option rows for a starting index.
 * @param index First option index shown by the collection.
 */
void InventorStatusList::refresh_rows(s32 index)
{
    for (s32 row_index = 0; row_index < unk4a0; index++, row_index++)
    {
        ItemCreationClass185030* row = static_cast<ItemCreationClass185030*>(rows[row_index]);

        if (index < entry_count)
        {
            row->func_slot10(this, index);
            row->func_slot0c(this, 1);
        }
        else
        {
            row->func_slot0c(this, 0);
        }
    }
}

/**
 * @brief Create the option row and attach its four text widgets.
 * @param index Requested row index, unused here.
 * @return Created option row.
 */
void* InventorStatusList::create_row(s32 index)
{
    InventorStatusRow* display = new (0) InventorStatusRow;
    display->inventor_name.init_resource_rectangle(0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    lib_container_attach_widget(this, &display->inventor_name);
    display->contract_status_label.init_resource_rectangle(0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    lib_container_attach_widget(this, &display->contract_status_label);
    display->skill_label.init_resource_rectangle(0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    lib_container_attach_widget(this, &display->skill_label);
    display->work_status_label.init_resource_rectangle(0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    lib_container_attach_widget(this, &display->work_status_label);
    return display;
}

/**
 * @brief Configure the option container and create its visible rows.
 * @param object Option container to configure.
 * @param associated Full resource source word.
 * @param count Number of selectable options.
 * @return One on success, or zero when configuration or allocation fails.
 */
s32 func_00352020(InventorStatusList* object, u32 associated, s32 count)
{
    object->text_source = associated;
    lib_container_init(object, 5, 64.0f, 128.0f, 0, 0.0f, 0);
    object->type_id = 0x6FF6;
    float height = 322.0f;
    s32 visible_rows = static_cast<s32>(height) / 27.0f;
    object->unk4a0 = visible_rows + 2;

    if (object->unk4a0 <= 0 || object->unk4a0 > 32)
    {
        return 0;
    }

    if (!lib_scissor_init_rectangle(&object->row_scissor, 0.0f, 2.0f, 506.0f, height))
    {
        return 0;
    }

    lib_container_attach_widget(object, &object->row_scissor);

    for (s32 index = 0; index < 32; index++)
    {
        object->rows[index] = 0;
    }

    for (s32 index = 0; index < object->unk4a0; index++)
    {
        void* row = object->create_row(index);

        if (!row)
        {
            return 0;
        }

        object->rows[index] = row;
    }

    if (!lib_scissor_init_reset(&object->scissor_reset, 1))
    {
        return 0;
    }

    lib_container_attach_widget(object, &object->scissor_reset);

    if (!lib_list_indicator_init(&object->scroll_indicator, 494.0f, 4.0f, 314.0f, 100.0f, 0.0f))
    {
        return 0;
    }

    lib_container_attach_widget(object, &object->scroll_indicator);

    if (!lib_moving_widget_init_position(&object->list_cursor, 12.0f, 14.0f))
    {
        return 0;
    }

    lib_container_attach_widget(object, &object->list_cursor);
    func_413C00(&static_cast<LibWidgetAggregate&>(*object), count, 1, visible_rows, 506.0f, 27.0f, 3.0f);
    func_4138E0(&static_cast<LibWidgetAggregate&>(*object), 0, 0, object->entry_count);
    object->unk4a4 = 3;
    return 1;
}

/** @brief Destroy the option container and its collection base. */
InventorStatusList::~InventorStatusList()
{
}

/** @brief Initialize the option container and clear its own state. */
InventorStatusList::InventorStatusList()
{
    unk4b0 = 0;
    text_source = 0;
    unk4b8 = 0;
}

/** @brief Destroy the widget aggregate and container. */
ItemCreationClass184F60::~ItemCreationClass184F60()
{
}

/** @brief Destroy the resident widget base. */
ItemCreationClass184F30::~ItemCreationClass184F30()
{
}

/** @brief Release the widget storage and destroy its base. */
LibScissorWidget::~LibScissorWidget()
{
}

/** @brief Release the widget storage and destroy its base. */
LibListIndicator::~LibListIndicator()
{
}

/** @brief Destroy the storage base and widget base. */
LibMovingWidget::~LibMovingWidget()
{
}

/** @brief Release the widget storage and destroy its base. */
LibSelectionBox::~LibSelectionBox()
{
}

/** @brief Release the widget storage and destroy its base. */
LibMarker::~LibMarker()
{
}

/**
 * @brief Store the transform receiver's halfword code.
 * @param object Transform receiver.
 * @param value Code to store.
 */
void func_003527C0(LibCallbackTransform* object, u16 value)
{
    object->type_id = value;
}

/** @brief Destroy the list head node and list receiver. */
LibListReceiver::~LibListReceiver()
{
}

#include "overlays/lib/selection_box_inlines.h"

/** @brief Initialize the widget and select kind 2. */
ItemCreationClass184F30::ItemCreationClass184F30()
{
    kind = 2;
}

/**
 * @brief Create and attach the selection transfer display.
 * @param x Horizontal coordinate.
 * @param y Vertical coordinate.
 * @return Whether the display was created.
 */
inline s32 ItemCreationClass185A60::create_selection_display_status(float x, float y)
{
    u8 display_created;

    if (window_container == 0)
    {
        display_created = 0;
    }
    else
    {
        workshop_selection_display = new (0) LibMovingWidget;

        if (workshop_selection_display == 0)
        {
            display_created = 0;
        }
        else
        {
            lib_moving_widget_init_position(workshop_selection_display, x, y);
            lib_container_attach_widget(window_container, workshop_selection_display);
            display_created = 1;
        }
    }

    return display_created;
}

/**
 * @brief Create the workshop selector, facility labels and assignment controls.
 * @param associated Full resource source word.
 * @return Whether the displays were created.
 */
s32 WorkshopSelectionWindow::create_widgets(u32 associated)
{
    this->FieldMenuWindow::create_container(associated, 16.0f, 72.0f, 17);
    this->workshop_selection->unk79 = 2;
    this->workshop_selection->selected_workshop_id = 1;
    float x;
    float initial_y;
    initial_y = this->workshop_selection->workshop_map_positions[0].unk00[1];
    x = this->workshop_selection->workshop_map_positions[0].unk00[0];

    if (!(u8)this->create_selection_display_status(x, initial_y))
    {
        return 0;
    }

    if (!(u8)func_0034FA70(this))
    {
        return 0;
    }

    LibPanel* panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 448.0f, 0.0f, 160.0f, 224.0f, 88.0f);
    lib_container_attach_widget(this->window_container, panel);
    LibTextWidget* heading = new (0) LibTextWidget;
    heading->init_resource_rectangle(448.0f, 12.0f, 160.0f, 24.0f, (s32)associated, 0x15F94, 1);
    heading->set_horizontal_align(1);
    heading->set_vertical_align(1);
    heading->set_scale(0.8f, 0.8f);
    heading->set_tint(0x808050);
    lib_container_attach_widget(this->window_container, heading);
    this->workshop_name = new (0) LibTextWidget;
    this->workshop_name->init_resource_rectangle(448.0f, 40.0f, 160.0f, 24.0f, (s32)associated, 0x15F95, 1);
    this->workshop_name->set_horizontal_align(1);
    this->workshop_name->set_vertical_align(1);
    set_text_spacing(this->workshop_name, -1.0f);
    this->workshop_name->set_scale(0.8f, 0.8f);
    lib_container_attach_widget(this->window_container, this->workshop_name);
    LibTextWidget* option_heading = new (0) LibTextWidget;
    option_heading->init_resource_rectangle(448.0f, 84.0f, 160.0f, 24.0f, (s32)associated, 0x32D7, 1);
    option_heading->set_horizontal_align(1);
    option_heading->set_vertical_align(1);
    option_heading->set_scale(0.8f, 0.8f);
    option_heading->set_tint(0x808050);
    set_text_horizontal_scale(option_heading, 0.5f);
    lib_container_attach_widget(this->window_container, option_heading);
    this->register_button = new (0) ItemCreationClass174C40;
    this->back_button = new (0) ItemCreationClass174C40;
    this->view_button = new (0) ItemCreationClass174C40;
    this->register_label = new (0) LibTextWidget;
    this->back_label = new (0) LibTextWidget;
    this->view_label = new (0) LibTextWidget;
    this->register_button->depth_offset = 6;
    this->back_button->depth_offset = 6;
    this->view_button->depth_offset = 6;
    lib_indexed_resource_init(this->register_button, 312.0f, 156.4f, 0x20);
    this->register_label->init_resource_rectangle(344.0f, 160.0f, 0.0f, 0.0f, (s32)associated, 0x15F9A, 1);
    lib_indexed_resource_init(this->view_button, 312.0f, 180.4f, 0x23);
    this->view_label->init_resource_rectangle(344.0f, 184.0f, 0.0f, 0.0f, (s32)associated, 0x15F9B, 1);
    lib_indexed_resource_init(this->back_button, 312.0f, 180.4f, 0x21);
    this->back_label->init_resource_rectangle(344.0f, 184.0f, 0.0f, 0.0f, (s32)associated, 0x15F9C, 1);
    this->register_button->set_scale(0.9f, 0.9f);
    this->back_button->set_scale(0.9f, 0.9f);
    this->view_button->set_scale(0.9f, 0.9f);
    this->register_label->set_scale(0.9f, 0.9f);
    this->back_label->set_scale(0.9f, 0.9f);
    this->view_label->set_scale(0.9f, 0.9f);
    lib_container_attach_widget(this->window_container, this->register_button);
    lib_container_attach_widget(this->window_container, this->back_button);
    lib_container_attach_widget(this->window_container, this->view_button);
    lib_container_attach_widget(this->window_container, this->register_label);
    lib_container_attach_widget(this->window_container, this->back_label);
    lib_container_attach_widget(this->window_container, this->view_label);
    float y = 126.0f;

    for (s32 index = 0; index < 8; index++)
    {
        if (index != 0 && index % 3 == 0)
        {
            y += 4.0f;
        }

        this->facility_labels[index] = new (0) LibTextWidget;
        this->facility_labels[index]->init_resource_rectangle(458.0f + 50.0f * (index % 3), y + 30.0f * (index / 3),
                                                                     0.0f, 0.0f, (s32)associated, index + ITEM_CREATION_SKILL_LABEL_BASE, 1);
        set_text_horizontal_scale(this->facility_labels[index], 0.6f);
        lib_container_attach_widget(this->window_container, this->facility_labels[index]);
    }

    if (this->facility_labels[8] != 0)
    {
        this->facility_labels[8]->visible = 0;
    }

    if (this->workshop_name != 0)
    {
        lib_text_set_resource(this->workshop_name, this->get_resource_slot(), 0x3521, 0);
    }

    func_0034A7A0(this, 1);
    WorkshopInventorStrip* alternate = static_cast<WorkshopInventorStrip*>(this->get_next_window());

    if (alternate != 0)
    {
        func_00349DE0(alternate, 1);
    }

    AssignInventorDialog* parent = static_cast<AssignInventorDialog*>(this->get_parent_window());

    if (parent != 0)
    {
        parent->unkc5 = 1;
        u32 key = parent->unkc5 + 0x3520;

        if (parent->unkb4 != 0)
        {
            lib_text_set_resource(parent->unkb4, parent->get_resource_slot(), key, 0);
        }
    }

    func_0034A670(this, 1);
    return 1;
}

/**
 * @brief Create the workshop map and source and destination inventor details.
 * @param associated Full resource source word.
 * @return Whether the window was created.
 */
s32 InventorTransferWindow::create_widgets(u32 associated)
{
    if (selection_state == 0)
    {
        return 0;
    }

    FieldMenuWindow::create_container(associated, 16.0f, 72.0f, 17);
    workshop_selection->unk79 = 1;
    current_workshop_id = selection_state->workshop_id;
    workshop_selection->selected_workshop_id = current_workshop_id;
    const float* position = workshop_map_position(workshop_selection, current_workshop_id);
    float x;
    float initial_y;
    initial_y = position[1];
    x = position[0];

    if (!(u8)create_selection_display_status(x, initial_y))
    {
        return 0;
    }

    if (!(u8)func_0034FA70(this))
    {
        return 0;
    }

    unk16c = new (0) LibMovingWidget;
    lib_moving_widget_init_position(unk16c, position[0], position[1]);
    set_display_opacity(unk16c, 80.0f);
    lib_container_attach_widget(window_container, unk16c);
    unk16c->visible = 0;
    LibPanel* panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 444.0f, 0.0f, 168.0f, 396.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    float y = 12.0f;
    LibTextWidget* heading = new (0) LibTextWidget;
    heading->init_resource_rectangle(444.0f, 12.0f, 168.0f, 396.0f, (s32)associated, 0x15F91, 1);
    heading->set_horizontal_align(1);
    heading->set_scale(0.8f, 0.8f);
    heading->set_tint(0x505080);
    lib_container_attach_widget(window_container, heading);
    y += 22.0f;
    current_workshop_name = new (0) LibTextWidget;
    (current_workshop_name)->init_resource_rectangle(444.0f, y, 168.0f, 396.0f, (s32)associated, current_workshop_id + 0x3520, 1);
    current_workshop_name->set_horizontal_align(1);
    current_workshop_name->set_scale(0.8f, 0.8f);
    lib_container_attach_widget(window_container, current_workshop_name);
    y += 30.0f;
    LibTextWidget* primary_heading = new (0) LibTextWidget;
    primary_heading->init_resource_rectangle(444.0f, y, 168.0f, 396.0f, (s32)associated, 0x15F92, 1);
    primary_heading->set_horizontal_align(1);
    primary_heading->set_scale(0.8f, 0.8f);
    primary_heading->set_tint(0x808050);
    lib_container_attach_widget(window_container, primary_heading);
    y += 22.0f;
    source_workshop_name = new (0) LibTextWidget;
    source_workshop_name->init_resource_rectangle(444.0f, y, 168.0f, 396.0f, (s32)associated, 0x15F95, 1);
    source_workshop_name->set_horizontal_align(1);
    source_workshop_name->set_scale(0.8f, 0.8f);
    lib_container_attach_widget(window_container, source_workshop_name);
    source_workshop_name->visible = 0;
    y += 22.0f;

    for (s32 index = 0; index < 8; index++)
    {
        source_facility_labels[index] = new (0) LibTextWidget;
        source_facility_labels[index]->init_resource_rectangle(458.0f + 50.0f * (index % 3), y + 22.0f * (index / 3), 0.0f, 0.0f, (s32)associated, index + ITEM_CREATION_SKILL_LABEL_BASE, 1);
        source_facility_labels[index]->set_scale(0.7f, 0.7f);
        lib_container_attach_widget(window_container, source_facility_labels[index]);
        source_facility_labels[index]->visible = 0;
    }

    y += 70.0f;
    source_inventor_widgets[0] = new (0) LibTextWidget;
    (static_cast<LibTextWidget*>(source_inventor_widgets[0]))->init_resource_rectangle(444.0f, y, 168.0f, 396.0f, (s32)associated, 0x3584, 1);
    source_inventor_widgets[0]->set_horizontal_align(1);
    source_inventor_widgets[0]->set_scale(0.8f, 0.8f);
    source_inventor_widgets[0]->set_tint(0x288080);
    lib_container_attach_widget(window_container, source_inventor_widgets[0]);
    source_inventor_widgets[0]->visible = 0;
    y += 23.0f;
    source_inventor_widgets[1] = new (0) LibTextWidget;
    (static_cast<LibTextWidget*>(source_inventor_widgets[1]))->init_resource_rectangle(490.0f, y, 0.0f, 0.0f, (s32)associated, ITEM_CREATION_SKILL_LABEL_BASE, 1);
    source_inventor_widgets[1]->set_scale(0.8f, 0.8f);
    lib_container_attach_widget(window_container, source_inventor_widgets[1]);
    source_inventor_widgets[1]->visible = 0;
    source_inventor_widgets[2] = new (0) LibNumberWidget;
    static_cast<LibNumberWidget*>(source_inventor_widgets[2])->init_numeric_resource_rectangle(528.0f, y, 38.4f, 19.2f, 99, (s32)associated, 1);
    source_inventor_widgets[2]->set_scale(0.8f, 0.8f);
    lib_container_attach_widget(window_container, source_inventor_widgets[2]);
    source_inventor_widgets[2]->visible = 0;
    y += 30.0f;
    LibTextWidget* alternate_heading = new (0) LibTextWidget;
    (alternate_heading)->init_resource_rectangle(444.0f, y, 168.0f, 396.0f, (s32)associated, 0x15F93, 1);
    alternate_heading->set_horizontal_align(1);
    alternate_heading->set_scale(0.8f, 0.8f);
    alternate_heading->set_tint(0x808050);
    lib_container_attach_widget(window_container, alternate_heading);
    y += 22.0f;
    destination_workshop_name = new (0) LibTextWidget;
    destination_workshop_name->init_resource_rectangle(444.0f, y, 168.0f, 396.0f, (s32)associated, 0x15F95, 1);
    destination_workshop_name->set_horizontal_align(1);
    destination_workshop_name->set_scale(0.8f, 0.8f);
    lib_container_attach_widget(window_container, destination_workshop_name);
    destination_workshop_name->visible = 0;
    y += 22.0f;

    for (s32 index = 0; index < 8; index++)
    {
        destination_facility_labels[index] = new (0) LibTextWidget;
        destination_facility_labels[index]->init_resource_rectangle(458.0f + 50.0f * (index % 3), y + 22.0f * (index / 3), 0.0f, 0.0f, (s32)associated, index + ITEM_CREATION_SKILL_LABEL_BASE, 1);
        destination_facility_labels[index]->set_scale(0.7f, 0.7f);
        lib_container_attach_widget(window_container, destination_facility_labels[index]);
        destination_facility_labels[index]->visible = 0;
    }

    y += 70.0f;
    destination_inventor_widgets[0] = new (0) LibTextWidget;
    (static_cast<LibTextWidget*>(destination_inventor_widgets[0]))->init_resource_rectangle(444.0f, y, 168.0f, 396.0f, (s32)associated, 0x3584, 1);
    destination_inventor_widgets[0]->set_horizontal_align(1);
    destination_inventor_widgets[0]->set_tint(0x288080);
    destination_inventor_widgets[0]->set_scale(0.8f, 0.8f);
    lib_container_attach_widget(window_container, destination_inventor_widgets[0]);
    destination_inventor_widgets[0]->visible = 0;
    y += 23.0f;
    destination_inventor_widgets[1] = new (0) LibTextWidget;
    (static_cast<LibTextWidget*>(destination_inventor_widgets[1]))->init_resource_rectangle(490.0f, y, 0.0f, 0.0f, (s32)associated, ITEM_CREATION_SKILL_LABEL_BASE, 1);
    destination_inventor_widgets[1]->set_scale(0.8f, 0.8f);
    lib_container_attach_widget(window_container, destination_inventor_widgets[1]);
    destination_inventor_widgets[1]->visible = 0;
    destination_inventor_widgets[2] = new (0) LibNumberWidget;
    static_cast<LibNumberWidget*>(destination_inventor_widgets[2])->init_numeric_resource_rectangle(528.0f, y, 38.4f, 19.2f, 99, (s32)associated, 1);
    destination_inventor_widgets[2]->set_scale(0.8f, 0.8f);
    lib_container_attach_widget(window_container, destination_inventor_widgets[2]);
    destination_inventor_widgets[2]->visible = 0;
    return 1;
}

/**
 * @brief Position the inventor row's four text widgets.
 * @param source Owning row collection; unused.
 * @param x Row horizontal coordinate.
 * @param y Row vertical coordinate.
 */
void InventorStatusRow::func_slot14(LibRowContainer* source, float x, float y)
{
    inventor_name.rect.x = shifted_position(x, 12.0f);
    inventor_name.rect.y = y;
    inventor_name.needs_redraw = 1;
    contract_status_label.rect.x = shifted_position(x, 240.0f) - 20.0f;
    contract_status_label.rect.y = y;
    contract_status_label.needs_redraw = 1;
    skill_label.rect.x = shifted_position(x, 345.0f) - 8.0f;
    skill_label.rect.y = y;
    skill_label.needs_redraw = 1;
    work_status_label.rect.x = shifted_position(x, 412.0f);
    work_status_label.rect.y = y;
    work_status_label.needs_redraw = 1;
}

/**
 * @brief Build the inventor's creation-skill capability mask.
 * @param inventor_id Inventor ID.
 * @return All nine capability bits for party inventors, otherwise the NPC specialty bit.
 */
static inline u16 inventor_skill_mask(u8 inventor_id)
{
    if (is_party_inventor(inventor_id))
    {
        return 0x1FF;
    }

    return 1 << (inventor_talent_record(inventor_id - 1)->skill - 1);
}

/**
 * @brief Test whether a skill is absent from a capability mask.
 * @param flags Skill capability mask.
 * @param index Skill index.
 * @return True when the skill's bit is clear.
 */
static inline bool skill_missing(u16 flags, s32 index)
{
    return !(flags & (1 << index));
}

/**
 * @brief Show one inventor's name, contract, specialty and work status.
 * @param source Inventor status list supplying the text resource.
 * @param index Position among the inventor records with nonzero contract status.
 */
void InventorStatusRow::func_slot10(LibRowContainer* source, s32 index)
{
    u32 text_source = static_cast<InventorStatusList*>(source)->text_source;
    ItemCreationInventorRecord* records[28];
    s32 count = 0;

    for (s32 position = 0; position < 28; position++)
    {
        ItemCreationInventorRecord* record = runtime_inventor_record(g_game_state, static_cast<u8>(position + 1));

        if (record->contract_status != 0)
        {
            records[count++] = record;
        }
    }

    ItemCreationInventorRecord** selected = &records[index];
    lib_text_set_resource(&inventor_name, text_source, (*selected)->inventor_id + 0x3584, 0);
    lib_text_set_resource(&contract_status_label, text_source, (*selected)->contract_status + 0x15FB7, 0);

    if ((*selected)->contract_status == 2)
    {
        contract_status_label.set_tint(0x505080);
    }
    else
    {
        contract_status_label.set_tint(0x805050);
    }

    u8 inventor_id = (*selected)->inventor_id;
    s32 skill_index = 0;
    u16 flags = inventor_skill_mask(inventor_id);

    for (s32 skill = 0; skill < 8; skill++)
    {
        if (!skill_missing(flags, skill))
        {
            skill_index = skill;
            break;
        }
    }

    lib_text_set_resource(&skill_label, text_source, skill_index + ITEM_CREATION_SKILL_LABEL_BASE, 0);
    lib_text_set_resource(&work_status_label, text_source, ((*selected)->working != 0) + 0x15FB6, 0);
}

/**
 * @brief Store the row display flag on each text widget.
 * @param source Owning row collection; unused.
 * @param value Flag byte to store.
 */
void InventorStatusRow::func_slot0c(LibRowContainer* source, u8 value)
{
    inventor_name.enabled = value;
    contract_status_label.enabled = value;
    skill_label.enabled = value;
    work_status_label.enabled = value;
}

/**
 * @brief Calculate the packed allocation checksum.
 * @param record Allocation record to read.
 * @return Calculated checksum.
 */
static inline u16 allocation_checksum(ItemCreationAllocationRecord* record)
{
    return (0x83CF << record->checksum_shift) ^
        ((record->unk08 + (record->unk00.raw + record->unk04)) ^
         (record->unk02 + (record->unk06 + record->unk0a)));
}

/**
 * @brief Test whether the packed allocation checksum differs.
 * @param record Allocation record to validate.
 * @return True when the stored checksum differs.
 */
static inline bool allocation_invalid(ItemCreationAllocationRecord* record)
{
    return record->checksum != (u16)((0x83CF << record->checksum_shift) ^
        ((((const u16*)record)[4] + (((const u16*)record)[0] + ((const u16*)record)[2])) ^
         (((const u16*)record)[1] + (((const u16*)record)[3] + ((const u16*)record)[5]))));
}

/**
 * @brief Read the ten-bit allocation value from a valid record.
 * @param record Allocation record to validate.
 * @return Packed value, or zero when the checksum differs.
 */
static inline u16 allocation_value(ItemCreationAllocationRecord* record)
{
    if (allocation_invalid(record))
    {
        return 0;
    }

    return record->unk00.bits.value;
}

/**
 * @brief Clear the allocation record and initialize its checksum.
 * @param record Allocation record to reset.
 */
static inline void reset_allocation_record(ItemCreationAllocationRecord* record)
{
    *(unsigned __int128*)record = 0;
    record->checksum_shift = resident_next_random_word() & 3;
    record->checksum = allocation_checksum(record);
}

/**
 * @brief Reset an allocation record and initialize it from an item-type record.
 * @param record Allocation record to initialize.
 * @param item_type Runtime item-type record supplying the catalog index.
 */
static inline void initialize_allocation_from_item_type(ItemCreationAllocationRecord* record, const ItemCreationCategoryRecord* item_type)
{
    reset_allocation_record(record);
    lib_allocation_initialize(record, item_type->catalog_index + 1, 0, 0, false, true);
}

/**
 * @brief Test the signed one-based allocation index.
 * @param index Allocation index.
 * @return True for indices from one through three thousand.
 */
static inline bool valid_allocation_index(s16 index)
{
    return index > 0 && index <= 3000;
}

/**
 * @brief Find an allocation record by its one-based index.
 * @param allocation_index Index narrowed to a signed halfword before validation.
 * @return Record, or null when the narrowed index is outside one through three thousand.
 */
static inline ItemCreationAllocationRecord* allocation_record(s32 allocation_index)
{
    ItemCreationRuntimeData* records = g_game_state;
    s16 index = allocation_index;

    if (valid_allocation_index(index))
    {
        return &records->records[index - 1];
    }

    return 0;
}

/**
 * @brief Test the one-based runtime item-type index.
 * @param index One-based runtime item-type index.
 * @return True for indices from one through seven hundred fifty.
 */
static inline u8 valid_item_type_index(u16 index)
{
    return index > 0 && index <= 750;
}

/**
 * @brief Find a runtime item-type record by its one-based index.
 * @param index One-based runtime item-type index.
 * @return Record, or null for an invalid index.
 */
static inline ItemCreationCategoryRecord* item_type_record(u16 index)
{
    ItemCreationRuntimeData* records = g_game_state;

    if (valid_item_type_index(index))
    {
        return &records->item_types[index - 1];
    }

    return 0;
}

/**
 * @brief Set the item-name code and optional numeric suffix, marking the widget for refresh.
 * @param display Code widget.
 * @param value One-based item-name code.
 * @param suffix_number Decimal suffix, or zero to omit it.
 */
static inline void set_item_name_code(LibItemCodeWidget* display, u16 value, u8 suffix_number)
{
    display->unkfc = value;
    display->unkfe = suffix_number;
    display->needs_redraw = 1;
}

/**
 * @brief Refresh the allocation value, detail codes, and selected display text.
 * @param object Allocation display window.
 */
void func_00352DE0(ItemDetailsWindow* object)
{
    ItemCreationSelectedDisplayState* state = object->unka8;

    if (state == 0)
    {
        return;
    }

    FieldDevelopmentTarget* target = state->line_targets[(s8)state->dialog_line_index];
    ItemCreationAllocationRecord temporary __attribute__((aligned(16)));
    ItemCreationAllocationRecord* record = 0;

    switch (target->kind)
    {
        case 1:
        {
            FieldNewItemTarget* category_target = static_cast<FieldNewItemTarget*>(target);
            ItemCreationCategoryRecord* category = item_type_record(category_target->item_type);
            reset_allocation_record(&temporary);
            initialize_allocation_from_item_type(&temporary, category);
            record = &temporary;
            object->unkb4->visible = 1;
            object->unke4->visible = 1;
            LibNumberWidget* value = object->unkb4;
            value->numeric_value = category_target->made_count;
            value->needs_redraw = 1;
            break;
        }
        case 2:
        {
            record = allocation_record(static_cast<FieldRefinementTarget*>(target)->item_id);
            object->unkb4->visible = 0;
            object->unke4->visible = 0;
            break;
        }
        case 3:
        {
            record = allocation_record(static_cast<FieldUpgradeTarget*>(target)->base_id);
            object->unkb4->visible = 0;
            object->unke4->visible = 0;
            break;
        }
    }

    lib_text_set_resource(object->unkac, object->get_resource_slot(), (u8)D_001B64F0[allocation_value(record)].category + 0x1B62, 0);
    set_item_name_code(object->unkb0, allocation_value(record) + 1, record->unk0c & 0x7F);
    lib_text_set_resource(object->unkbc, object->get_resource_slot(), (u16)(allocation_value(record) + 1) + 0xD6D8, 0);

    for (s32 index = 0; index < 8; index++)
    {
        object->unkc4[index]->visible = 0;
    }

    s32 display_index = 0;

    for (s32 index = 0; index < 8; index++)
    {
        u16 value = lib_allocation_factor(record, index);

        if (value != 0 && value != 700)
        {
            LibDetailCodeWidget* display = object->unkc4[display_index];
            display->unkfc = value;
            display->needs_redraw = 1;
            object->unkc4[display_index]->visible = 1;
            display_index++;
        }
    }

    s32 message = (u16)D_001B64F0[allocation_value(record)].model_index + 0x88;
    state = object->unka8;

    if (state->resource_window != 0)
    {
        state->resource_window->cancel_request();
        state->resource_window_release_pending = 1;
    }

    state->pending_resource_key = message;
    state->pending_secondary_resource_key = 0;
    state = object->unka8;
    state->background->get_container()->set_codes_and_z(0, 9, 0.0f, 1200, 0);
    state->status_banner->get_container()->set_codes_and_z(0, 9, 0.0f, 1400, 0);
    state->control_help->get_container()->set_codes_and_z(0, 9, 0.0f, 1800, 0);
    state->development_control_panel->get_container()->set_codes_and_z(0, 9, 0.0f, 1800, 0);
    state->development_lines_window->get_container()->set_codes_and_z(0, 9, 0.0f, 2000, 0);
}

/**
 * @brief Restore the selected item views and open the result window when ready.
 * @return Zero after opening the result window, otherwise one.
 */
u8 ItemDetailsWindow::on_confirm()
{
    set_visible(0);
    unke8->visible = 0;
    FieldMenuWindow* alternate = static_cast<FieldMenuWindow*>(get_next_window());

    if (alternate != 0)
    {
        static_cast<ItemCreationControlHelp*>(alternate)->func_003598E0(3, 1);
    }

    ItemCreationSelectedDisplayState* state = unka8;
    state->background->get_container()->set_codes_and_z(20, 0, 0.0f, 0, 0);
    state->status_banner->get_container()->set_codes_and_z(19, 0, 0.0f, 0, 0);
    state->control_help->get_container()->set_codes_and_z(18, 0, 0.0f, 0, 0);
    state->development_control_panel->get_container()->set_codes_and_z(18, 0, 0.0f, 0, 0);
    state->development_lines_window->get_container()->set_codes_and_z(17, 0, 0.0f, 0, 0);
    state = unka8;

    if (state->resource_window != 0)
    {
        state->resource_window->cancel_request();
        state->resource_window_release_pending = 1;
    }

    state->pending_secondary_resource_key = 0;
    state->pending_resource_key = 0;
    state->inventor_resource_countdown = 0;
    ItemCreationNineResourceView* window = static_cast<ItemCreationNineResourceView*>(get_parent_window());
    FieldGridSelector* grid = window->unk10c;

    if (grid != 0)
    {
        grid->LibMovementState::alpha = 128.0f;
        grid->geometry_dirty = 1;
        window->unka8->development_processing_enabled = 1;
    }

    g_menu_runtime->unk10->unk14->set_focus_window(window);

    if (any_line_not_stopped(unka8) == false)
    {
        DevelopmentCompleteDialog* next = new (0) DevelopmentCompleteDialog;
        next->create_widgets(unka8->get_resource_slot());
        unka8->add_child(next);
        unka8->set_focus_window(next);
        resident_sound_play(g_sound, 8, 0, 0, 127, 64, 0);
        return 0;
    }

    return 1;
}

/**
 * @brief Attach a widget to its container.
 * @param object Container.
 * @param child Widget to attach.
 */
/**
 * @brief Create the window's panels, text and value displays and register its runtime callback.
 * @param associated Full resource source word.
 * @return Always one.
 */
s32 ItemDetailsWindow::create_widgets(u32 associated)
{
    FieldMenuWindow::create_placed_container(associated, 0, 9, 0xA28, 28.0f, 82.0f, 0.0f);
    unke8 = new (0) LibContainer;
    lib_container_init(unke8, 5, 28.0f, 82.0f, 0, 0.0f, 0);
    lib_queue_display_object(g_field_runtime, static_cast<LibCallbackTransform*>(unke8));
    unkf8 = new (0) LibPanel;
    lib_panel_init_rectangle(unkf8, 1, 0.0f, 0.0f, 584.0f, 374.0f, 88.0f);
    lib_container_attach_widget(window_container, unkf8);
    lib_panel_init_transform(unkf8, 1500.0f);
    unkac = new (0) LibTextWidget;
    unkb0 = new (0) LibItemCodeWidget;
    unkb4 = new (0) LibNumberWidget;
    unkb8 = new (0) LibMarker;
    unkbc = new (0) LibTextWidget;
    unkc0 = new (0) LibTextWidget;

    for (s32 index = 0; index < 8; index++)
    {
        unkc4[index] = new (0) LibDetailCodeWidget;
    }

    unkac->init_resource_rectangle(16.0f, 12.0f, 0.0f, 0.0f, (s32)associated, unkec + 0x1B62, 0);
    set_text_spacing(unkac, -1.0f);
    unkac->set_scale(0.8f, 0.8f);
    unkac->set_tint(0x805050);
    lib_container_attach_widget(window_container, unkac);
    lib_item_code_init_rectangle(unkb0, 24.0f, 34.0f, 0.0f, 0.0f, (u16)(s32)associated, unkee + 0xC350, 0);
    set_text_spacing(unkb0, -1.0f);
    unkb0->set_scale(1.2f, 1.2f);
    lib_container_attach_widget(window_container, unkb0);
    unkb4->init_numeric_resource_rectangle(430.0f, 16.0f, 100.0f, 30.0f, 99, 0, 0);
    unkb4->set_scale(2.0f, 2.0f);
    unkb4->set_tint(0x508050);
    lib_container_attach_widget(window_container, unkb4);
    unke4 = new (0) LibTextWidget;
    unke4->init_resource_rectangle(550.0f, 40.0f, 0.0f, 0.0f, (s32)associated, 0x15FC4, 0);
    unke4->set_scale(0.9f, 0.9f);
    lib_container_attach_widget(window_container, unke4);
    lib_marker_init_rectangle(unkb8, 8.0f, 69.0f, 568.0f, 3.0f);
    LibMarker* frame = unkb8;
    frame->fill_color = 0x606060;
    frame->needs_redraw = 1;
    lib_container_attach_widget(window_container, unkb8);
    unkbc->init_resource_rectangle(24.0f, 80.0f, 534.0f, 66.0f, (s32)associated, unkee + 0xD6D8, 0);
    unkbc->set_horizontal_align(0);
    unkbc->set_vertical_align(1);
    set_text_spacing(unkbc, -1.0f);
    unkbc->set_scale(0.9f, 0.9f);
    lib_container_attach_widget(unke8, unkbc);
    unkc0->init_resource_rectangle(16.0f, 155.0f, 0.0f, 0.0f, (s32)associated, 0x15FE0, 0);
    unkc0->set_scale(0.8f, 0.8f);
    unkc0->set_tint(0x805050);
    set_text_spacing(unkc0, -1.0f);
    lib_container_attach_widget(window_container, unkc0);
    FieldRuntime* runtime = g_field_runtime;
    runtime->text_banks[1].resource_slot = associated;
    runtime->text_banks[1].base_key = 0x11171;

    for (s32 index = 0; index < 8; index++)
    {
        lib_detail_code_init_rectangle(unkc4[index], 0, 1, 0, 26.0f, 178.0f + 24.0f * index, 0.0f, 0.0f);
        set_text_spacing(unkc4[index], -1.0f);
        unkc4[index]->set_scale(0.8f, 0.8f);
        lib_container_attach_widget(unke8, unkc4[index]);
    }

    float heights[5] = {52.0f, 104.0f, 208.0f, 312.0f, 342.0f};
    LibTextWidget* footer = new (0) LibTextWidget;
    footer->init_resource_rectangle(12.0f, heights[4] - 8.0f, 555.0f, 24.0f, (s32)associated, 0x1B74, 0);
    footer->set_scale(0.9f, 0.9f);
    footer->set_horizontal_align(2);
    lib_container_attach_widget(unke8, footer);
    return 1;
}

/** @brief Release the container and base window contents. */
void ItemDetailsWindow::destroy_window()
{
    unke8->destroy();
    FieldMenuWindow::destroy_window();
}

/**
 * @brief Detach the owned panel and destroy the selected item window.
 */
ItemDetailsWindow::~ItemDetailsWindow()
{
    if (unkf8 != 0)
    {
        lib_panel_detach(unkf8);
    }
}

/**
 * @brief Initialize the selected item window and its display pointers.
 * @param object Selection state kept by the window.
 */
ItemDetailsWindow::ItemDetailsWindow(ItemCreationSelectedDisplayState* object)
{
    unkac = 0;
    unkb0 = 0;
    unkb4 = 0;
    unkb8 = 0;
    unkbc = 0;
    unkc0 = 0;
    unkc4[0] = 0;
    unkc4[1] = 0;
    unkc4[2] = 0;
    unkc4[3] = 0;
    unkc4[4] = 0;
    unkc4[5] = 0;
    unkc4[6] = 0;
    unkc4[7] = 0;
    unkec = 0;
    unkee = 0;
    unkf0 = 0;
    unkf4 = 0;
    unka8 = object;
    unkf8 = 0;
    FieldMenuWindow();
}

/**
 * @brief Close the popup and restore its associated window marker.
 * @return Always one.
 */
u8 MissingMaterialsDialog::on_confirm()
{
    g_menu_runtime->unk10->unk14->remove_child(this);
    AssignedInventorGrid* parent = static_cast<AssignedInventorGrid*>(get_parent_window());
    FieldGridSelector* marker = parent->unkb4;
    marker->LibMovementState::alpha = 128.0f;
    marker->geometry_dirty = 1;
    marker = parent->unkb4;

    if (marker != 0)
    {
        marker->draws_enabled = 1;
    }

    g_menu_runtime->unk10->unk14->set_focus_window(parent);
    return 1;
}

/**
 * @brief Create the popup display and attach its widgets.
 * @param associated Full resource source word.
 * @return Always one.
 */
s32 MissingMaterialsDialog::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 90.0f, 196.0f, 16);
    LibPanel* panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 436.0f, 160.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    LibTextWidget* heading = new (0) LibTextWidget;
    heading->init_resource_rectangle(36.0f, 12.0f, 0.0f, 0.0f, static_cast<s32>(associated), 0x1B6C, 1);
    lib_container_attach_widget(window_container, heading);
    LibTextWidget* description = new (0) LibTextWidget;
    description->init_resource_rectangle(36.0f, 40.0f, 0.0f, 0.0f, static_cast<s32>(associated), 0x1B6F, 0);
    lib_container_attach_widget(window_container, description);
    LibMarker* frame = new (0) LibMarker;
    lib_marker_init_rectangle(frame, 12.0f, 100.0f, 411.0f, 4.0f);
    frame->fill_color = 0x606060;
    frame->needs_redraw = 1;
    lib_container_attach_widget(window_container, frame);
    LibTextWidget* footer = new (0) LibTextWidget;
    footer->init_resource_rectangle(315.0f, 115.0f, 0.0f, 0.0f, static_cast<s32>(associated), 0x1B73, 0);
    footer->set_scale(0.9f, 0.9f);
    lib_container_attach_widget(window_container, footer);
    return 1;
}

/**
 * @brief Return to the associated window.
 * @return Always one.
 */
u8 InsufficientFolDialog::on_confirm()
{
    g_menu_runtime->unk10->unk14->remove_child(this);
    AssignedInventorGrid* parent = static_cast<AssignedInventorGrid*>(get_parent_window());

    if (parent->unkb4 != 0)
    {
        parent->unkb4->draws_enabled = 1;
    }

    g_menu_runtime->unk10->unk14->set_focus_window(parent);
    return 1;
}

/**
 * @brief Create and attach the popup panel, text, and frame.
 * @param associated Full resource source word.
 * @return Always one.
 */
s32 InsufficientFolDialog::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 80.0f, 196.0f, 16);
    LibPanel* panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 470.0f, 160.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    LibTextWidget* display = new (0) LibTextWidget;
    display->init_resource_rectangle(36.0f, 12.0f, 0.0f, 0.0f, (s32)associated, 0x1B6C, 1);
    lib_container_attach_widget(window_container, display);
    display = new (0) LibTextWidget;
    display->init_resource_rectangle(36.0f, 40.0f, 0.0f, 0.0f, (s32)associated, 0x1B6E, 0);
    lib_container_attach_widget(window_container, display);
    LibMarker* frame = new (0) LibMarker;
    lib_marker_init_rectangle(frame, 12.0f, 100.0f, 446.0f, 4.0f);
    frame->fill_color = 0x606060;
    frame->needs_redraw = 1;
    lib_container_attach_widget(window_container, frame);
    display = new (0) LibTextWidget;
    display->init_resource_rectangle(340.0f, 115.0f, 0.0f, 0.0f, (s32)associated, 0x1B73, 0);
    display->draw_scale_y = 0.9f;
    display->draw_scale = 0.9f;
    display->needs_redraw = 1;
    lib_container_attach_widget(window_container, display);
    return 1;
}

/**
 * @brief Clear both selected item IDs for one development line.
 * @param state Current selection state.
 * @param line_index Development-line index, zero through two.
 */
static inline void clear_line_item_ids(ItemCreationSelectedDisplayState* state, u16 line_index)
{
    s16* pair = state->line_item_ids[line_index];
    pair[0] = 0;
    pair[1] = 0;
}

/**
 * @brief Restore the resource window and reset completed result groups.
 * @return Always one.
 */
u8 DevelopmentCompleteDialog::on_confirm()
{
    ItemCreationSelectedDisplayState* state = static_cast<ItemCreationSelectedDisplayState*>(g_menu_runtime->unk10->unk14);
    state->remove_child(this);
    ItemCreationNineResourceView* window = state->development_lines_window;
    FieldGridSelector* grid = window->unk10c;

    if (grid != 0)
    {
        grid->LibMovementState::alpha = 128.0f;
        grid->geometry_dirty = 1;
        window->unka8->development_processing_enabled = 1;
    }

    state->set_focus_window(window);

    if (any_line_not_stopped(state) == false)
    {
        for (s32 index = 0; index < 3; index++)
        {
            clear_line_item_ids(state, index);

            if (line_plan_mode(state, index) != 0)
            {
                set_line_plan_mode(state, index, 1);
            }

            if (line_skill_id(state, index) == 8)
            {
                set_line_skill_id(state, index, 0);
                set_line_plan_mode(state, index, 0);
            }
        }

        state->requested_window_group = 1;
        switch_music_track(g_field_context_ref->context->sounds, state->unk1f0, 0, 0);

        if (state->line_targets[0] != 0)
        {
            item_creation_rebuild_line_target(state, 0);
        }

        if (state->line_targets[1] != 0)
        {
            item_creation_rebuild_line_target(state, 1);
        }

        if (state->line_targets[2] != 0)
        {
            item_creation_rebuild_line_target(state, 2);
        }

        state->development_processing_enabled = 0;
    }

    return 1;
}

/**
 * @brief Restore the selected display and open the result window when ready.
 * @return Zero after opening the result window, otherwise one.
 */
u8 LineFailureDialog::on_confirm()
{
    ItemCreationSelectedDisplayState* state = static_cast<ItemCreationSelectedDisplayState*>(g_menu_runtime->unk10->unk14);
    state->remove_child(this);
    ItemCreationNineResourceView* window = state->development_lines_window;
    FieldGridSelector* grid = window->unk10c;

    if (grid != 0)
    {
        grid->LibMovementState::alpha = 128.0f;
        grid->geometry_dirty = 1;
        window->unka8->development_processing_enabled = 1;
    }

    state->set_focus_window(window);

    if (any_line_not_stopped(state) == false)
    {
        DevelopmentCompleteDialog* next = new (0) DevelopmentCompleteDialog;
        next->create_widgets(state->get_resource_slot());
        state->add_child(next);
        state->set_focus_window(next);
        resident_sound_play(g_sound, 8, 0, 0, 127, 64, 0);
        return 0;
    }

    return 1;
}

/**
 * @brief Refresh and restore the selected item window and its display flag.
 * @return Always one.
 */
u8 InventionSuccessDialog::on_confirm()
{
    ItemCreationSelectedDisplayState* state = static_cast<ItemCreationSelectedDisplayState*>(g_menu_runtime->unk10->unk14);
    state->remove_child(this);
    ItemDetailsWindow* window = state->item_details_window;
    func_00352DE0(window);
    window->set_visible(1);
    window->unke8->visible = 1;
    g_menu_runtime->unk10->unk14->set_focus_window(window);
    return 1;
}

/** @brief Advance the dialog choices and refresh their colors and target. */
void ItemSubmissionDialog::on_down_repeat()
{
    if (choice_selector != 0 && choice_selector->move_selection(1) != 1)
    {
        u16 selected = choice_selector->get_selection();

        if (choice_selector != 0)
        {
            s32 index;

            for (index = 0; index < 2; index++)
            {
                LibTextWidget* display = static_cast<LibTextWidget*>(func_0036F230(&texts, index)->value);

                if (index == selected)
                {
                    display->set_tint(ITEM_CREATION_COLOR_SELECTED);
                    selection_marker->set_underline_target(display);
                }
                else
                {
                    display->set_tint(ITEM_CREATION_COLOR_BRIGHT);
                }
            }
        }
    }
}

/** @brief Move backward through the dialog choices and refresh their colors and target. */
void ItemSubmissionDialog::on_up_repeat()
{
    if (choice_selector != 0 && choice_selector->move_selection(0) != 1)
    {
        u16 selected = choice_selector->get_selection();

        if (choice_selector != 0)
        {
            s32 index;

            for (index = 0; index < 2; index++)
            {
                LibTextWidget* display = static_cast<LibTextWidget*>(func_0036F230(&texts, index)->value);

                if (index == selected)
                {
                    display->set_tint(ITEM_CREATION_COLOR_SELECTED);
                    selection_marker->set_underline_target(display);
                }
                else
                {
                    display->set_tint(ITEM_CREATION_COLOR_BRIGHT);
                }
            }
        }
    }
}

/**
 * @brief Restore the two display colors and associated resource window.
 * @return Always two.
 */
u8 ItemSubmissionDialog::on_cancel()
{
    set_visible(0);
    choice_selector->set_selection(1);

    if (choice_selector != 0)
    {
        s32 index;

        for (index = 0; index < 2; index++)
        {
            LibTextWidget* display = static_cast<LibTextWidget*>(
                func_0036F230(&texts, index)->value);

            if (index == 1)
            {
                display->set_tint(0x288080);
                selection_marker->set_underline_target(display);
            }
            else
            {
                display->set_tint(0x808080);
            }
        }
    }

    if (selection_state != 0 && selection_state->control_help != 0)
    {
        static_cast<ItemCreationControlHelp*>(selection_state->control_help)->func_003598E0(3, 1);
    }

    ItemCreationNineResourceView* parent = static_cast<ItemCreationNineResourceView*>(get_parent_window());
    FieldGridSelector* marker = parent->unk10c;

    if (marker != 0)
    {
        marker->LibMovementState::alpha = 128.0f;
        marker->geometry_dirty = 1;
        parent->unka8->development_processing_enabled = 1;
    }

    g_menu_runtime->unk10->unk14->set_focus_window(parent);
    return 2;
}

/**
 * @brief Apply the selected action or restore the resource window.
 * @return Action status.
 */
u8 ItemSubmissionDialog::on_confirm()
{
    if (choice_selector == 0)
    {
        return 0;
    }

    switch (choice_selector->get_selection())
    {
        case 0:
        {
            set_visible(0);
            choice_selector->set_selection(1);

            if (choice_selector != 0)
            {
                s32 index;

                for (index = 0; index < 2; index++)
                {
                    LibTextWidget* display = static_cast<LibTextWidget*>(
                        func_0036F230(&texts, index)->value);

                    if (index == 1)
                    {
                        display->set_tint(0x288080);
                        selection_marker->set_underline_target(display);
                    }
                    else
                    {
                        display->set_tint(0x808080);
                    }
                }
            }

            ItemCreationSelectedDisplayState* state = selection_state;
            u8 index = state->dialog_line_index;
            state->line_stopped[index] = 1;
            FieldDevelopmentTarget* target = state->line_targets[index];

            if (target != 0)
            {
                target->finish();
            }

            target = selection_state->line_targets[(s8)selection_state->dialog_line_index];

            if (target->kind == 1 && static_cast<FieldNewItemTarget*>(target)->made_count == 0)
            {
                LineFailureDialog* next = new (0) LineFailureDialog;
                next->create_widgets(selection_state->get_resource_slot());
                selection_state->add_child(next);
                selection_state->set_focus_window(next);
                resident_sound_play(g_sound, 3, 0, 0, 127, 64, 0);
            }
            else
            {
                ItemDetailsWindow* alternate = static_cast<ItemDetailsWindow*>(get_next_window());
                func_00352DE0(alternate);
                alternate->set_visible(1);
                alternate->unke8->visible = 1;
                resident_sound_play(g_sound, 18, 0, 0, 127, 64, 0);
                g_menu_runtime->unk10->unk14->set_focus_window(alternate);
            }

            break;
        }
        case 1:
            return on_cancel();
        default:
            return 0;
    }

    return 1;
}

/**
 * @brief Create the two-option display, selector, and marker.
 * @param associated Full resource source word.
 * @return Always one.
 */
s32 ItemSubmissionDialog::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 112.0f, 196.0f, 16);
    LibPanel* panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 416.0f, 156.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    LibTextWidget* heading = new (0) LibTextWidget;
    heading->init_resource_rectangle(36.0f, 12.0f, 0.0f, 0.0f, (s32)associated, 0x15FCA, 1);
    lib_container_attach_widget(window_container, heading);
    line_label = new (0) LibTextWidget;
    line_label->init_resource_rectangle(158.0f, 12.0f, 0.0f, 0.0f, (s32)associated, 0x15FD7, 1);
    lib_container_attach_widget(window_container, line_label);
    LibTextWidget* description = new (0) LibTextWidget;
    description->init_resource_rectangle(36.0f, 40.0f, 0.0f, 0.0f, (s32)associated, 0x15FCB, 0);
    lib_container_attach_widget(window_container, description);
    LibMarker* frame = new (0) LibMarker;
    lib_marker_init_rectangle(frame, 12.0f, 68.0f, 392.0f, 4.0f);
    frame->fill_color = 0x606060;
    frame->needs_redraw = 1;
    lib_container_attach_widget(window_container, frame);
    LibTextWidget* first = new (0) LibTextWidget;
    first->init_resource_rectangle(172.0f, 80.0f, 0.0f, 0.0f, (s32)associated, 0x15FCC, 0);
    lib_container_attach_widget(window_container, first);
    func_0036F1A0(&texts, first);
    LibTextWidget* second = new (0) LibTextWidget;
    second->init_resource_rectangle(172.0f, 108.0f, 0.0f, 0.0f, (s32)associated, 0x15FCD, 0);
    lib_container_attach_widget(window_container, second);
    func_0036F1A0(&texts, second);
    choice_selector = new (0) FieldSelectionWidget;
    choice_selector->setup_selection_grid(1, 2, 1, 1, 1, 172.0f, 92.0f, 0.0f, 28.0f);
    lib_container_attach_widget(window_container, choice_selector);
    LibTextWidget* target = static_cast<LibTextWidget*>(func_0036F230(&texts, 1)->value);
    selection_marker = new (0) FieldTextUnderline;
    selection_marker->init_text_underline(target, 0x288080);
    lib_container_attach_widget(window_container, selection_marker);

    if (choice_selector != 0)
    {
        s32 index;

        for (index = 0; index < 2; index++)
        {
            LibTextWidget* display = static_cast<LibTextWidget*>(func_0036F230(&texts, index)->value);

            if (index == 1)
            {
                display->set_tint(0x288080);
                selection_marker->set_underline_target(display);
            }
            else
            {
                display->set_tint(0x808080);
            }
        }
    }

    return 1;
}

/**
 * @brief Destroy the window through its Field base.
 */
ItemSubmissionDialog::~ItemSubmissionDialog()
{
}

void func_00356160(ItemCreationNineResourceView* object)
{
    void* allocation;
    u32 resource;
    s32 index;
    u32 value;
    FieldResourceRecord* record;

    object->unk109 = 0;

    for (index = 0; index < 9; index++)
    {
        value = object->unka8->assigned_inventor_option_codes[(u16)index];

        if (value != 0)
        {
            resource = (u8)inventor_resource_index(value);
            allocation = field_get_aligned_allocation(g_menu_runtime->unk20, resource);
            record = field_find_resource_record(g_menu_runtime->unk20, 0x51);
            object->unkdc[index]->replace_image(allocation, record, resource);
            object->unkdc[index]->visible = 1;
            object->unk109++;
        }
        else
        {
            object->unkdc[index]->visible = 0;
        }
    }
}

/**
 * @brief Restore the resource marker and reopen its option window.
 * @return Zero when inactive, otherwise one.
 */
u8 ItemCreationClass186770::on_triangle()
{
    if (unka8->development_processing_enabled == 0)
    {
        return 0;
    }

    FieldGridSelector* marker = unk10c;

    if (marker != 0)
    {
        marker->LibMovementState::alpha = 64.0f;
        marker->geometry_dirty = 1;
        unka8->development_processing_enabled = 0;
        ItemCreationSelectedDisplayState* state = unka8;

        if (state->resource_window != 0)
        {
            state->resource_window->cancel_request();
            state->resource_window_release_pending = 1;
        }

        state->pending_secondary_resource_key = 0;
        state->pending_resource_key = 0;
        state->inventor_resource_countdown = 0;
    }

    InventorStatusWindow* next = unka8->inventor_status_window;
    func_00351510(next, 1);
    next->set_visible(1);
    g_menu_runtime->unk10->unk14->set_focus_window(next);
    return 1;
}

/**
 * @brief Open the two-option window for the selected resource group.
 * @return Action status.
 */
u8 ItemCreationClass186770::on_confirm()
{
    if (unk110 == 0)
    {
        return 0;
    }

    if (unka8->development_processing_enabled == 0)
    {
        return 0;
    }

    u16 index = static_cast<u16>(unk10c->selected);

    if (unka8->line_stopped[index] != 0)
    {
        return 3;
    }

    ItemCreationControlHelp* parent = static_cast<ItemCreationControlHelp*>(get_parent_window());

    if (parent != 0)
    {
        parent->func_003598E0(4, 1);
    }

    if (unka8 != 0)
    {
        unka8->dialog_line_index = static_cast<u8>(static_cast<u16>(unk10c->selected));
    }

    unk110->set_visible(1);
    ItemSubmissionDialog* next = unk110;

    if (next->line_label != 0)
    {
        lib_text_set_resource(next->line_label, next->get_resource_slot(), 0x15FD7 + index, 0);
    }

    g_menu_runtime->unk10->unk14->set_focus_window(unk110);
    FieldGridSelector* marker = unk10c;

    if (marker != 0)
    {
        marker->LibMovementState::alpha = 64.0f;
        marker->geometry_dirty = 1;
        unka8->development_processing_enabled = 0;
        ItemCreationSelectedDisplayState* state = unka8;

        if (state->resource_window != 0)
        {
            state->resource_window->cancel_request();
            state->resource_window_release_pending = 1;
        }

        state->pending_secondary_resource_key = 0;
        state->pending_resource_key = 0;
        state->inventor_resource_countdown = 0;
    }

    return 1;
}

/**
 * @brief Restore the marker and reopen the associated window.
 * @return Zero when inactive, otherwise two.
 */
u8 ItemCreationClass186770::on_cancel()
{
    if (unka8->development_processing_enabled == 0)
    {
        return 0;
    }

    unka8->dialog_line_index = static_cast<u8>(static_cast<u16>(unk10c->selected));
    FieldGridSelector* marker = unk10c;

    if (marker != 0)
    {
        marker->LibMovementState::alpha = 64.0f;
        marker->geometry_dirty = 1;
        unka8->development_processing_enabled = 0;
        ItemCreationSelectedDisplayState* state = unka8;

        if (state->resource_window != 0)
        {
            state->resource_window->cancel_request();
            state->resource_window_release_pending = 1;
        }

        state->pending_secondary_resource_key = 0;
        state->pending_resource_key = 0;
        state->inventor_resource_countdown = 0;
    }

    unk1c0->set_visible(1);
    g_menu_runtime->unk10->unk14->set_focus_window(unk1c0);
    return 2;
}

/**
 * @brief Move the resource column while skipping unavailable alternatives.
 * @param object Resource window.
 * @param direction Direction code, zero or one.
 */
void func_003565A0(ItemCreationClass186770* object, u16 direction)
{
    if (object->unka8->development_processing_enabled == 0)
    {
        return;
    }

    FieldGridSelector* grid = object->unk10c;

    switch (static_cast<u16>(grid->selected))
    {
    case 0:
        if (direction == 0)
        {
            if (object->unk134[2]->tint == 0x505050UL)
            {
                if (object->unk134[1]->tint == 0x505050UL)
                {
                    return;
                }

                direction = 1;
            }
        }
        else
        {
            if (object->unk134[1]->tint == 0x505050UL)
            {
                if (object->unk134[2]->tint == 0x505050UL)
                {
                    return;
                }

                direction = 0;
            }
        }

        break;
    case 1:
        if (direction == 0)
        {
            if (object->unk134[0]->tint == 0x505050UL)
            {
                if (object->unk134[2]->tint == 0x505050UL)
                {
                    return;
                }

                direction = 1;
            }
        }
        else
        {
            if (object->unk134[2]->tint == 0x505050UL)
            {
                if (object->unk134[0]->tint == 0x505050UL)
                {
                    return;
                }

                direction = 0;
            }
        }

        break;
    case 2:
        if (direction == 0)
        {
            if (object->unk134[1]->tint == 0x505050UL)
            {
                if (object->unk134[0]->tint == 0x505050UL)
                {
                    return;
                }

                direction = 1;
            }
        }
        else
        {
            if (object->unk134[0]->tint == 0x505050UL)
            {
                if (object->unk134[1]->tint == 0x505050UL)
                {
                    return;
                }

                direction = 0;
            }
        }

        break;
    }

    if (grid != 0 && grid->process_direction(static_cast<s16>(direction)) != 1)
    {
        func_00356780(object, static_cast<u16>(object->unk10c->selected));
    }
}

/**
 * @brief Clear the option display flags and enable the selected group of four.
 * @param object Resource window owning the option displays.
 * @param group Group to enable; values outside zero through two leave all flags clear.
 */
void func_00356780(ItemCreationClass186770* object, u16 group)
{
    s32 index;

    for (index = 0; index < 12; index++)
    {
        ItemCreationOptionResourceDisplay* node = object->unk174[index];

        if (node != 0)
        {
            node->visible = 0;
        }
    }

    switch (group)
    {
    case 0:
        if (object->unk174[0] != 0)
        {
            object->unk174[0]->visible = 1;
        }

        if (object->unk174[1] != 0)
        {
            object->unk174[1]->visible = 1;
        }

        if (object->unk174[2] != 0)
        {
            object->unk174[2]->visible = 1;
        }

        if (object->unk174[3] != 0)
        {
            object->unk174[3]->visible = 1;
        }

        break;
    case 1:
        if (object->unk174[4] != 0)
        {
            object->unk174[4]->visible = 1;
        }

        if (object->unk174[5] != 0)
        {
            object->unk174[5]->visible = 1;
        }

        if (object->unk174[6] != 0)
        {
            object->unk174[6]->visible = 1;
        }

        if (object->unk174[7] != 0)
        {
            object->unk174[7]->visible = 1;
        }

        break;
    case 2:
        if (object->unk174[8] != 0)
        {
            object->unk174[8]->visible = 1;
        }

        if (object->unk174[9] != 0)
        {
            object->unk174[9]->visible = 1;
        }

        if (object->unk174[10] != 0)
        {
            object->unk174[10]->visible = 1;
        }

        if (object->unk174[11] != 0)
        {
            object->unk174[11]->visible = 1;
        }

        break;
    }
}

/**
 * @brief Move the selected resource column in direction 1.
 */
void ItemCreationClass186770::on_down_repeat()
{
    func_003565A0(this, 1);
}

/**
 * @brief Move the selected resource column in direction 0.
 */
void ItemCreationClass186770::on_up_repeat()
{
    func_003565A0(this, 0);
}

/**
 * @brief Hide a resource slot or refresh it from the selected item and mode.
 * @param object Resource window receiving the update.
 * @param index Selected resource slot.
 * @param mode Resource record selector.
 * @param active Zero hides the slot; a nonzero byte refreshes it.
 */
void func_003568F0(ItemCreationClass186770* object, u8 index, u8 mode, u8 active)
{
    u32 resource;
    FieldResourceRecord* record;
    void* allocation;

    if (active == 0)
    {
        object->unkdc[index]->visible = 0;
    }
    else
    {
        resource = (u8)inventor_resource_index(object->unka8->assigned_inventor_option_codes[(u16)index]);
        record = 0;

        switch (mode)
        {
        case 0:
            record = field_find_resource_record(g_menu_runtime->unk20, 0x51);
            break;
        case 1:
            record = field_find_resource_record(g_menu_runtime->unk20, 0x50);
            break;
        case 2:
            record = field_find_resource_record(g_menu_runtime->unk20, 0x4F);
            break;
        case 3:
            record = field_find_resource_record(g_menu_runtime->unk20, 0x52);
            break;
        }

        allocation = field_get_aligned_allocation(g_menu_runtime->unk20, resource);
        object->unkdc[index]->replace_image(allocation, record, resource);
    }
}

/**
 * @brief Test whether a resource group's duration has finished.
 * @param state Selection state.
 * @param index Resource group.
 * @return Nonzero when the group's finished flag is set.
 */
static inline u32 group_finished(ItemCreationSelectedDisplayState* state, u16 index)
{
    return state->line_stopped[index] != 0;
}

/**
 * @brief Test whether any resource group is still running.
 * @param state Selection state.
 * @return False when all three groups have finished.
 */
static inline bool groups_pending(ItemCreationSelectedDisplayState* state)
{
    if (state->line_stopped[0] != 0 && state->line_stopped[1] != 0 && state->line_stopped[2] != 0)
    {
        return false;
    }

    return true;
}

/**
 * @brief Reread the window's selection state.
 * @param window Resource window.
 * @return Selection state.
 */
// TODO: volatile is only known to match (keeps this load ahead of the slot index); find the real cause.
static inline ItemCreationSelectedDisplayState* reread_state(ItemCreationClass186770* window)
{
    return *const_cast<ItemCreationSelectedDisplayState* volatile*>(&window->unka8);
}

/** @brief Refresh the resource meters and handle groups whose duration has run out. */
void ItemCreationClass186770::update()
{
    if (g_menu_runtime->unk10->unk14->get_focus_window() == this && this->unka8 != 0)
    {
        for (s32 group = 0; group < 3; group++)
        {
            ItemCreationSelectedDisplayState* state = this->unka8;

            if (state->line_targets[static_cast<s8>(group)] != 0 && state->line_development_enabled[group] != 0 &&
            !group_finished(state, static_cast<u16>(group)))
            {
                s32 index = static_cast<u8>(group);
                FieldBevelPanel* meter = this->unk128[index];
                float amount = state->line_time_meter_widths[group];

                if (meter != 0)
                {
                    set_bevel_panel_fill_size(meter, amount, 8.0f);
                }

                for (s32 entry = 0; entry < 3; entry++)
                {
                    state = reread_state(this);
                    u8 code = state->line_inventor_states[group][entry];
                    func_003568F0(this, static_cast<u8>(group * 3 + entry), code, 1);
                }

                this->unk164[group]->visible = 1;
                LibWidget* marker = static_cast<LibWidget*>(this->unk11c[group]->fill);

                if (marker != 0)
                {
                    marker->visible = 1;
                }

                marker = static_cast<LibWidget*>(this->unk128[group]->fill);

                if (marker != 0)
                {
                    marker->visible = 1;
                }

                bool active = true;
                float value = this->unka8->line_quality_percentages[group];

                if (this->unk11c[index] != 0)
                {
                    float width = 256.0f * (value / 100.0f);

                    if (width <= 0.0f)
                    {
                        width = 0.0f;
                        active = false;
                    }

                    set_bevel_panel_fill_size(this->unk11c[index], width, 8.0f);
                }

                if (active == 0)
                {
                    this->unka8->development_processing_enabled = 0;
                    func_0036C080(this->unka8, group, 0);

                    if (this->unk128[index] != 0)
                    {
                        set_bevel_panel_fill_size(this->unk128[index], 0.0f, 8.0f);
                    }

                    for (s32 entry = 0; entry < 3; entry++)
                    {
                        func_003568F0(this, static_cast<u8>(group * 3 + entry), 0, 0);
                    }

                    state = this->unka8;
                    state->line_stopped[index] = 1;
                    FieldDevelopmentTarget* target = state->line_targets[index];

                    if (target != 0)
                    {
                        target->stop();
                    }

                    state = this->unka8;

                    if (state->resource_window != 0)
                    {
                        state->resource_window->cancel_request();
                        state->resource_window_release_pending = 1;
                    }

                    state->pending_secondary_resource_key = 0;
                    state->pending_resource_key = 0;
                    state->inventor_resource_countdown = 0;

                    if (this->unk118 != 0)
                    {
                        func_003500D0(this->unk118, static_cast<u8>(group));
                        this->unk118->set_visible(1);
                        g_menu_runtime->unk10->unk14->set_focus_window(this->unk118);
                    }

                    FieldGridSelector* grid = this->unk10c;

                    if (grid != 0)
                    {
                        grid->LibMovementState::alpha = 64.0f;
                        grid->geometry_dirty = 1;
                        this->unka8->development_processing_enabled = 0;
                        state = this->unka8;

                        if (state->resource_window != 0)
                        {
                            state->resource_window->cancel_request();
                            state->resource_window_release_pending = 1;
                        }

                        state->pending_secondary_resource_key = 0;
                        state->pending_resource_key = 0;
                        state->inventor_resource_countdown = 0;
                    }

                    resident_sound_play(g_sound, 3, 0, 0, 127, 64, 0);
                    return;
                }
            }
            else
            {
                s32 index = static_cast<u8>(group);

                if (this->unk128[index] != 0)
                {
                    set_bevel_panel_fill_size(this->unk128[index], 0.0f, 8.0f);
                }

                if (this->unk11c[index] != 0)
                {
                    set_bevel_panel_fill_size(this->unk11c[index], 0.0f, 8.0f);
                }

                for (s32 entry = 0; entry < 3; entry++)
                {
                    func_003568F0(this, static_cast<u8>(group * 3 + entry), 0, 0);
                }

                LibTextWidget* display = this->unk134[group];
                display->tint = 0x505050;
                display->needs_redraw = 1;
                display = this->unk140[group];
                display->tint = 0x505050;
                display->needs_redraw = 1;
                display = this->unk14c[group];
                display->tint = 0x505050;
                display->needs_redraw = 1;
                display = this->unk158[group];
                display->tint = 0x505050;
                display->needs_redraw = 1;
                this->unk164[group]->visible = 0;
            }
        }

        if (groups_pending(this->unka8))
        {
            FieldGridSelector* grid = this->unk10c;
            u16 index = static_cast<u16>(grid->selected);

            if (this->unk134[index]->tint == 0x505050UL)
            {
                switch (index)
                {
                case 0:
                    if (this->unk134[1]->tint == 0x505050UL)
                    {
                        if (this->unk134[2]->tint == 0x505050UL)
                        {
                            return;
                        }

                        index = 2;
                    }
                    else
                    {
                        index = 1;
                    }

                    break;
                case 1:
                    if (this->unk134[2]->tint == 0x505050UL)
                    {
                        if (this->unk134[0]->tint == 0x505050UL)
                        {
                            return;
                        }

                        index = 0;
                    }
                    else
                    {
                        index = 2;
                    }

                    break;
                case 2:
                    if (this->unk134[0]->tint == 0x505050UL)
                    {
                        if (this->unk134[1]->tint == 0x505050UL)
                        {
                            return;
                        }

                        index = 2;
                    }
                    else
                    {
                        index = 0;
                    }

                    break;
                }

                select_grid_cell(grid, static_cast<u8>(index));
            }

            func_00356780(this, index);
        }
    }
}

void func_00356FD0(ItemCreationNineResourceView* object)
{
    s32 index;

    object->unk1bc = object->unka8->line_count;

    for (index = 0; index < 3; index++)
    {
        if (index < object->unk1bc)
        {
            LibNumberWidget* value;
            LibTextWidget* display1;
            LibTextWidget* display2;
            LibTextWidget* display3;
            LibTextWidget* display4;

            display1 = object->unk134[index];
            display1->tint = ITEM_CREATION_COLOR_ASSIGNED;
            display1->needs_redraw = 1;
            display2 = object->unk140[index];
            display2->tint = ITEM_CREATION_COLOR_ASSIGNED;
            display2->needs_redraw = 1;
            display3 = object->unk14c[index];
            display3->tint = ITEM_CREATION_COLOR_ASSIGNED;
            display3->needs_redraw = 1;
            display4 = object->unk158[index];
            display4->tint = ITEM_CREATION_COLOR_ASSIGNED;
            display4->needs_redraw = 1;
            value = object->unk164[index];
            value->numeric_value = object->unka8->line_fol_costs[index];
            value->needs_redraw = 1;
        }
        else
        {
            LibWidget* marker;
            LibTextWidget* display1;
            LibTextWidget* display2;
            LibTextWidget* display3;
            LibTextWidget* display4;

            display1 = object->unk134[index];
            display1->tint = ITEM_CREATION_COLOR_DIM;
            display1->needs_redraw = 1;
            display2 = object->unk140[index];
            display2->tint = ITEM_CREATION_COLOR_DIM;
            display2->needs_redraw = 1;
            display3 = object->unk14c[index];
            display3->tint = ITEM_CREATION_COLOR_DIM;
            display3->needs_redraw = 1;
            display4 = object->unk158[index];
            display4->tint = ITEM_CREATION_COLOR_DIM;
            display4->needs_redraw = 1;
            object->unk164[index]->visible = 0;
            marker = object->unk11c[index]->fill;

            if (marker != 0)
            {
                marker->visible = 0;
            }

            marker = object->unk128[index]->fill;

            if (marker != 0)
            {
                marker->visible = 0;
            }
        }
    }

    object->unk10c->set_grid_dimensions(1, object->unk1bc);
    func_00356780(object, 0);
}

/**
 * @brief Create the resource grid, its meters and labels, and the selection displays.
 * @param associated Associated source passed to the Field setup and the labels.
 * @return Zero without a selected state, otherwise one.
 */
s32 ItemCreationClass186770::create_widgets(u32 associated)
{
    if (unka8 == 0)
    {
        return 0;
    }

    unk1bc = unka8->line_count;
    FieldMenuWindow::create_container(associated, 16.0f, 251.4f, 17);
    LibWidgetColors4C5590 colors = {0};
    colors.values[0] = 0xBCA4B4;
    colors.values[1] = 0xBCA4B4;
    colors.values[2] = 0x574C52;
    colors.values[3] = 0x574C52;
    float rows[3] = {0};

    for (s32 row = 0; row < 3; row++)
    {
        rows[row] = shifted_position(shifted_position(0.0f, 70.0f * row), 3.3f * row);

        for (s32 column = 0; column < 4; column++)
        {
            u32 index = column + row * 4;
            unkac[index] = new (0) FieldBevelPanel(window_container, 1);
            FieldBevelPanel*& resource = unkac[index];

            switch (column)
            {
            case 0:
                create_coloured_panel(resource, 0xBC, 0x18, &colors, 0.0f, rows[row], 226.0f, 70.0f);
                break;
            case 1:
                create_coloured_panel(resource, 0xBC, 0x18, &colors, 226.0f, rows[row], 264.0f, 35.0f);
                break;
            case 2:
                create_coloured_panel(resource, 0xBC, 0x18, &colors, 226.0f, 35.0f + rows[row], 264.0f, 35.0f);
                break;
            case 3:
                create_coloured_panel(resource, 0xBC, 0x18, &colors, 490.0f, rows[row], 118.0f, 70.0f);
                break;
            }

            LibWidget* child = resource->fill;

            if (child)
            {
                child->draw_alpha = 40.0f;
                child->needs_redraw = 1;
            }
        }
    }

    colors.values[0] = 0x2846AA;
    colors.values[1] = 0x233CA0;
    colors.values[2] = 0x46D7E6;
    colors.values[3] = 0x32C3D2;

    for (s32 row = 0; row < 3; row++)
    {
        unk134[row] = new (0) LibTextWidget;
        unk134[row]->init_resource_rectangle(8.0f, rows[row] - 6.0f, 0.0f, 0.0f, (s32)associated, row + 0x15FD7, 1);
        unk134[row]->set_tint(0x1E8CFF);
        unk134[row]->set_scale(0.75f, 0.75f);
        lib_container_attach_widget(window_container, unk134[row]);
        unk140[row] = new (0) LibTextWidget;
        unk140[row]->init_resource_rectangle(234.0f, rows[row] - 6.0f, 0.0f, 0.0f, (s32)associated, 0x15FA5, 1);
        unk140[row]->set_tint(0x1E8CFF);
        unk140[row]->set_scale(0.75f, 0.75f);
        lib_container_attach_widget(window_container, unk140[row]);
        unk14c[row] = new (0) LibTextWidget;
        unk14c[row]->init_resource_rectangle(234.0f, (35.0f + rows[row]) - 6.0f, 0.0f, 0.0f, (s32)associated, 0x15FA4, 1);
        unk14c[row]->set_tint(0x1E8CFF);
        unk14c[row]->set_scale(0.75f, 0.75f);
        lib_container_attach_widget(window_container, unk14c[row]);
        unk158[row] = new (0) LibTextWidget;
        unk158[row]->init_resource_rectangle(498.0f, rows[row] - 6.0f, 0.0f, 0.0f, (s32)associated, 0x15FA6, 1);
        unk158[row]->set_tint(0x1E8CFF);
        unk158[row]->set_scale(0.75f, 0.75f);
        lib_container_attach_widget(window_container, unk158[row]);
        unk164[row] = new (0) LibNumberWidget;
        lib_numeric_widget_init_rectangle(unk164[row], 0, 0, 0, 486.0f, 28.0f + rows[row], 112.0f, 24.0f);
        unk164[row]->set_horizontal_align(2);
        lib_container_attach_widget(window_container, unk164[row]);
        unk11c[row] = new (0) FieldBevelPanel(window_container, 0);
        create_coloured_panel(unk11c[row], 0, 0, &colors, 228.0f, 17.5f + rows[row], 256.0f, 8.0f);
        LibWidget* child = unk11c[row]->fill;

        if (child)
        {
            child->draw_alpha = 100.0f;
            child->needs_redraw = 1;
        }

        set_bevel_panel_fill_size(unk11c[row], 0.0f, 8.0f);
    }

    colors.values[0] = 0x1EAA32;
    colors.values[1] = 0x19A028;
    colors.values[2] = 0x46D7E6;
    colors.values[3] = 0x32C3D2;

    for (s32 row = 0; row < 3; row++)
    {
        unk128[row] = new (0) FieldBevelPanel(window_container, 0);
        create_coloured_panel(unk128[row], 0, 0, &colors, 228.0f, 17.5f + (35.0f + rows[row]), 0.0f, 8.0f);
        LibWidget* child = unk128[row]->fill;

        if (child)
        {
            child->draw_alpha = 100.0f;
            child->needs_redraw = 1;
        }
    }

    u8 slot;
    void* allocation;
    float y = 4.0f;

    for (s32 index = 0; index < 9; index++)
    {
        u8 code = unka8->assigned_inventor_option_codes[(u16)index];
        FieldResourceRecord* record;

        if (code == 0)
        {
            allocation = field_get_aligned_allocation(g_menu_runtime->unk20, 0);
            record = field_find_resource_record(g_menu_runtime->unk20, 0x20);
            slot = 0;
        }
        else
        {
            slot = (u8)inventor_resource_index(code);
            allocation = field_get_aligned_allocation(g_menu_runtime->unk20, slot);
            record = field_find_resource_record(g_menu_runtime->unk20, 0x51);
            unk109++;
            unk170[index / 3] = 1;
        }

        if (index != 0 && index % 3 == 0)
        {
            y = 4.0f + rows[index / 3];
        }

        ItemCreationOptionResourceDisplay* display = new (0) ItemCreationOptionResourceDisplay;
        display->image_buffer = allocation;
        display->image_slot = slot;
        display->init_image_display(10.0f + 72.0f * (index % 3), y, record);
        display->animation.scale_y = 1.0f;
        display->animation.scale_x = 1.0f;
        display->needs_redraw = 1;
        display->depth_offset = 3;
        lib_container_attach_widget(window_container, display);
        unkdc[index] = display;
    }

    allocation = field_get_aligned_allocation(g_menu_runtime->unk20, 0);

    for (s32 row = 0; row < 3; row++)
    {
        float y1 = 3.0f + rows[row];
        float y2 = shifted_position(y1, 29.0f);

        for (s32 column = 0; column < 4; column++)
        {
            ItemCreationOptionResourceDisplay* display = new (0) ItemCreationOptionResourceDisplay;
            display->image_buffer = allocation;
            display->image_slot = 0;

            switch (column)
            {
            case 0:
                display->init_image_display(4.0f, y1, field_find_resource_record(g_menu_runtime->unk20, 0x53));
                break;
            case 1:
                display->init_image_display(4.0f, y2, field_find_resource_record(g_menu_runtime->unk20, 0x54));
                break;
            case 2:
                display->init_image_display(187.0f, y1, field_find_resource_record(g_menu_runtime->unk20, 0x55));
                break;
            case 3:
                display->init_image_display(187.0f, y2, field_find_resource_record(g_menu_runtime->unk20, 0x56));
                break;
            }

            display->animation.scale_y = 2.0f;
            display->animation.scale_x = 2.0f;
            display->needs_redraw = 1;
            display->depth_offset = 3;
            lib_container_attach_widget(window_container, display);
            unk174[column + row * 4] = display;
        }
    }

    unk10c = new (0) FieldGridSelector;
    unk10c->set_grid_dimensions(1, unk1bc);
    unk10c->set_grid_spacing(0.0f, 73.3f);
    unk10c->layout = 0;
    unk10c->wrap = 1;
    unk10c->position_grid(0, 34.0f, 264.4f);
    func_0036F040(&grids, unk10c);
    set_grid_visible(unk10c, 0);
    func_00356780(this, 0);
    return 1;
}

/**
 * @brief Delete an owned object and clear its pointer.
 * @param resource Nullable owned object pointer.
 */
template <class T>
static inline void release_owned(T*& resource)
{
    if (resource)
    {
        delete resource;
        resource = 0;
    }
}

/** @brief Release the owned rectangles before destroying the Field window base. */
ItemCreationClass186770::~ItemCreationClass186770()
{
    for (s32 index = 0; index < 3; index++)
    {
        if (unk11c[index] != 0)
        {
            release_owned(unk11c[index]);
        }

        if (unk128[index] != 0)
        {
            release_owned(unk128[index]);
        }
    }

    for (s32 index = 0; index < 12; index++)
    {
        if (unkac[index] != 0)
        {
            release_owned(unkac[index]);
        }
    }
}

/**
 * @brief Initialize the resource window and its owned arrays.
 */
ItemCreationClass186770::ItemCreationClass186770()
{
    unka8 = 0;
    unk109 = 0;

    for (s32 index = 0; index < 3; index++)
    {
        unk134[index] = 0;
        unk140[index] = 0;
        unk14c[index] = 0;
        unk158[index] = 0;
        unk164[index] = 0;
        unk170[index] = 0;
        unk11c[index] = 0;
        unk128[index] = 0;
    }

    for (s32 index = 0; index < 12; index++)
    {
        unkac[index] = 0;
        unk174[index] = 0;
    }

    for (s32 index = 0; index < 9; index++)
    {
        unkdc[index] = 0;
        unk100[index] = 0xFF;
    }

    unk10c = 0;
    unk110 = 0;
    unk114 = 0;
    unk118 = 0;
    unk1bc = 0;
}

u8 StartInventingDialog::on_cancel()
{
    AssignedInventorGrid* parent = static_cast<AssignedInventorGrid*>(get_parent_window());

    if (parent != 0)
    {
        choice_selector->set_selection(1);
        yes_label->set_tint(ITEM_CREATION_COLOR_BRIGHT);
        no_label->set_tint(ITEM_CREATION_COLOR_SELECTED);
        selection_marker->set_underline_target(no_label);
        set_visible(0);

        if (parent->unkb4 != 0)
        {
            parent->unkb4->draws_enabled = 1;
        }

        g_menu_runtime->unk10->unk14->set_focus_window(parent);
    }

    line_development_requests[0] = 0;
    line_development_requests[1] = 0;
    line_development_requests[2] = 0;
    return 2;
}

u8 StartInventingDialog::on_confirm()
{
    FieldSelectionWidget* selector = choice_selector;

    if (selector->get_selection() == 0)
    {
        selection_state->func_0036BF30(0, line_development_requests[0]);
        selection_state->func_0036BF30(1, line_development_requests[1]);
        selection_state->func_0036BF30(2, line_development_requests[2]);
        selection_state->requested_window_group = 2;
        switch_music_track(g_field_context_ref->context->sounds, 0x42, 0, 0);
    }
    else
    {
        on_cancel();
    }

    return 1;
}

void StartInventingDialog::on_down_repeat()
{
    if (choice_selector != 0 && !selector_moving(choice_selector) && choice_selector->move_selection(1) != 1)
    {
        u16 selected = choice_selector->get_selection();

        switch (selected)
        {
        case 0:
        {
            yes_label->set_tint(ITEM_CREATION_COLOR_SELECTED);
            no_label->set_tint(ITEM_CREATION_COLOR_BRIGHT);
            selection_marker->set_underline_target(yes_label);
            break;
        }
        case 1:
        {
            yes_label->set_tint(ITEM_CREATION_COLOR_BRIGHT);
            no_label->set_tint(ITEM_CREATION_COLOR_SELECTED);
            selection_marker->set_underline_target(no_label);
            break;
        }
        }
    }
}

void StartInventingDialog::on_up_repeat()
{
    if (choice_selector != 0 && !selector_moving(choice_selector) && choice_selector->move_selection(0) != 1)
    {
        u16 selected = choice_selector->get_selection();

        switch (selected)
        {
        case 0:
        {
            yes_label->set_tint(ITEM_CREATION_COLOR_SELECTED);
            no_label->set_tint(ITEM_CREATION_COLOR_BRIGHT);
            selection_marker->set_underline_target(yes_label);
            break;
        }
        case 1:
        {
            yes_label->set_tint(ITEM_CREATION_COLOR_BRIGHT);
            no_label->set_tint(ITEM_CREATION_COLOR_SELECTED);
            selection_marker->set_underline_target(no_label);
            break;
        }
        }
    }
}

/**
 * @brief Create the option window's frame, resource widgets, and selection grid.
 * @param associated Full resource source word; unused.
 * @return One when the required window state is present, or zero otherwise.
 */
s32 TransferInventorStrip::create_widgets(u32 associated)
{
    if (unka8 == 0)
    {
        return 0;
    }

    if (window_container == 0)
    {
        return 0;
    }

    if (unkc4 == 0)
    {
        return 0;
    }

    for (s32 index = 0; index < 4; index++)
    {
        LibMarker* frame = new (0) LibMarker;

        switch (index)
        {
        case 0:
            lib_marker_init_rectangle(frame, 0.0f, 0.0f, 440.0f, 3.0f);
            break;
        case 1:
            lib_marker_init_rectangle(frame, 0.0f, 80.0f, 440.0f, 3.0f);
            break;
        case 2:
            lib_marker_init_rectangle(frame, 0.0f, 0.0f, 3.0f, 80.0f);
            break;
        case 3:
            lib_marker_init_rectangle(frame, 439.0f, 0.0f, 3.0f, 82.0f);
            break;
        }

        if (unka8 == 1)
        {
            func_420D20(frame, 0x505080);
        }
        else
        {
            func_420D20(frame, 0x808050);
        }

        lib_container_attach_widget(window_container, frame);
    }

    void* allocation = field_get_aligned_allocation(g_menu_runtime->unk20, 0);
    float offset = 0.0f;

    for (s32 index = 0; index < 6; index++)
    {
        offset += 8.0f;
        ItemCreationOptionResourceDisplay* resource = new (0) ItemCreationOptionResourceDisplay;
        FieldResourceRecord* record = field_find_resource_record(g_menu_runtime->unk20, 16);
        resource->image_buffer = allocation;
        resource->image_slot = 0;
        resource->init_image_display(offset + 64.0f * (index % 6), 8.0f, record);
        lib_container_attach_widget(window_container, resource);
        unkac[index] = resource;
    }

    unkc8 = new (0) FieldGridSelector;
    unkc8->set_grid_dimensions(6, 1);
    unkc8->set_grid_spacing(72.0f, 0.0f);
    unkc8->layout = 0;
    unkc8->wrap = 1;
    unkc8->position_grid(0, 36.0f, unka8 == 1 ? 320.0f : 400.0f);
    set_grid_visible(unkc8, 0);
    func_0036F040(&grids, unkc8);

    if (unkc8 != 0)
    {
        set_grid_visible(unkc8, 0);
    }

    return 1;
}

/**
 * @brief Create and attach the result window's display widgets.
 * @param object Result window.
 * @param associated Full resource source word.
 * @return Always one.
 */
s32 func_003501B0(InadequateLineDialog* object, u32 associated)
{
    object->FieldMenuWindow::create_container(associated, 95.0f, 188.0f, 16);
    LibPanel* panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 455.0f, 160.0f, 88.0f);
    lib_container_attach_widget(object->window_container, panel);
    LibTextWidget* heading = new (0) LibTextWidget;
    heading->init_resource_rectangle(36.0f, 12.0f, 0.0f, 0.0f, (s32)associated, 0x1B6C, 1);
    lib_container_attach_widget(object->window_container, heading);
    object->line_label = new (0) LibTextWidget;
    object->line_label->init_resource_rectangle(210.0f, 12.0f, 0.0f, 0.0f, (s32)associated, 0x15FD7, 1);
    lib_container_attach_widget(object->window_container, object->line_label);
    LibTextWidget* subheading = new (0) LibTextWidget;
    subheading->init_resource_rectangle(36.0f, 40.0f, 0.0f, 0.0f, (s32)associated, 0x1B6D, 0);
    lib_container_attach_widget(object->window_container, subheading);
    LibMarker* frame = new (0) LibMarker;
    lib_marker_init_rectangle(frame, 12.0f, 100.0f, 430.0f, 4.0f);
    frame->fill_color = 0x606060;
    frame->needs_redraw = 1;
    lib_container_attach_widget(object->window_container, frame);
    LibTextWidget* footer = new (0) LibTextWidget;
    footer->init_resource_rectangle(340.0f, 110.0f, 0.0f, 0.0f, (s32)associated, 0x1B73, 0);
    footer->set_scale(0.9f, 0.9f);
    lib_container_attach_widget(object->window_container, footer);
    return 1;
}

/**
 * @brief Create the result window display and clear the current selection flag.
 * @param associated Full resource source word.
 * @return Always one.
 */
s32 DevelopmentCompleteDialog::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 100.0f, 196.0f, 16);
    LibPanel* panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 430.0f, 160.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    LibTextWidget* heading = new (0) LibTextWidget;
    heading->init_resource_rectangle(36.0f, 12.0f, 0.0f, 0.0f, (s32)associated, 0x1B6C, 1);
    lib_container_attach_widget(window_container, heading);
    LibTextWidget* subheading = new (0) LibTextWidget;
    subheading->init_resource_rectangle(36.0f, 45.0f, 0.0f, 0.0f, (s32)associated, 0x1B88, 0);
    lib_container_attach_widget(window_container, subheading);
    LibMarker* frame = new (0) LibMarker;
    lib_marker_init_rectangle(frame, 12.0f, 110.0f, 408.0f, 4.0f);
    frame->fill_color = 0x606060;
    frame->needs_redraw = 1;
    lib_container_attach_widget(window_container, frame);
    LibTextWidget* footer = new (0) LibTextWidget;
    footer->init_resource_rectangle(320.0f, 120.0f, 0.0f, 0.0f, (s32)associated, 0x15FC3, 0);
    footer->set_scale(0.9f, 0.9f);
    lib_container_attach_widget(window_container, footer);
    static_cast<ItemCreationSelectedDisplayState*>(g_menu_runtime->unk10->unk14)->development_processing_enabled = 0;
    return 1;
}

/**
 * @brief Create and attach the result prompt display.
 * @param associated Full resource source word.
 * @return Always one.
 */
s32 LineFailureDialog::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 85.0f, 196.0f, 16);
    LibPanel* panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 470.0f, 160.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    LibTextWidget* heading = new (0) LibTextWidget;
    heading->init_resource_rectangle(36.0f, 12.0f, 0.0f, 0.0f, (s32)associated, 0x1B6C, 1);
    lib_container_attach_widget(window_container, heading);
    ItemCreationSelectedDisplayState* state = static_cast<ItemCreationSelectedDisplayState*>(g_menu_runtime->unk10->unk14);
    line_label = new (0) LibTextWidget;
    line_label->init_resource_rectangle(210.0f, 12.0f, 0.0f, 0.0f, (s32)associated, 0x15FD7 + state->dialog_line_index, 1);
    lib_container_attach_widget(window_container, line_label);
    LibTextWidget* subheading = new (0) LibTextWidget;
    subheading->init_resource_rectangle(36.0f, 40.0f, 0.0f, 0.0f, (s32)associated, 0x15FCE, 0);
    lib_container_attach_widget(window_container, subheading);
    LibMarker* frame = new (0) LibMarker;
    lib_marker_init_rectangle(frame, 12.0f, 100.0f, 448.0f, 4.0f);
    frame->fill_color = 0x606060;
    frame->needs_redraw = 1;
    lib_container_attach_widget(window_container, frame);
    LibTextWidget* footer = new (0) LibTextWidget;
    footer->init_resource_rectangle(360.0f, 115.0f, 0.0f, 0.0f, (s32)associated, 0x15FC3, 0);
    footer->set_scale(0.9f, 0.9f);
    lib_container_attach_widget(window_container, footer);
    return 1;
}

/**
 * @brief Create and attach the result prompt display.
 * @param associated Full resource source word.
 * @return Always one.
 */
s32 InventionSuccessDialog::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 112.0f, 196.0f, 16);
    LibPanel* panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 416.0f, 140.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    LibTextWidget* heading = new (0) LibTextWidget;
    heading->init_resource_rectangle(36.0f, 12.0f, 0.0f, 0.0f, (s32)associated, 0x15FC1, 1);
    lib_container_attach_widget(window_container, heading);
    ItemCreationSelectedDisplayState* state = static_cast<ItemCreationSelectedDisplayState*>(g_menu_runtime->unk10->unk14);
    line_label = new (0) LibTextWidget;
    line_label->init_resource_rectangle(210.0f, 12.0f, 0.0f, 0.0f, (s32)associated, 0x15FD7 + state->dialog_line_index, 1);
    lib_container_attach_widget(window_container, line_label);
    LibTextWidget* subheading = new (0) LibTextWidget;
    subheading->init_resource_rectangle(36.0f, 45.0f, 0.0f, 0.0f, (s32)associated, 0x15FC2, 0);
    lib_container_attach_widget(window_container, subheading);
    LibMarker* frame = new (0) LibMarker;
    lib_marker_init_rectangle(frame, 12.0f, 75.0f, 394.0f, 4.0f);
    frame->fill_color = 0x606060;
    frame->needs_redraw = 1;
    lib_container_attach_widget(window_container, frame);
    LibTextWidget* footer = new (0) LibTextWidget;
    footer->init_resource_rectangle(320.0f, 95.0f, 0.0f, 0.0f, (s32)associated, 0x15FC3, 0);
    footer->set_scale(0.9f, 0.9f);
    lib_container_attach_widget(window_container, footer);
    return 1;
}

#include "sdk/main/libc_guess_0013A4C0.h"

/** Partial controls containing the mode-list activation flag. */
struct ItemCreationControlState
{
    u8 unk00[0x9A];
    u8 unk9a;
};

/**
 * @brief Read the stored Fol after validating its checksum.
 * @param record Checked resident record containing the encoded amount.
 * @return Decoded Fol, or zero when the checksum is invalid.
 */
static inline u32 checked_fol(ResidentCheckedRecord* record)
{
    const u8* end = (const u8*)&record->checksum;
    u16 checksum = record->checksum;
    u32 value;

    if (checksum != lib_compute_checksum(record->checksum_seed, ((u8*)record + 0x26),
        end - ((const u8*)record + 0x26)))
    {
        value = 0;
    }
    else
    {
        value = record->encoded_fol ^ 0x7CE3C7F7;
    }

    return value;
}

/** String record with its text beginning at field 0x20. */
struct ItemCreationStringRecord
{
    u8 unk00[0x20];
    char unk20;
    u8 unk21[0xF3];
};

// These external interfaces are scoped here because their owning code is in other overlays.
    extern ResidentSound* g_sound;
    extern ItemCreationCategoryDefinition* D_001B64F0;
    extern const char D_0036F738[];

    /**
     * @brief Select the mode display state.
     * @param object Mode window.
     * @param mode Display mode.
     */
    void func_0035D7C0(PlanItemGroupWindow* object, u8 mode);

    /**
     * @brief Update the Field list count, selected index, and display bounds.
     * @param object List parameter and callback receiver.
     * @param count List entry count.
     * @param index Selected entry index.
     * @param row Visible row index.
     */

    /**
     * @brief Update the active Field list.
     * @param object List window receiver.
     */

    /**
     * @brief Update the Field list parameters.
     * @param object List parameter receiver.
     * @return Input result; unused here.
     */
    u16 poll_list_choice(FieldMenuListState* object);

    /**
     * @brief Update the list display marker.
     * @param object List window receiver.
     * @param display Selected display, or null.
     * @param color Packed marker color.
     */

    /**
     * @brief Return the text widget bounds.
     * @param object Text widget.
     * @return Stored bounds.
     */

    /**
     * @brief Refresh the panel grid selection and selected entry.
     * @param object Panel selection window.
     */
    void func_00365F20(WorkshopExpansionWindow* object);

    /**
     * @brief Reset the grid indices and update its position.
     * @param object Grid receiver.
     */
    void reset_grid_selection(FieldGridSelector* object);

/**
 * @brief Set the transform position.
 * @param object Drawing transform.
 * @param x Horizontal coordinate.
 * @param y Vertical coordinate.
 */
void func_44B190(LibCallbackTransform* object, float x, float y);

/**
 * @brief Set the widget height and refresh its rectangle.
 * @param widget Drawing widget.
 * @param height Rectangle height.
 */
static inline void set_height(LibWidget* widget, float height)
{
    widget->rect.height = height;
    widget->needs_redraw = 1;
}

/**
 * @brief Convert an inventor option code to a team portrait resource index.
 * @param inventor_option_code Inventor option code; zero denotes an empty slot.
 * @return Zero for an empty slot, or the option code minus eleven.
 */
static inline u32 team_inventor_resource_index(u16 inventor_option_code);

/**
 * @brief Set the panel size and mark its rectangle for refresh.
 * @param panel Panel widget.
 * @param width Rectangle width.
 * @param height Rectangle height.
 */
static inline void set_panel_size(LibPanel* panel, float width, float height);

/**
 * @brief Convert an inventor option code to a team portrait resource index.
 * @param inventor_option_code Inventor option code; zero denotes an empty slot.
 * @return Zero for an empty slot, or the option code minus eleven.
 */
static inline u32 team_inventor_resource_index(u16 inventor_option_code)
{
    if (inventor_option_code == 0)
    {
        return 0;
    }

    return inventor_option_code - 11;
}

/**
 * @brief Find the runtime inventor record after narrowing its index to a byte.
 * @param value One-based inventor record index to narrow.
 * @return Selected inventor record, or null when the narrowed index is outside one through thirty-eight.
 */
static inline ItemCreationInventorRecord* detail_record(s32 value)
{
    return runtime_inventor_record(g_game_state, static_cast<u8>(value));
}

/**
 * @brief Read an inventor's normalized placement code from the selected state's option table.
 * @param state Selected state whose option table may be null.
 * @param inventor_option_code Inventor option code selecting the table entry.
 * @return Placement code from one through thirteen, or zero otherwise.
 */
static inline u16 selected_inventor_location_code(ItemCreationSelectedDisplayState* state, u8 inventor_option_code)
{
    if (state->unk40 == 0)
    {
        return 0;
    }

    u16 code = state->unk40->variables[inventor_option_code];

    switch (code)
    {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        break;
    default:
        code = 0;
        break;
    }

    return code;
}

/**
 * @brief Find the first inventor whose placement code is one.
 * @param state Selected state, or null.
 * @return Inventor ID, or zero when there is no state or no such inventor.
 */
static inline u16 first_placed_inventor(ItemCreationSelectedDisplayState* state)
{
    if (state == 0)
    {
        return 0;
    }

    u16 inventor_id = 0;

    for (s32 inventor_option_code = 32; inventor_option_code <= 59; inventor_option_code++)
    {
        if (selected_inventor_location_code(state, (u8)inventor_option_code) == 1)
        {
            inventor_id = inventor_id_from_option_code(inventor_option_code);
            break;
        }
    }

    return inventor_id;
}

/**
 * @brief Read an inventor's talent for a one-based creation skill.
 * @param record Inventor record.
 * @param skill Creation skill from one through nine.
 * @return Talent value, or zero for an out-of-range or unassigned skill.
 */
static inline u8 inventor_skill_talent(ItemCreationInventorRecord* record, u8 skill)
{
    u8 talent = 0;

    if (skill_code_in_range(skill))
    {
        u8 inventor_id = record->inventor_id;

        if (is_party_inventor(inventor_id))
        {
            talent = party_talent_record(inventor_id - 29)->talents[skill - 1];
        }
        else
        {
            const ItemCreationInventorTalent* entry = inventor_talent_record(inventor_id - 1);

            if (skill == entry->skill)
            {
                talent = entry->talent;
            }
        }
    }

    return talent;
}

#pragma push
#pragma opt_strength_reduction off
/**
 * @brief Build the inventor detail window for the first placed inventor.
 * @param associated Associated source passed to the Field setup and the labels.
 * @return One.
 */
s32 PendingInventorSummary::create_widgets(u32 associated)
{
    unkb8 = first_placed_inventor(unka8);
    FieldMenuWindow::create_container(associated, 16.0f, 384.0f, 17);

    for (s32 index = 0; index < 4; index++)
    {
        LibMarker* frame = new (0) LibMarker;

        switch (index)
        {
        case 0:
            lib_marker_init_rectangle(frame, 0.0f, 0.0f, 440.0f, 3.0f);
            break;
        case 1:
            lib_marker_init_rectangle(frame, 0.0f, 80.0f, 440.0f, 3.0f);
            break;
        case 2:
            lib_marker_init_rectangle(frame, 0.0f, 0.0f, 3.0f, 80.0f);
            break;
        case 3:
            lib_marker_init_rectangle(frame, 439.0f, 0.0f, 3.0f, 82.0f);
            break;
        }

        func_420D20(frame, 0x505080);
        lib_container_attach_widget(window_container, frame);
    }

    void* allocation = field_get_aligned_allocation(g_menu_runtime->unk20, (u8)(unkb8 + 20));
    ItemCreationOptionResourceDisplay* display = new (0) ItemCreationOptionResourceDisplay;
    FieldResourceRecord* resource_record = field_find_resource_record(g_menu_runtime->unk20, 0x51);
    display->image_buffer = allocation;
    display->image_slot = 0;
    display->animation.scale_y = 1.0f;
    display->animation.scale_x = 1.0f;
    display->needs_redraw = 1;
    display->init_image_display(8.0f, 9.0f, resource_record);
    lib_container_attach_widget(window_container, display);
    unkb0 = new (0) LibTextWidget;
    unkb0->init_resource_rectangle(78.0f, 9.0f, 0.0f, 0.0f, (s32)associated, unkb8 + 0x3584, 0);
    lib_container_attach_widget(window_container, unkb0);
    unkb4 = new (0) LibTextWidget;
    unkb4->init_resource_rectangle(78.0f, 48.0f, 0.0f, 0.0f, (s32)associated, unkb8 + 0x35E8, 0);
    set_text_spacing(unkb4, -1.0f);
    lib_container_attach_widget(window_container, unkb4);
    u16 skill = 0;
    ItemCreationInventorRecord* record = detail_record(unkb8);

    if (record != 0)
    {
        u16 skills = inventor_skill_mask(record->inventor_id);

        if (skills & 1) { skill = 0; }

        if (skills & 2) { skill = 1; }

        if (skills & 4) { skill = 2; }

        if (skills & 8) { skill = 3; }

        if (skills & 0x10) { skill = 4; }

        if (skills & 0x20) { skill = 5; }

        if (skills & 0x40) { skill = 6; }

        if (skills & 0x80) { skill = 7; }

        unkbc = new (0) LibTextWidget;
        u16 selected = skill;
        unkbc->init_resource_rectangle(308.0f, 9.0f, 0.0f, 0.0f, (s32)associated, selected + 0x3458, 0);
        lib_container_attach_widget(window_container, unkbc);
        u16 talent = inventor_skill_talent(record, selected + 1);
        unkc0 = new (0) LibNumberWidget;
        lib_numeric_widget_init_rectangle(unkc0, (u16)talent, 0, 0, 408.0f, 9.0f, 24.0f, 24.0f);
        lib_container_attach_widget(window_container, unkc0);
    }

    return 1;
}
#pragma pop

/**
 * @brief Refresh one inventor skill label and numeric talent.
 * @param object Inventor information window.
 * @param record Selected inventor record.
 * @param index Creation-skill index from zero through seven.
 */
static inline void refresh_inventor_skill(InventorInformationWindow* object, ItemCreationInventorRecord* record, s32 index)
{
    if (object->skill_mask & (1 << index))
    {
        if (index != 0)
        {
            object->skill_labels[index]->enabled = 1;
        }

        u8 talent = inventor_talent(record->inventor_id, index);
        LibNumberWidget* value_widget = object->talent_displays[index];
        set_talent_value(value_widget, talent);
        object->talent_displays[index]->enabled = 1;
        object->skill_labels[index]->set_tint(0x808080);
        object->talent_displays[index]->set_tint(0x808080);
    }
    else
    {
        object->skill_labels[index]->set_tint(0x505050);
    }
}

s32 StartInventingDialog::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 40.0f, 88.0f, 15);
    LibPanel* panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 396.0f, 132.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    LibTextWidget* heading = new (0) LibTextWidget;
    heading->init_resource_rectangle(0.0f, 16.0f, 396.0f, 24.0f, (s32)associated, 0x1B72, 0);
    heading->set_vertical_align(1);
    heading->set_horizontal_align(1);
    lib_container_attach_widget(window_container, heading);
    yes_label = new (0) LibTextWidget;
    no_label = new (0) LibTextWidget;
    yes_label->init_resource_rectangle(168.0f, 56.0f, 396.0f, 24.0f, (s32)associated, 0x15FCC, 0);
    no_label->init_resource_rectangle(168.0f, 86.0f, 396.0f, 24.0f, (s32)associated, 0x15FCD, 0);
    yes_label->set_vertical_align(1);
    yes_label->set_horizontal_align(0);
    no_label->set_vertical_align(1);
    no_label->set_horizontal_align(0);
    lib_container_attach_widget(window_container, yes_label);
    lib_container_attach_widget(window_container, no_label);
    choice_selector = new (0) FieldSelectionWidget;
    choice_selector->setup_selection_grid(1, 2, 1, 1, 1, 168.0f, 68.0f, 0.0f, 30.0f);
    lib_container_attach_widget(window_container, choice_selector);
    selection_marker = new (0) FieldTextUnderline;
    selection_marker->init_text_underline(no_label, 0x288080);
    lib_container_attach_widget(window_container, selection_marker);
    yes_label->set_tint(0x808080);
    no_label->set_tint(0x288080);
    selection_marker->set_underline_target(no_label);
    return 1;
}

StartInventingDialog::~StartInventingDialog()
{
}

void InventorInformationWindow::func_00358850()
{
    if (inventor_option_code == 0)
    {
        portrait_display->enabled = 0;
        name_text_display->enabled = 0;
        name_message_display->enabled = 0;

        for (s32 index = 0; index < 8; index++)
        {
            skill_labels[index]->enabled = 0;
            talent_displays[index]->enabled = 0;
        }

        return;
    }

    FieldRecordSelection* selection = selection_state->record_selection;
    u32 resource = (u8)inventor_resource_index(inventor_option_code);
    void* allocation = field_get_aligned_allocation(g_menu_runtime->unk20, resource);
    FieldResourceRecord* source = field_find_resource_record(g_menu_runtime->unk20, 81);
    portrait_display->replace_image(allocation, source, resource);
    portrait_display->enabled = 1;

    if ((u8)resource > 59)
    {
        s8 index = find_record_by_byte(selection, inventor_option_code - 59);
        ItemCreationStringRecord* strings = static_cast<ItemCreationStringRecord*>(selection->equipment);
        LibStringLabel* display = name_text_display;
        display->text = &strings[index].unk20;
        display->needs_redraw = 1;
        name_text_display->enabled = 1;
        name_message_display->enabled = 0;
    }
    else
    {
        name_text_display->enabled = 0;
        s32 index = option_list_index(inventor_option_code);
        lib_text_set_resource(name_message_display, get_resource_slot(), index + 0x3584, 1);
        name_message_display->enabled = 1;
    }

    for (s32 index = 0; index < 8; index++)
    {
        skill_labels[index]->enabled = 1;
        talent_displays[index]->enabled = 0;
    }

    ItemCreationInventorRecord* record = detail_record(option_list_index(inventor_option_code));

    if (record != 0)
    {
        refresh_inventor_skill(this, record, 0);
        refresh_inventor_skill(this, record, 1);
        refresh_inventor_skill(this, record, 2);
        refresh_inventor_skill(this, record, 3);
        refresh_inventor_skill(this, record, 4);
        refresh_inventor_skill(this, record, 5);
        refresh_inventor_skill(this, record, 6);
        refresh_inventor_skill(this, record, 7);
    }
}

s32 InventorInformationWindow::create_widgets(u32 associated)
{
    if (selection_state == 0)
    {
        return 0;
    }

    FieldMenuWindow::create_container(associated, 252.0f, 260.0f, 15);
    LibPanel* panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 372.0f, 196.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    LibTextWidget* heading = new (0) LibTextWidget;
    heading->init_resource_rectangle(134.0f, 8.0f, 0.0f, 0.0f, (s32)associated, 0x15FA3, 0);
    heading->set_scale(0.9f, 0.9f);
    lib_container_attach_widget(window_container, heading);
    void* allocation = field_get_aligned_allocation(g_menu_runtime->unk20, 49);
    FieldResourceRecord* record = field_find_resource_record(g_menu_runtime->unk20, 81);
    portrait_display = new (0) ItemCreationOptionResourceDisplay;
    portrait_display->image_buffer = allocation;
    portrait_display->image_slot = 49;
    portrait_display->init_image_display(22.0f, 18.0f, record);
    ItemCreationOptionResourceDisplay* resource = portrait_display;
    resource->animation.scale_y = 1.0f;
    resource->animation.scale_x = 1.0f;
    resource->needs_redraw = 1;
    lib_container_attach_widget(window_container, portrait_display);
    portrait_display->enabled = 0;
    name_text_display = new (0) LibStringLabel;
    name_text_display->init_text_rectangle(96.0f, 42.0f, 0.0f, 0.0f, D_0036F738, 1);
    lib_container_attach_widget(window_container, name_text_display);
    name_text_display->enabled = 0;
    name_message_display = new (0) LibTextWidget;
    name_message_display->init_resource_rectangle(96.0f, 42.0f, 0.0f, 0.0f, (s32)associated, 0x3584, 1);
    lib_container_attach_widget(window_container, name_message_display);
    name_message_display->enabled = 0;

    for (s32 index = 0; index < 8; index++)
    {
        skill_labels[index] = new (0) LibTextWidget;
        talent_displays[index] = new (0) LibNumberWidget;
        float y = 88.0f + 36.0f * (index / 3);
        float x = 22.0f + 122.0f * (index % 3);
        skill_labels[index]->init_resource_rectangle(x, y, 0.0f, 0.0f, (s32)associated, ITEM_CREATION_SKILL_LABEL_BASE + index, 1);
        talent_displays[index]->init_numeric_resource_rectangle(x + 62.0f, y, 28.0f, 24.0f, 99, 0, 0);
        lib_container_attach_widget(window_container, skill_labels[index]);
        lib_container_attach_widget(window_container, talent_displays[index]);
        skill_labels[index]->enabled = 0;
        talent_displays[index]->enabled = 0;
    }

    LibTextWidget* footer = new (0) LibTextWidget;
    footer->init_resource_rectangle(278.0f, 161.0f, 0.0f, 0.0f, (s32)associated, 0x32F2, 0);
    footer->set_scale(0.9f, 0.9f);
    lib_container_attach_widget(window_container, footer);
    return 1;
}

InventorInformationWindow::~InventorInformationWindow()
{
}

InventorInformationWindow::InventorInformationWindow()
{
    selection_state = 0;
    portrait_display = 0;
    name_text_display = 0;
    name_message_display = 0;

    for (s32 i = 0; i < 9; i++)
    {
        skill_labels[i] = 0;
        talent_displays[i] = 0;
    }

    toggle_state = 0;
    inventor_option_code = 0;
    skill_mask = 0;
}

static inline void set_panel_size(LibPanel* panel, float width, float height)
{
    panel->rect.width = width;
    set_height(panel, height);
}

void ItemCreationControlHelp::func_003598E0(u16 mode, u32 unused)
{
    primary_control_label->visible = 0;
    primary_action_label->visible = 0;
    unkb8->visible = 0;
    unkb4->visible = 0;
    unkc0->visible = 0;
    unkbc->visible = 0;
    unkc8->visible = 0;
    unkc4->visible = 0;
    unkcc->visible = 0;
    unkd0->visible = 0;
    unkd4->visible = 0;
    unkd8->visible = 0;

    switch (mode)
    {
    case 1:
        break;
    case 2:
        set_panel_size(panel, panel_width, unke0);
        lib_text_set_resource(primary_control_label, get_resource_slot(), 0x32D9, 0);
        lib_text_set_resource(primary_action_label, get_resource_slot(), 0x32DE, 0);
        lib_text_set_resource(unkb8, get_resource_slot(), 0x32DA, 0);
        lib_text_set_resource(unkb4, get_resource_slot(), 0x32DF, 0);
        lib_text_set_resource(unkc0, get_resource_slot(), 0x32DB, 0);
        lib_text_set_resource(unkbc, get_resource_slot(), 0x32E0, 0);
        lib_text_set_resource(unkc8, get_resource_slot(), 0x32DC, 0);
        lib_text_set_resource(unkc4, get_resource_slot(), 0x32E1, 0);
        primary_control_label->visible = 1;
        primary_action_label->visible = 1;
        unkb8->visible = 1;
        unkb4->visible = 1;
        unkc0->visible = 1;
        unkbc->visible = 1;
        unkc8->visible = 1;
        unkc4->visible = 1;
        unkcc->visible = 1;
        unkd0->visible = 1;
        break;
    case 3:
    case 4:
        set_panel_size(panel, panel_width, unke4);
        lib_text_set_resource(primary_control_label, get_resource_slot(), 0x32D9, 0);
        lib_text_set_resource(primary_action_label, get_resource_slot(), 0x15FC5, 0);
        lib_text_set_resource(unkb8, get_resource_slot(), 0x32DB, 0);
        lib_text_set_resource(unkb4, get_resource_slot(), 0x15FA9, 0);
        lib_text_set_resource(unkc0, get_resource_slot(), 0x32DA, 0);
        lib_text_set_resource(unkbc, get_resource_slot(), 0x15FAB, 0);
        primary_control_label->visible = 1;
        primary_action_label->visible = 1;
        unkb8->visible = 1;
        unkb4->visible = 1;
        unkc0->visible = 1;
        unkbc->visible = 1;
        unkd4->visible = 1;
        unkd8->visible = 1;
        break;
    }
}

void ItemCreationControlHelp::update()
{
    if (this->unkd0 != 0)
    {
        LibNumberWidget* display;
        u32 value = checked_fol(g_field_context_ref->settings_record);
        display = this->unkd0;
        display->numeric_value = value;
        display->needs_redraw = 1;
    }

    if (this->unkd8 != 0)
    {
        LibNumberWidget* display;
        u32 value = checked_fol(g_field_context_ref->settings_record);
        display = this->unkd8;
        display->numeric_value = value;
        display->needs_redraw = 1;
    }
}

s32 ItemCreationControlHelp::create_widgets(u32 associated)
{
    panel_width = 168.0f;
    unke0 = 160.0f;
    unke4 = 176.0f;
    FieldMenuWindow::create_placed_container(associated, 0, 9, 1800, 460.0f, 72.0f, 0.0f);
    panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, panel_width, unke0, 88.0f);
    lib_container_attach_widget(window_container, panel);
    primary_control_label = new (0) LibTextWidget;
    primary_action_label = new (0) LibTextWidget;
    unkb8 = new (0) LibTextWidget;
    unkb4 = new (0) LibTextWidget;
    unkc0 = new (0) LibTextWidget;
    unkbc = new (0) LibTextWidget;
    unkc8 = new (0) LibTextWidget;
    unkc4 = new (0) LibTextWidget;
    unkcc = new (0) ItemCreationOptionResourceDisplay;
    unkd0 = new (0) LibNumberWidget;
    unkd4 = new (0) ItemCreationOptionResourceDisplay;
    unkd8 = new (0) LibNumberWidget;
    primary_control_label->init_resource_rectangle(8.0f, 6.0f, 0.0f, 0.0f, (s32)associated, 0x32D9, 0);
    primary_action_label->init_resource_rectangle(40.0f, 10.0f, 0.0f, 0.0f, (s32)associated, 0x32DE, 0);
    unkb8->init_resource_rectangle(8.0f, 34.0f, 0.0f, 0.0f, (s32)associated, 0x32DA, 0);
    unkb4->init_resource_rectangle(40.0f, 40.0f, 0.0f, 0.0f, (s32)associated, 0x32DF, 0);
    unkc0->init_resource_rectangle(8.0f, 62.0f, 0.0f, 0.0f, (s32)associated, 0x32DB, 0);
    unkbc->init_resource_rectangle(40.0f, 68.0f, 0.0f, 0.0f, (s32)associated, 0x32E0, 0);
    unkc8->init_resource_rectangle(8.0f, 90.0f, 0.0f, 0.0f, (s32)associated, 0x32DC, 0);
    unkc4->init_resource_rectangle(40.0f, 94.0f, 0.0f, 0.0f, (s32)associated, 0x32E1, 0);
    void* data = field_get_aligned_allocation(g_menu_runtime->unk20, 0);
    unkcc->image_buffer = data;
    unkcc->image_slot = 0;
    unkcc->init_image_display(5.0f, 126.0f, field_find_resource_record(g_menu_runtime->unk20, 25));

    {
        u32 value = checked_fol(g_field_context_ref->settings_record);
        unkd0->init_numeric_resource_rectangle(32.0f, 126.0f, 126.0f, 24.0f, value, (s32)associated, 0);
        unkd0->set_tint(0x288080);
    }

    unkd4->image_buffer = data;
    unkd4->image_slot = 0;
    unkd4->init_image_display(5.0f, 140.0f, field_find_resource_record(g_menu_runtime->unk20, 25));

    {
        u32 value = checked_fol(g_field_context_ref->settings_record);
        unkd8->init_numeric_resource_rectangle(32.0f, 140.0f, 126.0f, 24.0f, value, (s32)associated, 0);
        unkd8->set_tint(0x288080);
    }

    lib_container_attach_widget(window_container, primary_action_label);
    lib_container_attach_widget(window_container, primary_control_label);
    lib_container_attach_widget(window_container, unkb4);
    lib_container_attach_widget(window_container, unkb8);
    lib_container_attach_widget(window_container, unkbc);
    lib_container_attach_widget(window_container, unkc0);
    lib_container_attach_widget(window_container, unkc4);
    lib_container_attach_widget(window_container, unkc8);
    lib_container_attach_widget(window_container, unkcc);
    lib_container_attach_widget(window_container, unkd0);
    lib_container_attach_widget(window_container, unkd4);
    lib_container_attach_widget(window_container, unkd8);
    return 1;
}

ItemCreationControlHelp::~ItemCreationControlHelp()
{
}

ItemCreationControlHelp::ItemCreationControlHelp()
{
    panel = 0;
    primary_action_label = 0;
    primary_control_label = 0;
    unkb4 = 0;
    unkb8 = 0;
    unkbc = 0;
    unkc0 = 0;
    unkc4 = 0;
    unkc8 = 0;
    unkcc = 0;
    unkd0 = 0;
    unkd4 = 0;
    unkd8 = 0;
    panel_width = 0;
    unke0 = 0;
    unke4 = 0;
}

void InventoryItemInstanceList::set_list_visible(u32 value, u32 alternate)
{
    s32 index;
    LibWidget* nested;

    for (index = 0; index < 6; index++)
    {
        unk138[index]->visible = value;
        unk150[index]->visible = value;
    }

    nested = unk18c;

    if (nested != 0)
    {
        nested->visible = 1;
    }

    nested = FieldMenuListState::list_cursor;

    if (nested != 0)
    {
        nested->visible = alternate;

        if (alternate != 0)
        {
            LibMovingWidget* marker = static_cast<LibMovingWidget*>(FieldMenuListState::list_cursor);
            marker->LibMovementState::alpha = 128.0f;
            marker->needs_redraw = 1;
        }
        else
        {
            LibMovingWidget* marker = static_cast<LibMovingWidget*>(FieldMenuListState::list_cursor);
            marker->LibMovementState::alpha = 64.0f;
            marker->needs_redraw = 1;
        }
    }

    nested = FieldMenuListState::scroll_indicator;

    if (nested != 0)
    {
        nested->visible = alternate;
    }
}

u8 InventoryItemInstanceList::on_triangle()
{
    ItemCreationAllocationRecord* records[99];
    ItemCreationSelectedDisplayState* state =
        static_cast<ItemCreationSelectedDisplayState*>(g_menu_runtime->unk10->unk14);

    if (item_group_index == 7)
    {
        return 0;
    }

    if (preview_mode != 0)
    {
        if (state->resource_window != 0)
        {
            state->resource_window->cancel_request();
            state->resource_window_release_pending = 1;
        }

        state->pending_secondary_resource_key = 0;
        state->pending_resource_key = 0;
        state->inventor_resource_countdown = 0;
        preview_mode = 0;
        preview_switch_label->visible = 1;
        lib_text_set_resource(preview_switch_label, state->get_resource_slot(), 0x1B75, 0);
        LibTextWidget* display = action_controls_label;
        display->rect.x = 428.0f;
        display->rect.y = 330.0f;
        display->needs_redraw = 1;
        lib_text_set_resource(action_controls_label, state->get_resource_slot(), 0x1B76, 0);
        resident_sound_play(g_sound, 2, 0, 0, 127, 64, 0);
    }
    else
    {
        s32 count = lib_collect_unequipped_allocations(g_game_state->records, records, (u16)item_type_id);
        s32 selected = selected_index;

        if (count != 0 && selected >= 0)
        {
            s32 message = (u16)D_001B64F0[allocation_value(records[selected])].model_index + 0x88;

            if (state->resource_window != 0)
            {
                state->resource_window->cancel_request();
                state->resource_window_release_pending = 1;
            }

            state->pending_resource_key = message;
            state->pending_secondary_resource_key = 0;
            preview_mode = 1;
            preview_switch_label->visible = 0;
            lib_text_set_resource(preview_switch_label, state->get_resource_slot(), 0x1B75, 0);
            LibTextWidget* display = action_controls_label;
            display->rect.x = 405.0f;
            display->rect.y = 337.0f;
            display->needs_redraw = 1;
            lib_text_set_resource(action_controls_label, state->get_resource_slot(), 0x1B77, 0);
            resident_sound_play(g_sound, 1, 0, 0, 127, 64, 0);
        }
    }

    return 0;
}

/**
 * @brief Close the inventory item list and clear its pending resource preview.
 * @param state Current selection state.
 * @param window Inventory item list to close.
 */
static inline void close_inventory_item_list(ItemCreationSelectedDisplayState* state, InventoryItemInstanceList* window)
{
    state->remove_child(window);

    if (state->resource_window != 0)
    {
        state->resource_window->cancel_request();
        state->resource_window_release_pending = 1;
    }

    state->pending_secondary_resource_key = 0;
    state->pending_resource_key = 0;
    state->inventor_resource_countdown = 0;
}

u8 InventoryItemInstanceList::on_cancel()
{
    ItemCreationSelectedDisplayState* state =
        static_cast<ItemCreationSelectedDisplayState*>(g_menu_runtime->unk10->unk14);

    if (preview_mode != 0)
    {
        if (state->resource_window != 0)
        {
            state->resource_window->cancel_request();
            state->resource_window_release_pending = 1;
        }

        state->pending_secondary_resource_key = 0;
        state->pending_resource_key = 0;
        state->inventor_resource_countdown = 0;
        preview_mode = 0;
        preview_switch_label->visible = 1;
        lib_text_set_resource(preview_switch_label, state->get_resource_slot(), 0x1B75, 0);
        LibTextWidget* display = action_controls_label;
        display->rect.x = 428.0f;
        display->rect.y = 330.0f;
        display->needs_redraw = 1;
        lib_text_set_resource(action_controls_label, state->get_resource_slot(), 0x1B76, 0);
        return 2;
    }
    else
    {
        close_inventory_item_list(state, this);
        FieldMenuListWindow* parent = static_cast<FieldMenuListWindow*>(get_parent_window());
        parent->set_list_visible(1, 1);
        g_menu_runtime->unk10->unk14->set_focus_window(parent);
        return 2;
    }
}

/**
 * @brief Apply the selected category record and restore its parent display.
 * @return Zero while preview is active, three for an unavailable selection, or one for a valid selection.
 */
u8 InventoryItemInstanceList::on_confirm()
{
    ItemCreationAllocationRecord* records[99];

    if (preview_mode != 0)
    {
        return 0;
    }

    ItemCreationSelectedDisplayState* active = static_cast<ItemCreationSelectedDisplayState*>(g_menu_runtime->unk10->unk14);
    s32 count = lib_collect_unequipped_allocations(g_game_state->records, records, (u16)item_type_id);
    s32 selected = FieldMenuListState::selected_index;

    if (count == 0 || selected < 0)
    {
        return 3;
    }

    if ((u64)unk138[FieldMenuListState::cursor_cell]->tint == 0x505050U)
    {
        return 3;
    }

    ItemCreationAllocationRecord* record = records[selected];

    if (func_0035B310(this, record))
    {
        return 3;
    }

    s16 identifier = lib_allocation_get_identifier(record);
    AssignedInventorGrid* parent = selection_state->assigned_inventor_grid;
    u8 group;
    PlanItemGroupWindow* mode = selection_state->plan_item_group_window;
    group = parent->unk1f0;

    if (mode != 0)
    {
        if (mode->unk14c == 0)
        {
            close_inventory_item_list(active, this);
            func_0035E150(mode, identifier, -1, 0);
            func_0035D7C0(mode, 1);
            g_menu_runtime->unk10->unk14->set_focus_window(mode);
            selection_state->line_item_ids[(u8)group][0] = identifier;
        }
        else if (mode->unk14c == 1)
        {
            close_inventory_item_list(active, this);
            ItemCreationSelectedDisplayState* state = selection_state;

            if (state->plan_item_group_window != 0)
            {
                state->plan_item_group_window->set_visible(0);
            }

            if (state->inventory_item_type_list != 0)
            {
                state->inventory_item_type_list->set_visible(0);
            }

            selection_state->line_skill_ids[(u8)group] = 8;
            set_line_plan_mode(selection_state, (u8)group, 3);
            selection_state->line_item_ids[(u8)group][1] = identifier;
            item_creation_rebuild_line_target(selection_state, group);
            parent = selection_state->assigned_inventor_grid;
            FieldGridSelector* marker = parent->unkb4;
            marker->LibMovementState::alpha = 128.0f;
            marker->geometry_dirty = 1;

            if (parent->unkb4 != 0)
            {
                parent->unkb4->draws_enabled = 1;
            }

            g_menu_runtime->unk10->unk14->set_focus_window(parent);
        }
        else
        {
            close_inventory_item_list(active, this);
            ItemCreationSelectedDisplayState* state = selection_state;

            if (state->plan_item_group_window != 0)
            {
                state->plan_item_group_window->set_visible(0);
            }

            if (state->inventory_item_type_list != 0)
            {
                state->inventory_item_type_list->set_visible(0);
            }

            set_line_plan_mode(selection_state, (u8)group, 2);
            selection_state->line_item_ids[(u8)group][0] = identifier;
            selection_state->line_item_ids[(u8)group][1] = 0;
            item_creation_rebuild_line_target(selection_state, parent->unk1f0);
            parent = selection_state->assigned_inventor_grid;
            FieldGridSelector* marker = parent->unkb4;
            marker->LibMovementState::alpha = 128.0f;
            marker->geometry_dirty = 1;

            if (parent->unkb4 != 0)
            {
                parent->unkb4->draws_enabled = 1;
            }

            g_menu_runtime->unk10->unk14->set_focus_window(parent);
        }
    }

    return 1;
}

/** @brief Perform no work for the window hook at slot 0x6C. */
void InventoryItemInstanceList::on_down_repeat()
{
}

/** @brief Perform no work for the window hook at slot 0x68. */
void InventoryItemInstanceList::on_up_repeat()
{
}

/** @brief Update the category rows and selected item preview. */
void InventoryItemInstanceList::update()
{
    ItemCreationAllocationRecord* records[99];

    if (g_menu_runtime->unk10->unk14->get_focus_window() == this && preview_mode == 0)
    {
        FieldMenuListWindow::update();
    }
    else if (preview_mode == 0)
    {
        poll_list_choice(&static_cast<FieldMenuListState&>(*this));
    }

    if (g_menu_runtime->unk10->unk14->get_focus_window() == this)
    {
        LibMovingWidget* marker = static_cast<LibMovingWidget*>(FieldMenuListState::list_cursor);
        marker->LibMovementState::alpha = 128.0f;
        marker->needs_redraw = 1;
    }
    else
    {
        LibMovingWidget* marker = static_cast<LibMovingWidget*>(FieldMenuListState::list_cursor);
        marker->LibMovementState::alpha = 64.0f;
        marker->needs_redraw = 1;
    }

    s32 category = item_type_id;

    if (item_group_index != 7)
    {
        s32 count = lib_collect_unequipped_allocations(g_game_state->records, records, (u16)category);
        s32 selected = selected_index;

        if (count != 0 && selected >= 0)
        {
            s32 displayed = 0;

            for (s32 index = 0; index < 8; index++)
            {
                u16 value = lib_allocation_factor(records[selected], index);

                if (value != 0 && value != 700)
                {
                    LibDetailCodeWidget* display = unk168[displayed];
                    display->unkfc = value;
                    display->needs_redraw = 1;
                    unk168[displayed]->visible = 1;
                    displayed++;
                }
            }

            for (; displayed < 8; displayed++)
            {
                unk168[displayed]->visible = 0;
            }

            LibItemCodeWidget* display = unk138[cursor_cell];
            set_selection_marker(display, display->tint);
        }
        else
        {
            set_selection_marker(0, 0x808080);
        }
    }

    for (s32 index = 0; index < 6; index++)
    {
        unk138[index]->visible = 0;
        unk150[index]->visible = 0;
    }

    if (preview_mode != 0)
    {
        unk198->visible = 1;
        unk1a8->visible = 1;
        unk1a0->visible = 1;
        unk1a4->visible = 1;
        FieldMenuListState::list_cursor->visible = 0;
        scroll_indicator->visible = 0;
        LibMarker* marker = unk188;
        marker->rect.y = 66.0f;
        marker->needs_redraw = 1;
        set_selection_marker(0, 0x808080);
    }
    else
    {
        unk198->visible = 0;
        unk1a8->visible = 0;
        unk1a0->visible = 0;
        unk1a4->visible = 0;

        for (s32 index = 0; index < 6; index++)
        {
            unk138[index]->visible = 1;
            unk150[index]->visible = 1;
        }

        FieldMenuListState::list_cursor->visible = 1;
        scroll_indicator->visible = 1;
        LibMarker* marker = unk188;
        marker->rect.y = 160.0f;
        marker->needs_redraw = 1;
    }
}

bool func_0035B310(InventoryItemInstanceList* object, const ItemCreationAllocationRecord* record)
{
    if (record == 0)
    {
        return true;
    }

    bool result = false;

    switch (object->selection_state->plan_item_group_window->unk14c)
    {
    case 2:
        if (can_refine_item(lib_allocation_get_identifier(record)) == 0)
        {
            result = true;
        }

        break;
    case 0:
        if (has_empty_factor_slot(lib_allocation_get_identifier(record)) == 0)
        {
            result = true;
        }

        break;
    case 1:
        if (is_factor_material(lib_allocation_get_identifier(record)) == 0)
        {
            result = true;
        }

        break;
    }

    for (s32 index = 0; index < 3; index++)
    {
        if (object->selection_state->line_item_ids[(u16)index][0] == lib_allocation_get_identifier(record))
        {
            result = true;
        }

        if (object->selection_state->line_item_ids[(u16)index][1] == lib_allocation_get_identifier(record))
        {
            result = true;
        }
    }

    return result;
}

void InventoryItemInstanceList::set_scroll_position(float start)
{
    float value = start + 16.0f;
    s32 index = 0;

    do
    {
        LibItemCodeWidget* first = unk138[index];
        first->rect.y = value;
        first->needs_redraw = 1;
        ItemCreationOptionResourceDisplay* second = unk150[index];
        second->rect.y = value;
        second->needs_redraw = 1;
        value += 28.0f;
        index++;
    } while (index < 6);
}

void InventoryItemInstanceList::refresh_rows(s32 start)
{
    ItemCreationAllocationRecord* records[99];
    s32 category = item_type_id;
    memset_guess(records, 0, sizeof(records));
    list_entry_count = lib_collect_unequipped_allocations(g_game_state->records, records, (u16)category);

    for (s32 row = 0; row < 6; row++)
    {
        ItemCreationAllocationRecord* record = records[start + row];
        s32 count = 0;

        if (record != 0)
        {
            for (s32 index = 0; index < 8; index++)
            {
                u16 value = lib_allocation_factor(records[start + row], index);

                if (value != 0 && value != 700)
                {
                    count++;
                }
            }

            if (func_0035B310(this, record))
            {
                LibItemCodeWidget* display = unk138[row];
                display->tint = ITEM_CREATION_COLOR_DIM;
                display->needs_redraw = 1;
            }
            else if (record->new_item)
            {
                LibItemCodeWidget* display = unk138[row];
                display->tint = 0x508050;
                display->needs_redraw = 1;
            }
            else
            {
                LibItemCodeWidget* display = unk138[row];
                display->tint = ITEM_CREATION_COLOR_BRIGHT;
                display->needs_redraw = 1;
            }

            LibItemCodeWidget* display = unk138[row];
            u8 value = records[start + row]->unk0c & 0x7F;
            display->unkfc = category;
            display->unkfe = value;
            display->needs_redraw = 1;
            void* allocation = field_get_aligned_allocation(g_menu_runtime->unk20, 14);
            FieldResourceRecord* resource = field_find_resource_record(g_menu_runtime->unk20, count + 60);
            unk150[row]->replace_image(allocation, resource, 14);
            unk138[row]->enabled = 1;
            unk150[row]->enabled = 1;
        }
        else
        {
            unk138[row]->enabled = 0;
            unk150[row]->enabled = 0;
        }
    }
}

/**
 * @brief Create the category list, item previews, and selection displays.
 * @param associated Full resource source word.
 * @return Always one.
 */
s32 InventoryItemInstanceList::create_list_widgets(u32 associated)
{
    ItemCreationAllocationRecord* records[99];
    FieldMenuWindow::create_placed_container(associated, 0, 9, 2600, 25.0f, 83.0f, 0.0f);
    FieldMenuListState::marker_tracks = 1;
    detail_container = new (0) LibContainer;
    lib_container_init(detail_container, 5, 25.0f, 83.0f, 0, 0.0f, 0);
    lib_queue_display_object(g_field_runtime, detail_container);
    unk18c = new (0) LibPanel;
    lib_panel_init_rectangle(unk18c, 1, 0.0f, 0.0f, 590.0f, 370.0f, 88.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, unk18c);
    lib_panel_init_transform(unk18c, 1500.0f);
    LibScissorWidget* frame = new (0) LibScissorWidget;
    lib_scissor_init_rectangle(frame, 16.0f, 16.0f, 600.0f, 140.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, frame);
    void* allocation = field_get_aligned_allocation(g_menu_runtime->unk20, 14);

    for (s32 index = 0; index < 6; index++)
    {
        FieldResourceRecord* record = field_find_resource_record(g_menu_runtime->unk20, 60);
        unk150[index] = new (0) ItemCreationOptionResourceDisplay;
        unk150[index]->image_buffer = allocation;
        unk150[index]->image_slot = 14;
        float y = 16.0f + 28.0f * index;
        unk150[index]->init_image_display(30.0f, y, record);
        ItemCreationOptionResourceDisplay* resource = unk150[index];
        resource->animation.scale_y = 0.95f;
        resource->animation.scale_x = 0.95f;
        resource->needs_redraw = 1;
        unk150[index]->visible = 0;
        lib_container_attach_widget(FieldMenuWindow::window_container, unk150[index]);
        unk138[index] = new (0) LibItemCodeWidget;
        lib_item_code_init_rectangle(unk138[index], 60.0f, y, 323.99997f, 21.599998f, 100, 0, 0);
        unk138[index]->set_scale(0.9f, 0.9f);
        LibItemCodeWidget* display = unk138[index];
        display->unkfa = 1;
        display->needs_redraw = 1;
        set_text_spacing(unk138[index], -1.0f);
        unk138[index]->visible = 0;
        lib_container_attach_widget(FieldMenuWindow::window_container, unk138[index]);
    }

    frame = new (0) LibScissorWidget;
    lib_scissor_init_reset(frame, 1);
    lib_container_attach_widget(FieldMenuWindow::window_container, frame);
    unk188 = new (0) LibMarker;
    lib_marker_init_rectangle(unk188, 24.0f, 160.0f, 550.0f, 4.0f);
    LibMarker* divider = unk188;
    divider->fill_color = 0xDC6464;
    divider->needs_redraw = 1;
    lib_container_attach_widget(FieldMenuWindow::window_container, unk188);

    for (s32 index = 0; index < 8; index++)
    {
        unk168[index] = new (0) LibDetailCodeWidget;
        lib_detail_code_init_rectangle(unk168[index], 0, 1, 0, 24.0f, (float)(175 + 22 * index), 0.0f, 0.0f);
        LibDetailCodeWidget* display = unk168[index];
        display->draw_scale = 0.8f;
        display->draw_scale_y = 0.8f;
        display->needs_redraw = 1;
        unk168[index]->visible = 0;
        lib_container_attach_widget(detail_container, unk168[index]);
    }

    unk198 = new (0) LibTextWidget;
    unk198->init_resource_rectangle(16.0f, 12.0f, 0.0f, 0.0f, (s32)associated, item_group_index + 0x1B62, 0);
    set_text_spacing(unk198, -1.0f);
    unk198->set_scale(0.8f, 0.8f);
    unk198->set_tint(0x805050);
    unk198->visible = 0;
    lib_container_attach_widget(FieldMenuWindow::window_container, unk198);
    unk1a8 = new (0) LibItemCodeWidget;
    lib_item_code_init_rectangle(unk1a8, 24.0f, 34.0f, 561.6f, 31.199999f, 0, 0, 0);
    LibItemCodeWidget* category_display = unk1a8;
    category_display->unkfc = item_type_id;
    category_display->unkfe = 0;
    category_display->needs_redraw = 1;
    unk1a8->set_scale(1.3f, 1.3f);
    unk1a8->visible = 0;
    lib_container_attach_widget(FieldMenuWindow::window_container, unk1a8);

    if (item_group_index == 7)
    {
        LibTextWidget* title = new (0) LibTextWidget;
        title->init_resource_rectangle(24.0f, 34.0f, 0.0f, 0.0f, (s32)associated, item_type_id + 0x124F9, 0);
        title->set_scale(1.3f, 1.3f);
        lib_container_attach_widget(FieldMenuWindow::window_container, title);
        unk1a0 = new (0) LibTextWidget;
        unk1a0->init_resource_rectangle(24.0f, 76.0f, 534.0f, 66.0f, (s32)associated, item_type_id + 0x128E1, 0);
    }
    else
    {
        unk1a0 = new (0) LibTextWidget;
        unk1a0->init_resource_rectangle(24.0f, 76.0f, 534.0f, 66.0f, (s32)associated, item_type_id + 0xD6D8, 0);
    }

    unk1a0->set_horizontal_align(0);
    unk1a0->set_vertical_align(1);
    set_text_spacing(unk1a0, -1.0f);
    unk1a0->set_scale(0.9f, 0.9f);
    unk1a0->visible = 0;
    lib_container_attach_widget(detail_container, unk1a0);
    unk1a4 = new (0) LibTextWidget;
    unk1a4->init_resource_rectangle(16.0f, 150.0f, 0.0f, 0.0f, (s32)associated, 0x15FE0, 0);
    unk1a4->set_scale(0.8f, 0.8f);
    unk1a4->set_tint(0x805050);
    set_text_spacing(unk1a4, -1.0f);
    unk1a4->visible = 0;
    lib_container_attach_widget(FieldMenuWindow::window_container, unk1a4);
    preview_switch_label = new (0) LibTextWidget;
    preview_switch_label->init_resource_rectangle(460.0f, 295.0f, 0.0f, 0.0f, (s32)associated, 0x1B75, 0);
    lib_container_attach_widget(FieldMenuWindow::window_container, preview_switch_label);
    action_controls_label = new (0) LibTextWidget;
    action_controls_label->init_resource_rectangle(428.0f, 330.0f, 0.0f, 0.0f, (s32)associated, 0x1B76, 0);
    lib_container_attach_widget(detail_container, action_controls_label);
    FieldMenuListState::cursor_origin_x = 28.0f;
    FieldMenuListState::cursor_origin_y = 28.0f;
    FieldMenuListState::list_cursor = new (0) LibMovingWidget;
    lib_moving_widget_init_position(static_cast<LibMovingWidget*>(FieldMenuListState::list_cursor), 28.0f, 28.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, FieldMenuListState::list_cursor);
    FieldMenuListState::list_cursor->visible = 0;
    FieldMenuListState::scroll_indicator = new (0) LibListIndicator;
    lib_list_indicator_init(static_cast<LibListIndicator*>(FieldMenuListState::scroll_indicator), 558.0f, 14.0f, 140.0f, 10.0f, 0.0f);
    FieldMenuListState::scroll_indicator->visible = 0;
    lib_container_attach_widget(FieldMenuWindow::window_container, FieldMenuListState::scroll_indicator);
    configure_list_layout(&static_cast<FieldMenuListState&>(*this), 1, 5, 378, 28);
    FieldMenuListState::enabled_directions = 3;
    FieldMenuListNavigator::input_active = 0;
    FieldMenuListNavigator::refresh_pending = 0;
    set_input_active(1);
    set_list_visible(1, 1);
    selection_state = static_cast<ItemCreationSelectedDisplayState*>(g_menu_runtime->unk10->unk14);
    FieldMenuListNavigator::list_entry_count = 0;
    FieldMenuListNavigator::list_entry_count = lib_collect_unequipped_allocations(g_game_state->records, records, item_type_id);
    s32 visible = FieldMenuListNavigator::list_entry_count;

    if (visible >= 5)
    {
        visible = 5;
    }

    configure_list_layout(&static_cast<FieldMenuListState&>(*this), 1, visible, 378, 28);
    FieldMenuListNavigator::configure_selection(FieldMenuListNavigator::list_entry_count, 0, 0);
    return 1;
}

/**
 * @brief Turn the list's input handling on or off.
 * @param value Nonzero to take input.
 */
void FieldMenuListWindow::set_input_active(u8 value)
{
    input_active = value;
}

/** @brief Release the detail container and its base window contents. */
void InventoryItemInstanceList::destroy_window()
{
    detail_container->destroy();
    FieldMenuWindow::destroy_window();
}

InventoryItemInstanceList::~InventoryItemInstanceList()
{
    if (unk18c != 0)
    {
        lib_panel_detach(unk18c);
    }
}

/**
 * @brief Set the item-type list marker visibility and depth.
 * @param value Unused first argument.
 * @param alternate Marker visibility and depth mode.
 */
void InventoryItemTypeList::set_list_visible(u32 value, u32 alternate)
{
    LibWidget* nested = FieldMenuListState::list_cursor;

    if (nested != 0)
    {
        nested->visible = alternate;

        if (alternate != 0)
        {
            LibMovingWidget* marker = static_cast<LibMovingWidget*>(FieldMenuListState::list_cursor);
            marker->LibMovementState::alpha = 128.0f;
            marker->needs_redraw = 1;
        }
        else
        {
            LibMovingWidget* marker = static_cast<LibMovingWidget*>(FieldMenuListState::list_cursor);
            marker->LibMovementState::alpha = 64.0f;
            marker->needs_redraw = 1;
        }
    }
}

/**
 * @brief Return to the item-group window or restore its parent selection.
 * @return Always two.
 */
u8 InventoryItemTypeList::on_cancel()
{
    set_list_visible(0, 0);
    PlanItemGroupWindow* mode = static_cast<PlanItemGroupWindow*>(get_parent_window());

    if (mode != 0)
    {
        if (mode->unk14c == 0)
        {
            AssignedInventorGrid* parent = static_cast<AssignedInventorGrid*>(mode->get_parent_window());

            if (parent != 0)
            {
                ItemCreationSelectedDisplayState* state = unk1a0;

                if (state != 0)
                {
                    if (state->plan_item_group_window != 0)
                    {
                        state->plan_item_group_window->set_visible(0);
                    }

                    if (state->inventory_item_type_list != 0)
                    {
                        state->inventory_item_type_list->set_visible(0);
                    }

                    state = unk1a0;
                    u8 group = parent->unk1f0;
                    state->line_item_ids[group][0] = state->saved_first_plan_item_id;
                    state->line_item_ids[group][1] = state->saved_second_plan_item_id;
                    state->saved_second_plan_item_id = 0;
                    state->saved_first_plan_item_id = 0;
                }
            }

            FieldGridSelector* marker = parent->unkb4;
            marker->LibMovementState::alpha = 128.0f;
            marker->geometry_dirty = 1;
            marker = parent->unkb4;

            if (marker != 0)
            {
                marker->draws_enabled = 1;
            }

            g_menu_runtime->unk10->unk14->set_focus_window(parent);
        }
        else
        {
            mode->on_focus_returned();
            g_menu_runtime->unk10->unk14->set_focus_window(mode);
        }
    }

    return 2;
}

/**
 * @brief Return the item-type record at the selected list index.
 * @param self Item-type list.
 * @return Record stored in the selected list node.
 */
static inline ItemCreationCategoryRecord* selected_item_type_record(InventoryItemTypeList* self)
{
    return static_cast<ItemCreationCategoryRecord*>(func_0036EF70(&self->unk1a8, self->selected_index)->value);
}

/**
 * @brief Open the selected item type's instance list.
 * @return One on activation, three on rejection, or zero when unavailable.
 */
u8 InventoryItemTypeList::on_confirm()
{
    if (list_entry_count == 0)
    {
        return 3;
    }

    if (unk1a0 == 0)
    {
        return 0;
    }

    if (FieldMenuListNavigator::list_category == 7)
    {
        return 0;
    }

    ItemCreationCategoryRecord* record = selected_item_type_record(this);

    if (record != 0)
    {
        LibDrawWidget* display = static_cast<LibDrawWidget*>(row_texts[cursor_cell]);

        if (display->tint == 0x505050UL)
        {
            return 3;
        }

        if (func_0035CAD0(this, record))
        {
            return 3;
        }
    }
    else
    {
        return 3;
    }

    InventoryItemInstanceList* instances = new (0) InventoryItemInstanceList;
    u16 item_type_id = record->catalog_index + 1;
    instances->item_group_index = unk1a4;
    instances->item_type_id = item_type_id;
    instances->create_list_widgets(unk1a0->get_resource_slot());
    instances->set_parent_window(this);
    unk1a0->add_child(instances);
    unk1a0->set_focus_window(instances);
    LibMovingWidget* marker = static_cast<LibMovingWidget*>(FieldMenuListState::list_cursor);

    if (marker != 0)
    {
        marker->LibMovementState::alpha = 64.0f;
        marker->needs_redraw = 1;
    }

    return 1;
}

/**
 * @brief Position the item-type list rows.
 * @param start Base vertical coordinate.
 */
void InventoryItemTypeList::set_scroll_position(float start)
{
    s32 index;
    float value = start + 16.0f;
    index = 0;

    do
    {
        LibWidget* first;
        LibWidget* second;
        LibWidget* third;
        first = row_texts[index];
        first->rect.x = 24.0f;
        first->rect.y = value;
        first->needs_redraw = 1;
        second = unk138[index];
        second->rect.x = 326.0f;
        second->rect.y = value;
        second->needs_redraw = 1;
        third = unk168[index];
        third->rect.x = 334.0f;
        third->rect.y = value;
        third->needs_redraw = 1;
        value += 28.0f;
        index++;
    } while (index < 12);
}

/**
 * @brief Refresh twelve item-type rows beginning at the list index.
 * @param start First list index.
 */
void InventoryItemTypeList::refresh_rows(s32 start)
{
    if (unk1a0 != 0)
    {
        ItemCreationListNode* node = func_0036EF70(&unk1a8, start);

        for (s32 index = 0; index < 12; index++)
        {
            if (node != 0)
            {
                s32 identifier;
                s32 key;
                ItemCreationCategoryRecord* record = static_cast<ItemCreationCategoryRecord*>(node->value);

                if (record != 0)
                {
                    identifier = static_cast<u16>(record->catalog_index + 1);
                    key = identifier + 50000;
                    LibDrawWidget* display;

                    if (func_0035CAD0(this, record))
                    {
                        display = static_cast<LibDrawWidget*>(row_texts[index]);
                        display->set_tint(0x505050);
                    }
                    else if (unk1b8[identifier / 32] & (1 << (identifier % 32)))
                    {
                        display = static_cast<LibDrawWidget*>(row_texts[index]);
                        display->set_tint(0x508050);
                    }
                    else
                    {
                        display = static_cast<LibDrawWidget*>(row_texts[index]);
                        display->set_tint(0x808080);
                    }

                    lib_text_set_resource(static_cast<LibTextWidget*>(row_texts[index]), get_resource_slot(), key, 0);
                    LibNumberWidget* value = unk168[index];
                    value->numeric_value = record->inventory_count;
                    value->needs_redraw = 1;
                    row_texts[index]->enabled = 1;
                    unk168[index]->enabled = 1;
                    unk138[index]->enabled = 1;
                }

                node = node->next;
            }
            else
            {
                row_texts[index]->enabled = 0;
                unk168[index]->enabled = 0;
                unk138[index]->enabled = 0;
            }
        }
    }
}

u8 func_0035CAD0(InventoryItemTypeList* object, const ItemCreationCategoryRecord* category)
{
    ItemCreationAllocationRecord* records[100];
    bool result = false;
    s32 count;
    s32 index;

    switch (object->unk21c->unk14c)
    {
    case 2:
    {
        ItemCreationSelectedDisplayState* selected = object->unk1a0;

        if (selected->line_skill_ids[(u16)selected->selected_line_index] != (u8)D_001B64F0[category->catalog_index].creation_skill_id)
        {
            result = true;
        }
        else
        {
            count = lib_collect_unequipped_allocations(g_game_state->records, records, category->catalog_index + 1);

            for (index = 0; index < count; index++)
            {
                if (can_refine_item(lib_allocation_get_identifier(records[index])))
                {
                    break;
                }
            }

            if (index == count)
            {
                result = true;
            }
        }

        break;
    }
    case 0:
        if ((u8)D_001B64F0[category->catalog_index].category != 0)
        {
            result = true;
        }
        else
        {
            count = lib_collect_unequipped_allocations(g_game_state->records, records, category->catalog_index + 1);

            for (index = 0; index < count; index++)
            {
                if (has_empty_factor_slot(lib_allocation_get_identifier(records[index])))
                {
                    break;
                }
            }

            if (index == count)
            {
                result = true;
            }
        }

        break;
    case 1:
        if ((u8)D_001B64F0[category->catalog_index].synthesis_material == 0)
        {
            result = true;
        }
        else
        {
            count = lib_collect_unequipped_allocations(g_game_state->records, records, category->catalog_index + 1);

            for (index = 0; index < count; index++)
            {
                if (is_factor_material(lib_allocation_get_identifier(records[index])))
                {
                    break;
                }
            }

            if (index == count)
            {
                result = true;
            }
        }

        break;
    }

    return result;
}

/**
 * @brief Collect the unequipped allocation records of an item type.
 * @param category Item-type record, or null.
 * @param records Receives the allocation records.
 * @param identifier Receives the one-based item-type identifier, or zero without a record.
 * @return Number of records collected.
 */
static inline s32 item_type_allocations(ItemCreationCategoryRecord* category, ItemCreationAllocationRecord** records, u16& identifier)
{
    identifier = 0;
    s32 count = 0;

    if (category != 0)
    {
        u16 id = category->catalog_index + 1;
        identifier = id;
        count = lib_collect_unequipped_allocations(g_game_state->records, records, id);
    }

    return count;
}

/**
 * @brief Clamp a list length to the visible row count.
 * @param total List length.
 * @param rows Visible rows.
 * @return Rows to show.
 */
static inline s32 displayed_rows(s32 total, s32 rows)
{
    return total >= rows ? rows : total;
}

/**
 * @brief Rebuild the item-type list for a category mode.
 * @param reset Nonzero to return to the top of the list.
 * @param mode Item category mode, zero through five.
 */
void InventoryItemTypeList::func_slot11c(u16 reset, u8 mode)
{
    ItemCreationAllocationRecord* records[99];
    ItemCreationCategoryRecord* category;
    s32 total;
    s32 rows;
    s32 displayed;
    s32 selected;
    s32 start;
    func_0036EEF0(&this->unk1a8);

    for (s32 index = 0; index < 24; index++)
    {
        this->unk1b8[index] = 0;
    }

    this->list_entry_count = 0;
    this->unk1a4 = mode;

    switch (this->unk1a4)
    {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    {
        ItemCreationListNode* node = this->unk1a8.head;

        for (s32 index = 1; index <= 750; index++)
        {
            category = item_type_record(index);

            if (category != 0)
            {
                u16 category_index = category->catalog_index;

                if ((u8)D_001B64F0[category_index].category == this->unk1a4 && category->inventory_count != 0)
                {
                    u16 identifier;
                    s32 count = item_type_allocations(category, records, identifier);

                    for (s32 record_index = 0; record_index < count; record_index++)
                    {
                        if (records[record_index]->new_item)
                        {
                            this->unk1b8[identifier / 32] |= 1 << (identifier % 32);
                            break;
                        }
                    }

                    if (func_0035CAD0(this, category) == 0)
                    {
                        func_0036EE40(&this->unk1a8, node, reinterpret_cast<void* const*>(&category));
                        node = node->next;
                    }
                    else
                    {
                        func_0036EDB0(&this->unk1a8, category);
                    }

                    this->list_entry_count++;
                }
            }
        }

        break;
    }
    default:
        return;
    }

    rows = this->unk218;
    total = this->list_entry_count;
    displayed = displayed_rows(total, rows);
    start = static_cast<s16>(this->FieldMenuListState::top_row);

    if (total < start + rows)
    {
        start = total - rows;
    }

    if (start < 0)
    {
        start = 0;
    }

    selected = this->FieldMenuListState::cursor_cell;

    if (selected >= displayed)
    {
        selected = displayed - 1;
    }

    if (selected < 0)
    {
        selected = 0;
    }

    if (reset)
    {
        selected = 0;
        start = 0;
    }

    configure_list_layout(&static_cast<FieldMenuListState&>(*this), 1, displayed, 0x17A, 28);
    FieldMenuListNavigator::configure_selection(FieldMenuListNavigator::list_entry_count, start, selected);
}

/** @brief Refresh the item-type list's selection cursor. */
void InventoryItemTypeList::update()
{
    if (g_menu_runtime->unk10->unk14->get_focus_window() != this)
    {
        set_selection_marker(0, 0x808080);
    }
    else
    {
        FieldMenuListWindow::update();

        if (selected_index >= 0 && list_entry_count != 0)
        {
            LibDrawWidget* display = static_cast<LibDrawWidget*>(row_texts[cursor_cell]);
            set_selection_marker(display, display->tint);
        }
        else
        {
            set_selection_marker(0, 0x808080);
        }
    }
}

/**
 * @brief Resize the item-type list and rebuild its rows.
 * @param object Item-type list.
 * @param mode Compact display mode.
 */
void func_0035D0C0(InventoryItemTypeList* object, s32 mode)
{
    if (mode != 0)
    {
        LibCallbackTransform& transform = static_cast<LibCallbackTransform&>(*object->FieldMenuWindow::window_container);
        func_44B190(&transform, transform.translation.x, 186.0f);
        set_height(object->unk198, 280.0f);
        set_height(object->unk19c, 248.0f);
        set_height(object->FieldMenuListState::scroll_indicator, 260.0f);
        object->unk218 = 9;
    }
    else
    {
        LibCallbackTransform& transform = static_cast<LibCallbackTransform&>(*object->FieldMenuWindow::window_container);
        func_44B190(&transform, transform.translation.x, 128.0f);
        set_height(object->unk198, 336.0f);
        set_height(object->unk19c, 310.0f);
        set_height(object->FieldMenuListState::scroll_indicator, 300.0f);
        object->unk218 = 11;
    }

    object->func_slot11c(1, 0);
}

/**
 * @brief Create the item-type list widgets and initialize its selection.
 * @param associated Full resource source word.
 * @return Always one.
 */
s32 InventoryItemTypeList::create_list_widgets(u32 associated)
{
    FieldMenuWindow::create_placed_container(associated, 0, 9, 2400, 220.0f, 128.0f, 0.0f);
    marker_tracks = 1;
    unk198 = new (0) LibPanel;
    lib_panel_init_rectangle(unk198, 1, 0.0f, 0.0f, 400.0f, 336.0f, 88.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, unk198);
    unk19c = new (0) LibScissorWidget;
    lib_scissor_init_rectangle(unk19c, 18.0f, 14.0f, 378.0f, 316.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, unk19c);

    for (s32 index = 0; index < 12; index++)
    {
        row_texts[index] = new (0) LibTextWidget;
        unk138[index] = new (0) LibTextWidget;
        unk168[index] = new (0) LibNumberWidget;
        float y = 16.0f + 28.0f * index;
        static_cast<LibTextWidget*>(row_texts[index])->init_resource_rectangle(22.0f, y, 0.0f, 0.0f, static_cast<s32>(associated), 50000, 0);
        unk138[index]->init_resource_rectangle(326.0f, y - 4.0f, 0.0f, 0.0f, static_cast<s32>(associated), 2020, 1);
        unk168[index]->init_numeric_resource_rectangle(334.0f, y, 28.0f, 24.0f, index, static_cast<s32>(associated), 1);
        LibDrawWidget* display = static_cast<LibDrawWidget*>(row_texts[index]);
        display->unk88 = -1.0f;
        display->needs_redraw = 1;
        display = static_cast<LibDrawWidget*>(row_texts[index]);
        display->set_scale(0.9f, 0.9f);
        lib_container_attach_widget(FieldMenuWindow::window_container, row_texts[index]);
        lib_container_attach_widget(FieldMenuWindow::window_container, unk138[index]);
        lib_container_attach_widget(FieldMenuWindow::window_container, unk168[index]);
    }

    LibScissorWidget* frame = new (0) LibScissorWidget;
    lib_scissor_init_reset(frame, 1);
    lib_container_attach_widget(FieldMenuWindow::window_container, frame);
    FieldMenuListState::cursor_origin_x = 20.0f;
    FieldMenuListState::cursor_origin_y = 28.0f;
    FieldMenuListState::list_cursor = new (0) LibMovingWidget;
    lib_moving_widget_init_position(static_cast<LibMovingWidget*>(FieldMenuListState::list_cursor), 20.0f, 28.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, FieldMenuListState::list_cursor);
    FieldMenuListState::list_cursor->visible = 0;
    FieldMenuListState::scroll_indicator = new (0) LibListIndicator;
    lib_list_indicator_init(static_cast<LibListIndicator*>(FieldMenuListState::scroll_indicator), 376.0f, 16.0f, 308.0f, 10.0f, 0.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, FieldMenuListState::scroll_indicator);
    configure_list_layout(&static_cast<FieldMenuListState&>(*this), 1, unk218, 378, 28);
    enabled_directions = 3;
    input_active = 0;
    refresh_pending = 0;
    set_list_visible(1, 0);
    func_slot11c(1, 0);
    return 1;
}

/**
 * @brief Initialize the item-type list and retain its selection state.
 * @param state Selection state associated with the window.
 */
InventoryItemTypeList::InventoryItemTypeList(ItemCreationSelectedDisplayState* state)
{
    for (s32 index = 0; index < 12; index++)
    {
        row_texts[index] = 0;
        unk138[index] = 0;
        unk168[index] = 0;
    }

    unk1a0 = 0;
    unk1a0 = state;
    FieldMenuListWindow();
    unk1a4 = 0;
    unk1b4 = 0;
    unk218 = 11;
}

// Both enums are sized like the selector parameters they feed (u8 columns, u16 cursor).
#pragma enumsalwaysint off
/** Column count of a selection widget. */
enum SelectorColumns
{
    SELECTOR_SINGLE_COLUMN = 1
};

/** Initial cursor index of a selection widget. */
enum SelectorCursor
{
    SELECTOR_CURSOR_FIRST,
    SELECTOR_CURSOR_MAX = 0xFFFF
};
#pragma enumsalwaysint reset

/**
 * @brief Move a widget vertically.
 * @param widget Widget to move.
 * @param y New vertical position.
 */
static inline void set_y(LibWidget* widget, float y)
{
    widget->rect.y = y;
    widget->needs_redraw = 1;
}

/**
 * @brief Resize a widget.
 * @param widget Widget to resize.
 * @param width New width.
 * @param height New height.
 */
static inline void set_size(LibWidget* widget, float width, float height)
{
    widget->rect.width = width;
    widget->rect.height = height;
    widget->needs_redraw = 1;
}

/**
 * @brief Move a widget.
 * @param widget Widget to move.
 * @param x New horizontal position.
 * @param y New vertical position.
 */
static inline void set_position(LibWidget* widget, float x, float y)
{
    widget->rect.x = x;
    widget->rect.y = y;
    widget->needs_redraw = 1;
}

/**
 * @brief Set a selector's drawing extent.
 * @param widget Selector to update.
 * @param extent New extent.
 */
static inline void set_extent(FieldSelectionWidget* widget, float extent)
{
    widget->LibMovementState::alpha = extent;
    widget->needs_redraw = 1;
}

/**
 * @brief Set a numeric display's value.
 * @param widget Numeric display.
 * @param quantity Value to show.
 */
static inline void set_quantity(LibNumberWidget* widget, s32 quantity)
{
    widget->numeric_value = quantity;
    widget->needs_redraw = 1;
}

/**
 * @brief Highlight the first option row and dim the others.
 * @param object Plan window whose option rows are recoloured.
 */
static inline void highlight_first(PlanItemGroupWindow* object)
{
    if (object->unkac != 0)
    {
        for (s32 index = 0; index < object->unkb4; index++)
        {
            LibTextWidget* display = static_cast<LibTextWidget*>(func_0036F230(&object->texts, index)->value);

            if (index == 0)
            {
                display->set_tint(0x288080);
                object->unkb0->set_underline_target(display);
            }
            else
            {
                display->set_tint(0x808080);
            }
        }
    }
}

/**
 * @brief Rebuild the plan window's layout for a display mode.
 * @param object Plan window to rebuild.
 * @param mode Display mode, zero through two.
 */
void func_0035D7C0(PlanItemGroupWindow* object, u8 mode)
{
    for (s32 index = 0; index < 6; index++)
    {
        object->unkc8[index]->visible = 0;
        object->unke0[index]->visible = 0;
    }

    switch (mode)
    {
    case 0:
    {
        object->unkb4 = 6;
        object->unk14c = 0;
        u8 group = static_cast<AssignedInventorGrid*>(object->get_parent_window())->unk1f0;
        object->unka8->line_item_ids[group][0] = 0;
        object->unka8->line_item_ids[group][1] = 0;
        set_height(object->unkbc, 116.0f);
        lib_text_set_resource(object->unk110[0], object->get_resource_slot(), 0x1B7A, 0);
        lib_text_set_resource(object->unk110[1], object->get_resource_slot(), 0x1B7B, 0);
        lib_text_set_resource(object->unk110[2], object->get_resource_slot(), 0x1B78, 0);

        for (s32 index = 0; index < 3; index++)
        {
            object->unk110[index]->visible = 1;
            object->unk128[index * 2]->visible = 1;
            object->unk11c[index]->visible = 0;
            object->unk128[index * 2 + 1]->visible = 0;
            object->unk140[index]->visible = 0;
        }

        set_y(object->unkc0, 116.0f);
        set_size(object->unkc0, 200.0f, 190.0f);
        object->unkac->destroy();
        object->unkac = new (0) FieldSelectionWidget;
        SelectorColumns columns = SELECTOR_SINGLE_COLUMN;
        object->unkac->setup_selection_grid(columns, 1, 1, 0, 1, object->unkfc[3], 146.0f, 0.0f, object->unkfc[2]);
        lib_container_attach_widget(object->window_container, object->unkac);

        for (s32 index = 0; index < object->unkb4; index++)
        {
            object->unkc8[index]->visible = 1;
            object->unkc8[index]->set_tint(0x505050);
            set_y(object->unkc8[index], (float)(132 + index * 27));
            object->unke0[index]->visible = 1;
            set_y(object->unke0[index], (float)(132 + index * 27));
        }

        set_y(object->unkc4, 305.0f);
        object->unkc4->visible = 1;
        lib_text_set_resource(object->unkf8, object->get_resource_slot(), 0x1B7C, 0);
        set_y(object->unkf8, 320.0f);
        object->unkf8->visible = 1;

        if (object->unkac != 0)
        {
            set_extent(object->unkac, 64.0f);
        }

        func_0035D0C0(object->unk150, 1);
        object->unk150->set_list_visible(1, 1);
        object->unk150->set_input_active(1);

        if (g_menu_runtime->unk0c != 0)
        {
            g_menu_runtime->unk0c->unk9a = 1;
        }

        LibTextWidget* display = static_cast<LibTextWidget*>(func_0036F230(&object->texts, 0)->value);
        display->set_tint(0x288080);
        object->unkb0->set_underline_target(display);
        ItemCreationAllocationRecord* records[99];
        s32 count = lib_collect_unequipped_allocations(g_game_state, records, 0x20);
        func_0035E150(object, lib_allocation_get_identifier(records[0]), count, 2);
        g_menu_runtime->unk10->unk14->set_focus_window(object->unk150);
        break;
    }
    case 1:
    {
        object->unkb4 = 6;
        object->unk14c = 1;
        object->unkac->destroy();
        object->unkac = new (0) FieldSelectionWidget;
        SelectorColumns columns = SELECTOR_SINGLE_COLUMN;
        object->unkac->setup_selection_grid(columns, (u8)object->unkb4, 1, 0, 1, object->unkfc[3], 144.0f, 0.0f, object->unkfc[2]);
        lib_container_attach_widget(object->window_container, object->unkac);

        for (s32 index = 0; index < object->unkb4; index++)
        {
            object->unkc8[index]->visible = 1;
            object->unkc8[index]->set_tint(0x808080);
            object->unke0[index]->visible = 1;
        }

        lib_text_set_resource(object->unkf8, object->get_resource_slot(), 0x1B7D, 0);
        object->unkf8->visible = 1;
        object->unk150->func_slot11c(1, 0);
        object->unk150->set_list_visible(0, 0);
        object->unk128[1]->visible = 0;
        highlight_first(object);
        break;
    }
    case 2:
    {
        object->unkb4 = 6;
        object->unk14c = 2;
        set_size(object->unkc0, 200.0f, 200.0f);
        lib_text_set_resource(object->unk110[0], object->get_resource_slot(), 0x1B78, 0);
        set_height(object->unkbc, 56.0f);
        set_y(object->unkc0, 56.0f);

        for (s32 index = 1; index < 3; index++)
        {
            object->unk110[index]->visible = 0;
            object->unk128[index * 2]->visible = 0;
            object->unk11c[index]->visible = 0;
            object->unk128[index * 2 + 1]->visible = 0;
            object->unk140[index]->visible = 0;
        }

        for (s32 index = 0; index < object->unkb4; index++)
        {
            object->unkc8[index]->visible = 1;
            object->unkc8[index]->set_tint(0x808080);
            object->unke0[index]->visible = 1;
            set_y(object->unkc8[index], (float)(72 + index * 27));
            set_y(object->unke0[index], (float)(72 + index * 27));
        }

        object->unkac->destroy();
        object->unkac = new (0) FieldSelectionWidget;
        SelectorColumns columns = SELECTOR_SINGLE_COLUMN;
        object->unkac->setup_selection_grid(columns, (u8)object->unkb4, 1, 0, 1, object->unkfc[3], 12.0f + object->unkfc[1], 0.0f, object->unkfc[2]);
        lib_container_attach_widget(object->window_container, object->unkac);
        set_position(object->unkc4, 0.0f, 252.0f);
        object->unkc4->visible = 1;
        set_position(object->unkf8, 18.0f, 268.0f);
        lib_text_set_resource(object->unkf8, object->get_resource_slot(), 0x1B7F, 0);
        object->unkf8->visible = 1;
        func_0035D0C0(object->unk150, 0);
        object->unk150->set_list_visible(0, 0);
        s16 category = 0;

        switch (object->unka8->line_skill_ids[(u16)object->unka8->selected_line_index])
        {
        case 1: category = 0x14; break;
        case 2: category = 0x17; break;
        case 3: category = 0x24; break;
        case 4: category = 0x25; break;
        case 5: category = 0x21; break;
        case 6: category = 0x1E; break;
        case 7: category = 0x1F; break;
        case 8: category = 0x20; break;
        }

        LibItemCodeWidget* display = object->unk11c[0];
        display->unkfc = category;
        display->unkfe = 0;
        display->needs_redraw = 1;
        object->unk11c[0]->visible = 1;
        ItemCreationAllocationRecord* records[99];
        s32 count = lib_collect_unequipped_allocations(g_game_state, records, (u16)category);
        set_quantity(object->unk140[0], count);
        object->unk140[0]->visible = 1;
        object->unk128[1]->visible = 1;
        highlight_first(object);
        break;
    }
    }
}

void func_0035E150(PlanItemGroupWindow* object, s16 value, s32 quantity, s8 index)
{
    object->unk10c = value;

    if (object->unk10c != 0)
    {
        ItemCreationAllocationRecord* record = allocation_record(object->unk10c);
        u16 decoded = allocation_value(record);
        u8 flag = record->unk0c & 0x7F;
        LibItemCodeWidget* display = object->unk11c[index];
        display->unkfc = decoded + 1;
        display->unkfe = flag;
        display->needs_redraw = 1;
        object->unk11c[index]->visible = 1;

        if (quantity == -1)
        {
            object->unk140[index]->visible = 0;
            object->unk128[index * 2 + 1]->visible = 0;
        }
        else
        {
            LibNumberWidget* quantity_display = object->unk140[index];
            quantity_display->numeric_value = quantity;
            quantity_display->needs_redraw = 1;
            object->unk140[index]->visible = 1;
            object->unk128[index * 2 + 1]->visible = 1;
        }
    }
    else
    {
        object->unk11c[index]->visible = 0;
        object->unk128[index * 2 + 1]->visible = 0;
        object->unk140[index]->visible = 0;
    }
}

/**
 * @brief Set the selector opacity and request a refresh when present.
 * @param selector Selection widget to update, or null.
 * @param opacity Opacity value.
 */
static inline void set_selector_opacity(FieldSelectionWidget* selector, float opacity)
{
    if (selector != 0)
    {
        set_display_opacity(selector, opacity);
    }
}

/**
 * @brief Set the grid opacity and request a refresh when present.
 * @param selector Grid to update, or null.
 * @param opacity Opacity value.
 */
static inline void set_selector_opacity(FieldGridSelector* selector, float opacity)
{
    if (selector != 0)
    {
        selector->LibMovementState::alpha = opacity;
        selector->LibCallbackTransform::geometry_dirty = 1;
    }
}

/** @brief Restore the group selector opacity and request its redraw. */
void PlanItemGroupWindow::on_focus_returned()
{
    set_selector_opacity(unkac, 128.0f);
}

/**
 * @brief Restore the prior item pair and return to the parent window.
 * @return Always two.
 */
u8 PlanItemGroupWindow::on_cancel()
{
    if (unk14c == 1)
    {
        func_0035D7C0(this, 0);
        return 2;
    }

    AssignedInventorGrid* parent = static_cast<AssignedInventorGrid*>(get_parent_window());

    if (parent != 0)
    {
        ItemCreationSelectedDisplayState* state = unka8;

        if (state != 0)
        {
            if (state->plan_item_group_window != 0)
            {
                state->plan_item_group_window->set_visible(0);
            }

            if (state->inventory_item_type_list != 0)
            {
                state->inventory_item_type_list->set_visible(0);
            }

            state = unka8;
            u8 group = parent->unk1f0;
            state->line_item_ids[group][0] = state->saved_first_plan_item_id;
            state->line_item_ids[group][1] = state->saved_second_plan_item_id;
            state->saved_second_plan_item_id = 0;
            state->saved_first_plan_item_id = 0;
        }

        FieldGridSelector* marker = parent->unkb4;
        marker->LibMovementState::alpha = 128.0f;
        marker->geometry_dirty = 1;
        marker = parent->unkb4;

        if (marker != 0)
        {
            marker->draws_enabled = 1;
        }

        g_menu_runtime->unk10->unk14->set_focus_window(parent);
    }

    return 2;
}

/**
 * @brief Open the related list while the selection widget is active.
 * @return Zero for a missing or inactive selector; one after opening the list.
 */
u8 PlanItemGroupWindow::on_confirm()
{
    FieldSelectionWidget* selector = unkac;

    if (selector == 0)
    {
        return 0;
    }

    bool inactive = !selector->LibMovementState::arrived;

    if (inactive)
    {
        return 0;
    }

    set_selector_opacity(selector, 64.0f);
    unkac->get_selection();
    unk150->set_list_visible(1, 1);
    unk150->set_input_active(1);
    ItemCreationControlState* controls = g_menu_runtime->unk0c;

    if (controls != 0)
    {
        controls->unk9a = 1;
    }

    g_menu_runtime->unk10->unk14->set_focus_window(unk150);
    return 1;
}

/** @brief Refresh the selected mode colors, marker, and related list. */
void PlanItemGroupWindow::on_down_repeat()
{
    if (unkac != 0 && unkac->move_selection(1) != 1)
    {
        u16 raw_index = unkac->get_selection();
        s16 selected = raw_index;

        if (unkac != 0)
        {
            s32 index;

            for (index = 0; index < unkb4; index++)
            {
                ItemCreationListNode* node = func_0036F230(&texts, index);
                LibTextWidget* display = static_cast<LibTextWidget*>(node->value);

                if (index == selected)
                {
                    display->set_tint(0x288080);
                    unkb0->set_underline_target(display);
                }
                else
                {
                    display->set_tint(0x808080);
                }
            }
        }

        u8 selection = (u8)unkac->get_selection();
        unk150->func_slot11c(1, selection);
        unk150->set_list_visible(1, 0);
    }
}

/** @brief Refresh the previous mode colors, marker, and related list. */
void PlanItemGroupWindow::on_up_repeat()
{
    if (unkac != 0 && unkac->move_selection(0) != 1)
    {
        u16 raw_index = unkac->get_selection();
        s16 selected = raw_index;

        if (unkac != 0)
        {
            s32 index;

            for (index = 0; index < unkb4; index++)
            {
                ItemCreationListNode* node = func_0036F230(&texts, index);
                LibTextWidget* display = static_cast<LibTextWidget*>(node->value);

                if (index == selected)
                {
                    display->set_tint(0x288080);
                    unkb0->set_underline_target(display);
                }
                else
                {
                    display->set_tint(0x808080);
                }
            }
        }

        u8 selection = (u8)unkac->get_selection();
        unk150->func_slot11c(1, selection);
        unk150->set_list_visible(1, 0);
    }
}

/**
 * @brief Scale a row index by its spacing.
 * @param index Row index.
 * @param step Distance between rows.
 * @return Offset from the first row.
 */
static inline float row_offset(float index, float step)
{
    return index * step;
}

/**
 * @brief Build the plan window's rows, option list and option selector.
 * @param associated Full resource source word.
 * @return Always 1.
 */
s32 PlanItemGroupWindow::create_widgets(u32 associated)
{
    unkfc[2] = 26.0f;
    unkfc[0] = 20.0f;
    unkfc[1] = 74.0f;
    FieldMenuWindow::create_placed_container(associated, 0, 9, 2200, 20.0f, 72.0f, 0.0f);
    unkbc = new (0) LibPanel;
    lib_panel_init_rectangle(unkbc, 1, 0.0f, 2.0f, 600.0f, 56.0f, 88.0f);
    lib_container_attach_widget(window_container, unkbc);

    for (s32 index = 0; index < 3; index++)
    {
        unk110[index] = new (0) LibTextWidget;
        float offset = row_offset(index, 28.0f);
        float y = 18.0f + offset;
        unk110[index]->init_resource_rectangle(16.0f, y, 0.0f, 0.0f, (s32)associated, 0x1B78, 0);
        unk110[index]->set_scale(0.9f, 0.9f);
        set_text_spacing(unk110[index], -1.0f);
        lib_container_attach_widget(window_container, unk110[index]);
        unk128[index * 2] = new (0) LibTextWidget;
        float marker_y = 16.0f + offset;
        unk128[index * 2]->init_resource_rectangle(210.0f, marker_y, 0.0f, 0.0f, (s32)associated, 0x7E4, 0);
        lib_container_attach_widget(window_container, unk128[index * 2]);
        unk11c[index] = new (0) LibItemCodeWidget;
        lib_item_code_init_rectangle(unk11c[index], 226.0f, y, 323.99997f, 21.599998f, 0, 0, 0);
        unk11c[index]->set_scale(0.9f, 0.9f);
        LibItemCodeWidget* display = unk11c[index];
        display->unkfa = 1;
        display->needs_redraw = 1;
        set_text_spacing(unk11c[index], -1.0f);
        unk11c[index]->set_tint(0x804080FF);
        lib_container_attach_widget(window_container, unk11c[index]);
        unk128[index * 2 + 1] = new (0) LibTextWidget;
        unk128[index * 2 + 1]->init_resource_rectangle(526.0f, marker_y, 0.0f, 0.0f, (s32)associated, 0x7E4, 1);
        lib_container_attach_widget(window_container, unk128[index * 2 + 1]);
        unk140[index] = new (0) LibNumberWidget;
        unk140[index]->init_numeric_resource_rectangle(534.0f, marker_y, 28.0f, 24.0f, 99, (s32)associated, 1);
        lib_container_attach_widget(window_container, unk140[index]);
    }

    unkc0 = new (0) LibPanel;
    lib_panel_init_rectangle(unkc0, 1, 0.0f, 56.0f, 200.0f, 160.0f, 88.0f);
    lib_container_attach_widget(window_container, unkc0);
    unkc4 = new (0) LibPanel;
    lib_panel_init_rectangle(unkc4, 1, 0.0f, 244.0f, 200.0f, 84.0f, 88.0f);
    lib_container_attach_widget(window_container, unkc4);
    unkb4 = 6;

    for (s32 index = 0; index < unkb4; index++)
    {
        unkc8[index] = new (0) LibTextWidget;
        float y = 74.0f + 26.0f * index;
        unkc8[index]->init_resource_rectangle(42.0f, y, 0.0f, 0.0f, (s32)associated, index + 0x1B80, 0);
        set_text_spacing(unkc8[index], -1.0f);
        unkc8[index]->set_scale(0.9f, 0.9f);
        lib_container_attach_widget(window_container, unkc8[index]);
        func_0036F1A0(&texts, unkc8[index]);
        unke0[index] = new (0) ItemCreationOptionResourceDisplay;
        void* allocation = field_get_aligned_allocation(g_menu_runtime->unk20, 14);
        FieldResourceRecord* record = field_find_resource_record(g_menu_runtime->unk20, index + 50);
        unke0[index]->image_buffer = allocation;
        unke0[index]->image_slot = 14;
        unke0[index]->init_image_display(16.0f, y, record);
        lib_container_attach_widget(window_container, unke0[index]);
    }

    unkf8 = new (0) LibTextWidget;
    unkf8->init_resource_rectangle(20.0f, 262.0f, 0.0f, 0.0f, (s32)associated, 0x1B7C, 0);
    lib_container_attach_widget(window_container, unkf8);
    unkfc[3] = 20.0f;
    unkac = new (0) FieldSelectionWidget;
    SelectorColumns columns = SELECTOR_SINGLE_COLUMN;
    SelectorCursor cursor = SELECTOR_CURSOR_FIRST;
    unkac->setup_selection_grid(columns, (u8)unkb4, 1, cursor, 1, unkfc[3], 86.0f, 0.0f, 26.0f);
    lib_container_attach_widget(window_container, unkac);
    LibTextWidget* first = static_cast<LibTextWidget*>(func_0036F230(&texts, 0)->value);
    unkb0 = new (0) FieldTextUnderline;
    unkb0->init_text_underline(first, 0x288080);
    lib_container_attach_widget(window_container, unkb0);

    if (unkac != 0)
    {
        for (s32 index = 0; index < unkb4; index++)
        {
            LibTextWidget* display = static_cast<LibTextWidget*>(func_0036F230(&texts, index)->value);

            if (index == 0)
            {
                display->set_tint(0x288080);
                unkb0->set_underline_target(display);
            }
            else
            {
                display->set_tint(0x808080);
            }
        }
    }

    func_0035E150(this, 0, 0, 0);
    return 1;
}

PlanItemGroupWindow::~PlanItemGroupWindow()
{
}

/**
 * @brief Initialize the plan window for its selection state.
 * @param state Owning selection state.
 */
PlanItemGroupWindow::PlanItemGroupWindow(ItemCreationSelectedDisplayState* state)
{
    unka8 = 0;
    unka8 = state;
    unkac = 0;
    unkb0 = 0;
    unkb4 = 0;
    unkb8 = 0;
    unk150 = 0;

    for (s32 i = 0; i < 6; i++)
    {
        unkc8[i] = 0;
        unke0[i] = 0;
    }

    for (s32 i = 0; i < 4; i++)
    {
        unkfc[i] = 0;
    }

    unkbc = 0;
    unkc0 = 0;
    unkc4 = 0;
    FieldMenuWindow();
}

/**
 * @brief Reset the choice displays and return to the parent when enabled.
 * @return Always two.
 */
u8 InventionPolicyWindow::on_cancel()
{
    set_visible(0);
    unkcc->reset_selection();

    if (unkcc != 0)
    {
        for (s32 index = 0; index < 2; index++)
        {
            LibTextWidget* display = unkb4[index];

            if (index == 0)
            {
                display->set_tint(0x288080);
                unkd0->set_underline_target(display);
            }
            else
            {
                display->set_tint(0x808080);
            }
        }
    }

    u8 mode = unkd4;

    if (mode != 1)
    {
        switch (mode)
        {
        case 0:
            if (unka8 != 0)
            {
                FieldGridSelector* marker = unka8->unkb4;
                marker->LibMovementState::alpha = 128.0f;
                marker->geometry_dirty = 1;
                g_menu_runtime->unk10->unk14->set_focus_window(unka8);
            }

            break;
        }
    }

    return 2;
}

/**
 * @brief Handle the confirmed invention choice.
 * @return Zero for a missing or inactive selector, three when a dialog or the grid takes over, otherwise one.
 */
u8 InventionPolicyWindow::on_confirm()
{
    u16 selected;
    s32 key;
    u8* skill_ids;
    ItemCreationAllocationRecord* records[99];
    s32 label;

    if (this->unkcc == 0)
    {
        return 0;
    }

    bool inactive = !this->unkcc->LibMovementState::arrived;

    if (inactive)
    {
        return 0;
    }

    selected = this->unkcc->get_selection();
    u8 group = this->unka8->unk1f0;
    this->set_visible(0);
    this->unkcc->reset_selection();

    if (this->unkcc != 0)
    {
        for (label = 0; label < 2; label++)
        {
            LibTextWidget* text = this->unkb4[label];

            if (label == 0)
            {
                text->set_tint(0x288080);
                this->unkd0->set_underline_target(text);
            }
            else
            {
                text->set_tint(0x808080);
            }
        }
    }

    switch (this->unkd4)
    {
    case 0:
        if (selected == 0)
        {
            if (this->unka8 != 0)
            {
                this->selection_state->line_item_ids[group][0] = 0;
                this->selection_state->line_item_ids[group][1] = 0;
                this->selection_state->line_plan_modes[(u8)group] = 1;
                item_creation_rebuild_line_target(this->selection_state, group);
                FieldGridSelector* marker = this->unka8->unkb4;
                marker->LibMovementState::alpha = 128.0f;
                marker->geometry_dirty = 1;
                g_menu_runtime->unk10->unk14->set_focus_window(this->unka8);
            }
        }
        else if (this->unkdc != 0)
        {
            AssignedInventorGrid* parent = this->unka8;

            if (parent->unkac != 0)
            {
                parent->unkac->draws_enabled = 0;
            }

            if (parent->unkb0 != 0)
            {
                parent->unkb0->draws_enabled = 0;
            }

            ItemCreationSelectedDisplayState* state = this->selection_state;
            skill_ids = state->line_skill_ids;

            if (skill_ids[this->unkac] == 0)
            {
                if (this->unka8->unkb4 != 0)
                {
                    this->unka8->unkb4->draws_enabled = 1;
                }

                g_menu_runtime->unk10->unk14->set_focus_window(this->unka8);
                return 3;
            }

            s32 slot = state->selected_line_index;
            u8 category = skill_ids[(u16)slot];
            key = 0;

            switch (category)
            {
            case 1:
                key = 20;
                break;
            case 2:
                key = 23;
                break;
            case 3:
                key = 36;
                break;
            case 4:
                key = 37;
                break;
            case 5:
                key = 33;
                break;
            case 6:
                key = 30;
                break;
            case 7:
                key = 31;
                break;
            }

            s32 available = lib_collect_unequipped_allocations(g_game_state, records, (u16)key);
            s32 index;
            ItemCreationSelectedDisplayState* current = this->selection_state;
            u8 line_count = current->line_count;

            for (index = 0; index < line_count; index++)
            {
                if (index != slot && category == current->line_skill_ids[(u16)index] && current->line_plan_modes[(u16)index] >= 2)
                {
                    available--;
                }
            }

            if (available <= 0)
            {
                MissingMaterialsDialog* popup = new (0) MissingMaterialsDialog;
                popup->create_widgets(this->selection_state->get_resource_slot());
                popup->set_parent_window(this->unka8);
                this->selection_state->add_child(popup);
                this->selection_state->set_focus_window(popup);
                return 3;
            }

            current->saved_first_plan_item_id = current->line_item_ids[(u8)slot][0];
            current->saved_second_plan_item_id = current->line_item_ids[(u8)slot][1];
            current->line_item_ids[(u8)slot][1] = 0;
            current->line_item_ids[(u8)slot][0] = 0;
            func_0035D7C0(this->unkdc, 2);
            g_menu_runtime->unk10->unk14->set_focus_window(this->unkdc);
            this->unkdc->set_visible(1);
            this->unke0->set_visible(1);
        }

        break;
    case 1:
        break;
    }

    return 1;
}

/** @brief Move the selector and refresh the choice colors and target marker. */
void InventionPolicyWindow::on_down_repeat()
{
    if (this->unkcc != 0 && this->unkcc->move_selection(1) != 1)
    {
        u16 selected = this->unkcc->get_selection();

        if (this->unkcc != 0)
        {
            s32 index;

            for (index = 0; index < 2; index++)
            {
                LibTextWidget* display = this->unkb4[index];

                if (index == selected)
                {
                    display->set_tint(ITEM_CREATION_COLOR_SELECTED);
                    this->unkd0->set_underline_target(display);
                }
                else
                {
                    display->set_tint(ITEM_CREATION_COLOR_BRIGHT);
                }
            }
        }
    }
}

/** @brief Move the selector and refresh the choice colors and target marker. */
void InventionPolicyWindow::on_up_repeat()
{
    if (this->unkcc != 0 && this->unkcc->move_selection(0) != 1)
    {
        u16 selected = this->unkcc->get_selection();

        if (this->unkcc != 0)
        {
            s32 index;

            for (index = 0; index < 2; index++)
            {
                LibTextWidget* display = this->unkb4[index];

                if (index == selected)
                {
                    display->set_tint(ITEM_CREATION_COLOR_SELECTED);
                    this->unkd0->set_underline_target(display);
                }
                else
                {
                    display->set_tint(ITEM_CREATION_COLOR_BRIGHT);
                }
            }
        }
    }
}

/**
 * @brief Create the two choice displays and their selection widgets.
 * @param associated Full resource source word.
 * @return Zero without a parent, otherwise one.
 */
s32 InventionPolicyWindow::create_widgets(u32 associated)
{
    unka8 = static_cast<AssignedInventorGrid*>(get_parent_window());

    if (unka8 == 0)
    {
        return 0;
    }

    unkbc = 382.0f;
    unkc0[0] = 224.0f;
    unkc0[1] = 302.0f;
    unkc0[2] = 380.0f;
    FieldMenuWindow::create_container(associated, unkbc, unkc0[0], 14);
    unkb0 = new (0) LibPanel;
    lib_panel_init_rectangle(unkb0, 0, 0.0f, 0.0f, 204.0f, 100.0f, 88.0f);
    lib_container_attach_widget(window_container, unkb0);

    for (s32 index = 0; index < 2; index++)
    {
        unkb4[index] = new (0) LibTextWidget;
        unkb4[index]->init_resource_rectangle(20.0f, 20.0f + 32.0f * index, 0.0f, 0.0f, (s32)associated, index + 0x15FD4, 0);
        lib_container_attach_widget(window_container, unkb4[index]);
    }

    unkcc = new (0) FieldSelectionWidget;
    unkcc->setup_selection_grid(1, 2, 1, 0, 1, 16.0f, 32.0f, 0.0f, 32.0f);
    lib_container_attach_widget(window_container, unkcc);
    unkd0 = new (0) FieldTextUnderline;
    unkd0->init_text_underline(unkb4[0], 0x288080);
    lib_container_attach_widget(window_container, unkd0);

    if (unkcc != 0)
    {
        for (s32 index = 0; index < 2; index++)
        {
            LibTextWidget* display = unkb4[index];

            if (index == 0)
            {
                display->set_tint(0x288080);
                unkd0->set_underline_target(display);
            }
            else
            {
                display->set_tint(0x808080);
            }
        }
    }

    return 1;
}

InventionPolicyWindow::~InventionPolicyWindow()
{
}

/**
 * @brief Initialize the invention choices for their selection state.
 * @param state Owning selection state.
 */
InventionPolicyWindow::InventionPolicyWindow(ItemCreationSelectedDisplayState* state)
{
    unka8 = 0;
    unkac = 0;
    unkb0 = 0;
    unkb4[0] = 0;
    unkb4[1] = 0;
    unkbc = 0;
    unkc0[0] = 0;
    unkc0[1] = 0;
    unkc0[2] = 0;
    unkcc = 0;
    unkd0 = 0;
    unkd4 = 0;
    selection_state = 0;
    selection_state = state;
    unkdc = 0;
    unke0 = 0;
}

/**
 * @brief Apply the selectable creation-skill color and selected row marker.
 * @param object Creation-skill selection window.
 * @param text Skill-label display.
 * @param index Zero-based skill row.
 * @param selected Selected skill row.
 * @param mask Facility bit enabling this creation skill.
 */
static inline void highlight_skill_label(CreationSkillWindow* object, LibTextWidget* text, s32 index, u16 selected, u16 mask)
{
    if (object->selectable_skill_mask & mask)
    {
        text->tint = 0x808080;
        text->needs_redraw = 1;

        if (index == selected)
        {
            text->tint = 0x288080;
            text->needs_redraw = 1;
            object->skill_marker->set_underline_target(text);
            object->skill_marker->visible = 1;
        }
    }
}

/**
 * @brief Update creation-skill colors and the selected skill marker.
 * @param object Creation-skill selection window.
 * @param selected Selected skill row.
 */
void item_creation_update_skill_labels(CreationSkillWindow* object, u16 selected)
{
    for (s32 index = 0; index < 8; index++)
    {
        LibTextWidget* text = object->skill_labels[index];

        if (text != 0)
        {
            text->tint = 0x505050;
            text->needs_redraw = 1;
        }
    }

    if (object->skill_marker != 0)
    {
        object->skill_marker->visible = 0;
    }

    for (s32 index = 0; index < 8; index++)
    {
        ItemCreationSelectedDisplayState* state = object->selection_state;
        LibTextWidget* text = object->skill_labels[index];

        if (state->workshop_skill_enabled[(u8)(index + 1) - 1] != 0)
        {
            if (text != 0)
            {
                text->tint = 0x505080;
                text->needs_redraw = 1;
            }

            switch (index + 1)
            {
            case 1:
                highlight_skill_label(object, text, index, selected, ITEM_CREATION_FACILITY_COOK);
                break;
            case 2:
                highlight_skill_label(object, text, index, selected, ITEM_CREATION_FACILITY_ALCH);
                break;
            case 3:
                highlight_skill_label(object, text, index, selected, ITEM_CREATION_FACILITY_CRFT);
                break;
            case 4:
                highlight_skill_label(object, text, index, selected, ITEM_CREATION_FACILITY_CMPD);
                break;
            case 5:
                highlight_skill_label(object, text, index, selected, ITEM_CREATION_FACILITY_SMTH);
                break;
            case 6:
                highlight_skill_label(object, text, index, selected, ITEM_CREATION_FACILITY_WRIT);
                break;
            case 7:
                highlight_skill_label(object, text, index, selected, ITEM_CREATION_FACILITY_ENG);
                break;
            case 8:
                highlight_skill_label(object, text, index, selected, ITEM_CREATION_FACILITY_SYTH);
                break;
            }
        }
    }
}

/**
 * @brief Reset the skill selection and handle the current return mode.
 * @return Always two.
 */
u8 CreationSkillWindow::on_cancel()
{
    set_visible(0);
    skill_selector->reset_selection();
    item_creation_update_skill_labels(this, 0);

    switch (unkdc)
    {
    case 0:
        if (unkac != 0)
        {
            FieldGridSelector* marker = unkac->unkb4;
            marker->LibMovementState::alpha = 128.0f;
            marker->geometry_dirty = 1;
            g_menu_runtime->unk10->unk14->set_focus_window(unkac);
        }

        break;
    case 1:
        unkdc = 0;
        break;
    }

    return 2;
}

// The plan mode is stored in a byte; the comparison constant is a full-width enum.
#pragma enumsalwaysint off
/** Plan mode of a creation line, as stored in its byte. */
enum PlanMode
{
    PLAN_MODE_NONE,
    PLAN_MODE_FIXED
};
#pragma enumsalwaysint reset

/** Plan mode value the selection compares against. */
enum PlanModeValue
{
    PLAN_MODE_VALUE_FIXED = 1
};

u8 CreationSkillWindow::on_confirm()
{
    FieldSelectionWidget* selector = skill_selector;

    if (selector == 0)
    {
        return 0;
    }

    bool inactive = !selector->LibMovementState::arrived;

    if (inactive)
    {
        return 0;
    }

    u8 group;
    u16 selected = selector->get_selection();
    s32 option = selected + 1;

    if (selection_state->workshop_skill_enabled[(u8)option - 1] == 0)
    {
        return 3;
    }

    if ((selectable_skill_mask & (1 << selected)) == 0)
    {
        return 3;
    }

    set_visible(0);
    skill_selector->reset_selection();
    item_creation_update_skill_labels(this, 0);
    PlanModeValue fixed = PLAN_MODE_VALUE_FIXED;

    switch (unkdc)
    {
    case 0:
        if (unkac != 0)
        {
            group = unkac->unk1f0;

            if (option == 8)
            {
                ItemCreationAllocationRecord* records[99];
                s32 count = lib_collect_unequipped_allocations(g_game_state->records, records, 32);
                s32 index;
                u8 groups = selection_state->line_count;

                for (index = 0; index < groups; index++)
                {
                    if (index != (u8)group && selection_state->line_skill_ids[(u16)index] == 8 && selection_state->line_plan_modes[(u16)index] == 3)
                    {
                        count--;
                    }
                }

                AssignedInventorGrid* parent = unkac;

                if (parent->unkac != 0)
                {
                    parent->unkac->draws_enabled = 0;
                }

                if (parent->unkb0 != 0)
                {
                    parent->unkb0->draws_enabled = 0;
                }

                if (count <= 0)
                {
                    MissingMaterialsDialog* popup = new (0) MissingMaterialsDialog;
                    popup->create_widgets(selection_state->get_resource_slot());
                    popup->set_parent_window(unkac);
                    selection_state->add_child(popup);
                    selection_state->set_focus_window(popup);
                    return 3;
                }

                ItemCreationSelectedDisplayState* state = selection_state;
                state->saved_first_plan_item_id = state->line_item_ids[(u8)group][0];
                state->saved_second_plan_item_id = state->line_item_ids[(u8)group][1];
                state->line_item_ids[(u8)group][1] = 0;
                state->line_item_ids[(u8)group][0] = 0;
                func_0035D7C0(unke0, 0);
                unke0->set_visible(1);
                unke4->set_visible(1);
                return 1;
            }

            ItemCreationSelectedDisplayState* state = selection_state;

            if (state != 0)
            {
                s32 line = (u8)group;
                PlanMode status = (PlanMode)state->line_plan_modes[line];
                u8* entry = state->line_skill_ids;
                entry += (u8)group;

                if (*entry != option)
                {
                    *entry = option;
                    selection_state->line_item_ids[line][0] = 0;
                    selection_state->line_item_ids[line][1] = 0;

                    if (status != fixed)
                    {
                        selection_state->line_plan_modes[line] = 0;
                    }
                }
            }

            item_creation_rebuild_line_target(selection_state, group);
            FieldGridSelector* marker = unkac->unkb4;
            marker->LibMovementState::alpha = 128.0f;
            marker->geometry_dirty = 1;
            g_menu_runtime->unk10->unk14->set_focus_window(unkac);
        }

        break;
    case 1:
        break;
    }

    return 1;
}

/**
 * @brief Refresh the creation-skill display after selection movement.
 */
void CreationSkillWindow::on_down_repeat()
{
    if (skill_selector != 0 && skill_selector->move_selection(1) != 1)
    {
        u16 selected = skill_selector->get_selection();
        item_creation_update_skill_labels(this, selected);
    }
}

/**
 * @brief Refresh the creation-skill display after selection movement.
 */
void CreationSkillWindow::on_up_repeat()
{
    if (skill_selector != 0 && skill_selector->move_selection(0) != 1)
    {
        u16 selected = skill_selector->get_selection();
        item_creation_update_skill_labels(this, selected);
    }
}

/**
 * @brief Create the eight creation-skill labels and selection widgets.
 * @param associated Full resource source word.
 * @return Zero without a parent, otherwise one.
 */
s32 CreationSkillWindow::create_widgets(u32 associated)
{
    unkac = static_cast<AssignedInventorGrid*>(get_parent_window());

    if (unkac == 0)
    {
        return 0;
    }

    FieldMenuWindow::create_container(associated, 312.0f, 224.0f, 14);
    panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 96.0f, 248.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);

    for (s32 index = 0; index < 8; index++)
    {
        skill_labels[index] = new (0) LibTextWidget;
        skill_labels[index]->init_resource_rectangle(20.0f, 12.0f + 28.0f * index, 0.0f, 0.0f, (s32)associated, index + ITEM_CREATION_SKILL_LABEL_BASE, 0);
        lib_container_attach_widget(window_container, skill_labels[index]);

        if (selection_state->workshop_skill_enabled[(u8)(index + 1) - 1] != 0)
        {
            skill_labels[index]->set_tint(0x808080);
        }
        else
        {
            skill_labels[index]->set_tint(0x505050);
        }
    }

    skill_selector = new (0) FieldSelectionWidget;
    skill_selector->setup_selection_grid(1, 8, 1, 0, 1, 16.0f, 24.0f, 0.0f, 28.0f);
    lib_container_attach_widget(window_container, skill_selector);
    skill_marker = new (0) FieldTextUnderline;
    skill_marker->init_text_underline(skill_labels[0], 0x288080);
    lib_container_attach_widget(window_container, skill_marker);
    item_creation_update_skill_labels(this, 0);
    return 1;
}

CreationSkillWindow::~CreationSkillWindow()
{
}

/**
 * @brief Initialize the creation-skill window for its selection state.
 * @param state Owning selection state.
 */
CreationSkillWindow::CreationSkillWindow(ItemCreationSelectedDisplayState* state)
{
    selection_state = 0;
    selection_state = state;
    unkac = 0;
    panel = 0;
    skill_labels[0] = 0;
    skill_labels[1] = 0;
    skill_labels[2] = 0;
    skill_labels[3] = 0;
    skill_labels[4] = 0;
    skill_labels[5] = 0;
    skill_labels[6] = 0;
    skill_labels[7] = 0;
    skill_selector = 0;
    skill_marker = 0;
    unkdc = 0;
    selectable_skill_mask = 0;
}

/**
 * @brief Return the creation-skill channels an inventor can be assigned to.
 * @param inventor_id Inventor ID.
 * @return All nine channels for a party inventor, otherwise the NPC's one skill channel.
 */
static inline u16 inventor_channel_mask(u8 inventor_id)
{
    if (is_party_inventor(inventor_id))
    {
        return 0x1FF;
    }

    return (u16)(1 << (inventor_talent_record(inventor_id - 1)->skill - 1));
}

/**
 * @brief Restrict the permitted channels by an assigned inventor.
 * @param mask Channel mask to narrow.
 * @param value Inventor option code, or zero for an empty slot.
 */
static inline void restrict_channels(u32& mask, u8 value)
{
    if (value > 0)
    {
        ItemCreationInventorRecord* record = detail_record(option_list_index(value));

        if (record)
        {
            mask &= inventor_channel_mask(record->inventor_id);
        }
    }
}

/** @brief Refresh the selected groups and clear assignments outside their permitted channels. */
void AssignedInventorGrid::update()
{
    ItemCreationSelectedDisplayState* state = static_cast<ItemCreationSelectedDisplayState*>(g_menu_runtime->unk10->unk14);

    for (s32 index = 0; index < state->line_count; index++)
    {
        u8* channel = &state->line_skill_ids[(u16)index];

        if (*channel > 0)
        {
            u32 mask = 0;
            u32 first = state->assigned_inventor_option_codes[(u16)(index * 3)];

            if (first != 0 || state->assigned_inventor_option_codes[(u16)(index * 3 + 1)] != 0 || state->assigned_inventor_option_codes[(u16)(index * 3 + 2)] != 0)
            {
                for (s32 slot = 0; slot < 8; slot++)
                {
                    if (this->unka8->workshop_skill_enabled[(u8)(slot + 1) - 1])
                    {
                        mask |= 1 << slot;
                    }
                }

                restrict_channels(mask, first);
                restrict_channels(mask, state->assigned_inventor_option_codes[(u16)(index * 3 + 1)]);
                restrict_channels(mask, state->assigned_inventor_option_codes[(u16)(index * 3 + 2)]);
            }

            if (mask == 0 || !(mask & (1 << (*channel - 1))))
            {
                state->line_skill_ids[(u8)index] = 0;
                state->line_plan_modes[(u8)index] = 0;
                state->line_item_ids[(u16)index][0] = 0;
                state->line_item_ids[(u16)index][1] = 0;
                state->line_fol_costs[index] = 0;
                item_creation_rebuild_line_target(state, index);
            }
        }

        u16 selected = *channel;
        u16 status = state->line_plan_modes[(u16)index];

        if (selected)
        {
            this->unk1fc[index] = selected + 0x3457;
            lib_text_set_resource(this->unk194[index], this->get_resource_slot(), this->unk1fc[index], 0);
        }
        else
        {
            this->unk1fc[index] = 0x15FDD;
            lib_text_set_resource(this->unk194[index], this->get_resource_slot(), this->unk1fc[index], 0);
        }

        if (selected == 8)
        {
            this->unk208[index] = 0x15FD6;
            lib_text_set_resource(this->unk1a0[index], this->get_resource_slot(), this->unk208[index], 0);
            this->unk1a0[index]->set_tint(0x505050);
        }
        else if (status)
        {
            this->unk208[index] = status + 0x15FD3;
            lib_text_set_resource(this->unk1a0[index], this->get_resource_slot(), this->unk208[index], 0);
            this->unk1a0[index]->set_tint(0x808080);
        }
        else
        {
            this->unk208[index] = 0x15FDD;
            lib_text_set_resource(this->unk1a0[index], this->get_resource_slot(), this->unk208[index], 0);
            this->unk1a0[index]->set_tint(0x808080);
        }

        LibNumberWidget* image = this->unk1ac[index];
        image->numeric_value = state->line_fol_costs[index];
        image->needs_redraw = 1;
    }
}

void func_00360E60(AssignedInventorGrid* object, u16 mode)
{
    s32 index;

    switch (mode)
    {
    case 1:
        if (object->unkb4 != 0)
        {
            set_grid_visible(object->unkb4, 1);
        }

        func_00361220(object);
        break;
    case 0:
        if (object->unka8->inventor_swap_stage != 1)
        {
            if (object->unkac != 0)
            {
                set_grid_visible(object->unkac, 0);
            }

            if (object->unkb0 != 0)
            {
                set_grid_visible(object->unkb0, 0);
            }
        }
        else
        {
            if (object->unkb4 != 0)
            {
                set_grid_visible(object->unkb4, 0);
            }
        }

        for (index = 0; index < 9; index++)
        {
            object->unkb8[index]->visible = 0;
        }

        for (index = 0; index < 12; index++)
        {
            object->unkdc[index]->visible = 0;
            object->unk10c[index]->visible = 0;
        }

        break;
    }
}

/**
 * @brief Hide the inventor detail window or update the assigned-grid selection.
 * @param object Assigned inventor grid.
 */
void func_00360FD0(AssignedInventorGrid* object)
{
    if (object->unka8 != 0 && object->unkb4 != 0)
    {
        s16 index = object->unkb4->selected;

        if ((u32)(index - 3) <= 1U || (u32)(index - 8) <= 1U || index == 13 || index == 14)
        {
            InventorInformationWindow* details = object->unka8->inventor_information_window;

            if (details != 0)
            {
                details->set_visible(0);
                details->toggle_state = 0;
            }

            return;
        }

        if ((u32)(index - 5) <= 1U || index == 7)
        {
            index -= 2;
        }

        if ((u32)(index - 10) <= 1U || index == 12)
        {
            index -= 4;
        }

        item_creation_show_inventor_information(object->unka8, object, index);
    }
}

/**
 * @brief Update the selection grids and the window's display activation.
 * @tparam Window Window type with primary, alternate and selected grids.
 * @param object Selection window.
 * @param enabled Full-word display flag; zero disables the grids.
 */
template <class Window>
static inline void update_selection_markers(Window* object, u32 enabled)
{
    if (object->unkac)
    {
        if (enabled)
        {
            if (object == g_menu_runtime->unk10->unk14->get_focus_window())
            {
                if (object->unkb4 == object->unkac)
                {
                    set_grid_visible(object->unkac, 1);
                }
                else
                {
                    set_grid_visible(object->unkac, 0);
                }
            }
            else
            {
                set_grid_visible(object->unkac, 0);
            }
        }
        else
        {
            set_grid_visible(object->unkac, 0);
        }
    }

    if (object->unkb0)
    {
        if (enabled)
        {
            if (object == g_menu_runtime->unk10->unk14->get_focus_window())
            {
                if (object->unkb4 == object->unkb0)
                {
                    set_grid_visible(object->unkb0, 1);
                }
                else
                {
                    set_grid_visible(object->unkb0, 0);
                }
            }
            else
            {
                set_grid_visible(object->unkb0, 0);
            }
        }
        else
        {
            set_grid_visible(object->unkb0, 0);
        }
    }

    object->set_visible(enabled);
}

/**
 * @brief Update the two selection markers, then set the window activation.
 * @param object Nine-slot window.
 * @param active Activation value.
 */
void func_003610D0(AssignedInventorGrid* object, u32 active)
{
    update_selection_markers(object, active);
}

void func_00361220(AssignedInventorGrid* object)
{
    s16 selected;

    if (object->unkb4 != 0)
    {
        selected = object->unkb4->selected;

        for (s32 index = 0; index < 9; index++)
        {
            object->unkb8[index]->visible = 0;
        }

        for (s32 index = 0; index < 12; index++)
        {
            object->unkdc[index]->visible = 0;
            object->unk10c[index]->visible = 0;
        }

        if (object->unka8->line_count != 0 && object->unkb4->draws_enabled != 0)
        {
            switch (selected)
            {
            case 0:
                object->unkb8[0]->visible = 1;
                break;
            case 1:
                object->unkb8[1]->visible = 1;
                break;
            case 2:
                object->unkb8[2]->visible = 1;
                break;
            case 3:
                object->unkdc[0]->visible = 1;
                object->unkdc[1]->visible = 1;
                object->unkdc[2]->visible = 1;
                object->unkdc[3]->visible = 1;
                break;
            case 4:
                object->unk10c[0]->visible = 1;
                object->unk10c[1]->visible = 1;
                object->unk10c[2]->visible = 1;
                object->unk10c[3]->visible = 1;
                break;
            case 5:
                object->unkb8[3]->visible = 1;
                break;
            case 6:
                object->unkb8[4]->visible = 1;
                break;
            case 7:
                object->unkb8[5]->visible = 1;
                break;
            case 8:
                object->unkdc[4]->visible = 1;
                object->unkdc[5]->visible = 1;
                object->unkdc[6]->visible = 1;
                object->unkdc[7]->visible = 1;
                break;
            case 9:
                object->unk10c[4]->visible = 1;
                object->unk10c[5]->visible = 1;
                object->unk10c[6]->visible = 1;
                object->unk10c[7]->visible = 1;
                break;
            case 10:
                object->unkb8[6]->visible = 1;
                break;
            case 11:
                object->unkb8[7]->visible = 1;
                break;
            case 12:
                object->unkb8[8]->visible = 1;
                break;
            case 13:
                object->unkdc[8]->visible = 1;
                object->unkdc[9]->visible = 1;
                object->unkdc[10]->visible = 1;
                object->unkdc[11]->visible = 1;
                break;
            case 14:
                object->unk10c[8]->visible = 1;
                object->unk10c[9]->visible = 1;
                object->unk10c[10]->visible = 1;
                object->unk10c[11]->visible = 1;
                break;
            }
        }
    }
}

/**
 * @brief Refresh the nine assigned-inventor portraits and their inventor IDs.
 * @param object Inventor grid for the three development lines.
 */
void func_003614B0(AssignedInventorGrid* object)
{
    void* allocation;
    u32 portrait_index;
    s32 slot_index;
    u32 inventor_option_code;
    FieldResourceRecord* record;

    object->unk190 = 0;

    for (slot_index = 0; slot_index < 9; slot_index++)
    {
        inventor_option_code = object->unka8->assigned_inventor_option_codes[(u16)slot_index];

        if (inventor_option_code != 0)
        {
            portrait_index = (u8)inventor_resource_index(inventor_option_code);
            allocation = field_get_aligned_allocation(g_menu_runtime->unk20, portrait_index);
            record = field_find_resource_record(g_menu_runtime->unk20, 0x51);
            object->unk13c[slot_index]->replace_image(allocation, record, portrait_index);
            object->unk13c[slot_index]->visible = 1;
            object->unk190++;
            object->unk1f2[slot_index] = option_list_index(inventor_option_code);
        }
        else
        {
            object->unk13c[slot_index]->visible = 0;
            object->unk1f2[slot_index] = 0;
        }
    }
}

/**
 * @brief Apply the selected three-component item.
 * @return Action status.
 */
u8 AssignedInventorGrid::on_square()
{
    if (unk214 == 0)
    {
        return 0;
    }

    if (unka8->requested_window_group != 1)
    {
        return 0;
    }

    if (unka8->inventor_swap_stage == 1)
    {
        return 3;
    }

    for (s32 index = 0; index < 3; index++)
    {
        unk218[index] = 0;
        unk21b[index] = 0;
    }

    u8 active_count = 0;

    for (s32 index = 0; index < unk1f1; index++)
    {
        unk218[index] = func_003623C0(this, index);

        if (unk218[index] != 0)
        {
            if (unk1fc[index] != 0 && unk208[index] != 0)
            {
                unk21b[index] = 1;
            }
            else
            {
                unk21b[index] = 0;
            }

            active_count++;
        }
        else if (unk1fc[index] == 0 && unk208[index] == 0)
        {
            unk21b[index] = 1;
        }
        else
        {
            unk21b[index] = 0;
        }
    }

    if (active_count == 0)
    {
        return 3;
    }

    s32 index;

    for (index = 0; index < 3; index++)
    {
        if ((s32)unka8->line_fol_costs[index] > 0)
        {
            break;
        }
    }

    if (index == 3)
    {
        return 3;
    }

    u32 value = checked_fol(g_menu_runtime->unk00);
    ItemCreationSelectedDisplayState* state = unka8;

    if (value < state->line_fol_costs[2] + (state->line_fol_costs[0] + state->line_fol_costs[1]))
    {
        InsufficientFolDialog* popup = new (0) InsufficientFolDialog;
        popup->create_widgets(unka8->get_resource_slot());
        popup->set_parent_window(this);
        unka8->add_child(popup);
        unka8->set_focus_window(popup);

        if (unkb4 != 0)
        {
            unkb4->draws_enabled = 0;
        }

        return 3;
    }

    StartInventingDialog* child = unk214;

    for (index = 0; index < 3; index++)
    {
        child->line_development_requests[index] = 0;
    }

    for (s32 part = 0; part < unk1f1; part++)
    {
        if (unk218[part] != 0 || unk21b[part] != 0)
        {
            if (unk218[part] == 1 && unk21b[part] == 0)
            {
                StartInventingDialog* reset = unk214;

                for (s32 flag = 0; flag < 3; flag++)
                {
                    reset->line_development_requests[flag] = 0;
                }

                return 3;
            }

            if (unk218[part] == 1 && unk21b[part] == 1)
            {
                unk214->line_development_requests[part] = 1;
            }
        }
    }

    if (unkb4 != 0)
    {
        unkb4->draws_enabled = 0;
    }

    child = unk214;
    child->set_visible(1);
    LibTextWidget* first = child->yes_label;
    first->tint = ITEM_CREATION_COLOR_BRIGHT;
    first->needs_redraw = 1;
    LibTextWidget* second = child->no_label;
    second->tint = ITEM_CREATION_COLOR_SELECTED;
    second->needs_redraw = 1;
    child->selection_marker->set_underline_target(child->no_label);
    child->choice_selector->set_selection(1);
    g_menu_runtime->unk10->unk14->set_focus_window(unk214);
    return 1;
}

/**
 * @brief Toggle information for the selected inventor.
 * @return One when available, or zero for a non-inventor cell or missing state.
 */
u8 AssignedInventorGrid::on_triangle()
{
    u8 active;

    if (unka8 == 0)
    {
        return 0;
    }

    if (unkb4 == 0)
    {
        return 0;
    }

    s16 index = unkb4->selected;

    if ((u32)(index - 3) <= 1U || (u32)(index - 8) <= 1U || index == 13 || index == 14)
    {
        return 0;
    }

    func_00360FD0(this);
    InventorInformationWindow* details = unka8->inventor_information_window;

    if (details != 0)
    {
        active = !details->toggle_state;
        details->set_visible(active);
        details->toggle_state = active;
    }

    return 1;
}

/**
 * @brief Restore the active selection window or leave item selection.
 * @return Two when handled; zero when inactive.
 */
u8 AssignedInventorGrid::on_cancel()
{
    ItemCreationSelectedDisplayState* state = unka8;

    if (state == 0)
    {
        return 0;
    }

    if (unkb4 == 0)
    {
        return 0;
    }

    if (state->requested_window_group != 1)
    {
        return 0;
    }

    if (state->inventor_swap_stage == 1 && state->swap_source_grid != this)
    {
        AvailableInventorGrid* other = state->available_inventor_grid;
        FieldGridSelector* primary = unkac;
        primary->LibMovementState::alpha = 128.0f;
        primary->geometry_dirty = 1;
        set_grid_visible(unkb0, 0);
        FieldGridSelector* alternate = unkb0;
        alternate->index = unkac->selected;
        sync_grid_selection(alternate);
        glide_to_grid_cell(unkb0);
        unkb4 = unkac;
        func_00361220(this);
        primary = other->unkac;
        primary->LibMovementState::alpha = 128.0f;
        primary->geometry_dirty = 1;
        set_grid_visible(other->unkb0, 0);
        alternate = other->unkb0;
        alternate->index = other->unkac->selected;
        sync_grid_selection(alternate);
        glide_to_grid_cell(other->unkb0);
        other->unkb4 = other->unkac;

        if (other->unkb4 != 0)
        {
            s16 selected = other->unkb4->selected;

            for (s32 index = 0; index < 14; index++)
            {
                if (selected == index)
                {
                    other->unkb8[index]->visible = 1;
                }
                else
                {
                    other->unkb8[index]->visible = 0;
                }
            }
        }

        unka8->set_focus_window(other);
        unkac->draws_enabled = 0;
        unkb0->draws_enabled = 0;

        for (s32 index = 0; index < 9; index++)
        {
            unkb8[index]->visible = 0;
        }

        item_creation_select_inventor_for_swap(unka8, this, -1);
    }
    else
    {
        item_creation_select_inventor_for_swap(state, this, -1);

        if (unkb4 == unkb0)
        {
            FieldGridSelector* primary = unkac;
            primary->LibMovementState::alpha = 128.0f;
            primary->geometry_dirty = 1;
            set_grid_visible(unkb0, 0);
            FieldGridSelector* alternate = unkb0;
            alternate->index = unkac->selected;
            sync_grid_selection(alternate);
            glide_to_grid_cell(unkb0);
            unkb4 = unkac;
            func_00361220(this);
        }
        else
        {
            ItemCreationSelectedDisplayState* state = unka8;
            state->requested_window_group = 0;
            switch_music_track(g_field_context_ref->context->sounds, state->unk1f0, 0, 0);
            state = unka8;
            state->swap_destination_grid = 0;
            state->swap_source_grid = 0;
            state->swap_destination_slot_index = -1;
            state->swap_source_slot_index = -1;
            state->inventor_swap_stage = 0;
        }
    }

    return 2;
}

/**
 * @brief Read the creation-skill bits for an assigned inventor.
 * @param inventor_id One-based runtime inventor record ID.
 * @return Skill bits.
 */
static inline u32 assigned_inventor_skill_mask(s32 inventor_id)
{
    return inventor_skill_mask(runtime_inventor_record(g_game_state, static_cast<u8>(inventor_id))->inventor_id);
}

/**
 * @brief Intersect the selected line's inventor skill bits.
 * @param object Assigned-inventor grid.
 * @return Shared skill bits, or zero for an empty line.
 */
static inline u16 assigned_selection_skill_mask(AssignedInventorGrid* object)
{
    u16 first_mask = 0x1FF;
    u16 second_mask = 0x1FF;
    u16 third_mask = 0x1FF;
    u32 first = 0;
    u32 second = 0;
    u32 third = 0;

    switch (object->unk1f0)
    {
    case 0:
        first = object->unk1f2[0];
        second = object->unk1f2[1];
        third = object->unk1f2[2];
        break;
    case 1:
        first = object->unk1f2[3];
        second = object->unk1f2[4];
        third = object->unk1f2[5];
        break;
    case 2:
        first = object->unk1f2[6];
        second = object->unk1f2[7];
        third = object->unk1f2[8];
        break;
    }

    u16 count = 0;

    if (first != 0)
    {
        first_mask = assigned_inventor_skill_mask(first);
        count++;
    }

    if (second != 0)
    {
        second_mask = assigned_inventor_skill_mask(second);
        count++;
    }

    if (third != 0)
    {
        third_mask = assigned_inventor_skill_mask(third);
        count++;
    }

    if (count)
    {
        return first_mask & second_mask & third_mask;
    }

    return 0;
}

/**
 * @brief Open the selected line's skill or policy window, or start swapping an inventor.
 * @return Zero when inactive, one when handled, or three when unavailable.
 */
u8 AssignedInventorGrid::on_confirm()
{
    ItemCreationSelectedDisplayState* state = this->unka8;

    if (state == 0)
    {
        return 0;
    }

    FieldGridSelector* marker = this->unkb4;

    if (marker == 0)
    {
        return 0;
    }

    bool inactive = !marker->LibMovementState::arrived;

    if (inactive)
    {
        return 0;
    }

    if (state->requested_window_group != 1)
    {
        return 0;
    }

    LibPoint2* position;
    s16 selected = marker->selected;
    position = &marker->LibMovementState::position;

    if (selected == 3 || selected == 8 || selected == 13)
    {
        if (this->unk1e8 != 0)
        {
            this->unk1f0 = (u8)((selected + 1) % 4);
            u16 mask = assigned_selection_skill_mask(this);
            CreationSkillWindow* choices = this->unk1e8;
            choices->selectable_skill_mask = mask;
            item_creation_update_skill_labels(choices, 0);
            FieldGridSelector* marker = this->unkb4;
            marker->LibMovementState::alpha = 64.0f;
            marker->geometry_dirty = 1;
            this->unk1e8->set_visible(1);
            static_cast<ItemCreationSelectedDisplayState*>(g_menu_runtime->unk10->unk14)->selected_line_index = this->unk1f0;
            g_menu_runtime->unk10->unk14->set_focus_window(this->unk1e8);
        }

        return 1;
    }

    if (selected == 4 || selected == 9 || selected == 14)
    {
        if (this->unk1ec != 0)
        {
            this->unk1f0 = (u8)((selected + 1) / 5 - 1);
            u8 first = 0;
            u8 second = 0;
            u8 third = 0;

            switch (this->unk1f0)
            {
            case 0:
                first = this->unk1f2[0];
                second = this->unk1f2[1];
                third = this->unk1f2[2];
                break;
            case 1:
                first = this->unk1f2[3];
                second = this->unk1f2[4];
                third = this->unk1f2[5];
                break;
            case 2:
                first = this->unk1f2[6];
                second = this->unk1f2[7];
                third = this->unk1f2[8];
                break;
            }

            if (first == 0 && second == 0 && third == 0)
            {
                return 3;
            }

            if (this->unk208[this->unk1f0] == 0x15FD6)
            {
                return 3;
            }

            FieldGridSelector* marker = this->unkb4;
            marker->LibMovementState::alpha = 64.0f;
            marker->geometry_dirty = 1;
            s32 index = this->unk1f0;
            InventionPolicyWindow* choice = this->unk1ec;

            if (index >= 0 && index < 4)
            {
                choice->unkac = index;
                LibContainer* container = choice->get_container();

                if (container != 0)
                {
                    LibCallbackTransform& transform = static_cast<LibCallbackTransform&>(*container);
                    func_44B190(&transform, choice->unkbc, choice->unkc0[choice->unkac]);
                }
            }

            this->unk1ec->set_visible(1);
            static_cast<ItemCreationSelectedDisplayState*>(g_menu_runtime->unk10->unk14)->selected_line_index = this->unk1f0;
            g_menu_runtime->unk10->unk14->set_focus_window(this->unk1ec);
        }

        return 1;
    }

    s32 index = 0;

    switch (selected)
    {
    case 0:
    case 1:
    case 2:
        index = selected;
        break;
    case 5:
    case 6:
    case 7:
        index = selected - 2;
        break;
    case 10:
    case 11:
    case 12:
        index = selected - 4;
        break;
    }

    item_creation_select_inventor_for_swap(state, this, (s16)index);

    if (this->unka8->inventor_swap_stage == 1)
    {
        FieldGridSelector* primary = this->unkac;
        primary->LibMovementState::alpha = 96.0f;
        primary->geometry_dirty = 1;
        float x = position->x;
        float y = position->y;
        FieldGridSelector* alternate = this->unkb0;
        alternate->LibMovementState::position.x = x;
        alternate->LibMovementState::position.y = y;
        alternate->LibMovementState::arrived = 1;
        alternate->geometry_dirty = 1;
        set_grid_visible(this->unkb0, 1);
        alternate = this->unkb0;
        alternate->index = selected;
        sync_grid_selection(alternate);
        glide_to_grid_cell(this->unkb0);
        this->unkb4 = this->unkb0;
    }

    return 1;
}

/**
 * @brief Test whether a development line contains any assigned inventor.
 * @param object Assigned-inventor grid containing three lines of inventor IDs.
 * @param line_index Development-line index from zero through two.
 * @return One when the line contains an inventor, or zero for an empty or invalid line.
 */
u8 func_003623C0(AssignedInventorGrid* object, u8 line_index)
{
    u8 present;
    u8 first_inventor_id = 0;
    u8 second_inventor_id = 0;
    u8 third_inventor_id = 0;

    switch (line_index)
    {
    case 0:
        first_inventor_id = object->unk1f2[0];
        second_inventor_id = object->unk1f2[1];
        third_inventor_id = object->unk1f2[2];
        break;
    case 1:
        first_inventor_id = object->unk1f2[3];
        second_inventor_id = object->unk1f2[4];
        third_inventor_id = object->unk1f2[5];
        break;
    case 2:
        first_inventor_id = object->unk1f2[6];
        second_inventor_id = object->unk1f2[7];
        third_inventor_id = object->unk1f2[8];
        break;
    }

    if (first_inventor_id == 0 && second_inventor_id == 0 && third_inventor_id == 0)
    {
        present = 0;
    }
    else
    {
        present = 1;
    }

    return present;
}

/** @brief Move the active nine-slot marker right and refresh its selected detail. */
void AssignedInventorGrid::on_right()
{
    if (unkb4 == unkb0 || unka8->inventor_swap_stage == 1)
    {
        s16 index = unkb4->selected;

        if (index == 2)
        {
            if (unkb4 != 0)
            {
                select_grid_cell(unkb4, 0);
            }

            func_00361220(this);
            resident_sound_play(g_sound, 0, 0, 0, 127, 64, 0);
            return;
        }
        else if (index == 7)
        {
            if (unkb4 != 0)
            {
                select_grid_cell(unkb4, 5);
            }

            func_00361220(this);
            resident_sound_play(g_sound, 0, 0, 0, 127, 64, 0);
            return;
        }
        else if (index == 12)
        {
            if (unkb4 != 0)
            {
                select_grid_cell(unkb4, 10);
            }

            func_00361220(this);
            resident_sound_play(g_sound, 0, 0, 0, 127, 64, 0);
            return;
        }
    }

    if (unkb4 != 0 && unkb4->process_direction(2) != 1)
    {
        func_00361220(this);
        func_00360FD0(this);
    }
}

/** @brief Move the active nine-slot marker left and refresh its selected detail. */
void AssignedInventorGrid::on_left()
{
    if (unkb4 == unkb0 || unka8->inventor_swap_stage == 1)
    {
        s16 index = unkb4->selected;

        if (index == 0)
        {
            if (unkb4 != 0)
            {
                select_grid_cell(unkb4, 2);
            }

            func_00361220(this);
            resident_sound_play(g_sound, 0, 0, 0, 127, 64, 0);
            return;
        }
        else if (index == 5)
        {
            if (unkb4 != 0)
            {
                select_grid_cell(unkb4, 7);
            }

            func_00361220(this);
            resident_sound_play(g_sound, 0, 0, 0, 127, 64, 0);
            return;
        }
        else if (index == 10)
        {
            if (unkb4 != 0)
            {
                select_grid_cell(unkb4, 12);
            }

            func_00361220(this);
            resident_sound_play(g_sound, 0, 0, 0, 127, 64, 0);
            return;
        }
    }

    if (unkb4 != 0 && unkb4->process_direction(3) != 1)
    {
        func_00361220(this);
        func_00360FD0(this);
    }
}

/** @brief Move to the related window from the last row or move the grid marker down. */
void AssignedInventorGrid::on_down()
{
    bool inactive = !unkb4->LibMovementState::arrived;

    if (inactive)
    {
        return;
    }

    u8 base = (u8)((unk1f1 - 1) * 5);
    s16 index = unkb4->selected;

    if (base == index || base + 1 == index || base + 2 == index || base + 3 == index || base + 4 == index)
    {
        AvailableInventorGrid* other = static_cast<AvailableInventorGrid*>(get_parent_window());

        if (base == index)
        {
            if (other->unkb4 != 0)
            {
                select_grid_cell(other->unkb4, 0);
            }
        }
        else if (base + 1 == index)
        {
            if (other->unkb4 != 0)
            {
                select_grid_cell(other->unkb4, 1);
            }
        }
        else if (base + 2 == index)
        {
            if (other->unkb4 != 0)
            {
                select_grid_cell(other->unkb4, 2);
            }
        }
        else if (base + 3 == index)
        {
            if (other->unkb4 != 0)
            {
                select_grid_cell(other->unkb4, 3);
            }
        }
        else if (base + 4 == index)
        {
            if (other->unkb4 != 0)
            {
                select_grid_cell(other->unkb4, 4);
            }
        }

        func_00364090(other, 1);

        if (other->unka8 != 0 && other->unkb4 != 0)
        {
            item_creation_show_inventor_information(other->unka8, other, other->unkb4->selected);
        }

        func_00360E60(this, 0);
        g_menu_runtime->unk10->unk14->set_focus_window(other);
        resident_sound_play(g_sound, 0, 0, 0, 127, 64, 0);
    }
    else if (unkb4 != 0 && unkb4->process_direction(1) != 1)
    {
        func_00361220(this);
        func_00360FD0(this);
    }
}

/** @brief Move to the related window from the first row or move the grid marker up. */
void AssignedInventorGrid::on_up()
{
    bool inactive = !unkb4->LibMovementState::arrived;

    if (inactive)
    {
        return;
    }

    s16 index = unkb4->selected;

    if (index >= 0 && index < 5)
    {
        AvailableInventorGrid* other = static_cast<AvailableInventorGrid*>(get_parent_window());

        if (other->unkb4 != 0)
        {
            select_grid_cell(other->unkb4, (u8)(index + 7));
        }

        func_00364090(other, 1);

        if (other->unka8 != 0 && other->unkb4 != 0)
        {
            item_creation_show_inventor_information(other->unka8, other, other->unkb4->selected);
        }

        func_00360E60(this, 0);
        g_menu_runtime->unk10->unk14->set_focus_window(other);
        resident_sound_play(g_sound, 0, 0, 0, 127, 64, 0);
    }
    else if (unkb4 != 0 && unkb4->process_direction(0) != 1)
    {
        func_00361220(this);
        func_00360FD0(this);
    }
}

void AssignedInventorGrid::on_right_repeat()
{
    on_right();
}

void AssignedInventorGrid::on_left_repeat()
{
    on_left();
}

void AssignedInventorGrid::on_down_repeat()
{
    on_down();
}

void AssignedInventorGrid::on_up_repeat()
{
    on_up();
}

/**
 * @brief Create the three development-line rows: frames, labels, inventor slots and markers.
 * @param associated Associated source passed to the Field setup and the labels.
 * @return Zero without a selection state, otherwise one.
 */
s32 AssignedInventorGrid::create_widgets(u32 associated)
{
    if (this->unka8 == 0)
    {
        return 0;
    }

    this->unk1f1 = this->unka8->line_count;
    FieldMenuWindow::create_placed_container(associated, 0, 9, 2000, 16.0f, 234.0f, 0.0f);
    LibWidgetColors4C5590 colors = {0};
    colors.values[0] = 0xBCA4B4;
    colors.values[1] = 0xBCA4B4;
    colors.values[2] = 0x574C52;
    colors.values[3] = 0x574C52;
    float rows[3] = {0};
    float y = shifted_position(0.0f, shifted_position(rows[0], 2.0f));

    for (s32 slot = 0; slot < 12; slot += 4)
    {
        s32 row = slot / 4;
        rows[row] = shifted_position(shifted_position(0.0f, 76.0f * row), 3.6f * row);
        this->unk160[slot] = new (0) FieldBevelPanel(this->window_container, 1);
        create_coloured_panel(this->unk160[slot], 0xBC, 0x18, &colors, 0.0f, rows[row], 226.0f, 76.0f);
        LibWidget* border = this->unk160[slot]->fill;

        if (border)
        {
            border->draw_alpha = 40.0f;
            border->needs_redraw = 1;
        }

        {
            FieldBevelPanel* frame = new (0) FieldBevelPanel(this->window_container, 1);
            FieldBevelPanel*& entry = this->unk160[slot + 1];
            entry = frame;
            create_coloured_panel(entry, 0xBC, 0x18, &colors, 226.0f, rows[row], 72.0f, 76.0f);
            LibWidget* border = entry->fill;

            if (border)
            {
                border->draw_alpha = 40.0f;
                border->needs_redraw = 1;
            }
        }

        {
            FieldBevelPanel* frame = new (0) FieldBevelPanel(this->window_container, 1);
            FieldBevelPanel*& entry = this->unk160[slot + 2];
            entry = frame;
            create_coloured_panel(entry, 0xBC, 0x18, &colors, 298.0f, rows[row], 192.0f, 76.0f);
            LibWidget* border = entry->fill;

            if (border)
            {
                border->draw_alpha = 40.0f;
                border->needs_redraw = 1;
            }
        }

        {
            FieldBevelPanel* frame = new (0) FieldBevelPanel(this->window_container, 1);
            FieldBevelPanel*& entry = this->unk160[slot + 3];
            entry = frame;
            create_coloured_panel(entry, 0xBC, 0x18, &colors, 490.0f, rows[row], 118.0f, 76.0f);
            LibWidget* border = entry->fill;

            if (border)
            {
                border->draw_alpha = 40.0f;
                border->needs_redraw = 1;
            }
        }
    }

    for (s32 row = 0; row < 3; row++)
    {
        this->unk194[row] = new (0) LibTextWidget;
        this->unk1a0[row] = new (0) LibTextWidget;
        this->unk1ac[row] = new (0) LibNumberWidget;
        this->unk1b8[row] = new (0) LibTextWidget;
        this->unk1c4[row] = new (0) LibTextWidget;
        this->unk1d0[row] = new (0) LibTextWidget;
        this->unk1dc[row] = new (0) LibTextWidget;
        this->unk194[row]->init_resource_rectangle(234.0f, 28.0f + rows[row], 0.0f, 0.0f, (s32)associated, 0x15FDD, 0);
        this->unk1a0[row]->init_resource_rectangle(306.0f, 28.0f + rows[row], 0.0f, 0.0f, (s32)associated, 0x15FDD, 0);
        lib_numeric_widget_init_rectangle(this->unk1ac[row], 0, (s32)associated, 0, 486.0f, 28.0f + rows[row], 112.0f, 24.0f);
        this->unk1b8[row]->init_resource_rectangle(8.0f, rows[row] - 6.0f, 0.0f, 0.0f, (s32)associated, row + 0x15FD7, 1);
        this->unk1c4[row]->init_resource_rectangle(234.0f, rows[row] - 6.0f, 0.0f, 0.0f, (s32)associated, 0x15FDA, 1);
        this->unk1d0[row]->init_resource_rectangle(306.0f, rows[row] - 6.0f, 0.0f, 0.0f, (s32)associated, 0x15FDB, 1);
        this->unk1dc[row]->init_resource_rectangle(498.0f, rows[row] - 6.0f, 0.0f, 0.0f, (s32)associated, 0x15FDC, 1);
        this->unk1ac[row]->set_horizontal_align(2);
        this->unk1b8[row]->set_scale(0.75f, 0.75f);
        this->unk1c4[row]->set_scale(0.75f, 0.75f);
        this->unk1d0[row]->set_scale(0.75f, 0.75f);
        this->unk1dc[row]->set_scale(0.75f, 0.75f);
        this->unk1b8[row]->set_tint(0x1E8CFF);
        this->unk1c4[row]->set_tint(0x1E8CFF);
        this->unk1d0[row]->set_tint(0x1E8CFF);
        this->unk1dc[row]->set_tint(0x1E8CFF);

        if (row >= this->unk1f1)
        {
            this->unk194[row]->set_tint(0x808080);
            this->unk1a0[row]->set_tint(0x808080);
            this->unk1ac[row]->set_tint(0x808080);
        }

        lib_container_attach_widget(this->window_container, this->unk194[row]);
        lib_container_attach_widget(this->window_container, this->unk1a0[row]);
        lib_container_attach_widget(this->window_container, this->unk1ac[row]);
        lib_container_attach_widget(this->window_container, this->unk1b8[row]);
        lib_container_attach_widget(this->window_container, this->unk1c4[row]);
        lib_container_attach_widget(this->window_container, this->unk1d0[row]);
        lib_container_attach_widget(this->window_container, this->unk1dc[row]);
    }

    void* allocation = field_get_aligned_allocation(g_menu_runtime->unk20, 0);
    FieldResourceRecord* record = field_find_resource_record(g_menu_runtime->unk20, 45);

    for (s32 index = 0; index < 9; index++)
    {
        if (index != 0 && index % 3 == 0)
        {
            y = shifted_position(0.0f, shifted_position(2.0f, rows[index / 3]));
        }

        ItemCreationOptionResourceDisplay* image = new (0) ItemCreationOptionResourceDisplay;
        image->image_buffer = allocation;
        image->image_slot = 0;
        image->init_image_display(6.0f + 72.0f * (index % 3), y, record);
        image->animation.scale_y = 2.0f;
        image->animation.scale_x = 2.0f;
        image->needs_redraw = 1;
        image->depth_offset = 3;
        lib_container_attach_widget(this->window_container, image);
        this->unkb8[index] = image;
    }

    for (s32 row = 0; row < 3; row++)
    {
        float bottom;
        float top = shifted_position(0.0f, shifted_position(2.0f, rows[row]));
        bottom = shifted_position(top, 37.0f);

        for (s32 column = 0; column < 4; column++)
        {
            ItemCreationOptionResourceDisplay* image = new (0) ItemCreationOptionResourceDisplay;
            image->image_buffer = allocation;
            image->image_slot = 0;

            switch (column)
            {
            case 0:
                image->init_image_display(230.0f, top, field_find_resource_record(g_menu_runtime->unk20, 83));
                break;
            case 1:
                image->init_image_display(230.0f, bottom, field_find_resource_record(g_menu_runtime->unk20, 84));
                break;
            case 2:
                image->init_image_display(259.0f, top, field_find_resource_record(g_menu_runtime->unk20, 85));
                break;
            case 3:
                image->init_image_display(259.0f, bottom, field_find_resource_record(g_menu_runtime->unk20, 86));
                break;
            }

            image->animation.scale_y = 2.0f;
            image->animation.scale_x = 2.0f;
            image->needs_redraw = 1;
            image->depth_offset = 3;
            lib_container_attach_widget(this->window_container, image);
            this->unkdc[column + row * 4] = image;
        }
    }

    for (s32 row = 0; row < 3; row++)
    {
        float bottom;
        float top = shifted_position(0.0f, shifted_position(2.0f, rows[row]));
        bottom = shifted_position(top, 37.0f);

        for (s32 column = 0; column < 4; column++)
        {
            ItemCreationOptionResourceDisplay* image = new (0) ItemCreationOptionResourceDisplay;
            image->image_buffer = allocation;
            image->image_slot = 0;

            switch (column)
            {
            case 0:
                image->init_image_display(302.0f, top, field_find_resource_record(g_menu_runtime->unk20, 83));
                break;
            case 1:
                image->init_image_display(302.0f, bottom, field_find_resource_record(g_menu_runtime->unk20, 84));
                break;
            case 2:
                image->init_image_display(450.0f, top, field_find_resource_record(g_menu_runtime->unk20, 85));
                break;
            case 3:
                image->init_image_display(450.0f, bottom, field_find_resource_record(g_menu_runtime->unk20, 86));
                break;
            }

            image->animation.scale_y = 2.0f;
            image->animation.scale_x = 2.0f;
            image->needs_redraw = 1;
            image->depth_offset = 3;
            lib_container_attach_widget(this->window_container, image);
            this->unk10c[column + row * 4] = image;
        }
    }

    float first_y = y = shifted_position(4.0f, shifted_position(0.0f, shifted_position(rows[0], 2.0f)));
    this->unk190 = 0;
    u8 kind;
    void* data;

    for (s32 index = 0; index < 9; index++)
    {
        u8 code = this->unka8->assigned_inventor_option_codes[(u16)index];
        FieldResourceRecord* resource;

        if (code == 0)
        {
            data = field_get_aligned_allocation(g_menu_runtime->unk20, 0);
            resource = field_find_resource_record(g_menu_runtime->unk20, 32);
            kind = 0;
        }
        else
        {
            kind = (u8)inventor_resource_index(code);
            data = field_get_aligned_allocation(g_menu_runtime->unk20, kind);
            resource = field_find_resource_record(g_menu_runtime->unk20, 81);
            this->unk190++;
        }

        if (index != 0 && index % 3 == 0)
        {
            y = shifted_position(4.0f, shifted_position(0.0f, shifted_position(2.0f, rows[index / 3])));
        }

        ItemCreationOptionResourceDisplay* image = new (0) ItemCreationOptionResourceDisplay;
        image->image_buffer = data;
        image->image_slot = kind;
        image->init_image_display(10.0f + 72.0f * (index % 3), y, resource);
        image->animation.scale_y = 1.0f;
        image->animation.scale_x = 1.0f;
        image->needs_redraw = 1;
        lib_container_attach_widget(this->window_container, image);
        image->depth_offset = 3;
        this->unk13c[index] = image;
    }

    this->unkac = new (0) FieldGridSelector;
    this->unkac->set_grid_dimensions(5, this->unk1f1);
    this->unkac->set_grid_spacing(72.0f, 79.6f);
    this->unkac->layout = 2;
    this->unkac->wrap = 1;
    float marker_y = 36.0f + (234.0f + first_y);
    this->unkac->position_grid(0, 34.0f, marker_y - 24.0f);
    func_0036F040(&this->grids, this->unkac);
    set_grid_visible(this->unkac, 0);
    this->unkb0 = new (0) FieldGridSelector;
    this->unkb0->set_grid_dimensions(5, this->unk1f1);
    this->unkb0->set_grid_spacing(72.0f, 79.6f);
    this->unkb0->layout = 2;
    this->unkb0->wrap = 1;
    this->unkb0->position_grid(0, 34.0f, marker_y - 8.0f);
    func_0036F040(&this->grids, this->unkb0);
    set_grid_visible(this->unkb0, 0);
    this->unkb4 = this->unkac;
    func_003614B0(this);
    func_00361220(this);
    return 1;
}

void func_00363D20(AssignedInventorGrid* object)
{
    s32 index;
    object->unk1f1 = object->unka8->line_count;

    for (index = 0; index < 3; index++)
    {
        if (index < object->unk1f1)
        {
            LibTextWidget* display1;
            LibTextWidget* display2;
            LibTextWidget* display3;
            LibTextWidget* display4;
            object->unk194[index]->visible = 1;
            object->unk1a0[index]->visible = 1;
            object->unk1ac[index]->visible = 1;
            display1 = object->unk1b8[index];
            display1->tint = ITEM_CREATION_COLOR_ASSIGNED;
            display1->needs_redraw = 1;
            display2 = object->unk1c4[index];
            display2->tint = ITEM_CREATION_COLOR_ASSIGNED;
            display2->needs_redraw = 1;
            display3 = object->unk1d0[index];
            display3->tint = ITEM_CREATION_COLOR_ASSIGNED;
            display3->needs_redraw = 1;
            display4 = object->unk1dc[index];
            display4->tint = ITEM_CREATION_COLOR_ASSIGNED;
            display4->needs_redraw = 1;
        }
        else
        {
            LibTextWidget* display1;
            LibTextWidget* display2;
            LibTextWidget* display3;
            LibTextWidget* display4;
            object->unk194[index]->visible = 0;
            object->unk1a0[index]->visible = 0;
            object->unk1ac[index]->visible = 0;
            display1 = object->unk1b8[index];
            display1->tint = ITEM_CREATION_COLOR_DIM;
            display1->needs_redraw = 1;
            display2 = object->unk1c4[index];
            display2->tint = ITEM_CREATION_COLOR_DIM;
            display2->needs_redraw = 1;
            display3 = object->unk1d0[index];
            display3->tint = ITEM_CREATION_COLOR_DIM;
            display3->needs_redraw = 1;
            display4 = object->unk1dc[index];
            display4->tint = ITEM_CREATION_COLOR_DIM;
            display4->needs_redraw = 1;
        }
    }

    object->unkac->set_grid_dimensions(5, object->unk1f1);
    object->unkb0->set_grid_dimensions(5, object->unk1f1);
}

/** @brief Release the twelve owned resources before destroying the window base. */
AssignedInventorGrid::~AssignedInventorGrid()
{
    for (s32 index = 0; index < 12; index++)
    {
        if (unk160[index])
        {
            release_owned(unk160[index]);
        }
    }
}

/** @brief Initialize the assigned-inventor selection window and clear its owned arrays. */
AssignedInventorGrid::AssignedInventorGrid()
{
    set_direction_presses(1);
    unka8 = 0;
    unkac = 0;
    unkb0 = 0;
    unkb4 = 0;

    for (s32 index = 0; index < 9; index++)
    {
        unk13c[index] = 0;
        unkb8[index] = 0;
        unk1f2[index] = 0;
    }

    for (s32 index = 0; index < 12; index++)
    {
        unkdc[index] = 0;
        unk10c[index] = 0;
    }

    for (s32 index = 0; index < 12; index++)
    {
        unk160[index] = 0;
    }

    for (s32 index = 0; index < 3; index++)
    {
        unk160[index] = 0;
        unk194[index] = 0;
        unk1a0[index] = 0;
        unk1ac[index] = 0;
        unk1b8[index] = 0;
        unk1c4[index] = 0;
        unk1d0[index] = 0;
        unk1dc[index] = 0;
        unk1fc[index] = 0;
        unk208[index] = 0;
    }

    unk190 = 0;
    unk1e8 = 0;
    unk1ec = 0;
    unk1f1 = 0;
    unk214 = 0;

    for (s32 index = 0; index < 3; index++)
    {
        unk218[index] = 0;
        unk21b[index] = 0;
    }
}

void func_00364090(AvailableInventorGrid* object, u16 mode)
{
    s32 index;
    s32 selected;

    switch (mode)
    {
    case 1:
        if (object->unkb4 != 0)
        {
            set_grid_visible(object->unkb4, 1);
        }

        if (object->unkb4 != 0)
        {
            selected = object->unkb4->selected;

            for (index = 0; index < 14; index++)
            {
                if (selected == index)
                {
                    object->unkb8[index]->visible = 1;
                }
                else
                {
                    object->unkb8[index]->visible = 0;
                }
            }
        }

        break;
    case 0:
        if (object->unka8->inventor_swap_stage != 1)
        {
            if (object->unkac != 0)
            {
                set_grid_visible(object->unkac, 0);
            }

            if (object->unkb0 != 0)
            {
                set_grid_visible(object->unkb0, 0);
            }
        }
        else
        {
            if (object->unkb4 != 0)
            {
                set_grid_visible(object->unkb4, 0);
            }
        }

        for (index = 0; index < 14; index++)
        {
            object->unkb8[index]->visible = 0;
        }

        break;
    }
}

void func_003641F0(void* object)
{
}

/**
 * @brief Highlight the attached marker's current fourteen-slot row.
 * @param object Fourteen-slot selection window.
 */
static inline void highlight_current_row(AvailableInventorGrid* object)
{
    if (object->unkb4 != 0)
    {
        s16 selected = object->unkb4->selected;

        for (s32 index = 0; index < 14; index++)
        {
            if (selected == index)
            {
                object->unkb8[index]->visible = 1;
            }
            else
            {
                object->unkb8[index]->visible = 0;
            }
        }
    }
}

/**
 * @brief Restore the fourteen-slot selection window or leave item selection.
 * @return Two when handled, zero when inactive.
 */
u8 AvailableInventorGrid::on_cancel()
{
    ItemCreationSelectedDisplayState* state = unka8;

    if (state == 0)
    {
        return 0;
    }

    bool inactive = !unkb4->LibMovementState::arrived;

    if (inactive)
    {
        return 0;
    }

    if (state->requested_window_group != 1)
    {
        return 0;
    }

    if (state->inventor_swap_stage == 1 && state->swap_source_grid != this)
    {
        AssignedInventorGrid* other = state->assigned_inventor_grid;
        FieldGridSelector* primary = unkac;
        primary->LibMovementState::alpha = 128.0f;
        primary->geometry_dirty = 1;
        set_grid_visible(unkb0, 0);
        FieldGridSelector* alternate = unkb0;
        alternate->index = unkac->selected;
        sync_grid_selection(alternate);
        glide_to_grid_cell(unkb0);
        unkb4 = unkac;
        highlight_current_row(this);
        primary = other->unkac;
        primary->LibMovementState::alpha = 128.0f;
        primary->geometry_dirty = 1;
        set_grid_visible(other->unkb0, 0);
        alternate = other->unkb0;
        alternate->index = other->unkac->selected;
        sync_grid_selection(alternate);
        glide_to_grid_cell(other->unkb0);
        other->unkb4 = other->unkac;
        func_00361220(other);
        unka8->set_focus_window(other);
        unkac->draws_enabled = 0;
        unkb0->draws_enabled = 0;

        for (s32 index = 0; index < 14; index++)
        {
            unkb8[index]->visible = 0;
        }

        item_creation_select_inventor_for_swap(unka8, this, -1);
    }
    else
    {
        item_creation_select_inventor_for_swap(state, this, -1);

        if (unkb4 == unkb0)
        {
            FieldGridSelector* primary = unkac;
            primary->LibMovementState::alpha = 128.0f;
            primary->geometry_dirty = 1;
            set_grid_visible(unkb0, 0);
            FieldGridSelector* alternate = unkb0;
            alternate->index = unkac->selected;
            sync_grid_selection(alternate);
            glide_to_grid_cell(unkb0);
            unkb4 = unkac;
            highlight_current_row(this);
        }
        else
        {
            ItemCreationSelectedDisplayState* state = unka8;
            state->requested_window_group = 0;
            switch_music_track(g_field_context_ref->context->sounds, state->unk1f0, 0, 0);
            state = unka8;
            state->swap_destination_grid = 0;
            state->swap_source_grid = 0;
            state->swap_destination_slot_index = -1;
            state->swap_source_slot_index = -1;
            state->inventor_swap_stage = 0;
        }
    }

    return 2;
}

u8 func_003644F0(AvailableInventorGrid* object)
{
    ItemCreationSelectedDisplayState* state = object->unka8;
    FieldGridSelector* display;
    u16 index;
    bool inactive;
    const LibPoint2* position;

    if (state == 0)
    {
        return 0;
    }

    display = object->unkb4;

    if (display == 0)
    {
        return 0;
    }

    inactive = !display->arrived;

    if (inactive)
    {
        return 0;
    }

    if (state->requested_window_group != 1)
    {
        return 0;
    }

    index = display->selected;
    position = &display->position;
    item_creation_select_inventor_for_swap(state, object, (s16)index);

    if (object->unka8->inventor_swap_stage == 1)
    {
        FieldGridSelector* restore = object->unkac;
        FieldGridSelector* target;
        float x;
        float y;
        restore->LibMovementState::alpha = 96.0f;
        restore->geometry_dirty = 1;
        x = position->x;
        y = position->y;
        target = object->unkb0;
        target->position.x = x;
        target->position.y = y;
        target->arrived = 1;
        target->geometry_dirty = 1;
        set_grid_visible(object->unkb0, 1);
        target = object->unkb0;
        target->index = (s16)index;
        sync_grid_selection(target);
        glide_to_grid_cell(object->unkb0);
        object->unkb4 = object->unkb0;
    }

    return 1;
}

/**
 * @brief Apply the selected marker index when its state and marker are present.
 * @param state Current selection state.
 * @param object Selection window containing the marker.
 */
static inline void apply_selected_index(ItemCreationSelectedDisplayState* state, AvailableInventorGrid* object)
{
    if (state)
    {
        FieldGridSelector* marker = object->unkb4;

        if (marker)
        {
            item_creation_show_inventor_information(state, object, marker->selected);
        }
    }
}

/**
 * @brief Toggle information for the selected available inventor.
 * @return One when state is attached, zero otherwise.
 */
u8 AvailableInventorGrid::on_triangle()
{
    u8 flag;

    if (unkac == 0)
    {
        return 0;
    }

    ItemCreationSelectedDisplayState* state = unka8;

    if (state == 0)
    {
        return 0;
    }

    apply_selected_index(state, this);
    InventorInformationWindow* display = unka8->inventor_information_window;

    if (display)
    {
        flag = !display->toggle_state;
        display->set_visible(flag);
        display->toggle_state = flag;
    }

    return 1;
}

/**
 * @brief Update row visibility while a selection marker is attached.
 * @param object Fourteen-slot selection window.
 * @param index Selected row index.
 */
static inline void highlight_selected_row(AvailableInventorGrid* object, s16 index)
{
    if (object->unkb4 != 0)
    {
        for (s32 slot = 0; slot < 14; slot++)
        {
            if (index == slot)
            {
                object->unkb8[slot]->visible = 1;
            }
            else
            {
                object->unkb8[slot]->visible = 0;
            }
        }
    }
}

/** @brief Move the fourteen-slot marker right and refresh its selected detail. */
void AvailableInventorGrid::on_right()
{
    if (unkb4 != 0 && unkb4->process_direction(2) != 1)
    {
        highlight_selected_row(this, unkb4->selected);

        if (unka8 != 0 && unkb4 != 0)
        {
            item_creation_show_inventor_information(unka8, this, unkb4->selected);
        }
    }
}

/** @brief Move the fourteen-slot marker left and refresh its selected detail. */
void AvailableInventorGrid::on_left()
{
    if (unkb4 != 0 && unkb4->process_direction(3) != 1)
    {
        highlight_selected_row(this, unkb4->selected);

        if (unka8 != 0 && unkb4 != 0)
        {
            item_creation_show_inventor_information(unka8, this, unkb4->selected);
        }
    }
}

/**
 * @brief Return the current signed marker row.
 * @param marker Selection marker.
 * @return Selected row index.
 */
static inline s16 selected_row(FieldGridSelector* marker)
{
    return marker->selected;
}

/**
 * @brief Map a lower fourteen-slot row to its related grid row.
 * @param index Fourteen-slot row index.
 * @return Related grid row index.
 */
static inline u8 related_row(s16 index)
{
    s16 row = index - 7;

    if (index >= 11)
    {
        row = 4;
    }

    return row;
}

/** @brief Transfer a supported row to the related window or move the marker down. */
void AvailableInventorGrid::on_down()
{
    FieldGridSelector* marker = unkb4;
    ItemCreationSelectedDisplayState* state = unka8;
    s16 index = selected_row(marker);

    if (state->line_count && index >= 7 && index < 14)
    {
        u16 selected = related_row(index);

        if (state->inventor_swap_stage == 1 && index >= 10)
        {
            selected = 2;
        }

        AssignedInventorGrid* other = static_cast<AssignedInventorGrid*>(get_parent_window());

        if (other->unkb4 != 0)
        {
            select_grid_cell(other->unkb4, selected);
        }

        func_00360FD0(other);
        func_00360E60(other, 1);
        func_00364090(this, 0);
        g_menu_runtime->unk10->unk14->set_focus_window(other);
        resident_sound_play(g_sound, 0, 0, 0, 127, 64, 0);
        return;
    }

    if (marker != 0 && marker->process_direction(1) != 1)
    {
        highlight_selected_row(this, unkb4->selected);

        if (unka8 != 0 && unkb4 != 0)
        {
            item_creation_show_inventor_information(unka8, this, unkb4->selected);
        }
    }
}

/**
 * @brief Clamp the source column to the related grid's last column.
 * @param index Source column index.
 * @return Related column index.
 */
static inline s16 related_column(s16 index)
{
    if (index >= 4)
    {
        index = 4;
    }

    return index;
}

/**
 * @brief Map an upper fourteen-slot row to the related grid's final row.
 * @param row_count Number of related grid rows.
 * @param index Fourteen-slot row index.
 * @return Related grid row index.
 */
static inline u8 upper_related_row(u8 row_count, s16 index)
{
    s16 column = related_column(index);
    return column + (row_count - 1) * 5;
}

/**
 * @brief Keep a related grid row on its center column.
 * @param index Related grid row index.
 * @return Index at the grid row's center column.
 */
static inline u8 centered_related_row(u8 index)
{
    return (index / 5) * 5 + 2;
}

/** @brief Transfer a supported row to the related window or move the marker up. */
void AvailableInventorGrid::on_up()
{
    FieldGridSelector* marker = unkb4;
    s16 index = selected_row(marker);
    u8 row_count = unka8->line_count;

    if (row_count && index >= 0 && index < 7)
    {
        u16 selected = upper_related_row(row_count, index);

        if (unka8->inventor_swap_stage == 1 && index >= 3 && index < 7)
        {
            selected = centered_related_row(selected);
        }

        AssignedInventorGrid* other = static_cast<AssignedInventorGrid*>(get_parent_window());

        if (other->unkb4 != 0)
        {
            select_grid_cell(other->unkb4, selected);
        }

        func_00360FD0(other);
        func_00360E60(other, 1);
        func_00364090(this, 0);
        g_menu_runtime->unk10->unk14->set_focus_window(other);
        resident_sound_play(g_sound, 0, 0, 0, 127, 64, 0);
        return;
    }

    if (marker != 0 && marker->process_direction(0) != 1)
    {
        highlight_selected_row(this, unkb4->selected);

        if (unka8 != 0 && unkb4 != 0)
        {
            item_creation_show_inventor_information(unka8, this, unkb4->selected);
        }
    }
}

void AvailableInventorGrid::on_right_repeat()
{
    on_right();
}

void AvailableInventorGrid::on_left_repeat()
{
    on_left();
}

void AvailableInventorGrid::on_down_repeat()
{
    on_down();
}

void AvailableInventorGrid::on_up_repeat()
{
    on_up();
}

/**
 * @brief Refresh the fourteen available-inventor portraits.
 * @param object Available-inventor grid.
 */
void func_00364D20(AvailableInventorGrid* object)
{
    void* allocation;
    s32 slot_index;
    u32 inventor_option_code;
    u32 portrait_index;
    FieldResourceRecord* record;

    for (slot_index = 0; slot_index < 14; slot_index++)
    {
        inventor_option_code = object->unka8->available_inventor_option_codes[(u16)slot_index];

        if (inventor_option_code != 0)
        {
            portrait_index = (u8)inventor_resource_index(inventor_option_code);
            allocation = field_get_aligned_allocation(g_menu_runtime->unk20, portrait_index);
            record = field_find_resource_record(g_menu_runtime->unk20, 0x51);
            object->unkf0[slot_index]->replace_image(allocation, record, portrait_index);
            object->unkf0[slot_index]->visible = 1;
        }
        else
        {
            object->unkf0[slot_index]->visible = 0;
        }
    }
}

/**
 * @brief Update the fourteen-slot selection markers and display activation.
 * @param object Selection window.
 * @param enabled Full-word activation flag.
 */
void func_00364E00(AvailableInventorGrid* object, u32 enabled)
{
    update_selection_markers(object, enabled);
}

/**
 * @brief Create the fourteen available-inventor portraits and their two selection grids.
 * @param associated Full resource source word.
 * @return Zero without a selected state, one after setup.
 */
s32 AvailableInventorGrid::create_widgets(u32 associated)
{
    if (this->unka8 == 0)
    {
        return 0;
    }

    FieldMenuWindow::create_placed_container(associated, 0, 9, 2000, 16.0f, 72.0f, 0.0f);
    LibWidgetColors4C5590 colors = {0};
    colors.values[0] = 0xBCA4B4;
    colors.values[1] = 0xBCA4B4;
    colors.values[2] = 0x574C52;
    colors.values[3] = 0x574C52;
    this->unk128 = new (0) FieldBevelPanel(this->window_container, 1);
    create_coloured_panel(this->unk128, 0xBC, 0x18, &colors, 0.0f, 0.0f, 444.0f, 154.0f);
    LibWidget* child = this->unk128->fill;

    if (child)
    {
        child->draw_alpha = 40.0f;
        child->needs_redraw = 1;
    }

    float x = 6.0f;
    float y = 6.0f;
    void* allocation = field_get_aligned_allocation(g_menu_runtime->unk20, 0);
    FieldResourceRecord* record = field_find_resource_record(g_menu_runtime->unk20, 0x2D);

    for (s32 index = 0; index < 14; index++)
    {
        ItemCreationOptionResourceDisplay* widget = new (0) ItemCreationOptionResourceDisplay;
        widget->image_buffer = allocation;
        widget->image_slot = 0;
        widget->init_image_display(6.0f + 61.7142868f * (index % 7), 6.0f + 72.0f * (index / 7), record);
        widget->animation.scale_x = 1.71428573f;
        widget->animation.scale_y = 2.0f;
        widget->needs_redraw = 1;
        widget->visible = 0;
        lib_container_attach_widget(this->window_container, widget);
        this->unkb8[index] = widget;
    }

    u8 resource;
    x += 4.0f;
    y += 4.0f;

    for (s32 index = 0; index < 14; index++)
    {
        u8 value = this->unka8->available_inventor_option_codes[(u16)index];

        if (value == 0)
        {
            allocation = field_get_aligned_allocation(g_menu_runtime->unk20, 0);
            record = field_find_resource_record(g_menu_runtime->unk20, 0x20);
            resource = 0;
        }
        else
        {
            resource = inventor_resource_index(value);
            allocation = field_get_aligned_allocation(g_menu_runtime->unk20, resource);
            record = field_find_resource_record(g_menu_runtime->unk20, 0x51);
        }

        ItemCreationOptionResourceDisplay* widget = new (0) ItemCreationOptionResourceDisplay;
        widget->image_buffer = allocation;
        widget->image_slot = resource;
        widget->init_image_display(x + 61.7142868f * (index % 7), y + 72.0f * (index / 7), record);
        widget->animation.scale_x = 0.856999993f;
        widget->animation.scale_y = 1.0f;
        widget->needs_redraw = 1;
        lib_container_attach_widget(this->window_container, widget);
        this->unkf0[index] = widget;
    }

    this->unkac = new (0) FieldGridSelector;
    this->unkac->set_grid_dimensions(7, 2);
    this->unkac->set_grid_spacing(61.7142868f, 72.0f);
    this->unkac->layout = 1;
    this->unkac->wrap = 1;
    float bottom = 36.0f + (72.0f + y);
    float left = 8.0f + (16.0f + x);
    this->unkac->position_grid(0, left, bottom - 24.0f);
    func_0036F040(&this->grids, this->unkac);
    set_grid_visible(this->unkac, 0);
    this->unkb0 = new (0) FieldGridSelector;
    this->unkb0->set_grid_dimensions(7, 2);
    this->unkb0->set_grid_spacing(61.7142868f, 72.0f);
    this->unkb0->layout = 1;
    this->unkb0->wrap = 1;
    this->unkb0->position_grid(0, left, bottom - 8.0f);
    func_0036F040(&this->grids, this->unkb0);
    set_grid_visible(this->unkb0, 0);
    this->unkb4 = this->unkac;
    func_00364D20(this);
    return 1;
}

/** @brief Release the owned resource before destroying the selection window. */
AvailableInventorGrid::~AvailableInventorGrid()
{
    if (unk128)
    {
        release_owned(unk128);
    }
}

/**
 * @brief Initialize facility and development-line expansion costs for a workshop.
 * @param object Workshop-expansion window.
 * @param workshop_id Workshop ID from one through twelve.
 */
void item_creation_initialize_expansion_costs(WorkshopExpansionWindow* object, u8 workshop_id)
{
    switch (workshop_id)
    {
    case 1:
        object->facility_costs[0] = 800;
        object->facility_costs[1] = 2000;
        object->facility_costs[2] = 8000;
        object->facility_costs[3] = 4000;
        object->facility_costs[4] = 3000;
        object->facility_costs[5] = 5000;
        object->facility_costs[6] = 6000;
        object->facility_costs[7] = 9500;
        object->additional_line_costs[0] = 1000;
        object->additional_line_costs[1] = 2000;
        object->additional_line_costs[2] = 3000;
        break;
    case 2:
        object->facility_costs[0] = 800;
        object->facility_costs[1] = 2000;
        object->facility_costs[2] = 8000;
        object->facility_costs[3] = 4000;
        object->facility_costs[4] = 3000;
        object->facility_costs[5] = 5000;
        object->facility_costs[6] = 6000;
        object->facility_costs[7] = 9500;
        object->additional_line_costs[0] = 1000;
        object->additional_line_costs[1] = 2000;
        object->additional_line_costs[2] = 3000;
        break;
    case 3:
        object->facility_costs[0] = 800;
        object->facility_costs[1] = 2000;
        object->facility_costs[2] = 8000;
        object->facility_costs[3] = 4000;
        object->facility_costs[4] = 3000;
        object->facility_costs[5] = 5000;
        object->facility_costs[6] = 6000;
        object->facility_costs[7] = 9500;
        object->additional_line_costs[0] = 1000;
        object->additional_line_costs[1] = 2000;
        object->additional_line_costs[2] = 3000;
        break;
    case 4:
        object->facility_costs[0] = 800;
        object->facility_costs[1] = 2000;
        object->facility_costs[2] = 8000;
        object->facility_costs[3] = 4000;
        object->facility_costs[4] = 3000;
        object->facility_costs[5] = 5000;
        object->facility_costs[6] = 6000;
        object->facility_costs[7] = 9500;
        object->additional_line_costs[0] = 1000;
        object->additional_line_costs[1] = 2000;
        object->additional_line_costs[2] = 3000;
        break;
    case 5:
        object->facility_costs[0] = 800;
        object->facility_costs[1] = 2000;
        object->facility_costs[2] = 8000;
        object->facility_costs[3] = 4000;
        object->facility_costs[4] = 3000;
        object->facility_costs[5] = 5000;
        object->facility_costs[6] = 6000;
        object->facility_costs[7] = 9500;
        object->additional_line_costs[0] = 1000;
        object->additional_line_costs[1] = 2000;
        object->additional_line_costs[2] = 3000;
        break;
    case 6:
        object->facility_costs[0] = 800;
        object->facility_costs[1] = 2000;
        object->facility_costs[2] = 8000;
        object->facility_costs[3] = 4000;
        object->facility_costs[4] = 3000;
        object->facility_costs[5] = 5000;
        object->facility_costs[6] = 6000;
        object->facility_costs[7] = 9500;
        object->additional_line_costs[0] = 1000;
        object->additional_line_costs[1] = 2000;
        object->additional_line_costs[2] = 3000;
        break;
    case 7:
        object->facility_costs[0] = 800;
        object->facility_costs[1] = 2000;
        object->facility_costs[2] = 8000;
        object->facility_costs[3] = 4000;
        object->facility_costs[4] = 3000;
        object->facility_costs[5] = 5000;
        object->facility_costs[6] = 6000;
        object->facility_costs[7] = 9500;
        object->additional_line_costs[0] = 1000;
        object->additional_line_costs[1] = 2000;
        object->additional_line_costs[2] = 3000;
        break;
    case 8:
        object->facility_costs[0] = 800;
        object->facility_costs[1] = 2000;
        object->facility_costs[2] = 8000;
        object->facility_costs[3] = 4000;
        object->facility_costs[4] = 3000;
        object->facility_costs[5] = 5000;
        object->facility_costs[6] = 6000;
        object->facility_costs[7] = 9500;
        object->additional_line_costs[0] = 1000;
        object->additional_line_costs[1] = 2000;
        object->additional_line_costs[2] = 3000;
        break;
    case 9:
        object->facility_costs[0] = 800;
        object->facility_costs[1] = 2000;
        object->facility_costs[2] = 8000;
        object->facility_costs[3] = 4000;
        object->facility_costs[4] = 3000;
        object->facility_costs[5] = 5000;
        object->facility_costs[6] = 6000;
        object->facility_costs[7] = 9500;
        object->additional_line_costs[0] = 1000;
        object->additional_line_costs[1] = 2000;
        object->additional_line_costs[2] = 3000;
        break;
    case 10:
        object->facility_costs[0] = 800;
        object->facility_costs[1] = 2000;
        object->facility_costs[2] = 8000;
        object->facility_costs[3] = 4000;
        object->facility_costs[4] = 3000;
        object->facility_costs[5] = 5000;
        object->facility_costs[6] = 6000;
        object->facility_costs[7] = 9500;
        object->additional_line_costs[0] = 1000;
        object->additional_line_costs[1] = 2000;
        object->additional_line_costs[2] = 3000;
        break;
    case 11:
        object->facility_costs[0] = 800;
        object->facility_costs[1] = 2000;
        object->facility_costs[2] = 8000;
        object->facility_costs[3] = 4000;
        object->facility_costs[4] = 3000;
        object->facility_costs[5] = 5000;
        object->facility_costs[6] = 6000;
        object->facility_costs[7] = 9500;
        object->additional_line_costs[0] = 1000;
        object->additional_line_costs[1] = 2000;
        object->additional_line_costs[2] = 3000;
        break;
    case 12:
        object->facility_costs[0] = 800;
        object->facility_costs[1] = 2000;
        object->facility_costs[2] = 8000;
        object->facility_costs[3] = 4000;
        object->facility_costs[4] = 3000;
        object->facility_costs[5] = 5000;
        object->facility_costs[6] = 6000;
        object->facility_costs[7] = 9500;
        object->additional_line_costs[0] = 1000;
        object->additional_line_costs[1] = 2000;
        object->additional_line_costs[2] = 3000;
        break;
    }
}

/**
 * @brief Move the panel grid in direction one and refresh its selected entry.
 */
void WorkshopExpansionWindow::on_down_repeat()
{
    if (unkd8 > 1)
    {
        FieldGridSelector* grid = unkdc;

        if (grid != 0 && grid->process_direction(1) != 1)
        {
            func_00365F20(this);
        }
    }
}

/**
 * @brief Move the panel grid in direction zero and refresh its selected entry.
 */
void WorkshopExpansionWindow::on_up_repeat()
{
    if (unkd8 > 1)
    {
        FieldGridSelector* grid = unkdc;

        if (grid != 0 && grid->process_direction(0) != 1)
        {
            func_00365F20(this);
        }
    }
}

/**
 * @brief Disable and reset the panel selection, then return to its associated parent.
 * @return Always two.
 */
u8 WorkshopExpansionWindow::on_cancel()
{
    if (unkdc != 0)
    {
        set_grid_visible(unkdc, 0);
    }

    set_visible(0);

    if (unkdc != 0)
    {
        reset_grid_selection(unkdc);
    }

    func_00365F20(this);
    ItemCreationMainMenu* parent = static_cast<ItemCreationMainMenu*>(get_parent_window());

    if (parent != 0)
    {
        FieldGridSelector* marker = parent->choice_selector;

        if (marker != 0)
        {
            marker->LibMovementState::alpha = 128.0f;
            marker->geometry_dirty = 1;
        }

        g_menu_runtime->unk10->unk14->set_focus_window(parent);
    }

    return 2;
}

u8 WorkshopExpansionWindow::on_confirm()
{
    u8 rejected;
    ItemCreationSelectedDisplayState* selected;
    FieldGridSelector* selector = this->unkdc;
    s16 index;
    u8 code;
    s32 value;
    u32 cost;

    if (selector == 0)
    {
        return 0;
    }

    selected = this->unka8;

    if (selected == 0)
    {
        return 0;
    }

    index = selector->selected;
    code = 0;
    rejected = 0;

    if (this->unk10c != index)
    {
        code = this->unkd0[index];
        rejected = selected->workshop_skill_enabled[code - 1];
    }
    else
    {
        if (selected->line_count < 3)
        {
            rejected = false;
        }
        else
        {
            rejected = true;
        }
    }

    if (rejected == 0)
    {
        ResidentCheckedRecord* record = g_menu_runtime->unk00;
        s32 checksum = record->checksum;
        const u8* end = (const u8*)&record->checksum;

        if (checksum != (u16)lib_compute_checksum(record->checksum_seed, (u8*)record + 0x26, end - ((const u8*)record + 0x26)))
        {
            value = 0;
        }
        else
        {
            value = record->encoded_fol ^ 0x7CE3C7F7;
        }

        if (this->unk10c != index)
        {
            cost = this->facility_costs[code - 1];
        }
        else
        {
            cost = this->additional_line_costs[this->unk10d];
        }

        if (cost <= (u32)value)
        {
            value -= cost;
            ResidentCheckedRecord* stored = g_menu_runtime->unk00;
            const u8* stored_end = (const u8*)&stored->checksum;
            s32 stored_checksum = stored->checksum;

            if (stored_checksum == (u16)lib_compute_checksum(stored->checksum_seed, (u8*)stored + 0x26, stored_end - ((const u8*)stored + 0x26)))
            {
                value = clamp_biased(value, 99999999);
                stored->encoded_fol = value ^ 0x7CE3C7F7;
                stored->checksum_seed = resident_next_random_word();
                stored_end = (const u8*)&stored->checksum;
                stored->checksum = lib_compute_checksum(stored->checksum_seed, stored->checksummed, stored_end - stored->checksummed);
            }

            if (this->unk10c != index)
            {
                ItemCreationSelectedDisplayState* state = this->unka8;

                if (state->workshop != 0)
                {
                    state->workshop->facility_mask |= (u16)(1 << (code - 1));
                }

                state->workshop_skill_enabled[code - 1] = 1;
            }
            else
            {
                ItemCreationSelectedDisplayState* state = this->unka8;
                ItemCreationRuntimeData* runtime = g_game_state;

                if (runtime != 0)
                {
                    u8 entry = state->unk12e[0];
                    u8 valid = entry > 0 && entry < 13;
                    ItemCreationWorkshopRecord* workshop;

                    if (valid != 0)
                    {
                        workshop = &runtime->workshops[entry - 1];
                    }
                    else
                    {
                        workshop = 0;
                    }

                    if (workshop->line_count < 3)
                    {
                        workshop->line_count++;
                    }

                    state->line_count = state->workshop->line_count;
                }
            }

            item_creation_refresh_team_and_transfer_windows(this->unka8, 1);
            func_00369EB0(this->unka8);
            func_00366050(this);
        }
        else
        {
            return 3;
        }
    }
    else
    {
        func_00366050(this);
        return 3;
    }

    return 1;
}

/**
 * @brief Refresh the panel grid selection and selected entry.
 * @param object Panel selection window.
 */
void func_00365F20(WorkshopExpansionWindow* object)
{
    if (object->unkdc && object->unke0)
    {
        s16 selected = object->unkdc->selected;
        s32 index = 0;
        ItemCreationListNode* node = object->texts.head->next;

        while (node)
        {
            LibTextWidget* widget = static_cast<LibTextWidget*>(node->value);

            if (index == selected)
            {
                object->unke0->move_grid_underline((s16)index, lib_text_measure_bounds(widget)->width);
                widget->tint = 0x288080;
                widget->needs_redraw = 1;
                FieldMenuWindow* text =
                    static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window());

                if (text)
                {
                    text->show_help(0x352F);
                }
            }
            else
            {
                widget->tint = 0x808080;
                widget->needs_redraw = 1;
            }

            node = node->next;
            ++index;
        }
    }
}

/**
 * @brief Read the alternate associated object.
 * @return Stored object.
 */
void* ItemCreationSelectedDisplayState::get_help_window()
{
    return help;
}

/**
 * @brief Refresh expansion availability, prices, and the checked Fol display.
 * @param object Expansion window to refresh.
 */
void func_00366050(WorkshopExpansionWindow* object)
{
    if (object->unka8 != 0)
    {
        if (object->unkd8 != 0)
        {
            for (s32 index = 0; index < object->unkd8; index++)
            {
                LibTextWidget* display = object->unke8[index];

                if (display != 0)
                {
                    if (index != object->unk10c)
                    {
                        ItemCreationListNode* node = func_0036F160(&object->numbers, index);
                        LibNumberWidget* other = static_cast<LibNumberWidget*>(node->value);

                        if (other != 0)
                        {
                            if (object->unka8->workshop_skill_enabled[object->unkd0[index] - 1] == 0)
                            {
                                display->visible = 0;
                                other->visible = 1;
                            }
                            else
                            {
                                display->visible = 1;
                                other->visible = 0;
                            }
                        }
                    }
                    else
                    {
                        object->unk10d = object->unka8->line_count;

                        if (object->unk10d < 3)
                        {
                            LibNumberWidget* valueDisplay = object->unk120;
                            valueDisplay->numeric_value = object->additional_line_costs[object->unk10d];
                            valueDisplay->needs_redraw = 1;
                        }
                        else
                        {
                            display->visible = 1;

                            if (object->unk120 != 0)
                            {
                                object->unk120->visible = 0;
                            }
                        }
                    }
                }
            }

            if (object->unke4 != 0)
            {
                LibNumberWidget* display;
                u32 value = checked_fol(g_menu_runtime->unk00);
                display = object->unke4;
                display->numeric_value = value;
                display->needs_redraw = 1;
            }
        }
    }
}

/**
 * @brief Position an expansion entry below the heading.
 * @param row Zero-based visible row.
 * @param spacing Distance between row origins.
 * @return Vertical position.
 */
static inline float expansion_row_y(u32 row, float spacing)
{
    return 68.0f + (float)row * spacing;
}

/**
 * @brief Scale a row coordinate by its spacing.
 * @param row Row coordinate.
 * @param spacing Distance between rows.
 * @return Offset from the first row.
 */
static inline float expansion_row_offset(float row, float spacing)
{
    return row * spacing;
}

/**
 * @brief Build the available workshop facilities and additional-line entries.
 * @param associated Full resource source word.
 * @return One after setup, or zero without a selected workshop state or workshop id.
 */
s32 WorkshopExpansionWindow::create_widgets(u32 associated)
{
    if (unka8 == 0)
    {
        return 0;
    }

    if (workshop_id == 0)
    {
        return 0;
    }

    unk10d = unka8->line_count;
    item_creation_initialize_expansion_costs(this, workshop_id);
    FieldMenuWindow::create_container(associated, 280.0f, 78.0f, 16);
    LibPanel* panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 344.0f, 388.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    LibTextWidget* left = new (0) LibTextWidget;
    LibTextWidget* right = new (0) LibTextWidget;
    LibTextWidget* footer_left = new (0) LibTextWidget;
    LibTextWidget* footer_right = new (0) LibTextWidget;
    left->init_resource_rectangle(28.0f, 24.0f, 0.0f, 0.0f, (s32)associated, 0x32F3, 1);
    right->init_resource_rectangle(240.0f, 24.0f, 0.0f, 0.0f, (s32)associated, 0x32F4, 1);
    footer_left->init_resource_rectangle(62.0f, 350.0f, 0.0f, 0.0f, (s32)associated, 0x32F5, 0);
    footer_right->init_resource_rectangle(242.0f, 350.0f, 0.0f, 0.0f, (s32)associated, 0x32F6, 0);
    lib_container_attach_widget(window_container, left);
    lib_container_attach_widget(window_container, right);
    lib_container_attach_widget(window_container, footer_left);
    lib_container_attach_widget(window_container, footer_right);
    unke4 = new (0) LibNumberWidget;
    u32 value = checked_fol(g_menu_runtime->unk00);
    unke4->init_numeric_resource_rectangle(112.0f, 350.0f, 126.0f, 24.0f, value, (s32)associated, 0);
    LibNumberWidget* value_display = unke4;
    value_display->tint = 0x288080;
    value_display->needs_redraw = 1;
    lib_container_attach_widget(window_container, unke4);
    LibMarker* first = new (0) LibMarker;
    lib_marker_init_rectangle(first, 24.0f, 52.0f, 288.0f, 5.0f);
    first->fill_color = 0x606060;
    first->needs_redraw = 1;
    lib_container_attach_widget(window_container, first);
    LibMarker* second = new (0) LibMarker;
    lib_marker_init_rectangle(second, 24.0f, 338.0f, 288.0f, 5.0f);
    second->fill_color = 0x606060;
    second->needs_redraw = 1;
    lib_container_attach_widget(window_container, second);

    for (s32 index = 0; index < 9; index++)
    {
        LibTextWidget* text = new (0) LibTextWidget;
        text->init_resource_rectangle(203.0f, 68.0f + expansion_row_offset((float)index, 30.0f), 0.0f, 0.0f,
                            (s32)associated, 0x352E, 0);
        lib_container_attach_widget(window_container, text);
        text->visible = 0;
        unke8[index] = text;
    }

    for (s32 index = 0; index < 8; index++)
    {
        u8 option = index + 1;

        if (unka8->workshop_skill_enabled[option - 1] != 1)
        {
            unkd0[unkd8] = option;
            u32 cost = facility_costs[index];
            LibTextWidget* text = new (0) LibTextWidget;
            LibNumberWidget* quantity = new (0) LibNumberWidget;
            text->init_resource_rectangle(62.0f, expansion_row_y((u32)unkd8, 30.0f), 0.0f, 0.0f,
                                (s32)associated, 0x3672 + index, 0);
            quantity->init_numeric_resource_rectangle(160.0f, expansion_row_y((u32)unkd8, 30.0f), 126.0f, 24.0f, cost,
                                    (s32)associated, 0);
            lib_container_attach_widget(window_container, text);
            lib_container_attach_widget(window_container, quantity);
            func_0036F1A0(&texts, text);
            func_0036F0D0(&numbers, quantity);
            unkd8++;
        }
    }

    if (unk10d < 3)
    {
        unk10c = unkd8;
        unk11c = new (0) LibTextWidget;
        unk120 = new (0) LibNumberWidget;
        unk11c->init_resource_rectangle(62.0f, expansion_row_y((u32)unkd8, 30.0f), 0.0f, 0.0f,
                              (s32)associated, 0x1B71, 0);
        unk120->init_numeric_resource_rectangle(160.0f, expansion_row_y((u32)unkd8, 30.0f), 126.0f, 24.0f,
                              additional_line_costs[unk10d], (s32)associated, 0);
        lib_container_attach_widget(window_container, unk11c);
        lib_container_attach_widget(window_container, unk120);
        func_0036F1A0(&texts, unk11c);
        func_0036F0D0(&numbers, unk120);
        unkd8++;
    }

    unkdc = new (0) FieldGridSelector;
    u16 count = unkd8;
    unkdc->set_grid_dimensions(1, count ? count : 1);
    unkdc->set_grid_spacing(0.0f, 30.0f);
    unkdc->layout = 0;
    unkdc->position_grid(0, 334.0f, 146.0f);
    func_0036F040(&grids, unkdc);

    if (unkd8 != 0)
    {
        FieldGridUnderline* marker = new (0) FieldGridUnderline;
        unke0 = marker;
        unke0->init_grid_underline(unkdc, 0x288080, 62.0f, 67.0f, 48.0f, 1.0f);
        lib_container_attach_widget(window_container, unke0);
        func_0036EFB0(&markers, unke0);
    }

    func_00365F20(this);
    FieldGridSelector* grid = unkdc;

    if (grid)
    {
        set_grid_visible(grid, 0);
    }

    set_visible(0);
    func_00366050(this);
    return 1;
}

/** @brief Refresh the displayed Fol after validating the stored amount. */
void WorkshopExpansionWindow::update()
{
    if (this->unke4 != 0)
    {
        LibNumberWidget* display;
        u32 value = checked_fol(g_field_context_ref->settings_record);
        display = this->unke4;
        display->numeric_value = value;
        display->needs_redraw = 1;
    }
}

WorkshopExpansionWindow::WorkshopExpansionWindow()
{
    unka8 = 0;
    workshop_id = 0;

    for (s32 i = 0; i < 8; i++)
    {
        facility_costs[i] = 0;
        unkd0[i] = 0;
    }

    for (s32 i = 0; i < 9; i++)
    {
        unke8[i] = 0;
    }

    unk11c = 0;
    unk120 = 0;
    unk10c = 0xFF;
    unk10d = 0;
    unkd8 = 0;
    unke4 = 0;
    unkdc = 0;
    unke0 = 0;
}

/** @brief Refresh the three option labels and their visibility. */
void DevelopmentTeamsWindow::update()
{
    ItemCreationSelectedDisplayState* state =
        static_cast<ItemCreationSelectedDisplayState*>(g_menu_runtime->unk10->unk14);

    for (s32 index = 0; index < 3; ++index)
    {
        if (index < state->line_count)
        {
            u16 code = state->line_skill_ids[(u16)index];

            if (code)
            {
                lib_text_set_resource(unk140[index], get_resource_slot(), code + 0x3457, 0);
            }
            else
            {
                lib_text_set_resource(unk140[index], get_resource_slot(), 0x15FDD, 0);
            }

            unk140[index]->visible = 1;
        }
        else
        {
            unk140[index]->visible = 0;
        }
    }
}

void func_00366F10(DevelopmentTeamsWindow* object)
{
    u16 resource;

    if (object->unk120 != 0)
    {
        if (object->unk120->record_selection != 0)
        {
            for (s32 index = 0; index < 9; index++)
            {
                ItemCreationOptionResourceDisplay* display = object->unka8[index];

                if (display != 0)
                {
                    display->visible = 0;
                }
            }

            for (s32 index = 0; index < 14; index++)
            {
                ItemCreationOptionResourceDisplay* display = object->unkcc[index];

                if (display != 0)
                {
                    display->visible = 0;
                }
            }

            object->unk124 = object->unk120->workshop_id + 1;

            if (object->unk124 != 0)
            {
                s32 slot = 0;

                for (s32 index = 0; index < 14; index++)
                {
                    u8 value = object->unk120->available_inventor_option_codes[(u16)index];

                    if (value != 0)
                    {
                        resource = team_inventor_resource_index(value);
                        void* allocation = field_get_aligned_allocation(g_menu_runtime->unk20, (u8)resource);
                        FieldResourceRecord* record = field_find_resource_record(g_menu_runtime->unk20, 0x51);
                        object->unkcc[slot]->image_slot = resource;
                        object->unkcc[slot]->replace_image(allocation, record, 0);
                        object->unkcc[slot]->visible = 1;
                        slot++;
                    }
                }

                for (s32 index = 0; index < 9; index++)
                {
                    u8 value = object->unk120->assigned_inventor_option_codes[(u16)index];

                    if (value != 0)
                    {
                        resource = team_inventor_resource_index(value);
                        void* allocation = field_get_aligned_allocation(g_menu_runtime->unk20, (u8)resource);
                        FieldResourceRecord* record = field_find_resource_record(g_menu_runtime->unk20, 0x51);
                        object->unka8[index]->image_slot = resource;
                        object->unka8[index]->replace_image(allocation, record, 0);
                        object->unka8[index]->visible = 1;
                    }
                }
            }
        }
    }
}

/**
 * @brief Set a resource panel child's scalar drawing value.
 * @param resource Resource panel; nothing happens without a child.
 * @param value Scalar drawing value.
 */
static inline void set_resource_scalar(FieldBevelPanel* resource, float value)
{
    LibWidget* child = resource->fill;

    if (child)
    {
        child->draw_alpha = value;
        child->needs_redraw = 1;
    }
}

/**
 * @brief Construct the assigned and available option displays.
 * @param associated Object associated with the window.
 * @return One when the selection state is present, otherwise zero.
 */
s32 DevelopmentTeamsWindow::create_widgets(u32 associated)
{
    if (unk120 == 0)
    {
        return 0;
    }

    unk125 = unk120->line_count;
    FieldMenuWindow::create_container(associated, 288.0f, 78.0f, 17);
    LibWidgetColors4C5590 colors = {0};
    colors.values[0] = 0xBCA4B4;
    colors.values[1] = 0xBCA4B4;
    colors.values[2] = 0x574C52;
    colors.values[3] = 0x574C52;
    float rows[3] = {0};
    rows[0] = 0.0f;
    rows[1] = 75.0f;
    rows[2] = 150.0f;
    unk104[0] = new (0) FieldBevelPanel(window_container, 1);
    create_coloured_panel(unk104[0], 0xBC, 0x18, &colors, 0.0f, rows[0], 230.0f, 72.0f);
    set_resource_scalar(unk104[0], 40.0f);
    unk104[1] = new (0) FieldBevelPanel(window_container, 1);
    create_coloured_panel(unk104[1], 0xBC, 0x18, &colors, 0.0f, rows[1], 230.0f, 72.0f);
    set_resource_scalar(unk104[1], 40.0f);
    unk104[2] = new (0) FieldBevelPanel(window_container, 1);
    create_coloured_panel(unk104[2], 0xBC, 0x18, &colors, 0.0f, rows[2], 230.0f, 72.0f);
    set_resource_scalar(unk104[2], 40.0f);
    void* allocation = field_get_aligned_allocation(g_menu_runtime->unk20, 0);
    FieldResourceRecord* record = field_find_resource_record(g_menu_runtime->unk20, 16);
    float inset = 10.0f;

    for (s32 index = 0; index < 9; index++)
    {
        if (index && index % 3 == 0)
        {
            inset = 10.0f;
        }

        ItemCreationOptionResourceDisplay* display = new (0) ItemCreationOptionResourceDisplay;
        display->image_buffer = allocation;
        display->image_slot = 0;
        display->init_image_display(inset + 66.0f * (index % 3), 4.0f + 75.0f * (index / 3), record);
        lib_container_attach_widget(window_container, display);
        unka8[index] = display;
        unka8[index]->depth_offset = 3;
        display->animation.scale_y = 1.0f;
        display->animation.scale_x = 1.0f;
        display->needs_redraw = 1;
        inset += 6.0f;
    }

    colors.values[0] = 0xBCA4B4;
    colors.values[1] = 0xBCA4B4;
    colors.values[2] = 0x574C52;
    colors.values[3] = 0x574C52;
    unk104[3] = new (0) FieldBevelPanel(window_container, 1);
    create_coloured_panel(unk104[3], 0xBC, 0x18, &colors, 230.0f, rows[0], 106.0f, 72.0f);
    set_resource_scalar(unk104[3], 40.0f);
    unk104[4] = new (0) FieldBevelPanel(window_container, 1);
    create_coloured_panel(unk104[4], 0xBC, 0x18, &colors, 230.0f, rows[1], 106.0f, 72.0f);
    set_resource_scalar(unk104[4], 40.0f);
    unk104[5] = new (0) FieldBevelPanel(window_container, 1);
    create_coloured_panel(unk104[5], 0xBC, 0x18, &colors, 230.0f, rows[2], 106.0f, 72.0f);
    set_resource_scalar(unk104[5], 40.0f);

    for (s32 index = 0; index < 3; index++)
    {
        unk140[index] = new (0) LibTextWidget;
        unk140[index]->init_resource_rectangle(230.0f, 72.0f * index + 3.0f * index, 106.0f, 72.0f, (s32)associated, 0x15FDD, 0);
        unk140[index]->set_horizontal_align(1);
        unk140[index]->set_vertical_align(1);

        if (index >= unk125)
        {
            unk140[index]->visible = 0;
        }

        lib_container_attach_widget(window_container, unk140[index]);
    }

    for (s32 index = 0; index < 3; index++)
    {
        unk128[index] = new (0) LibTextWidget;
        unk134[index] = new (0) LibTextWidget;
        unk128[index]->init_resource_rectangle(8.0f, rows[index] - 6.0f, 0.0f, 0.0f, (s32)associated, index + 0x15FD7, 1);
        unk134[index]->init_resource_rectangle(238.0f, rows[index] - 6.0f, 0.0f, 0.0f, (s32)associated, 0x15FDA, 1);
        unk128[index]->set_scale(0.75f, 0.75f);
        unk134[index]->set_scale(0.75f, 0.75f);

        if (index < unk125)
        {
            unk128[index]->set_tint(0x1E8CFF);
            unk134[index]->set_tint(0x1E8CFF);
        }
        else
        {
            unk128[index]->set_tint(0x505050);
            unk134[index]->set_tint(0x505050);
        }

        lib_container_attach_widget(window_container, unk128[index]);
        lib_container_attach_widget(window_container, unk134[index]);
    }

    colors.values[0] = 0xBCA4B4;
    colors.values[1] = 0xBCA4B4;
    colors.values[2] = 0x574C52;
    colors.values[3] = 0x574C52;
    unk104[6] = new (0) FieldBevelPanel(window_container, 1);
    create_coloured_panel(unk104[6], 0xBC, 0x18, &colors, 0.0f, 226.0f, 336.0f, 161.0f);
    set_resource_scalar(unk104[6], 40.0f);
    allocation = field_get_aligned_allocation(g_menu_runtime->unk20, 0);
    record = field_find_resource_record(g_menu_runtime->unk20, 16);
    inset = 4.0f;
    s32 columns = 4;

    for (s32 index = 0; index < 14; index++)
    {
        if (index && index % columns == 0)
        {
            inset = 4.0f;
        }

        ItemCreationOptionResourceDisplay* display = new (0) ItemCreationOptionResourceDisplay;
        columns = 7;
        display->image_buffer = allocation;
        display->image_slot = 0;
        display->init_image_display(inset + 44.57f * (index % columns), 236.0f + 78.0f * (index / columns), record);
        display->animation.scale_x = 0.6857f;
        display->animation.scale_y = 1.0f;
        display->needs_redraw = 1;
        lib_container_attach_widget(window_container, display);
        unkcc[index] = display;
        inset += 3.0f;
    }

    func_00366F10(this);
    return 1;
}

/** @brief Release the seven resource owners and destroy the option window. */
DevelopmentTeamsWindow::~DevelopmentTeamsWindow()
{
    for (s32 i = 0; i < 7; i++)
    {
        if (unk104[i])
        {
            release_owned(unk104[i]);
        }
    }
}

DevelopmentTeamsWindow::DevelopmentTeamsWindow()
{
    for (s32 i = 0; i < 9; i++)
    {
        unka8[i] = 0;
    }

    for (s32 i = 0; i < 14; i++)
    {
        unkcc[i] = 0;
    }

    for (s32 i = 0; i < 7; i++)
    {
        unk104[i] = 0;
    }

    for (s32 i = 0; i < 3; i++)
    {
        unk128[i] = 0;
        unk134[i] = 0;
        unk140[i] = 0;
    }

    unk120 = 0;
    unk124 = 0;
    unk125 = 0;
}

/**
 * @brief Create the workshop-facility panel and color its eight creation-skill labels.
 * @param associated Full resource source word.
 * @return Always one.
 */
s32 WorkshopFacilitiesWindow::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 16.0f, 288.0f, 17);
    LibPanel* panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 266.0f, 176.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    LibTextWidget* heading = new (0) LibTextWidget;
    heading->init_resource_rectangle(0.0f, 20.0f, 266.0f, 16.0f, (s32)associated, 0x32D7, 0);
    heading->set_horizontal_align(1);
    heading->set_vertical_align(1);
    lib_container_attach_widget(window_container, heading);
    LibMarker* divider = new (0) LibMarker;
    lib_marker_init_rectangle(divider, heading->extent.unk00, 44.0f, lib_text_measure_bounds(heading)->width, 4.0f);
    func_420D20(divider, 0x505050);
    lib_container_attach_widget(window_container, divider);

    for (s32 skill_index = 0; skill_index < 8; skill_index++)
    {
        LibTextWidget* skill_label = new (0) LibTextWidget;
        float x = 26.0f + 80.0f * (skill_index % 3);
        float y = 64.0f + 36.0f * (skill_index / 3);
        skill_label->init_resource_rectangle(x, y, 0.0f, 0.0f, (s32)associated, ITEM_CREATION_SKILL_LABEL_BASE + skill_index, 0);
        lib_container_attach_widget(window_container, skill_label);
        func_0036F1A0(&texts, skill_label);
    }

    if (selection_state)
    {
        for (s32 skill_index = 0; skill_index < 8; skill_index++)
        {
            ItemCreationListNode* node = func_0036F230(&texts, skill_index);
            LibTextWidget* skill_label = static_cast<LibTextWidget*>(node->value);

            if (skill_label)
            {
                if (selection_state->workshop_skill_enabled[(u8)(skill_index + 1) - 1])
                {
                    skill_label->set_tint(0x808080);
                }
                else
                {
                    skill_label->set_tint(0x505050);
                }
            }
        }
    }

    return 1;
}

WorkshopFacilitiesWindow::~WorkshopFacilitiesWindow()
{
}

/**
 * @brief Create the panel and name label for the current workshop.
 * @param associated Full resource source word.
 * @return Zero without the selection state, otherwise one.
 */
s32 WorkshopNameWindow::create_widgets(u32 associated)
{
    if (selection_state == 0)
    {
        return 0;
    }

    FieldMenuWindow::create_container(associated, 16.0f, 220.0f, 17);
    LibPanel* panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 266.0f, 64.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    u32 workshop_name_key = 0x3520;

    if (selection_state)
    {
        workshop_name_key = item_creation_current_workshop_name_key(selection_state);
    }

    LibTextWidget* heading = new (0) LibTextWidget;
    heading->init_resource_rectangle(0.0f, 16.0f, 266.0f, 32.0f, (s32)associated, workshop_name_key, 1);
    heading->set_horizontal_align(1);
    heading->set_vertical_align(1);
    heading->set_tint(0x806080);
    heading->set_scale(1.3f, 1.3f);
    lib_container_attach_widget(window_container, heading);
    return 1;
}

WorkshopNameWindow::~WorkshopNameWindow()
{
}

/**
 * @brief Refresh the choice labels, selection marker, and current status text.
 * @param object Three-choice window.
 */
void func_00368370(ItemCreationMainMenu* object)
{
    if (object->choice_selector)
    {
        s16 selected = object->choice_selector->selected;
        s32 index = 0;
        ItemCreationListNode* node = object->texts.head->next;

        while (node)
        {
            LibTextWidget* widget = static_cast<LibTextWidget*>(node->value);

            if (index == selected)
            {
                object->selection_marker->move_grid_underline((s16)index, lib_text_measure_bounds(widget)->width);
                object->selection_marker->visible = 1;
                widget->tint = ITEM_CREATION_COLOR_SELECTED;
                widget->needs_redraw = 1;

                if (!object->transfer_available && index == 2)
                {
                    widget->tint = ITEM_CREATION_COLOR_DIM;
                    widget->needs_redraw = 1;
                    object->selection_marker->visible = 0;
                }

                FieldMenuWindow* text =
                    static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window());

                if (text)
                {
                    text->show_help(selected);
                }
            }
            else
            {
                widget->tint = ITEM_CREATION_COLOR_BRIGHT;
                widget->needs_redraw = 1;

                if (!object->transfer_available && index == 2)
                {
                    widget->tint = ITEM_CREATION_COLOR_DIM;
                    widget->needs_redraw = 1;
                }
            }

            node = node->next;
            ++index;
        }
    }
}

/**
 * @brief Return the text display bounds.
 * @param object Text display.
 * @return Stored bounds.
 */

enum
{
    ITEM_CREATION_FLAG_0 = 0x1,
    ITEM_CREATION_FLAG_1 = 0x2,
    ITEM_CREATION_FLAG_2 = 0x4,
    ITEM_CREATION_FLAG_3 = 0x8,
    ITEM_CREATION_FLAG_4 = 0x10,
    ITEM_CREATION_FLAG_5 = 0x20,
    ITEM_CREATION_FLAG_6 = 0x40,
    ITEM_CREATION_FLAG_7 = 0x80,
    ITEM_CREATION_FLAG_8 = 0x100
};

    extern LibVector4 g_default_bounding_sphere[];

/**
 * @brief Convert an inventor option code to its saved inventor ID.
 * @param value Inventor option code; zero denotes an empty position.
 * @return Zero for an empty code, or the code minus 31.
 */
static inline u32 inventor_id_from_option_code(u8 value);

/**
 * @brief Test a one-based workshop ID.
 * @param index Workshop ID.
 * @return True for indices one through twelve.
 */
static inline bool workshop_id_valid(u8 index);

/**
 * @brief Test a nonzero saved inventor ID.
 * @param index Inventor ID.
 * @return True for indices one through thirty-eight.
 */
static inline bool saved_inventor_id_valid(u8 index);

/**
 * @brief Test a nonzero saved skill ID.
 * @param index Skill ID.
 * @return True for values one through nine.
 */
static inline bool saved_skill_id_valid(u8 index);

/**
 * @brief Save the inventors and creation skill for one development line.
 * @param state Runtime workshop data.
 * @param workshop_id One-based workshop ID.
 * @param line_index Development-line index, zero through two.
 * @param first First inventor ID, or zero for an empty position.
 * @param second Second inventor ID, or zero for an empty position.
 * @param third Third inventor ID, or zero for an empty position.
 * @param skill_id Saved skill ID, or zero for an empty line.
 */
static inline void store_workshop_line(ItemCreationRuntimeData* state, u8 workshop_id, u8 line_index, u8 first, u8 second, u8 third, u8 skill_id);

/**
 * @brief Set the requested bits in the saved workshop facility mask.
 * @param object Selection state with its optional saved workshop record.
 * @param mask Facility-mask bits to set.
 */
static inline void set_workshop_facility_flags(ItemCreationSelectedDisplayState* object, u16 mask)
{
    if (object->workshop != 0)
    {
        object->workshop->facility_mask |= mask;
    }
}

/**
 * @brief Convert an inventor option code to its saved inventor ID.
 * @param value Inventor option code; zero denotes an empty position.
 * @return Zero for an empty code, or the code minus 31.
 */
static inline u32 inventor_id_from_option_code(u8 value)
{
    if (value == 0)
    {
        return 0;
    }

    return value - 31;
}

/**
 * @brief Test a one-based workshop ID.
 * @param index Workshop ID.
 * @return True for indices one through twelve.
 */
static inline bool workshop_id_valid(u8 index)
{
    return index > 0 && index < 13;
}

/**
 * @brief Test a nonzero saved inventor ID.
 * @param index Inventor ID.
 * @return True for indices one through thirty-eight.
 */
static inline bool saved_inventor_id_valid(u8 index)
{
    return index >= 1 && index < 39;
}

/**
 * @brief Test a nonzero saved skill ID.
 * @param index Skill ID.
 * @return True for values one through nine.
 */
static inline bool saved_skill_id_valid(u8 index)
{
    return index >= 1 && index < 10;
}

/**
 * @brief Save the inventors and creation skill for one development line.
 * @param state Runtime workshop data.
 * @param workshop_id One-based workshop ID.
 * @param line_index Development-line index, zero through two.
 * @param first First inventor ID, or zero for an empty position.
 * @param second Second inventor ID, or zero for an empty position.
 * @param third Third inventor ID, or zero for an empty position.
 * @param skill_id Saved skill ID, or zero for an empty line.
 */
static inline void store_workshop_line(ItemCreationRuntimeData* state, u8 workshop_id, u8 line_index, u8 first, u8 second, u8 third, u8 skill_id)
{
    if (!workshop_id_valid(workshop_id) || (s32)line_index < 0 || (s32)line_index >= 3)
    {
        return;
    }

    if (first > 0 && !saved_inventor_id_valid(first))
    {
        return;
    }

    if (second > 0 && !saved_inventor_id_valid(second))
    {
        return;
    }

    if (third > 0 && !saved_inventor_id_valid(third))
    {
        return;
    }

    if (skill_id > 0 && !saved_skill_id_valid(skill_id))
    {
        return;
    }

    ItemCreationWorkshopRecord* selected = &state->workshops[workshop_id - 1];
    ItemCreationLineRecord* line = &selected->lines[line_index];
    line->inventors[0] = first;
    line->inventors[1] = second;
    line->inventors[2] = third;
    line->skill_id = skill_id;
}

/** @brief Move the selector in its second direction and refresh the choice labels. */
void ItemCreationMainMenu::on_down_repeat()
{
    if (!is_input_locked())
    {
        if (choice_selector->process_direction(1) != 1)
        {
            func_00368370(this);
        }
    }
}

/** @brief Move the selector in its first direction and refresh the choice labels. */
void ItemCreationMainMenu::on_up_repeat()
{
    if (!is_input_locked())
    {
        if (choice_selector->process_direction(0) != 1)
        {
            func_00368370(this);
        }
    }
}

/**
 * @brief Restore the prior display.
 * @return Zero while blocked, otherwise two.
 */
u8 ItemCreationMainMenu::on_cancel()
{
    if (is_input_locked())
    {
        return 0;
    }

    set_state(0xFF, 0x80);
    return 2;
}

/**
 * @brief Confirm the selected choice and open its related window or record action.
 * @return Zero while blocked or for an unknown choice, three for an unavailable third choice, otherwise one.
 */
u8 ItemCreationMainMenu::on_confirm()
{
    if (is_input_locked())
    {
        return 0;
    }

    ItemCreationSelectedDisplayState* state;
    FieldGridSelector* selector = choice_selector;
    bool inactive = !selector->LibMovementState::arrived;

    if (inactive)
    {
        return 0;
    }

    state = static_cast<ItemCreationSelectedDisplayState*>(
        g_menu_runtime->unk10->unk14);

    if (!state)
    {
        return 0;
    }

    switch (selector->selected)
    {
    case 0:
        state->requested_window_group = 1;
        switch_music_track(g_field_context_ref->context->sounds, state->unk1f0, 0, 0);
        break;
    case 1:
        {
            set_selector_opacity(selector, 64.0f);
            WorkshopExpansionWindow* panel = static_cast<WorkshopExpansionWindow*>(get_next_window());

            if (panel)
            {
                if (panel->unkdc)
                {
                    set_grid_visible(panel->unkdc, 1);
                }

                panel->set_visible(1);
                g_menu_runtime->unk10->unk14->set_focus_window(panel);
            }

            break;
        }
    case 2:
        if (!transfer_available)
        {
            return 3;
        }

        state->requested_window_group = 3;
        switch_music_track(g_field_context_ref->context->sounds, state->unk1f0, 0, 0);
        break;
    case 3:
        break;
    default:
        return 0;
    }

    return 1;
}

/**
 * @brief Create the choice labels and field selection widgets.
 * @param associated Full resource source word.
 * @return Always one.
 */
s32 ItemCreationMainMenu::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 16.0f, 78.0f, 17);
    LibPanel* panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 266.0f, 140.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);

    for (s32 index = 0; index < 3; index++)
    {
        LibTextWidget* text = new (0) LibTextWidget;
        float y = 20.0f + 34.0f * index;
        lib_text_init_resource_rectangle(text, (s32)associated, 0x32D3 + index, 0, 22.0f, y, 0.0f, 0.0f);
        text->set_scale(0.9f, 0.9f);
        text->unk88 = -1.0f;
        text->needs_redraw = 1;
        lib_container_attach_widget(window_container, text);
        func_0036F1A0(&texts, text);
    }

    bool outside_first_group = selection_state->workshop_id >= 6;

    if (selection_state->contracted_inventor_tally != 0 && !outside_first_group)
    {
        transfer_available = 1;
    }
    else
    {
        ItemCreationListNode* node = func_0036F230(&texts, 2);
        LibTextWidget* text = static_cast<LibTextWidget*>(node->value);

        if (text != 0)
        {
            text->tint = 0x505050;
            text->needs_redraw = 1;
        }
    }

    choice_selector = new (0) FieldGridSelector;
    choice_selector->set_grid_dimensions(1, 3);
    choice_selector->set_grid_spacing(0.0f, 34.0f);
    choice_selector->layout = 0;
    choice_selector->position_grid(0, 38.0f, 98.0f);
    func_0036F040(&grids, choice_selector);
    FieldGridUnderline* marker = new (0) FieldGridUnderline;
    selection_marker = marker;
    selection_marker->init_grid_underline(choice_selector, 0x288080, 22.0f, 18.0f, 215.99998f, 1.0f);
    lib_container_attach_widget(window_container, selection_marker);
    func_0036EFB0(&markers, selection_marker);
    func_00368370(this);
    return 1;
}

/** @brief Destroy the choice window through its Field base. */
ItemCreationMainMenu::~ItemCreationMainMenu()
{
}

/**
 * @brief Set a status message and reset its timed scroll.
 * @param text_key Absolute text key from 0x32CB through 0x32D2, or a signed relative index.
 */
void ItemCreationStatusBanner::show_help(s32 text_key)
{
    s32 key = text_key;

    if (text_key < 0x32CB)
    {
        key += 0x32CB;
    }

    if (key >= 0x32CB && key < 0x32D3)
    {
        scroll_started = 0;
        message_hold_count = 0;
        u32 associated = get_resource_slot();
        lib_text_set_resource(message_text, associated, key, 1);
        LibTextExtent* bounds = lib_text_measure_bounds(message_text);
        message_scroll_span = (s32)bounds->width + 6;
    }
}

/** @brief Hold, then advance and wrap the horizontal status message. */
void ItemCreationStatusBanner::update()
{
    LibTextWidget* position = message_text;
    float x = position->rect.x;
    float y = position->rect.y;
    float z = position->rect.width;
    float w = position->rect.height;
    float start;

    if (this->scroll_started == 0)
    {
        position->rect.x = this->message_start_x;
        position->rect.y = y;
        position->rect.width = z;
        position->rect.height = w;
        position->needs_redraw = 1;
        this->message_hold_count++;

        if (!((float)this->message_hold_count <= 120.0f))
        {
            this->message_hold_count = 0;
            this->scroll_started = 1;
        }

        return;
    }

    start = this->message_frame_x;
    x -= 108.0f * g_frame_seconds;

    if (x < start - (float)this->message_scroll_span)
    {
        x = start + this->message_frame_width + 2.0f;
    }

    position->rect.x = x;
    position->rect.y = y;
    position->rect.width = z;
    position->rect.height = w;
    position->needs_redraw = 1;
}

/**
 * @brief Create the heading, scrolling message, footer, and frame widgets.
 * @param associated Full resource source word.
 * @return Zero when an allocation failed, otherwise one.
 */
s32 ItemCreationStatusBanner::create_widgets(u32 associated)
{
    FieldMenuWindow::create_placed_container(associated, 0, 9, 1400, 16.0f, 16.0f, 0.0f);
    message_text = new (0) LibTextWidget;
    LibTextWidget* footer = new (0) LibTextWidget;
    message_frame = new (0) LibScissorWidget;
    unkd0 = new (0) LibScissorWidget;

    if (message_text == 0 || message_frame == 0 || unkd0 == 0)
    {
        return 0;
    }

    heading_text = new (0) LibTextWidget;
    lib_text_init_resource_rectangle(heading_text, (s32)associated, 0x32C8, 0, 16.0f, 6.0f, 0.0f, 0.0f);
    LibTextWidget* heading = heading_text;
    heading->unk88 = -1.0f;
    heading->needs_redraw = 1;
    lib_container_attach_widget(window_container, heading_text);
    LibTextExtent* bounds = lib_text_measure_bounds(heading_text);
    heading_width = bounds->width;
    message_frame_x = 18.0f + heading_width;
    message_frame_width = 640.0f - (16.0f + shifted_position(message_frame_x, 32.0f));
    message_start_x = 24.0f + heading_width;
    lib_scissor_init_rectangle(message_frame, message_frame_x, 0.0f, message_frame_width, 56.0f);
    lib_container_attach_widget(window_container, message_frame);
    func_0036F270(&scissors, message_frame);
    lib_text_init_resource_rectangle(message_text, (s32)associated, 0x32CB, 0, message_start_x, 6.0f, 0.0f, 0.0f);
    lib_container_attach_widget(window_container, message_text);
    func_0036F1A0(&texts, message_text);
    lib_scissor_init_reset(unkd0, 1);
    lib_container_attach_widget(window_container, unkd0);
    func_0036F270(&scissors, unkd0);
    lib_text_init_resource_rectangle(footer, (s32)associated, 0x32CA, 0, 36.0f, 39.0f, 0.0f, 0.0f);
    footer->draw_scale_y = 0.65f;
    footer->draw_scale = 0.65f;
    footer->needs_redraw = 1;
    lib_container_attach_widget(window_container, footer);
    show_help(0);
    return 1;
}

/** @brief Destroy the status message window through its Field base. */
ItemCreationStatusBanner::~ItemCreationStatusBanner()
{
}

/**
 * @brief Create and position the three resource displays.
 * @param associated Full resource source word.
 * @return Always one.
 */
s32 ItemCreationBackground::create_widgets(u32 associated)
{
    FieldMenuWindow::create_placed_container(associated, 0, 9, 1200, 16.0f, 16.0f, 0.0f);
    left_display = new (0) ItemCreationOptionResourceDisplay;
    middle_display = new (0) ItemCreationOptionResourceDisplay;
    right_display = new (0) ItemCreationOptionResourceDisplay;
    void* allocation = field_get_aligned_allocation(g_menu_runtime->unk20, 11);
    left_display->image_buffer = allocation;
    middle_display->image_buffer = allocation;
    right_display->image_buffer = allocation;
    left_display->image_slot = 11;
    middle_display->image_slot = 11;
    right_display->image_slot = 11;
    FieldResourceRecord* record = field_find_resource_record(g_menu_runtime->unk20, 5);
    left_display->init_image_display(0.0f, 0.0f, record);
    record = field_find_resource_record(g_menu_runtime->unk20, 6);
    middle_display->init_image_display(256.0f, 0.0f, record);
    record = field_find_resource_record(g_menu_runtime->unk20, 7);
    right_display->init_image_display(512.0f, 0.0f, record);
    ItemCreationOptionResourceDisplay* display = left_display;
    display->animation.red = 200.0f;
    display->animation.green = 200.0f;
    display->animation.blue = 200.0f;
    display->needs_redraw = 1;
    display = middle_display;
    display->animation.red = 200.0f;
    display->animation.green = 200.0f;
    display->animation.blue = 200.0f;
    display->needs_redraw = 1;
    display = right_display;
    display->animation.red = 200.0f;
    display->animation.green = 200.0f;
    display->animation.blue = 200.0f;
    display->needs_redraw = 1;
    display = left_display;
    display->draw_alpha = 80.0f;
    display->needs_redraw = 1;
    display = middle_display;
    display->draw_alpha = 80.0f;
    display->needs_redraw = 1;
    display = right_display;
    display->draw_alpha = 80.0f;
    display->needs_redraw = 1;
    lib_container_attach_widget(window_container, left_display);
    lib_container_attach_widget(window_container, middle_display);
    lib_container_attach_widget(window_container, right_display);
    return 1;
}

/** @brief Destroy the resource window through its Field base. */
ItemCreationBackground::~ItemCreationBackground()
{
}

/** @brief Initialize the twelve float pairs and their selection order. */
void ItemCreationSelection::func_slot10()
{
    workshop_map_positions[0].unk00[0] = 136.0f;
    workshop_map_positions[0].unk00[1] = 164.0f;
    workshop_map_positions[1].unk00[0] = 136.0f;
    workshop_map_positions[1].unk00[1] = 180.0f;
    workshop_map_positions[2].unk00[0] = 60.0f;
    workshop_map_positions[2].unk00[1] = 168.0f;
    workshop_map_positions[3].unk00[0] = 348.0f;
    workshop_map_positions[3].unk00[1] = 44.0f;
    workshop_map_positions[4].unk00[0] = 340.0f;
    workshop_map_positions[4].unk00[1] = 92.0f;
    workshop_map_positions[5].unk00[0] = 212.0f;
    workshop_map_positions[5].unk00[1] = 196.0f;
    workshop_map_positions[6].unk00[0] = 160.0f;
    workshop_map_positions[6].unk00[1] = 96.0f;
    workshop_map_positions[7].unk00[0] = 96.0f;
    workshop_map_positions[7].unk00[1] = 80.0f;
    workshop_map_positions[8].unk00[0] = 108.0f;
    workshop_map_positions[8].unk00[1] = 56.0f;
    workshop_map_positions[9].unk00[0] = 60.0f;
    workshop_map_positions[9].unk00[1] = 16.0f;
    workshop_map_positions[10].unk00[0] = 380.0f;
    workshop_map_positions[10].unk00[1] = 20.0f;
    workshop_map_positions[11].unk00[0] = 16.0f;
    workshop_map_positions[11].unk00[1] = 198.0f;
    workshop_navigation_indices[0] = 1;
    workshop_navigation_indices[1] = 2;
    workshop_navigation_indices[2] = 0;
    workshop_navigation_indices[3] = 5;
    workshop_navigation_indices[4] = 4;
    workshop_navigation_indices[5] = 3;
    workshop_navigation_indices[6] = 10;
    workshop_navigation_indices[7] = 9;
    workshop_navigation_indices[8] = 8;
    workshop_navigation_indices[9] = 7;
    workshop_navigation_indices[10] = 6;
    workshop_navigation_indices[11] = 11;
}

void func_00369510(ItemCreationSelection* object)
{
    s32 enabled;
    FieldRuntimeValues* flags = reinterpret_cast<FieldRuntimeValues*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 4));

    if (flags != 0)
    {
        enabled = (flags->flags[118] & ITEM_CREATION_FLAG_4) != 0;

        if (enabled)
        {
            object->workshop_selection_flags[0] = 1;
        }

        enabled = (flags->flags[118] & ITEM_CREATION_FLAG_5) != 0;

        if (enabled)
        {
            object->workshop_selection_flags[1] = 1;
        }

        enabled = (flags->flags[118] & ITEM_CREATION_FLAG_6) != 0;

        if (enabled)
        {
            object->workshop_selection_flags[2] = 1;
        }

        enabled = (flags->flags[118] & ITEM_CREATION_FLAG_7) != 0;

        if (enabled)
        {
            object->workshop_selection_flags[3] = 1;
        }

        enabled = (flags->flags[119] & ITEM_CREATION_FLAG_0) != 0;

        if (enabled)
        {
            object->workshop_selection_flags[4] = 1;
        }

        enabled = (flags->flags[119] & ITEM_CREATION_FLAG_1) != 0;

        if (enabled)
        {
            object->workshop_selection_flags[5] = 1;
        }

        enabled = (flags->flags[119] & ITEM_CREATION_FLAG_2) != 0;

        if (enabled)
        {
            object->workshop_selection_flags[6] = 1;
        }

        enabled = (flags->flags[119] & ITEM_CREATION_FLAG_3) != 0;

        if (enabled)
        {
            object->workshop_selection_flags[7] = 1;
        }

        enabled = (flags->flags[119] & ITEM_CREATION_FLAG_4) != 0;

        if (enabled)
        {
            object->workshop_selection_flags[8] = 1;
        }

        enabled = (flags->flags[119] & ITEM_CREATION_FLAG_5) != 0;

        if (enabled)
        {
            object->workshop_selection_flags[9] = 1;
        }

        enabled = (flags->flags[119] & ITEM_CREATION_FLAG_6) != 0;

        if (enabled)
        {
            object->workshop_selection_flags[10] = 1;
        }

        enabled = (flags->flags[119] & ITEM_CREATION_FLAG_7) != 0;

        if (enabled)
        {
            object->workshop_selection_flags[11] = 1;
        }

        if (object->unk79 == 1 || object->unk79 == 2)
        {
            for (s32 index = 5; index < 12; index++)
            {
                object->workshop_selection_flags[index] = 0;
            }
        }
    }
}

u8 func_003696B0(ItemCreationSelection* object, u16 direction)
{
    s32 selected = object->workshop_navigation_indices[object->selected_workshop_id - 1];
    s32 slot;
    s32 index;

    do
    {
        switch (direction)
        {
        case 1:
        case 4:
            selected--;
            break;
        case 3:
        case 2:
            selected++;
            break;
        }

        if (selected < 0)
        {
            selected = 11;
        }

        if (selected >= 12)
        {
            selected = 0;
        }

        slot = -1;

        for (index = 0; index < 12; index++)
        {
            if (selected == object->workshop_navigation_indices[index])
            {
                slot = index + 1;
                break;
            }
        }
    } while (!object->workshop_selection_flags[slot - 1]);

    object->selected_workshop_id = slot;
    return object->selected_workshop_id;
}

/**
 * @brief Refresh the enabled selection slots.
 * @return Always one.
 */
s32 ItemCreationSelection::func_slot0c()
{
    func_00369510(this);
    return 1;
}

/** @brief Initialize the selection coordinates, slot flags, and order. */
ItemCreationSelection::ItemCreationSelection()
{
    for (s32 index = 0; index < 12; index++)
    {
        workshop_map_positions[index].unk00[0] = 0.0f;
        workshop_map_positions[index].unk00[1] = 0.0f;
        workshop_selection_flags[index] = 0;
        workshop_navigation_indices[index] = 0;
    }

    selected_workshop_id = 0;
    func_slot10();
}

// Field target setup interfaces; their shared declarations belong to Field.
    u8 setup_new_item_target(FieldNewItemTarget* target, u8 code, u8 group, u8 first, u8 second, u8 third, u8 count);

    u8 setup_refinement_target(FieldRefinementTarget* target, u8 code, u8 group, u8 first, u8 second, u8 third, u8 count, s16 value);

    u8 setup_upgrade_target(FieldUpgradeTarget* target, u8 code, u8 group, u8 first, u8 second, u8 third, s16 first_value,
                     s16 second_value);

/**
 * @brief Rebuild the creation target for one three-inventor development line.
 * @param object Selection state.
 * @param line_index Development-line index from zero through two.
 */
void item_creation_rebuild_line_target(ItemCreationSelectedDisplayState* object, u8 line_index)
{
    u8 index = line_index;

    if (object->line_skill_ids[index] != 0 && object->line_plan_modes[index] != 0)
    {
        u8 first_inventor_id = inventor_id_from_option_code(object->assigned_inventor_option_codes[index * 3]);
        u8 second_inventor_id = inventor_id_from_option_code(object->assigned_inventor_option_codes[index * 3 + 1]);
        u8 third_inventor_id = inventor_id_from_option_code(object->assigned_inventor_option_codes[index * 3 + 2]);
        ::operator delete(object->line_targets[index]);
        object->line_targets[index] = 0;
        u8 result = 0;

        switch (object->line_plan_modes[index])
        {
        case 1:
            object->line_targets[index] = new (0) FieldNewItemTarget;
            result = setup_new_item_target(static_cast<FieldNewItemTarget*>(object->line_targets[index]), object->workshop_id, line_index,
                                  first_inventor_id, second_inventor_id, third_inventor_id, object->line_skill_ids[index]);
            break;
        case 2:
            object->line_targets[index] = new (0) FieldRefinementTarget;
            result = setup_refinement_target(static_cast<FieldRefinementTarget*>(object->line_targets[index]), object->workshop_id, line_index,
                                  first_inventor_id, second_inventor_id, third_inventor_id, object->line_skill_ids[index], object->line_item_ids[index][0]);
            break;
        case 3:
            object->line_targets[index] = new (0) FieldUpgradeTarget;
            result = setup_upgrade_target(static_cast<FieldUpgradeTarget*>(object->line_targets[index]), object->workshop_id, line_index,
                                  first_inventor_id, second_inventor_id, third_inventor_id, object->line_item_ids[index][0], object->line_item_ids[index][1]);
            break;
        }

        if (result == 1)
        {
            object->line_fol_costs[index] = object->line_targets[index]->cost;
        }
        else
        {
            object->line_fol_costs[index] = 0;
        }
    }
    else
    {
        object->line_fol_costs[index] = 0;
        ::operator delete(object->line_targets[index]);
        object->line_targets[index] = 0;
    }
}

/**
 * @brief Advance or cancel the workshop/inventor selection steps of an inventor transfer.
 * @param object Selection state.
 * @param selection_value Workshop ID or inventor option code for the current step; -1 cancels it.
 */
void item_creation_advance_inventor_transfer(ItemCreationSelectedDisplayState* object, s32 selection_value)
{
    ItemCreationSelection* selection;
    InventorTransferWindow* transfer_window;
    s32 source_workshop_id;

    switch (object->inventor_transfer_stage)
    {
    case 0:
        if (selection_value == -1)
        {
            object->inventor_transfer_stage = 0;
            object->pending_transfer_source_workshop_id = 0;
            object->pending_transfer_source_inventor_option_code = 0;
            object->pending_transfer_destination_workshop_id = 0;
            object->pending_transfer_destination_inventor_option_code = 0;
        }
        else
        {
            object->pending_transfer_source_workshop_id = selection_value;
            object->inventor_transfer_stage = 1;
        }

        break;
    case 1:
        if (selection_value == -1)
        {
            object->pending_transfer_source_inventor_option_code = 0;
            object->inventor_transfer_stage = 0;
        }
        else
        {
            object->pending_transfer_source_inventor_option_code = selection_value;
            object->inventor_transfer_stage = 2;
        }

        break;
    case 2:
        if (selection_value == -1)
        {
            object->pending_transfer_destination_workshop_id = 0;
            object->inventor_transfer_stage = 1;
        }
        else
        {
            object->pending_transfer_destination_workshop_id = selection_value;
            object->inventor_transfer_stage = 3;
        }

        break;
    case 3:
        if (selection_value == -1)
        {
            object->pending_transfer_destination_inventor_option_code = 0;
            object->inventor_transfer_stage = 2;
            break;
        }

        object->pending_transfer_destination_inventor_option_code = selection_value;

        if (object->pending_transfer_source_inventor_option_code != 0)
        {
            u8 placement_code = object->pending_transfer_destination_workshop_id == 0 ? 0 : object->pending_transfer_destination_workshop_id + 1;

            if (object->unk40 != 0)
            {
                object->unk40->variables[object->pending_transfer_source_inventor_option_code] = placement_code;
            }
        }

        if (object->pending_transfer_destination_inventor_option_code != 0)
        {
            u8 placement_code = object->pending_transfer_source_workshop_id == 0 ? 0 : object->pending_transfer_source_workshop_id + 1;

            if (object->unk40 != 0)
            {
                object->unk40->variables[object->pending_transfer_destination_inventor_option_code] = placement_code;
            }
        }

        source_workshop_id = object->pending_transfer_source_workshop_id;

        if (object->source_inventor_strip != 0)
        {
            item_creation_build_transfer_inventor_list(object, source_workshop_id, 1);
            func_0034D340(object->source_inventor_strip);

            if (object->source_inventor_strip->unkc8 != 0)
            {
                set_grid_visible(object->source_inventor_strip->unkc8, 0);
            }
        }

        object->inventor_transfer_stage = 0;
        object->pending_transfer_source_workshop_id = 0;
        object->pending_transfer_source_inventor_option_code = 0;
        object->pending_transfer_destination_workshop_id = 0;
        object->pending_transfer_destination_inventor_option_code = 0;
        transfer_window = object->inventor_transfer_window;

        if (transfer_window != 0)
        {
            const float* position;
            LibMovingWidget* display;
            float x;
            float y;
            transfer_window->workshop_selection->selected_workshop_id = source_workshop_id;
            selection = transfer_window->workshop_selection;

            if ((u8)source_workshop_id <= 0)
            {
                position = 0;
            }
            else if ((u8)source_workshop_id > 12)
            {
                position = 0;
            }
            else
            {
                position = selection->workshop_map_positions[(u8)source_workshop_id - 1].unk00;
            }

            display = transfer_window->workshop_selection_display;
            x = position[0];
            y = position[1];
            display->position.x = x;
            display->position.y = y;
            display->arrived = 1;
            display->needs_redraw = 1;
            transfer_window = object->inventor_transfer_window;

            switch (transfer_window->selection_state->inventor_transfer_stage)
            {
            case 0:
                transfer_window->unk16c->visible = 0;
                transfer_window->workshop_selection_display->visible = 1;
                break;
            case 1:
                break;
            case 2:
                transfer_window->workshop_selection_display->visible = 1;
                break;
            case 3:
                break;
            }

            func_0034DA30(object->inventor_transfer_window);
            func_0034DB00(object->inventor_transfer_window, source_workshop_id);
        }

        if (object->destination_inventor_strip != 0)
        {
            object->destination_transfer_inventor_option_codes[0] = 0;
            object->destination_transfer_inventor_option_codes[1] = 0;
            object->destination_transfer_inventor_option_codes[2] = 0;
            object->destination_transfer_inventor_option_codes[3] = 0;
            object->destination_transfer_inventor_option_codes[4] = 0;
            object->destination_transfer_inventor_option_codes[5] = 0;
            func_0034D340(object->destination_inventor_strip);

            if (object->destination_inventor_strip->unkc8 != 0)
            {
                set_grid_visible(object->destination_inventor_strip->unkc8, 0);
            }
        }

        break;
    }
}

/**
 * @brief Copy the first five workshops' saved facility masks into the selection state.
 * @param object Selection state; its other seven workshop masks are left unchanged.
 */
void func_00369EB0(ItemCreationSelectedDisplayState* object)
{
    object->workshop_facility_masks[0] = g_game_state->workshops[0].facility_mask;
    object->workshop_facility_masks[1] = g_game_state->workshops[1].facility_mask;
    object->workshop_facility_masks[2] = g_game_state->workshops[2].facility_mask;
    object->workshop_facility_masks[3] = g_game_state->workshops[3].facility_mask;
    object->workshop_facility_masks[4] = g_game_state->workshops[4].facility_mask;
}

/**
 * @brief Read the specialty message key for an inventor option code.
 * @param object Unused receiver.
 * @param inventor_option_code Inventor ID plus 31, or an unmapped byte.
 * @return The NPC specialty key from 0x3458 through 0x345E, or 0x3457 for party or unmapped codes.
 */
u16 item_creation_inventor_skill_message(void* object, u8 inventor_option_code)
{
    u16 skill_code = 0;

    switch (inventor_option_code)
    {
    case 35:
    case 45:
    case 54:
    case 58:
        skill_code = 1;
        break;
    case 33:
    case 39:
    case 49:
    case 50:
        skill_code = 2;
        break;
    case 34:
    case 41:
    case 48:
    case 52:
        skill_code = 5;
        break;
    case 43:
    case 51:
    case 53:
    case 56:
        skill_code = 4;
        break;
    case 36:
    case 46:
    case 55:
    case 57:
        skill_code = 7;
        break;
    case 38:
    case 44:
    case 47:
    case 59:
        skill_code = 3;
        break;
    case 32:
    case 37:
    case 40:
    case 42:
        skill_code = 6;
        break;
    case 60:
    case 61:
    case 62:
    case 63:
    case 64:
    case 65:
    case 66:
    case 67:
    case 68:
    case 69:
        skill_code = 0;
        break;
    }

    return skill_code + 0x3457;
}

/**
 * @brief Read the creation-skill capability mask for an inventor option code.
 * @param object Unused receiver.
 * @param inventor_option_code Inventor ID plus 31, or an unmapped byte.
 * @return One specialty bit for NPC codes, 0x1FF for party codes, or zero when unmapped.
 */
u16 item_creation_inventor_skill_mask(void* object, u8 inventor_option_code)
{
    u16 skill_mask = 0;

    switch (inventor_option_code)
    {
    case 35:
    case 45:
    case 54:
    case 58:
        skill_mask |= 0x1;
        break;
    case 33:
    case 39:
    case 49:
    case 50:
        skill_mask |= 0x2;
        break;
    case 34:
    case 41:
    case 48:
    case 52:
        skill_mask |= 0x10;
        break;
    case 43:
    case 51:
    case 53:
    case 56:
        skill_mask |= 0x8;
        break;
    case 36:
    case 46:
    case 55:
    case 57:
        skill_mask |= 0x40;
        break;
    case 38:
    case 44:
    case 47:
    case 59:
        skill_mask |= 0x4;
        break;
    case 32:
    case 37:
    case 40:
    case 42:
        skill_mask |= 0x20;
        break;
    case 60:
    case 61:
    case 62:
    case 63:
    case 64:
    case 65:
    case 66:
    case 67:
    case 68:
    case 69:
        skill_mask |= 0x1ff;
        break;
    }

    return skill_mask;
}

/**
 * @brief Select or cancel an inventor slot, swapping inventor codes after the second selection.
 * @param object Selection state.
 * @param grid Assigned or available inventor grid.
 * @param slot_index Grid slot; -1 cancels the pending selection.
 */
void item_creation_select_inventor_for_swap(ItemCreationSelectedDisplayState* object, void* grid, s16 slot_index)
{
    switch (object->inventor_swap_stage)
    {
    case 0:
        if (slot_index == -1)
        {
            object->swap_destination_grid = 0;
            object->swap_source_grid = 0;
            object->swap_destination_slot_index = -1;
            object->swap_source_slot_index = -1;
            object->inventor_swap_stage = 0;
        }
        else
        {
            object->swap_source_grid = grid;
            object->swap_destination_grid = 0;
            object->swap_source_slot_index = slot_index;
            object->inventor_swap_stage = 1;
        }

        break;
    case 1:
        if (slot_index == -1)
        {
            object->swap_destination_grid = 0;
            object->swap_source_grid = 0;
            object->swap_destination_slot_index = -1;
            object->swap_source_slot_index = -1;
            object->inventor_swap_stage = 0;
        }
        else
        {
            object->swap_destination_grid = grid;
            object->swap_destination_slot_index = slot_index;
            object->inventor_swap_stage = 2;
        }

        break;
    }

    if (object->swap_source_grid != 0 && object->swap_destination_grid != 0 && object->inventor_swap_stage == 2)
    {
        void* source_grid = object->swap_source_grid;
        void* destination_grid = object->swap_destination_grid;
        u8 source_inventor_code = 0;
        u8 destination_inventor_code = 0;
        AvailableInventorGrid* available_grid;
        AssignedInventorGrid* assigned_grid;

        if (source_grid == object->available_inventor_grid)
        {
            source_inventor_code = object->available_inventor_option_codes[(u16)object->swap_source_slot_index];
        }
        else if (source_grid == object->assigned_inventor_grid)
        {
            source_inventor_code = object->assigned_inventor_option_codes[(u16)object->swap_source_slot_index];
        }

        if (destination_grid == object->available_inventor_grid)
        {
            destination_inventor_code = object->available_inventor_option_codes[(u16)object->swap_destination_slot_index];
        }
        else if (destination_grid == object->assigned_inventor_grid)
        {
            destination_inventor_code = object->assigned_inventor_option_codes[(u16)object->swap_destination_slot_index];
        }

        if (source_grid == object->available_inventor_grid)
        {
            object->available_inventor_option_codes[(u16)object->swap_source_slot_index] = destination_inventor_code;
        }
        else if (source_grid == object->assigned_inventor_grid)
        {
            object->assigned_inventor_option_codes[(u16)object->swap_source_slot_index] = destination_inventor_code;
        }

        if (object->swap_destination_grid == object->available_inventor_grid)
        {
            s32 marker_index;
            object->available_inventor_option_codes[(u16)object->swap_destination_slot_index] = source_inventor_code;
            available_grid = object->available_inventor_grid;

            if (available_grid->unkb4 != 0)
            {
                s32 active = available_grid->unkb4->selected;

                for (marker_index = 0; marker_index < 14; marker_index++)
                {
                    if (active == marker_index)
                    {
                        available_grid->unkb8[marker_index]->visible = 1;
                    }
                    else
                    {
                        available_grid->unkb8[marker_index]->visible = 0;
                    }
                }
            }
        }
        else if (object->swap_destination_grid == object->assigned_inventor_grid)
        {
            object->assigned_inventor_option_codes[(u16)object->swap_destination_slot_index] = source_inventor_code;
            func_00361220(object->assigned_inventor_grid);
        }

        func_00364D20(object->available_inventor_grid);
        func_003614B0(object->assigned_inventor_grid);
        source_grid = object->swap_source_grid;
        available_grid = object->available_inventor_grid;

        if (available_grid == source_grid)
        {
            FieldGridSelector* restore;
            FieldGridSelector* display = available_grid->unkb4;

            if (display == available_grid->unkb0)
            {
                s16 selected_index = display->selected;
                float x;
                float y;
                restore = available_grid->unkac;
                restore->LibMovementState::alpha = 128.0f;
                restore->geometry_dirty = 1;
                x = display->position.x;
                y = display->position.y;
                restore = available_grid->unkac;
                restore->position.x = x;
                restore->position.y = y;
                restore->arrived = 1;
                restore->geometry_dirty = 1;
                restore = available_grid->unkac;
                restore->index = selected_index;
                sync_grid_selection(restore);
                glide_to_grid_cell(available_grid->unkac);
                set_grid_visible(available_grid->unkb0, 0);
                available_grid->unkb4 = available_grid->unkac;
            }

            func_00364090(object->available_inventor_grid, 0);

            if (object->available_inventor_grid == object->swap_destination_grid)
            {
                func_00364090(object->available_inventor_grid, 1);
            }
            else if (object->assigned_inventor_grid == object->swap_destination_grid)
            {
                func_00360E60(object->assigned_inventor_grid, 1);
                item_creation_rebuild_line_target(object, (u8)(object->swap_destination_slot_index / 3));
            }
        }
        else
        {
            assigned_grid = object->assigned_inventor_grid;

            if (assigned_grid == source_grid)
            {
                FieldGridSelector* restore;
                FieldGridSelector* display = assigned_grid->unkb4;

                if (display == assigned_grid->unkb0)
                {
                    s16 selected_index = display->selected;
                    float x;
                    float y;
                    restore = assigned_grid->unkac;
                    restore->LibMovementState::alpha = 128.0f;
                    restore->geometry_dirty = 1;
                    x = display->position.x;
                    y = display->position.y;
                    restore = assigned_grid->unkac;
                    restore->position.x = x;
                    restore->position.y = y;
                    restore->arrived = 1;
                    restore->geometry_dirty = 1;
                    restore = assigned_grid->unkac;
                    restore->index = selected_index;
                    sync_grid_selection(restore);
                    glide_to_grid_cell(assigned_grid->unkac);
                    set_grid_visible(assigned_grid->unkb0, 0);
                    assigned_grid->unkb4 = assigned_grid->unkac;
                }

                func_00360E60(object->assigned_inventor_grid, 0);

                if (object->available_inventor_grid == object->swap_destination_grid)
                {
                    func_00364090(object->available_inventor_grid, 1);
                    item_creation_rebuild_line_target(object, (u8)(object->swap_source_slot_index / 3));
                }
                else if (object->assigned_inventor_grid == object->swap_destination_grid)
                {
                    func_00360E60(object->assigned_inventor_grid, 1);
                    item_creation_rebuild_line_target(object, (u8)(object->swap_source_slot_index / 3));
                    item_creation_rebuild_line_target(object, (u8)(object->swap_destination_slot_index / 3));
                }
            }
        }

        item_creation_show_inventor_information(object, object->swap_destination_grid, object->swap_destination_slot_index);
        object->swap_destination_grid = 0;
        object->swap_source_grid = 0;
        object->swap_destination_slot_index = -1;
        object->swap_source_slot_index = -1;
        object->inventor_swap_stage = 0;
    }
}

/**
 * @brief Refresh inventor information from a slot in the assigned or available grid.
 * @param object Selection state.
 * @param grid Grid supplying the inventor code; another nonnull grid clears the inventor.
 * @param slot_index Slot in the supplied grid.
 */
void item_creation_show_inventor_information(ItemCreationSelectedDisplayState* object, void* grid, s16 slot_index)
{
    if (grid != 0 && object->available_inventor_grid != 0 && object->assigned_inventor_grid != 0 && object->inventor_information_window != 0)
    {
        u8 inventor_option_code = 0;
        InventorInformationWindow* information_window;
        object->inventor_information_grid = grid;

        if (object->inventor_information_grid == object->available_inventor_grid)
        {
            inventor_option_code = object->available_inventor_option_codes[(u16)slot_index];
        }
        else if (object->inventor_information_grid == object->assigned_inventor_grid)
        {
            inventor_option_code = object->assigned_inventor_option_codes[(u16)slot_index];
        }

        information_window = object->inventor_information_window;
        information_window->inventor_option_code = inventor_option_code;

        if (information_window->selection_state != 0)
        {
            information_window->skill_mask = 0;
            information_window->skill_mask = item_creation_inventor_skill_mask(information_window->selection_state, information_window->inventor_option_code);
        }

        information_window->func_00358850();
        object->inventor_information_grid = 0;
    }
}

/**
 * @brief Refresh workshop skill and line colors, or one transfer inventor strip.
 * @param object Selection state.
 * @param refresh_mode One refreshes workshop/team labels; six refreshes source inventors; seven refreshes destination inventors.
 */
void item_creation_refresh_team_and_transfer_windows(ItemCreationSelectedDisplayState* object, u8 refresh_mode)
{
    switch (refresh_mode)
    {
    case 1:
        if (object->workshop_facilities_window != 0)
        {
            WorkshopFacilitiesWindow* display = object->workshop_facilities_window;

            if (display->selection_state != 0)
            {
                s32 index;

                for (index = 0; index < 8; index++)
                {
                    ItemCreationListNode* node = func_0036F230(&display->texts, index);
                    LibTextWidget* label = static_cast<LibTextWidget*>(node->value);

                    if (label != 0)
                    {
                        u8 skill_id = index + 1;

                        if (display->selection_state->workshop_skill_enabled[skill_id - 1] != 0)
                        {
                            label->set_tint(0x808080);
                        }
                        else
                        {
                            label->set_tint(0x505050);
                        }
                    }
                }
            }
        }

        if (object->development_teams_window != 0)
        {
            DevelopmentTeamsWindow* display = object->development_teams_window;
            s32 index;
            display->unk125 = display->unk120->line_count;

            for (index = 0; index < 3; index++)
            {
                if (index < display->unk125)
                {
                    LibTextWidget* label = display->unk128[index];
                    label->set_tint(0x1E8CFF);
                    label = display->unk134[index];
                    label->set_tint(0x1E8CFF);
                }
                else
                {
                    LibTextWidget* label = display->unk128[index];
                    label->set_tint(0x505050);
                    label = display->unk134[index];
                    label->set_tint(0x505050);
                }
            }
        }

        break;
    case 6:
        if (object->source_inventor_strip != 0)
        {
            func_0034D340(object->source_inventor_strip);
        }

        break;
    case 7:
        if (object->destination_inventor_strip != 0)
        {
            func_0034D340(object->destination_inventor_strip);
        }

        break;
    }
}

/**
 * @brief Encode a workshop ID as an inventor location code.
 * @param workshop_id Workshop ID, or zero for no workshop.
 * @return Zero for no workshop, otherwise the workshop ID plus one.
 */
static inline s32 workshop_location_code(u16 workshop_id)
{
    return workshop_id == 0 ? 0 : workshop_id + 1;
}

/**
 * @brief Rebuild a transfer strip from the NPC inventors placed in the selected workshop.
 * @param object Selection state.
 * @param workshop_id Workshop ID from one through eleven; other values leave state unchanged.
 * @param transfer_list One selects the source strip and two the destination strip.
 */
void item_creation_build_transfer_inventor_list(ItemCreationSelectedDisplayState* object, u16 workshop_id, u8 transfer_list)
{
    s32 clear_index;
    u16 inventor_count;
    s32 inventor_option_code;
    u8 selected_workshop_id;

    if (object->unk40 != 0 && workshop_location_code(workshop_id) > 1 && workshop_location_code(workshop_id) < 13)
    {
        clear_index = 0;

        do
        {
            switch (transfer_list)
            {
            case 1:
                object->source_transfer_inventor_option_codes[clear_index] = 0;
                break;
            case 2:
                object->destination_transfer_inventor_option_codes[clear_index] = 0;
                break;
            }

            clear_index++;
        } while (clear_index < 6);

        selected_workshop_id = 0;

        switch (transfer_list)
        {
        case 1:
            object->source_transfer_workshop_id = workshop_id;
            selected_workshop_id = object->source_transfer_workshop_id;
            break;
        case 2:
            object->destination_transfer_workshop_id = workshop_id;
            selected_workshop_id = object->destination_transfer_workshop_id;
            break;
        }

        inventor_count = 0;
        inventor_option_code = 32;

        do
        {
            s32 placement_code = object->unk40->variables[inventor_option_code];

            if (placement_code > 1 && placement_code == workshop_location_code(selected_workshop_id))
            {
                switch (transfer_list)
                {
                case 1:
                    object->source_transfer_inventor_option_codes[inventor_count++] = inventor_option_code;
                    break;
                case 2:
                    object->destination_transfer_inventor_option_codes[inventor_count++] = inventor_option_code;
                    break;
                }
            }

            inventor_option_code++;
        } while (inventor_option_code <= 59);
    }
}

/**
 * @brief Save the three-inventor teams and creation skills for the current workshop.
 * @param object Selected display state.
 */
void item_creation_save_workshop_lines(ItemCreationSelectedDisplayState* object)
{
    for (s32 index = 0; index < object->line_count; index++)
    {
        store_workshop_line(g_game_state, object->workshop->workshop_id, index,
            inventor_id_from_option_code(object->assigned_inventor_option_codes[index * 3]),
            inventor_id_from_option_code(object->assigned_inventor_option_codes[index * 3 + 1]),
            inventor_id_from_option_code(object->assigned_inventor_option_codes[index * 3 + 2]), object->line_skill_ids[index]);
    }
}

/**
 * @brief Find a saved development line of a workshop.
 * @param workshop Workshop record.
 * @param line_index Line index, zero through two.
 * @return Line record.
 */
static inline ItemCreationLineRecord* workshop_line(ItemCreationWorkshopRecord* workshop, u8 line_index)
{
    return &workshop->lines[line_index];
}

/**
 * @brief Restore saved workshop teams and rebuild the available-inventor list.
 * @param object Selection state containing the current workshop and inventor assignments.
 */
void item_creation_restore_workshop_assignments(ItemCreationSelectedDisplayState* object)
{
    s32 index;
    u16 count;
    s32 group;
    s32 code;
    s32 position;

    if (object->unk40 != 0 && object->record_selection != 0 && object->workshop_id != 0)
    {
        for (index = 0; index < 14; index++)
        {
            object->available_inventor_option_codes[index] = 0;
        }

        for (index = 0; index < 9; index++)
        {
            object->assigned_inventor_option_codes[index] = 0;
        }

        count = 0;

        for (index = 0; index < 8; index++)
        {
            u32 value = (u16)object->record_selection->slots[(s16)index];

            if (value != 0)
            {
                object->available_inventor_option_codes[count++] = (u16)value + 59;
            }
        }

        for (code = 32; code <= 59; code++)
        {
            s32 value = object->unk40->variables[code];

            if (value > 1)
            {
                if (value == workshop_location_code(object->workshop_id))
                {
                    object->available_inventor_option_codes[count++] = code;
                }
            }
        }

        object->facility_mask = object->workshop->facility_mask;

        for (group = 0; group < object->workshop->line_count; group++)
        {
            ItemCreationLineRecord* entry = workshop_line(object->workshop, group);

            if (entry != 0)
            {
                bool valid = true;
                bool populated = false;

                for (s32 slot = 0; slot < 3; slot++)
                {
                    u8 value = inventor_option_code_from_id(entry->inventors[slot]);

                    if (value != 0)
                    {
                        s32 found;

                        for (found = 0; found < 14; found++)
                        {
                            if (object->available_inventor_option_codes[found] == value)
                            {
                                break;
                            }
                        }

                        if (found == 14)
                        {
                            valid = false;
                        }

                        populated = true;
                    }
                }

                if (valid && populated)
                {
                    for (s32 slot = 0; slot < 3; slot++)
                    {
                        u8 value = inventor_option_code_from_id(entry->inventors[slot]);
                        s32 found;
                        object->assigned_inventor_option_codes[group * 3 + slot] = value;

                        for (found = 0; found < 14; found++)
                        {
                            if (object->available_inventor_option_codes[found] == value)
                            {
                                object->available_inventor_option_codes[found] = 0;
                                break;
                            }
                        }
                    }

                    object->line_skill_ids[group] = entry->skill_id;
                    object->line_plan_modes[group] = 0;

                    if (object->line_skill_ids[group] == 8)
                    {
                        object->line_skill_ids[group] = 0;
                    }

                    item_creation_rebuild_line_target(object, (u8)group);
                }
            }
        }

        for (position = 0; position < 14;)
        {
            if (object->available_inventor_option_codes[position] == 0)
            {
                s32 shift;
                s32 next;

                for (shift = position; shift < 13; shift++)
                {
                    object->available_inventor_option_codes[shift] = object->available_inventor_option_codes[shift + 1];
                }

                object->available_inventor_option_codes[13] = 0;

                for (next = position; next < 14; next++)
                {
                    if (object->available_inventor_option_codes[next] != 0)
                    {
                        break;
                    }
                }

                if (next == 14)
                {
                    break;
                }
            }
            else
            {
                position++;
            }
        }
    }
}

/**
 * @brief Restore installed workshop skills and enable appraisal.
 * @param object Selection state with its optional workshop record.
 */
void item_creation_restore_workshop_skill_flags(ItemCreationSelectedDisplayState* object)
{
    if (object->workshop != 0)
    {
        object->facility_mask = object->workshop->facility_mask;

        if (object->facility_mask & ITEM_CREATION_FACILITY_COOK)
        {
            set_workshop_facility_flags(object, ITEM_CREATION_FACILITY_COOK);
            object->workshop_skill_enabled[0] = 1;
        }

        if (object->facility_mask & ITEM_CREATION_FACILITY_ALCH)
        {
            set_workshop_facility_flags(object, ITEM_CREATION_FACILITY_ALCH);
            object->workshop_skill_enabled[1] = 1;
        }

        if (object->facility_mask & ITEM_CREATION_FACILITY_CRFT)
        {
            set_workshop_facility_flags(object, ITEM_CREATION_FACILITY_CRFT);
            object->workshop_skill_enabled[2] = 1;
        }

        if (object->facility_mask & ITEM_CREATION_FACILITY_CMPD)
        {
            set_workshop_facility_flags(object, ITEM_CREATION_FACILITY_CMPD);
            object->workshop_skill_enabled[3] = 1;
        }

        if (object->facility_mask & ITEM_CREATION_FACILITY_SMTH)
        {
            set_workshop_facility_flags(object, ITEM_CREATION_FACILITY_SMTH);
            object->workshop_skill_enabled[4] = 1;
        }

        if (object->facility_mask & ITEM_CREATION_FACILITY_WRIT)
        {
            set_workshop_facility_flags(object, ITEM_CREATION_FACILITY_WRIT);
            object->workshop_skill_enabled[5] = 1;
        }

        if (object->facility_mask & ITEM_CREATION_FACILITY_ENG)
        {
            set_workshop_facility_flags(object, ITEM_CREATION_FACILITY_ENG);
            object->workshop_skill_enabled[6] = 1;
        }

        if (object->facility_mask & ITEM_CREATION_FACILITY_SYTH)
        {
            set_workshop_facility_flags(object, ITEM_CREATION_FACILITY_SYTH);
            object->workshop_skill_enabled[7] = 1;
        }

        set_workshop_facility_flags(object, ITEM_CREATION_FLAG_8);
        object->workshop_skill_enabled[8] = 1;
    }
}

/**
 * @brief Read the workshop ID corresponding to the current area.
 * @param object Unused receiver.
 * @return Workshop ID from one through twelve, or zero outside a workshop area.
 */
u8 item_creation_current_workshop_id(ItemCreationSelectedDisplayState* object)
{
    u8 workshop_id;

    switch (g_field_context_ref->context->loader->map_index)
    {
    case 31:
        workshop_id = 1;
        break;
    case 32:
        workshop_id = 2;
        break;
    case 94:
        workshop_id = 3;
        break;
    case 113:
        workshop_id = 4;
        break;
    case 142:
        workshop_id = 5;
        break;
    case 499:
        workshop_id = 6;
        break;
    case 575:
        workshop_id = 7;
        break;
    case 602:
        workshop_id = 8;
        break;
    case 652:
        workshop_id = 9;
        break;
    case 664:
        workshop_id = 10;
        break;
    case 805:
        workshop_id = 11;
        break;
    case 1135:
        workshop_id = 12;
        break;
    default:
        workshop_id = 0;
        break;
    }

    return workshop_id;
}

/**
 * @brief Read the workshop name message corresponding to the current area.
 * @param object Unused receiver.
 * @return Message key from 0x3521 through 0x352C, or the 0x3520 error label.
 */
u32 item_creation_current_workshop_name_key(void* object)
{
    switch (g_field_context_ref->context->loader->map_index)
    {
    case 31:
        return 0x3521;
    case 32:
        return 0x3522;
    case 94:
        return 0x3523;
    case 113:
        return 0x3524;
    case 142:
        return 0x3525;
    case 499:
        return 0x3526;
    case 575:
        return 0x3527;
    case 602:
        return 0x3528;
    case 652:
        return 0x3529;
    case 664:
        return 0x352A;
    case 805:
        return 0x352B;
    case 1135:
        return 0x352C;
    default:
        return 0x3520;
    }
}

/**
 * @brief Enable or disable the inventor transfer windows and restore the selected workshop.
 * @param object State owning the transfer window and source/destination inventor strips.
 * @param enabled Full-word control flag; nonzero refreshes the workshop selections and inventor strips.
 */
void func_0036B1E0(ItemCreationSelectedDisplayState* object, u32 enabled)
{
    if (object->inventor_transfer_window != 0)
    {
        if (enabled != 0)
        {
            func_0034DA30(object->inventor_transfer_window);
            func_0034DB00(object->inventor_transfer_window, object->workshop_id);
            func_0034D980(object->inventor_transfer_window, object->workshop_id);
            InventorTransferWindow* transfer_window = object->inventor_transfer_window;
            s32 selected_workshop_id = object->workshop_id;
            transfer_window->workshop_selection->selected_workshop_id = selected_workshop_id;
            const float* workshop_position = workshop_map_position(transfer_window->workshop_selection, selected_workshop_id);
            set_transfer_position(transfer_window->workshop_selection_display, workshop_position[0], workshop_position[1]);
            object->set_focus_window(object->inventor_transfer_window);
        }

        object->inventor_transfer_window->set_visible(enabled);
    }

    if (object->source_inventor_strip != 0)
    {
        object->source_inventor_strip->set_visible(enabled);

        if (enabled != 0)
        {
            func_0034D340(object->source_inventor_strip);
        }
    }

    if (object->destination_inventor_strip != 0)
    {
        object->destination_inventor_strip->set_visible(enabled);

        if (enabled != 0)
        {
            func_0034D340(object->destination_inventor_strip);
        }
    }

    if (object->status_banner != 0 && enabled != 0)
    {
        object->status_banner->show_help(0x32CD);
    }
}

/**
 * @brief Activate the resource window and reset the related selection displays.
 * @param object State owning the resource, option, and message windows.
 * @param enabled Full-word activation flag; zero disables the resource window.
 */
void func_0036B360(ItemCreationSelectedDisplayState* object, u32 enabled)
{
    ItemCreationClass186770* resource = object->development_lines_window;

    if (resource != 0)
    {
        if (resource->unk10c != 0)
        {
            set_grid_visible(resource->unk10c, enabled);

            if (enabled != 0)
            {
                FieldGridSelector* marker = resource->unk10c;
                marker->LibMovementState::alpha = 128.0f;
                marker->geometry_dirty = 1;
            }
            else
            {
                FieldGridSelector* marker = resource->unk10c;
                marker->LibMovementState::alpha = 64.0f;
                marker->geometry_dirty = 1;
            }
        }

        resource->set_visible(enabled);

        if (enabled != 0)
        {
            func_00356FD0(object->development_lines_window);
            func_00356160(object->development_lines_window);
            object->set_focus_window(object->development_lines_window);

            for (s32 index = 0; index < 3; index++)
            {
                u8 value = object->line_development_enabled[index];
                func_0036C080(object, index, value);

                if (value == 0)
                {
                    object->line_stopped[index] = 1;
                }
            }

            item_creation_schedule_inventor_resource(object);
        }
    }

    if (object->development_control_panel != 0)
    {
        object->development_control_panel->set_visible(enabled);
    }

    if (object->control_help != 0)
    {
        if (enabled != 0)
        {
            object->control_help->func_003598E0(3, enabled);
        }

        object->control_help->set_visible(enabled);
    }

    if (object->inventor_status_window != 0)
    {
        object->inventor_status_window->set_visible(0);
    }

    if (object->abort_development_dialog != 0)
    {
        object->abort_development_dialog->set_visible(0);
    }

    ItemDetailsWindow* actor = object->item_details_window;

    if (actor != 0)
    {
        actor->set_visible(0);
        actor->unke8->visible = 0;
    }

    ItemSubmissionDialog* colors = object->item_submission_dialog;

    if (colors != 0)
    {
        colors->set_visible(0);
        colors->choice_selector->set_selection(1);

        if (colors->choice_selector != 0)
        {
            for (s32 index = 0; index < 2; index++)
            {
                LibTextWidget* display = static_cast<LibTextWidget*>(
                    func_0036F230(&colors->texts, index)->value);

                if (index == 1)
                {
                    display->set_tint(ITEM_CREATION_COLOR_SELECTED);
                    colors->selection_marker->set_underline_target(display);
                }
                else
                {
                    display->set_tint(ITEM_CREATION_COLOR_BRIGHT);
                }
            }
        }
    }

    if (object->inadequate_line_dialog != 0)
    {
        object->inadequate_line_dialog->set_visible(0);
    }

    ItemCreationStatusBanner* message = object->status_banner;

    if (message != 0 && enabled != 0)
    {
        if (message->heading_text != 0)
        {
            lib_text_set_resource(message->heading_text, message->get_resource_slot(), 0x1B89, 0);
            float heading_width = lib_text_measure_bounds(message->heading_text)->width;
            message->heading_width = heading_width;
            message->message_frame_x = 18.0f + heading_width;
            message->message_frame_width = 640.0f - (16.0f + (32.0f + message->message_frame_x));
            message->message_start_x = 24.0f + message->heading_width;
            float width = message->message_frame_width;
            LibScissorWidget* frame = message->message_frame;
            frame->rect.x = message->message_frame_x;
            frame->rect.y = 0.0f;
            frame->rect.width = width;
            frame->rect.height = 56.0f;
            frame->unk50 = 0;
            frame->needs_redraw = 1;
        }

        object->status_banner->show_help(0x32D0);
    }
}

/**
 * @brief Enable or disable inventor team selection and reset its subsidiary windows.
 * @param object State owning the assigned/available inventor grids and their detail windows.
 * @param enabled Full-word control flag; nonzero refreshes the inventor grids and team-selection prompt.
 */
void func_0036B6E0(ItemCreationSelectedDisplayState* object, u32 enabled)
{
    if (object->control_help != 0)
    {
        if (enabled != 0)
        {
            object->control_help->func_003598E0(2, enabled);
        }

        object->control_help->set_visible(enabled);
    }

    if (object->assigned_inventor_grid != 0)
    {
        if (enabled != 0)
        {
            func_00363D20(object->assigned_inventor_grid);

            if (object->assigned_inventor_grid->unkb4 != 0)
            {
                select_grid_cell(object->assigned_inventor_grid->unkb4, 0);
            }

            func_00361220(object->assigned_inventor_grid);
            func_003614B0(object->assigned_inventor_grid);
        }

        func_003610D0(object->assigned_inventor_grid, enabled);
    }

    if (object->available_inventor_grid != 0)
    {
        func_00364E00(object->available_inventor_grid, enabled);

        if (enabled != 0)
        {
            func_00364090(object->available_inventor_grid, 1);

            if (object->available_inventor_grid->unkb4 != 0)
            {
                select_grid_cell(object->available_inventor_grid->unkb4, 0);
            }

            func_00364D20(object->available_inventor_grid);
            AvailableInventorGrid* available_grid = object->available_inventor_grid;

            if (available_grid->unkb4 != 0)
            {
                s32 slot_index;
                s32 selected_slot = available_grid->unkb4->selected;

                for (slot_index = 0; slot_index < 14; slot_index++)
                {
                    if (selected_slot == slot_index)
                    {
                        available_grid->unkb8[slot_index]->visible = 1;
                    }
                    else
                    {
                        available_grid->unkb8[slot_index]->visible = 0;
                    }
                }
            }

            object->set_focus_window(object->available_inventor_grid);
        }
    }

    InventorInformationWindow* inventor_information = object->inventor_information_window;

    if (inventor_information != 0)
    {
        inventor_information->set_visible(0);
        inventor_information->toggle_state = 0;
    }

    if (object->creation_skill_window != 0)
    {
        object->creation_skill_window->set_visible(0);
    }

    if (object->invention_policy_window != 0)
    {
        object->invention_policy_window->set_visible(0);
    }

    if (object->start_inventing_dialog != 0)
    {
        object->start_inventing_dialog->set_visible(0);
    }

    if (object->plan_item_group_window != 0)
    {
        object->plan_item_group_window->set_visible(0);
    }

    if (object->inventory_item_type_list != 0)
    {
        object->inventory_item_type_list->set_visible(0);
    }

    ItemCreationStatusBanner* status_banner = object->status_banner;

    if (status_banner != 0 && enabled != 0)
    {
        if (status_banner->heading_text != 0)
        {
            lib_text_set_resource(status_banner->heading_text, status_banner->get_resource_slot(), 0x32C9, 0);
            float title_width = lib_text_measure_bounds(status_banner->heading_text)->width;
            status_banner->heading_width = title_width;
            status_banner->message_frame_x = 18.0f + title_width;
            status_banner->message_frame_width = 640.0f - (16.0f + (32.0f + status_banner->message_frame_x));
            status_banner->message_start_x = 24.0f + status_banner->heading_width;
            float message_frame_width = status_banner->message_frame_width;
            LibScissorWidget* message_frame = status_banner->message_frame;
            message_frame->rect.x = status_banner->message_frame_x;
            message_frame->rect.y = 0.0f;
            message_frame->rect.width = message_frame_width;
            message_frame->rect.height = 56.0f;
            message_frame->unk50 = 0;
            message_frame->needs_redraw = 1;
        }

        object->status_banner->show_help(0x32D2);
    }
}

/**
 * @brief Enable or disable the main menu and workshop summary windows.
 * @param object State owning the main menu, facilities, workshop name and development-team summary.
 * @param enabled Full-word control flag; nonzero selects the main menu as active receiver when present and restores its status prompt.
 */
void func_0036BA10(ItemCreationSelectedDisplayState* object, u32 enabled)
{
    ItemCreationMainMenu* main_menu = object->main_menu;

    if (main_menu != 0)
    {
        if (main_menu->choice_selector != 0)
        {
            set_grid_visible(main_menu->choice_selector, enabled);
        }

        main_menu->set_visible(enabled);

        if (enabled != 0)
        {
            object->set_focus_window(object->main_menu);
            object->line_stopped[0] = 0;
            object->line_stopped[1] = 0;
            object->line_stopped[2] = 0;
        }
    }

    if (object->workshop_facilities_window != 0)
    {
        object->workshop_facilities_window->set_visible(enabled);
    }

    WorkshopExpansionWindow* expansion_window = object->workshop_expansion_window;

    if (expansion_window != 0)
    {
        if (expansion_window->unkdc != 0)
        {
            set_grid_visible(expansion_window->unkdc, 0);
        }

        expansion_window->set_visible(0);
    }

    if (object->development_teams_window != 0)
    {
        object->development_teams_window->set_visible(enabled);

        if (enabled != 0)
        {
            func_00366F10(object->development_teams_window);
        }
    }

    if (object->workshop_name_window != 0)
    {
        object->workshop_name_window->set_visible(enabled);
    }

    ItemCreationStatusBanner* status_banner = object->status_banner;

    if (status_banner != 0 && enabled != 0)
    {
        if (status_banner->heading_text != 0)
        {
            lib_text_set_resource(status_banner->heading_text, status_banner->get_resource_slot(), 0x32C8, 0);
            float title_width = lib_text_measure_bounds(status_banner->heading_text)->width;
            status_banner->heading_width = title_width;
            status_banner->message_frame_x = 18.0f + title_width;
            status_banner->message_frame_width = 640.0f - (16.0f + (32.0f + status_banner->message_frame_x));
            status_banner->message_start_x = 24.0f + status_banner->heading_width;
            float message_frame_width = status_banner->message_frame_width;
            LibScissorWidget* message_frame = status_banner->message_frame;
            message_frame->rect.x = status_banner->message_frame_x;
            message_frame->rect.y = 0.0f;
            message_frame->rect.width = message_frame_width;
            message_frame->rect.height = 56.0f;
            message_frame->unk50 = 0;
            message_frame->needs_redraw = 1;
        }

        object->status_banner->show_help(0x32CB);

        if (object->entry_mode == 0 && object->main_menu != 0)
        {
            s16 menu_index = object->main_menu->choice_selector != 0 ? object->main_menu->choice_selector->selected : -1;

            if (menu_index == 2)
            {
                object->status_banner->show_help(0x32CD);
            }
        }
    }
}

/**
 * @brief Activate an item-creation window group after clearing pending inventor resources.
 *
 * Group zero shows the main menu, one selects team members, two shows inventing,
 * and three transfers inventors. Group four and other values leave visibility unchanged.
 * All groups clear pending inventor resources.
 * Activated groups restore their active receiver when one is available.
 *
 * @param object State owning the window groups and pending inventor resources.
 * @param group Window group to activate.
 */
void item_creation_activate_window_group(ItemCreationSelectedDisplayState* object, u8 group)
{
    if (object->resource_window != 0)
    {
        object->resource_window->cancel_request();
        object->resource_window_release_pending = 1;
    }

    object->pending_secondary_resource_key = 0;
    object->pending_resource_key = 0;
    object->inventor_resource_countdown = 0;

    switch (group)
    {
    case 0:
        func_0036B6E0(object, 0);
        func_0036B1E0(object, 0);
        func_0036B360(object, 0);
        func_0036BA10(object, 1);
        break;
    case 1:
        func_0036BA10(object, 0);
        func_0036B1E0(object, 0);
        func_0036B360(object, 0);
        func_0036B6E0(object, 1);
        object->background->get_container()->set_codes_and_z(0, 9, 0.0f, 1200, 0);
        object->status_banner->get_container()->set_codes_and_z(0, 9, 0.0f, 1400, 0);
        object->control_help->get_container()->set_codes_and_z(0, 9, 0.0f, 1800, 0);
        break;
    case 2:
        func_0036BA10(object, 0);
        func_0036B6E0(object, 0);
        func_0036B1E0(object, 0);
        func_0036B360(object, 1);
        object->background->get_container()->set_codes_and_z(20, 0, 0.0f, 0, 0);
        object->status_banner->get_container()->set_codes_and_z(19, 0, 0.0f, 0, 0);
        object->control_help->get_container()->set_codes_and_z(18, 0, 0.0f, 0, 0);
        object->runtime_data_update_countdown = 360;
        break;
    case 3:
        func_0036BA10(object, 0);
        func_0036B6E0(object, 0);
        func_0036B360(object, 0);
        func_0036B1E0(object, 1);
        item_creation_save_workshop_lines(object);
        break;
    case 4:
    default:
        break;
    }

    object->window_group_snapshot = object->requested_window_group;
}

void ItemCreationSelectedDisplayState::func_0036BF30(s32 index, bool enabled)
{
    ItemCreationAllocationRecord* records[100];
    line_development_enabled[index] = enabled;
    line_stopped[index] = 0;

    if (line_targets[index] == 0)
    {
        line_stopped[index] = 1;
        line_development_enabled[index] = 0;
    }

    if (enabled && line_targets[index] != 0)
    {
        s32 category = 0;

        if (line_plan_modes[index] >= 2)
        {
            switch (line_skill_ids[index])
            {
                case 1:
                    category = 20;
                    break;
                case 2:
                    category = 23;
                    break;
                case 3:
                    category = 36;
                    break;
                case 4:
                    category = 37;
                    break;
                case 5:
                    category = 33;
                    break;
                case 6:
                    category = 30;
                    break;
                case 7:
                    category = 31;
                    break;
                case 8:
                    category = 32;
                    break;
            }

            if (lib_collect_unequipped_allocations(g_game_state, records, (u16)category) != 0)
            {
                func_0040C9F0(g_game_state, lib_allocation_get_identifier(records[0]));
            }
        }
    }

    line_inventor_states[index][0] = 0;
    line_inventor_states[index][1] = 0;
    line_inventor_states[index][2] = 0;
    unk191[index][0] = 1;
    unk191[index][1] = 1;
    unk191[index][2] = 1;
}

void func_0036C080(ItemCreationSelectedDisplayState* object, s32 index, u32 value)
{
    object->line_development_enabled[index] = value;

    if (value != 0)
    {
        if (object->line_targets[index] != 0)
        {
            object->line_target_update_intervals[index] = 360.0f * (1.0f + object->line_targets[index]->unk7c / 100.0f);
        }
        else
        {
            object->line_target_update_intervals[index] = 360.0f;
        }

        object->unk170[index] = resident_random_range(1, 5);
        object->line_target_update_countdowns[index] = object->line_target_update_intervals[index];
        object->line_quality_percentages[index] = 100.0f;
        object->line_target_update_results[index] = 0;
        object->line_time_meter_widths[index] = 0.0f;

        if (object->line_targets[index] == 0)
        {
            object->line_stopped[index] = 1;
        }
    }
    else
    {
        object->line_quality_percentages[index] = 0.0f;
    }

    if (value != 0)
    {
        object->development_processing_enabled = 1;
    }
}

/**
 * @brief Choose an eligible assigned inventor and schedule the corresponding display resources.
 * @param object Selection state containing development lines and assigned inventor codes.
 */
void item_creation_schedule_inventor_resource(ItemCreationSelectedDisplayState* object)
{
    if (object->line_stopped[0] == 0 || object->line_stopped[1] == 0 || object->line_stopped[2] == 0)
    {
        s32 slot_index;
        s32 line_index;
        s32 inventor_option_code;

        for (;;)
        {
            slot_index = resident_next_random_word() % 9;
            line_index = slot_index / 3;

            if (object->line_targets[line_index] == 0)
            {
                continue;
            }

            if (object->line_stopped[line_index] != 0)
            {
                continue;
            }

            if (get_inventor_state(object->line_targets[line_index], slot_index % 3) == 3)
            {
                continue;
            }

            inventor_option_code = object->assigned_inventor_option_codes[slot_index];

            if (inventor_option_code > 0)
            {
                break;
            }
        }

        if (inventor_option_code >= 32 && inventor_option_code < 60)
        {
            s32 resource_key = inventor_option_code + 596;

            if (object->resource_window != 0)
            {
                object->resource_window->cancel_request();
                object->resource_window_release_pending = 1;
            }

            object->pending_resource_key = resource_key;
            object->pending_secondary_resource_key = 0;
        }
        else
        {
            s32 resource_key = (inventor_option_code - 60) * 9 + 538;
            s32 skill_id = object->line_skill_ids[line_index];

            if (object->resource_window != 0)
            {
                object->resource_window->cancel_request();
                object->resource_window_release_pending = 1;
            }

            object->pending_resource_key = resource_key;

            if (skill_id != 0)
            {
                object->pending_secondary_resource_key = resource_key + skill_id;
            }
            else
            {
                object->pending_secondary_resource_key = 0;
            }
        }
    }
}

/** Partial runtime section 1: the wide-screen flag at 0x18C. */
struct ItemCreationRuntimeSection1
{
    u8 unk00[0x18C];
    u8 unk18c;
};
/** Partial view of g_menu_runtime's geometry receiver at 0x1C. */
struct ItemCreationRuntime643CGeometry
{
    u8 unk00[0x1C];
    LibPositionTransform* unk1c;
};
    /** Attachment for the window-group animation. */
    // TODO: volatile is only known to match (keeps the attach argument a separate temp); find the real cause.
    extern void* volatile g_screen_overlay_depth;
    extern s16 D_0036F400[][2];
    extern s16 D_0036F402[][2];

    void reset_inventor_states(FieldLineTargets* object);

    void func_40B7E0(ItemCreationRuntimeData* records);

/**
 * @brief Find the field's display script, which owns the screen transitions.
 * @return Display script.
 */
static inline FieldDisplayScript* animation_owner()
{
    return g_field_context_ref->context->script;
}

/**
 * @brief Read a line target's kind.
 * @param target Line target.
 * @return Kind byte.
 */
static inline u32 target_kind(const FieldLineTargets* target)
{
    return target->kind;
}

/**
 * @brief Fill a four-component vector.
 * @param vector Vector to fill.
 * @param x First component.
 * @param y Second component.
 * @param z Third component.
 * @param w Fourth component.
 */
static inline void initialize_vector(LibVector4* vector, float x, float y, float z, float w)
{
    vector->x = x;
    vector->y = y;
    vector->z = z;
    vector->w = w;
}

/**
 * @brief Set the status window's five geometry floats.
 * @param window Status window.
 * @param a Angle.
 * @param b Distance.
 * @param c Pitch.
 * @param d Height.
 * @param e Offset.
 */
static inline void set_window_geometry(FieldStatusModelWindow* window, float a, float b, float c, float d, float e)
{
    window->start_orbit(a, b, c, d, e);
}

/**
 * @brief Attach an object to the owner's current animation.
 * @param owner Animation owner.
 * @param attachment Object to attach.
 * @param phase Animation phase.
 */
static inline void attach_animation(FieldDisplayScript* owner, void* attachment, u8 phase)
{
    FieldColorTransition* animation = owner->effects.transition;
    animation->depth = reinterpret_cast<s32>(attachment);
    animation->draw_bucket_default = phase;
}

/** @brief Advance display transitions and active target animation. */
void ItemCreationSelectedDisplayState::update()
{
    if (resource_window_release_pending)
    {
        if (resource_window && resource_window->is_idle())
        {
            if (resource_window)
            {
                resource_window->release();
                resource_window = 0;
            }

            resource_window_release_pending = 0;
        }
    }

    if (pending_resource_key > 0 && !resource_window)
    {
        resource_window = new(0) FieldStatusModelWindow;
        LibVector4 vector;
        initialize_vector(&vector, 400.0f, -400.0f, 500.0f, 1.0f);
        reinterpret_cast<ItemCreationRuntime643CGeometry*>(g_menu_runtime)->unk1c->set_translation_vector(&vector);
        resource_window->animating = 1;
        resource_window->replace_camera(reinterpret_cast<ItemCreationRuntime643CGeometry*>(g_menu_runtime)->unk1c);
        resource_window->attach_display();
        ItemCreationRuntimeSection1* section = reinterpret_cast<ItemCreationRuntimeSection1*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1));

        if (pending_resource_key > 487)
        {
            if (pending_secondary_resource_key)
            {
                resource_window->request_resources(pending_resource_key, pending_secondary_resource_key);
            }
            else
            {
                resource_window->request_resource(pending_resource_key);
            }

            s32 difference = 0;

            if (pending_secondary_resource_key)
            {
                difference = pending_secondary_resource_key - pending_resource_key;
            }

            if (section->unk18c)
            {
                resource_placement_offset = 0.6f * D_0036F402[pending_resource_key - 538 + difference][0];
                resource_placement_radius = 510.0f;
                resource_motion_offset = 360.0f;
            }
            else
            {
                resource_placement_offset = D_0036F400[pending_resource_key - 538 + difference][0];
                resource_placement_radius = 450.0f;
                resource_motion_offset = 320.0f;
            }
        }
        else
        {
            resource_window->request_resource(pending_resource_key);

            if (section->unk18c)
            {
                set_window_geometry(resource_window, 0.5235988f, 600.0f, 0.34906584f, 120.0f, 35.0f);
            }
            else
            {
                set_window_geometry(resource_window, 0.5235988f, 500.0f, 0.34906584f, 90.0f, 50.0f);
            }
        }

        g_update_list->append_node(resource_window, -1);

        if (section->unk18c)
        {
            inventor_resource_countdown = 750;
        }
        else
        {
            inventor_resource_countdown = 650;
        }

        pending_secondary_resource_key = 0;
        pending_resource_key = 0;
    }

    switch (update_phase)
    {
    case 0:
        if (!window_setup_ready)
        {
            break;
        }

        update_phase = 1;
        break;
    case 1:
        update_phase = 2;
        return;
    case 2:
        if (requested_window_group == 2)
        {
            if (development_processing_enabled)
            {
                for (s32 index = 0; index < 3; index++)
                {
                    if (line_development_enabled[index] && !line_stopped[index])
                    {
                        line_time_meter_widths[index] += 256.0f / line_target_update_intervals[index];

                        if (!(line_time_meter_widths[index] <= 256.0f))
                        {
                            line_time_meter_widths[index] = 0.0f;
                        }

                        if (unk191[index][0] > 0)
                        {
                            if (--unk191[index][0] <= 0)
                            {
                                reset_inventor_states(line_targets[index]);

                                for (s32 column = 0; column < 3; column++)
                                {
                                    if (assigned_inventor_option_codes[index * 3 + column])
                                    {
                                        line_inventor_states[index][column] = get_inventor_state(line_targets[index], column);
                                    }
                                }
                            }
                        }

                        line_target_update_countdowns[index] -= 1.0f;

                        if (line_target_update_countdowns[index] <= 0.0f && line_target_update_results[index] != 2)
                        {
                            line_target_update_countdowns[index] = line_target_update_intervals[index];
                            line_time_meter_widths[index] = 0.0f;
                            line_target_update_results[index] = line_targets[index]->advance();
                            FieldDevelopmentTarget* target = line_targets[index];

                            if (target_kind(target) != 1 && line_target_update_results[index] == 2)
                            {
                                development_processing_enabled = 0;
                                line_stopped[(u8)index] = 1;
                                FieldDevelopmentTarget* selected = line_targets[(u8)index];

                                if (selected)
                                {
                                    selected->finish();
                                }

                                dialog_line_index = index;

                                if (resource_window)
                                {
                                    resource_window->cancel_request();
                                    resource_window_release_pending = 1;
                                }

                                pending_secondary_resource_key = 0;
                                pending_resource_key = 0;
                                inventor_resource_countdown = 0;
                                InventionSuccessDialog* popup = new(0) InventionSuccessDialog;
                                popup->create_widgets(get_resource_slot());
                                FieldMenuController::add_child(popup);
                                FieldMenuController::focus = popup;
                                resident_sound_play(g_sound, 18, 0, 0, 127, 64, 0);
                                break;
                            }
                            else if (target->status[2])
                            {
                                development_processing_enabled = 0;
                                line_stopped[(u8)index] = 1;
                                FieldDevelopmentTarget* selected = line_targets[(u8)index];

                                if (selected)
                                {
                                    selected->stop();
                                }

                                func_0036C080(this, index, 0);
                                dialog_line_index = index;

                                if (resource_window)
                                {
                                    resource_window->cancel_request();
                                    resource_window_release_pending = 1;
                                }

                                pending_secondary_resource_key = 0;
                                pending_resource_key = 0;
                                inventor_resource_countdown = 0;
                                func_003500D0(inadequate_line_dialog, (u8)index);
                                inadequate_line_dialog->set_visible(1);
                                FieldMenuController::focus = inadequate_line_dialog;
                                resident_sound_play(g_sound, 3, 0, 0, 127, 64, 0);
                                break;
                            }
                            else
                            {
                                float percent;

                                if (target->kind == 3)
                                {
                                    percent = 100.0f;
                                }
                                else
                                {
                                    percent = 100.0f * ((float)target->talent / (float)target->base_talent);
                                }

                                line_quality_percentages[index] = percent;

                                for (s32 column = 0; column < 3; column++)
                                {
                                    if (assigned_inventor_option_codes[index * 3 + column])
                                    {
                                        line_inventor_states[index][column] = get_inventor_state(line_targets[index], column);
                                    }
                                }

                                unk191[index][0] = 90;
                                s32 value = checked_fol(g_menu_runtime->unk00);

                                if (value < 0)
                                {
                                    value = 0;
                                }

                                ItemCreationControlHelp* display = control_help;

                                if (display)
                                {
                                    if (display->unkd0)
                                    {
                                        LibNumberWidget* quantity = display->unkd0;
                                        quantity->numeric_value = value;
                                        quantity->needs_redraw = 1;
                                    }

                                    if (display->unkd8)
                                    {
                                        LibNumberWidget* quantity = display->unkd8;
                                        quantity->numeric_value = value;
                                        quantity->needs_redraw = 1;
                                    }
                                }
                            }
                        }
                    }
                }

                if (development_processing_enabled)
                {
                    if (--inventor_resource_countdown < 0)
                    {
                        item_creation_schedule_inventor_resource(this);
                    }

                    if (resource_window)
                    {
                        resource_motion_offset -= 0.9f;
                        resource_window->orbit_camera(resource_placement_radius, 0.34906584f, 1.5707964f, resource_motion_offset, 0.75f * resource_placement_offset);
                    }

                    s32 previous = runtime_data_update_countdown--;

                    if (previous < 0)
                    {
                        func_40B7E0(g_game_state);
                        runtime_data_update_countdown = 360;
                    }
                }
            }
        }

        if (window_group_snapshot != requested_window_group)
        {
            window_group_change_pending = 1;
            start_screen_transition(animation_owner(), 0, 0, 0x80000000, 0, 0, 0, 4.0f, 0.0f, 0.0f);
            attach_animation(animation_owner(), g_screen_overlay_depth, 10);
            update_phase = 3;
        }

        break;
    case 3:
    {
        FieldColorTransition* animation = animation_owner()->effects.transition;

        if (!animation || !(is_transition_running(animation) & 0xFF))
        {
            if (!resource_window_release_pending || !resource_window || (resource_window->is_idle() & 0xFF))
            {
                if (window_group_change_pending)
                {
                    update_phase = 4;
                }
                else
                {
                    update_phase = 2;
                }
            }
        }

        break;
    }
    case 4:
    {
        item_creation_activate_window_group(this, requested_window_group);
        window_group_change_pending = 0;
        start_screen_transition(animation_owner(), 0, 0x80000000, 0, 0, 0, 0, 4.0f, 0.0f, 0.0f);
        attach_animation(animation_owner(), g_screen_overlay_depth, 10);
        update_phase = 3;
        break;
    }
    }
}

s32 func_0036CD60(void* object)
{
    return -1;
}

/**
 * @brief Release the record selection and detach the selected-display state.
 * @param object Selection state.
 */
void func_0036CD70(ItemCreationSelectedDisplayState* object)
{
    if (object->record_selection != 0)
    {
        release_owned(object->record_selection);
    }

    if (object->unk34 != 0)
    {
        lib_release_resource_slot(g_field_runtime, static_cast<s32>(object->unk34));
    }

    lib_object_detach_owner(object);
    object->release();
    object->update_phase = 5;
}

/**
 * @brief Allocate and configure the windows for the selected display mode.
 * @return Always one.
 */
s32 ItemCreationSelectedDisplayState::init_windows()
{
    background = new (0) ItemCreationBackground;
    status_banner = new (0) ItemCreationStatusBanner;
    background->create_widgets(unk34);
    FieldMenuController::add_child(background);
    background->set_parent_window(0);
    status_banner->create_widgets(unk34);
    FieldMenuController::add_child(status_banner);
    help = status_banner;
    status_banner->set_parent_window(background);

    if (entry_mode == 0)
    {
        main_menu = new (0) ItemCreationMainMenu(this);
        workshop_name_window = new (0) WorkshopNameWindow(this);
        workshop_facilities_window = new (0) WorkshopFacilitiesWindow;
        workshop_expansion_window = new (0) WorkshopExpansionWindow;
        development_teams_window = new (0) DevelopmentTeamsWindow;
        control_help = new (0) ItemCreationControlHelp;
        available_inventor_grid = new (0) AvailableInventorGrid;
        assigned_inventor_grid = new (0) AssignedInventorGrid;
        inventor_information_window = new (0) InventorInformationWindow;
        creation_skill_window = new (0) CreationSkillWindow(this);
        invention_policy_window = new (0) InventionPolicyWindow(this);
        start_inventing_dialog = new (0) StartInventingDialog(this);
        plan_item_group_window = new (0) PlanItemGroupWindow(this);
        inventory_item_type_list = new (0) InventoryItemTypeList(this);
        development_lines_window = new (0) ItemCreationClass186770;
        item_submission_dialog = new (0) ItemSubmissionDialog;
        item_details_window = new (0) ItemDetailsWindow(this);
        development_control_panel = new (0) DevelopmentControlPanel;
        inventor_status_window = new (0) InventorStatusWindow;
        abort_development_dialog = new (0) AbortDevelopmentDialog;
        inadequate_line_dialog = new (0) InadequateLineDialog(this);
        inventor_transfer_window = new (0) InventorTransferWindow;
        source_inventor_strip = new (0) SourceInventorStrip;
        destination_inventor_strip = new (0) DestinationInventorStrip;
        main_menu->set_next_window(workshop_expansion_window);
        main_menu->create_widgets(unk34);
        FieldMenuController::add_child(main_menu);
        workshop_name_window->create_widgets(unk34);
        FieldMenuController::add_child(workshop_name_window);
        workshop_facilities_window->selection_state = this;
        workshop_facilities_window->create_widgets(unk34);
        FieldMenuController::add_child(workshop_facilities_window);
        workshop_expansion_window->unka8 = this;
        workshop_expansion_window->workshop_id = workshop_id;
        workshop_expansion_window->set_parent_window(main_menu);
        workshop_expansion_window->create_widgets(unk34);
        FieldMenuController::add_child(workshop_expansion_window);
        development_teams_window->unk120 = this;
        development_teams_window->create_widgets(unk34);
        FieldMenuController::add_child(development_teams_window);
        control_help->create_widgets(unk34);
        FieldMenuController::add_child(control_help);
        available_inventor_grid->unka8 = this;
        available_inventor_grid->set_parent_window(assigned_inventor_grid);
        available_inventor_grid->create_widgets(unk34);
        FieldMenuController::add_child(available_inventor_grid);
        assigned_inventor_grid->unka8 = this;
        assigned_inventor_grid->set_parent_window(available_inventor_grid);
        assigned_inventor_grid->unk1e8 = creation_skill_window;
        assigned_inventor_grid->unk1ec = invention_policy_window;
        assigned_inventor_grid->unk214 = start_inventing_dialog;
        assigned_inventor_grid->create_widgets(unk34);
        FieldMenuController::add_child(assigned_inventor_grid);
        inventor_information_window->selection_state = this;
        inventor_information_window->create_widgets(unk34);
        FieldMenuController::add_child(inventor_information_window);
        CreationSkillWindow* skill_window;
        InventoryItemTypeList* skill_item_types;
        skill_item_types = inventory_item_type_list;
        skill_window = creation_skill_window;
        skill_window->unke0 = plan_item_group_window;
        skill_window->unke4 = skill_item_types;
        creation_skill_window->set_parent_window(assigned_inventor_grid);
        creation_skill_window->create_widgets(unk34);
        FieldMenuController::add_child(creation_skill_window);
        InventionPolicyWindow* policy_window;
        InventoryItemTypeList* policy_item_types;
        policy_item_types = inventory_item_type_list;
        policy_window = invention_policy_window;
        policy_window->unkdc = plan_item_group_window;
        policy_window->unke0 = policy_item_types;
        invention_policy_window->set_parent_window(assigned_inventor_grid);
        invention_policy_window->create_widgets(unk34);
        FieldMenuController::add_child(invention_policy_window);
        start_inventing_dialog->set_parent_window(assigned_inventor_grid);
        start_inventing_dialog->create_widgets(unk34);
        FieldMenuController::add_child(start_inventing_dialog);
        plan_item_group_window->set_parent_window(assigned_inventor_grid);
        plan_item_group_window->unk150 = inventory_item_type_list;
        plan_item_group_window->create_widgets(unk34);
        FieldMenuController::add_child(plan_item_group_window);
        inventory_item_type_list->set_parent_window(plan_item_group_window);
        inventory_item_type_list->unk21c = plan_item_group_window;
        inventory_item_type_list->create_list_widgets(unk34);
        FieldMenuController::add_child(inventory_item_type_list);
        development_lines_window->unka8 = this;
        development_lines_window->set_parent_window(control_help);
        development_lines_window->unk110 = item_submission_dialog;
        development_lines_window->unk114 = item_details_window;
        development_lines_window->unk118 = inadequate_line_dialog;
        development_lines_window->unk1c0 = abort_development_dialog;
        development_lines_window->create_widgets(unk34);
        FieldMenuController::add_child(development_lines_window);
        item_submission_dialog->selection_state = this;
        item_submission_dialog->set_parent_window(development_lines_window);
        item_submission_dialog->set_next_window(item_details_window);
        item_submission_dialog->create_widgets(unk34);
        FieldMenuController::add_child(item_submission_dialog);
        item_details_window->unka8 = this;
        item_details_window->set_parent_window(development_lines_window);
        item_details_window->set_next_window(control_help);
        item_details_window->create_widgets(unk34);
        FieldMenuController::add_child(item_details_window);
        development_control_panel->unka8 = this;
        development_control_panel->create_widgets(unk34);
        FieldMenuController::add_child(development_control_panel);
        inventor_status_window->selection_state = this;
        inventor_status_window->create_widgets(unk34);
        FieldMenuController::add_child(inventor_status_window);
        abort_development_dialog->selection_state = this;
        abort_development_dialog->create_widgets(unk34);
        FieldMenuController::add_child(abort_development_dialog);
        inadequate_line_dialog->set_parent_window(development_lines_window);
        inadequate_line_dialog->create_widgets(unk34);
        FieldMenuController::add_child(inadequate_line_dialog);
        inventor_transfer_window->selection_state = this;
        inventor_transfer_window->set_parent_window(source_inventor_strip);
        inventor_transfer_window->set_next_window(destination_inventor_strip);
        inventor_transfer_window->create_widgets(unk34);
        FieldMenuController::add_child(inventor_transfer_window);
        source_inventor_strip->unkc4 = this;
        source_inventor_strip->unka8 = 1;
        source_inventor_strip->set_parent_window(inventor_transfer_window);
        source_inventor_strip->create_widgets(unk34);
        FieldMenuController::add_child(source_inventor_strip);
        destination_inventor_strip->unkc4 = this;
        destination_inventor_strip->unka8 = 2;
        destination_inventor_strip->set_parent_window(inventor_transfer_window);
        destination_inventor_strip->create_widgets(unk34);
        FieldMenuController::add_child(destination_inventor_strip);
        item_creation_activate_window_group(this, 0);
        focus = main_menu;
    }
    else if (entry_mode == 1)
    {
        inventor_talents_window = new (0) InventorTalentsWindow;
        workshop_inventor_strip = new (0) WorkshopInventorStrip;
        pending_inventor_summary = new (0) PendingInventorSummary;
        assign_inventor_dialog = new (0) AssignInventorDialog;
        workshop_full_dialog = new (0) WorkshopFullDialog;
        workshop_selection_window = new (0) WorkshopSelectionWindow;
        inventor_talents_window->selection_state = this;
        inventor_talents_window->create_widgets(unk34);
        FieldMenuController::add_child(inventor_talents_window);
        workshop_inventor_strip->selection_state = this;
        workshop_inventor_strip->create_widgets(unk34);
        workshop_inventor_strip->set_next_window(inventor_talents_window);
        workshop_inventor_strip->set_parent_window(workshop_selection_window);
        FieldMenuController::add_child(workshop_inventor_strip);
        pending_inventor_summary->unka8 = this;
        pending_inventor_summary->create_widgets(unk34);
        FieldMenuController::add_child(pending_inventor_summary);
        assign_inventor_dialog->unkc4 = pending_inventor_summary->unkb8;
        assign_inventor_dialog->create_widgets(unk34);
        FieldMenuController::add_child(assign_inventor_dialog);
        assign_inventor_dialog->set_visible(0);
        workshop_full_dialog->create_widgets(unk34);
        FieldMenuController::add_child(workshop_full_dialog);
        workshop_full_dialog->set_visible(0);
        workshop_selection_window->set_parent_window(assign_inventor_dialog);
        workshop_selection_window->set_next_window(workshop_inventor_strip);
        workshop_selection_window->workshop_full_dialog = workshop_full_dialog;
        workshop_selection_window->create_widgets(unk34);
        FieldMenuController::add_child(workshop_selection_window);
        assign_inventor_dialog->set_parent_window(workshop_selection_window);
        workshop_full_dialog->set_parent_window(workshop_selection_window);
        status_banner->show_help(0x32CF);
        item_creation_activate_window_group(this, 4);
        focus = workshop_selection_window;
    }

    window_setup_ready = 1;
    return 1;
}

/** Partial header of a loaded resource. */
struct ItemCreationBufferHeader
{
    u8 unk00[0x40];
    s32 resource_size;
};

/**
 * @brief Align a loaded buffer to its header.
 * @param buffer Loaded buffer.
 * @return Header at the next 128-byte boundary.
 */
static inline ItemCreationBufferHeader* buffer_header(void* buffer)
{
    return reinterpret_cast<ItemCreationBufferHeader*>((reinterpret_cast<u32>(buffer) + 0x7F) & ~0x7FU);
}

/**
 * @brief Load the completed buffer into the Field runtime and finish setup.
 * @param buffer Completed buffer, or null.
 * @return Zero without a buffer, otherwise the setup result.
 */
s32 ItemCreationSelectedDisplayState::on_resource_loaded(void* buffer)
{
    if (!buffer)
    {
        return 0;
    }

    s32 size = buffer_header(buffer)->resource_size + 0x80;
    void* previous_heap = resident_get_allocation_heap();
    void* heap = g_field_context_ref->context->resident_heap;
    void* memory = resident_heap_allocate(heap, size);

    if (memory)
    {
        resident_heap_release(memory);
        resident_exchange_allocation_heap(heap);
    }

    unk34 = lib_load_resource_slot(g_field_runtime, buffer_header(buffer));
    resident_exchange_allocation_heap(previous_heap);
    FieldRuntime* runtime = g_field_runtime;
    runtime->text_banks[0].resource_slot = unk34;
    runtime->text_banks[0].base_key = 0xC351;
    return init_windows();
}

/**
 * @brief Save workshop lines and append the selection state to the resident queue.
 */
void ItemCreationSelectedDisplayState::release()
{
    item_creation_save_workshop_lines(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Find a saved workshop.
 * @param index Workshop ID.
 * @return Record, or null outside IDs one through twelve.
 */
static inline ItemCreationWorkshopRecord* saved_workshop_record(u8 index)
{
    ItemCreationRuntimeData* records = g_game_state;

    if (workshop_id_valid(index))
    {
        return &records->workshops[index - 1];
    }

    return 0;
}

/**
 * @brief Find a saved inventor.
 * @param index Inventor ID.
 * @return Record, or null outside IDs one through thirty-eight.
 */
static inline ItemCreationInventorRecord* saved_inventor_record(u8 index)
{
    ItemCreationRuntimeData* records = g_game_state;

    if (saved_inventor_id_valid(index))
    {
        return &records->inventors[index - 1];
    }

    return 0;
}

/**
 * @brief Initialize workshop assignments and tally contracted inventors.
 * @return One on success, zero when required runtime data is missing.
 */
u8 ItemCreationSelectedDisplayState::setup()
{
    unk40 = reinterpret_cast<FieldRuntimeValues*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 4));

    if (!unk40)
    {
        return 0;
    }

    record_selection = new(0) FieldRecordSelection;

    if (!record_selection)
    {
        return 0;
    }

    if (!(select_nonzero_entries(record_selection) & 0xFF))
    {
        return 0;
    }

    if (entry_mode == 0)
    {
        workshop_id = item_creation_current_workshop_id(this);
    }

    if (entry_mode == 0)
    {
        unk12e[0] = workshop_id;
        workshop = saved_workshop_record(unk12e[0]);
        line_count = workshop->line_count;
    }

    unk1f0 = g_field_context_ref->context->sounds->music;
    item_creation_restore_workshop_assignments(this);
    item_creation_restore_workshop_skill_flags(this);
    func_00369EB0(this);

    for (s32 index = 1; index < 28; index++)
    {
        ItemCreationInventorRecord* record = saved_inventor_record(index);

        if (record && record->contract_status == 2)
        {
            contracted_inventor_tally++;
        }
    }

    return 1;
}

/** @brief Release the assigned target storage and selection-state base. */
ItemCreationSelectedDisplayState::~ItemCreationSelectedDisplayState()
{
    for (s32 index = 0; index < 3; index++)
    {
        operator delete(line_targets[index]);
        line_targets[index] = 0;
    }
}

/** @brief Initialize the selected-display windows and resource state. */
ItemCreationSelectedDisplayState::ItemCreationSelectedDisplayState()
{
    unk34 = 0;
    window_setup_ready = 0;
    resource_buffer_slots = 0;
    resource_buffer_slots = g_menu_runtime->unk20;
    unk40 = 0;
    update_phase = 0;
    entry_mode = 0;
    requested_window_group = 0;
    window_group_snapshot = 0;
    entry_mode = g_menu_runtime->unk10->unk1a;
    record_selection = 0;
    window_group_change_pending = 0;
    workshop_id = 0;
    line_count = 0;
    source_transfer_workshop_id = 0;
    destination_transfer_workshop_id = 0;
    resource_placement_offset = 130.0f;

    for (s32 index = 0; index < 9; index++)
    {
        workshop_skill_enabled[index] = 0;
    }

    for (s32 index = 0; index < 14; index++)
    {
        available_inventor_option_codes[index] = 0;
    }

    for (s32 index = 0; index < 9; index++)
    {
        assigned_inventor_option_codes[index] = 0;
    }

    for (s32 index = 0; index < 6; index++)
    {
        source_transfer_inventor_option_codes[index] = 0;
        destination_transfer_inventor_option_codes[index] = 0;
    }

    for (s32 index = 0; index < 12; index++)
    {
        workshop_facility_masks[index] = 0;
    }

    saved_second_plan_item_id = 0;
    saved_first_plan_item_id = 0;

    for (s32 index = 0; index < 3; index++)
    {
        for (s32 column = 0; column < 2; column++)
        {
            line_item_ids[index][column] = 0;
        }
    }

    background = 0;
    status_banner = 0;
    main_menu = 0;
    workshop_name_window = 0;
    workshop_facilities_window = 0;
    workshop_expansion_window = 0;
    development_teams_window = 0;
    control_help = 0;
    available_inventor_grid = 0;
    assigned_inventor_grid = 0;
    inventor_information_window = 0;
    creation_skill_window = 0;
    invention_policy_window = 0;
    start_inventing_dialog = 0;
    plan_item_group_window = 0;
    inventory_item_type_list = 0;
    development_lines_window = 0;
    item_submission_dialog = 0;
    item_details_window = 0;
    development_control_panel = 0;
    inventor_status_window = 0;
    abort_development_dialog = 0;
    inadequate_line_dialog = 0;
    inventor_transfer_window = 0;
    source_inventor_strip = 0;
    destination_inventor_strip = 0;
    workshop_selection_window = 0;
    workshop_inventor_strip = 0;
    pending_inventor_summary = 0;
    assign_inventor_dialog = 0;
    workshop_full_dialog = 0;
    inventor_talents_window = 0;
    inventor_information_grid = 0;
    swap_source_grid = 0;
    swap_destination_grid = 0;
    swap_source_slot_index = -1;
    swap_destination_slot_index = -1;
    inventor_swap_stage = 0;
    inventor_transfer_stage = 0;
    pending_transfer_source_workshop_id = 0;
    pending_transfer_source_inventor_option_code = 0;
    pending_transfer_destination_workshop_id = 0;
    pending_transfer_destination_inventor_option_code = 0;
    unk12e[0] = 0;
    facility_mask = 0;
    workshop = 0;
    unk138 = 0;

    for (s32 index = 0; index < 3; index++)
    {
        line_target_update_countdowns[index] = 0.0f;
        line_quality_percentages[index] = 0.0f;
        line_target_update_intervals[index] = 0.0f;
        unk170[index] = 0.0f;
        line_time_meter_widths[index] = 0.0f;
        line_inventor_states[index][0] = 0;
        line_inventor_states[index][1] = 0;
        line_inventor_states[index][2] = 0;
        unk191[index][0] = 1;
        unk191[index][1] = 1;
        unk191[index][2] = 1;
    }

    development_processing_enabled = 0;
    contracted_inventor_tally = 0;
    resource_window = 0;
    inventor_resource_countdown = 0;
    dialog_line_index = 0xFF;
    resource_window = 0;
    resource_window_release_pending = 0;
    pending_secondary_resource_key = 0;
    pending_resource_key = 0;
    line_stopped[0] = 0;
    line_stopped[1] = 0;
    line_stopped[2] = 0;

    for (s32 index = 0; index < 3; index++)
    {
        line_targets[index] = 0;
        line_stopped[index] = 0;
        line_skill_ids[index] = 0;
        line_plan_modes[index] = 0;
        line_fol_costs[index] = 0;
        line_target_update_results[index] = 0;
    }
}

s32 LibListObject::get_default_list_kind()
{
    return 3;
}

void LibListObject::update()
{
}

void LibListObject::render()
{
}

/**
 * @brief Update the transform components and mark the transform dirty.
 * @param value Source vector.
 */
void LibOrientedTransform::copy_translation(const LibVector4* value)
{
    transform_dirty = 1;
    copy_vector(&translation, value);
}

/**
 * @brief Update the transform components and mark the transform dirty.
 * @param value Source vector.
 */
void LibOrientedTransform::set_translation_vector(const LibVector4* value)
{
    transform_dirty = 1;
    copy_vector(&translation, value);
}

/**
 * @brief Update the transform components and mark the transform dirty.
 * @param x Component value.
 * @param y Component value.
 * @param z Component value.
 */
void LibOrientedTransform::set_translation(float x, float y, float z)
{
    transform_dirty = 1;
    translation.x = x;
    translation.y = y;
    translation.z = z;
    translation.w = 1.0f;
}

/**
 * @brief Update the transform components and mark the transform dirty.
 * @param x Component value.
 * @param y Component value.
 * @param z Component value.
 * @param w Component value.
 */
void LibOrientedTransform::set_orientation_components(float x, float y, float z, float w)
{
    transform_dirty = 1;
    orientation.x = x;
    orientation.y = y;
    orientation.z = z;
    orientation.w = w;
}

/**
 * @brief Update the transform components and mark the transform dirty.
 * @param value Source vector.
 */
void LibOrientedTransform::copy_orientation(const LibVector4* value)
{
    transform_dirty = 1;
    copy_vector(&orientation, value);
}

/**
 * @brief Update the transform components and mark the transform dirty.
 * @param value Source vector.
 */
void LibOrientedTransform::set_orientation(const LibVector4* value)
{
    transform_dirty = 1;
    copy_vector(&orientation, value);
}

/**
 * @brief Update the transform components and mark the transform dirty.
 * @param value Source vector.
 */
void LibOrientedTransform::convert_rotation(const LibVector4* value)
{
    transform_dirty = 1;
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(&orientation), &value->x);
}

/**
 * @brief Update the transform components and mark the transform dirty.
 * @param value Source vector.
 */
void LibOrientedTransform::set_rotation_vector(const LibVector4* value)
{
    transform_dirty = 1;
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(&orientation), &value->x);
}

/**
 * @brief Update the transform components and mark the transform dirty.
 * @param x Component value.
 * @param y Component value.
 * @param z Component value.
 */
void LibOrientedTransform::set_rotation(float x, float y, float z)
{
    float value[4];
    transform_dirty = 1;
    value[0] = x;
    value[1] = y;
    value[2] = z;
    value[3] = 1.0f;
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(&orientation), value);
}

/**
 * @brief Update the transform components and mark the transform dirty.
 * @param value Source vector.
 */
void LibOrientedTransform::copy_scale(const LibVector4* value)
{
    transform_dirty = 1;
    copy_vector(&scale, value);
}

/**
 * @brief Update the transform components and mark the transform dirty.
 * @param value Source vector.
 */
void LibOrientedTransform::set_scale_vector(const LibVector4* value)
{
    transform_dirty = 1;
    copy_vector(&scale, value);
}

/**
 * @brief Update the transform components and mark the transform dirty.
 * @param x Component value.
 * @param y Component value.
 * @param z Component value.
 */
void LibOrientedTransform::set_scale(float x, float y, float z)
{
    transform_dirty = 1;
    scale.x = x;
    scale.y = y;
    scale.z = z;
}

/**
 * @brief Return the default output status.
 * @param output Unused output object.
 * @return Zero.
 */
s32 LibTransformOwner::get_box_cull_center(void* output)
{
    return 0;
}

/**
 * @brief Test whether a value is negative.
 * @param value Value to test.
 * @param mode Unused mode.
 * @return One if negative, otherwise zero.
 */
s32 LibTransformOwner::set_fade_alpha(float value, float mode)
{
    s32 result = 1;

    if (!(value < 0.0f))
    {
        result = 0;
    }

    return result;
}

/**
 * @brief Return the default transform vector.
 * @return Resident vector pointer.
 */
const LibVector4* LibTransformOwner::get_bounding_sphere()
{
    return g_default_bounding_sphere;
}

/**
 * @brief Return the default transform receiver.
 * @return Null.
 */
LibTransformOwner* LibTransformOwner::clone()
{
    return 0;
}

/** @brief Run the default transform detach hook. */
void LibTransformOwner::release_clone()
{
}

void func_0036E790(void* object)
{
}

void func_0036E7A0(void* object)
{
}

float func_0036E7B0(void* object)
{
    return 0.0f;
}

/** @brief Run the default container state hook. */
void LibContainer::update_state()
{
}

/** @brief Draw in the default bucket. */
void LibCallbackTransform::set_default_draw_bucket()
{
    draw_bucket = default_draw_bucket;
}

/**
 * @brief Run the default notification hook.
 * @param value Unused argument.
 */
void LibDmaCallbacks::on_packet_notify(u32 value)
{
}

/**
 * @brief Return the default row float setting.
 * @param source Owning row collection, unused by the base implementation.
 * @return Zero.
 */
float ItemCreationClass185030::func_slot18(LibRowContainer* source)
{
    return 0.0f;
}

/** @brief Called once the position reaches the target; the base version does nothing. */
void LibMovementState::on_arrived()
{
}

/** @brief Run the window's per-frame work; the base window does nothing. */
void FieldMenuWindow::update()
{
}

/** @brief Handle left on the pad, repeating while held; the base window ignores it. */
void FieldMenuWindow::on_left_repeat()
{
}

/** @brief Handle right on the pad, repeating while held; the base window ignores it. */
void FieldMenuWindow::on_right_repeat()
{
}

/**
 * @brief Handle a press of the configured confirm button.
 * @return One to three to play that menu sound, four for the cursor sound, or zero for none; the base window
 * returns zero.
 */
u8 FieldMenuWindow::on_confirm()
{
    return 0;
}

/**
 * @brief Handle a press of the configured cancel button.
 * @return One to three to play that menu sound, four for the cursor sound, or zero for none; the base window
 * returns zero.
 */
u8 FieldMenuWindow::on_cancel()
{
    return 0;
}

/** @brief Destroy the four embedded text widgets and their row interface. */
InventorStatusRow::~InventorStatusRow()
{
}

/** @brief Destroy the popup Field window base. */
MissingMaterialsDialog::~MissingMaterialsDialog()
{
}

/**
 * @brief Destroy the popup through its Field window base.
 */
InsufficientFolDialog::~InsufficientFolDialog()
{
}

/**
 * @brief Destroy the result window through its Field base.
 */
DevelopmentCompleteDialog::~DevelopmentCompleteDialog()
{
}

/**
 * @brief Destroy the result prompt window and release its Field base.
 */
LineFailureDialog::~LineFailureDialog()
{
}

/**
 * @brief Destroy the selected item prompt window through its Field base.
 */
InventionSuccessDialog::~InventionSuccessDialog()
{
}

/** @brief Release the embedded list and destroy the Field window. */
InventoryItemTypeList::~InventoryItemTypeList()
{
}

/** @brief Destroy the selection window through its Field window base. */
WorkshopExpansionWindow::~WorkshopExpansionWindow()
{
}

/**
 * @brief Read the selected-display state flag.
 * @return Stored state flag.
 */
u8 ItemCreationSelectedDisplayState::windows_ready()
{
    return window_setup_ready;
}

/**
 * @brief Report this object's default list kind.
 * @return Always 4.
 */
s32 ItemCreationSelectedDisplayState::get_default_list_kind()
{
    return 4;
}

/**
 * @brief Store the alternate associated object.
 * @param value Object to store.
 */
void ItemCreationSelectedDisplayState::set_help_window(void* value)
{
    help = value;
}

/**
 * @brief Store the signed state byte.
 * @param value State byte to store.
 */
void ItemCreationSelectedDisplayState::set_menu_argument(s8 value)
{
    menu_argument = value;
}

/**
 * @brief Read the signed state byte.
 * @return Stored state byte.
 */
s8 ItemCreationSelectedDisplayState::get_menu_argument()
{
    return menu_argument;
}

s32 func_0036EC10(void* object)
{
    return 0;
}

s32 func_0036EC20(void* object)
{
    return 0;
}

void func_0036EC30(void* object)
{
}

s32 func_0036EC40(void* object)
{
    return 0;
}

void func_0036EC50(void* object)
{
}

void func_0036EC60(void* object)
{
}

void func_0036EC70(void* object)
{
}

s32 func_0036EC80(void* object)
{
    return 0;
}

s32 func_0036EC90(void* object)
{
    return 0;
}

s32 func_0036ECA0(void* object)
{
    return 0;
}

/** @brief Allocate the head node and initialize the list count. */
ItemCreationClass187A60::ItemCreationClass187A60()
{
    head = new (0) ItemCreationListNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

/** @brief Release the list nodes and its head node. */
ItemCreationClass187A60::~ItemCreationClass187A60()
{
    func_0036EEF0(this);

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Append a record to the list.
 * @param object List containing a valid head node.
 * @param record Record stored by the new node.
 */
void func_0036EDB0(ItemCreationCountedList* object, void* record)
{
    ItemCreationListNode* node = new (0) ItemCreationListNode;

    if (node != 0)
    {
        ItemCreationListNode* tail;
        node->value = record;
        node->next = 0;
        tail = object->head;

        while (tail->next)
        {
            tail = tail->next;
        }

        tail->next = node;
        object->count++;
    }
}

/**
 * @brief Insert a record pointer after a node, or append it when no node is supplied.
 * @param object List containing a valid head node.
 * @param after Node to insert after, or null to append.
 * @param record Pointer to the record pointer stored by the new node.
 */
void func_0036EE40(ItemCreationCountedList* object, ItemCreationListNode* after, void* const* record)
{
    ItemCreationListNode* node = new (0) ItemCreationListNode;
    node->value = *record;

    if (after != 0)
    {
        node->next = after->next;
        after->next = node;
    }
    else
    {
        ItemCreationListNode* tail = object->head;

        while (tail->next)
        {
            tail = tail->next;
        }

        tail->next = node;
        node->next = 0;
    }

    object->count++;
}

/**
 * @brief Release the nodes after the list head node and clear the count.
 * @param object Counted list whose linked nodes are owned allocations.
 */
void func_0036EEF0(ItemCreationCountedList* object)
{
    ItemCreationListNode* node = object->head->next;

    if (node == 0)
    {
        return;
    }

    while (node != 0)
    {
        ItemCreationListNode* next = node->next;
        delete node;
        node = next;
    }

    object->head->next = 0;
    object->count = 0;
}

/**
 * @brief Find the data node at a list index.
 * @param object List containing a valid head node.
 * @param index Data-node index; nonpositive values select the first node.
 * @return Selected node, or null when the list ends first.
 */
ItemCreationListNode* func_0036EF70(ItemCreationCountedList* object, s32 index)
{
    ItemCreationListNode* node = object->head->next;

    for (s32 current = 0; current < index; current++)
    {
        if (node == 0)
        {
            return 0;
        }

        node = node->next;
    }

    return node;
}

/**
 * @brief Append a value to the list with a head node.
 * @param object List containing a valid head node.
 * @param value Value stored by the new node.
 */
void func_0036EFB0(ItemCreationCountedList* object, void* value)
{
    ItemCreationListNode* node = new (0) ItemCreationListNode;

    if (node != 0)
    {
        ItemCreationListNode* tail;
        node->value = value;
        node->next = 0;
        tail = object->head;

        while (tail->next)
        {
            tail = tail->next;
        }

        tail->next = node;
        object->count++;
    }
}

/**
 * @brief Append a value to the list with a head node.
 * @param object List containing a valid head node.
 * @param value Value stored by the new node.
 */
void func_0036F040(ItemCreationCountedList* object, void* value)
{
    ItemCreationListNode* node = new (0) ItemCreationListNode;

    if (node != 0)
    {
        ItemCreationListNode* tail;
        node->value = value;
        node->next = 0;
        tail = object->head;

        while (tail->next)
        {
            tail = tail->next;
        }

        tail->next = node;
        object->count++;
    }
}

/**
 * @brief Append a value to the list with a head node.
 * @param object List containing a valid head node.
 * @param value Value stored by the new node.
 */
void func_0036F0D0(ItemCreationCountedList* object, void* value)
{
    ItemCreationListNode* node = new (0) ItemCreationListNode;

    if (node != 0)
    {
        ItemCreationListNode* tail;
        node->value = value;
        node->next = 0;
        tail = object->head;

        while (tail->next)
        {
            tail = tail->next;
        }

        tail->next = node;
        object->count++;
    }
}

/**
 * @brief Find the data node at a list index.
 * @param object List containing a valid head node.
 * @param index Data-node index; nonpositive values select the first node.
 * @return Selected node, or null when the list ends first.
 */
ItemCreationListNode* func_0036F160(ItemCreationCountedList* object, s32 index)
{
    ItemCreationListNode* node = object->head->next;

    for (s32 current = 0; current < index; current++)
    {
        if (node == 0)
        {
            return 0;
        }

        node = node->next;
    }

    return node;
}

/**
 * @brief Append a value to the list with a head node.
 * @param object List containing a valid head node.
 * @param value Value stored by the new node.
 */
void func_0036F1A0(ItemCreationCountedList* object, void* value)
{
    ItemCreationListNode* node = new (0) ItemCreationListNode;

    if (node != 0)
    {
        ItemCreationListNode* tail;
        node->value = value;
        node->next = 0;
        tail = object->head;

        while (tail->next)
        {
            tail = tail->next;
        }

        tail->next = node;
        object->count++;
    }
}

/**
 * @brief Find the data node at a list index.
 * @param object List containing a valid head node.
 * @param index Data-node index; nonpositive values select the first node.
 * @return Selected node, or null when the list ends first.
 */
ItemCreationListNode* func_0036F230(FieldCountedList* object, s32 index)
{
    ItemCreationListNode* node = object->head->next;

    for (s32 current = 0; current < index; current++)
    {
        if (node == 0)
        {
            return 0;
        }

        node = node->next;
    }

    return node;
}

/**
 * @brief Append a value to the list with a head node.
 * @param object List containing a valid head node.
 * @param value Value stored by the new node.
 */
void func_0036F270(ItemCreationCountedList* object, void* value)
{
    ItemCreationListNode* node = new (0) ItemCreationListNode;

    if (node != 0)
    {
        ItemCreationListNode* tail;
        node->value = value;
        node->next = 0;
        tail = object->head;

        while (tail->next)
        {
            tail = tail->next;
        }

        tail->next = node;
        object->count++;
    }
}
