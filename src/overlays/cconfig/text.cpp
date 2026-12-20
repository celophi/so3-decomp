#include "overlays/cconfig/config_controller.h"
#include "include_asm.h"
#include "overlays/cconfig/text.h"
#include "main/resident_data.h"

#include "overlays/lib/field_runtime.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/text_widget.h"
#include "overlays/lib/moving_widget.h"
#include "overlays/lib/system_settings.h"
#include "overlays/lib/list_indicator_inlines.h"
#include "overlays/lib/selection_box_inlines.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "overlays/1067-00/input_state.h"
#include "overlays/1067-00/resource_widgets.h"

/** Partial configuration callback receiver with its resource slot at offset 0x34. */
struct ConfigControlReceiver : public FieldMenuController
{
    s32 resource;
};

/** Resource descriptor containing its signed allocation size. */
struct ConfigAlignedResource
{
    u8 unk00[0x40];
    s32 size;
};

/** Runtime callback directory exposing the active Field callback receiver. */
struct ConfigRuntimeCallbacks
{
    u8 unk00[0x14];
    ConfigController* unk14;
};
/**
 * @brief Process the supplied window when it is present.
 * @param callbacks Runtime callback directory.
 * @param object Window to process.
 */

/** Partial settings storage containing the protected option flags and checksums. */
struct ConfigSettings
{
    u16 bindings[8];
    LibWidgetColors4C5590 window_colors;
    u8 unk20[4];
    u8 unk24_low : 2;
    u8 unk24 : 2;
    u8 unk24_bit4 : 1;
    u8 unk24_bit5 : 1;
    u8 unk24_bit6 : 1;
    u8 unk24_bit7 : 1;
    u8 unk25_low : 1;
    u8 unk25_bit1 : 1;
    u8 unk25_mode : 2;
    u8 unk25_mid : 2;
    u8 flag : 1;
    u8 high : 1;
    u8 unk26;
    u8 mode;
    u8 enabled;
    u8 unk29[0x7B];
    u16 checksum;
    u16 key;
    u8 unka8[0xE4];
    u8 widescreen;
    u8 unk18d;
    u8 unk18e;
    u8 unk18f[0x11];
    u8 extra;
    u8 unk1a1[3];
    u16 extra_checksum;
    u16 extra_key;
};

/** Partial menu control state read when leaving the menu. */
struct ConfigMenuRuntime
{
    u8 unk00[0x2D];
    u8 unk2d;
    u8 unk2e[0x22];
    LibCamera* camera;
};

struct ConfigRuntime
{
    ConfigSettings* settings;
    u8 unk04[8];
    ConfigMenuRuntime* runtime;
    ConfigRuntimeCallbacks* unk10;
    u8 unk14[0xC];
    FieldBufferSlots* resources;
};

/** Configuration preview window, its resource widgets, and saved display flag. */
struct ConfigPreviewWindow : public FieldMenuWindow
{
    /**
     * @brief Create the window displays.
     * @param associated Full resource source word.
     * @return Creation result.
     */
    virtual s32 create_widgets(u32 associated);

    /** @brief Destroy the window base. */
    virtual ~ConfigPreviewWindow();

    /** @brief Clear the resource widgets. */
    ConfigPreviewWindow()
    {
        resources[0] = 0;
        resources[1] = 0;
        resources[2] = 0;
        display = 0;
    }

    ItemCreationOptionResourceDisplay* resources[3];
    ItemCreationOptionResourceDisplay* display;
};
struct ConfigPreviewSection
{
    u8 unk00[0x18C];
    u8 flag;
};

/** Partial configuration text window with its message state and bounds. */
struct ConfigMessageWindow : public FieldMenuWindow
{
    /**
     * @brief Create the window displays.
     * @param associated Full resource source word.
     * @return Creation result.
     */
    virtual s32 create_widgets(u32 associated);

    /** @brief Destroy the window base. */
    virtual ~ConfigMessageWindow();

    /** @brief Clear the message state. */
    ConfigMessageWindow()
    {
        source = 0;
        text = 0;
        initial_pause_frames = 0;
        scroll_phase = 0;
        label_width = 0;
        initial_text_x = 0;
        clip_x = 0;
        clip_width = 0;
        key = 0;
        extent = 0;
        active = 0;
        unkcd = 0;
    }

    s32 source;
    LibTextWidget* text;
    s16 initial_pause_frames;
    u8 scroll_phase;
    u8 unkb3;
    float label_width;
    float initial_text_x;
    float clip_x;
    float clip_width;
    s32 key;
    float extent;
    u8 active;
    u8 unkcd;
};

/** Partial configuration window containing its panel widget. */
struct ConfigFrameWindow : public FieldMenuWindow
{
    /**
     * @brief Create the window displays.
     * @param associated Full resource source word.
     * @return Creation result.
     */
    virtual s32 create_widgets(u32 associated);

    /** @brief Destroy the window base. */
    virtual ~ConfigFrameWindow();

    /** @brief Construct the window base. */
    ConfigFrameWindow()
    {
    }

    LibPanel* frame;
};

/** Partial configuration selector window with a signed grid selection. */
struct ConfigGridWindow : public FieldMenuWindow
{
    /**
     * @brief Update the row highlights.
     * @param selected Selected row index.
     */
    virtual void create_widgets(s16 selected);

    /** @brief Destroy the window base. */
    virtual ~ConfigGridWindow();

    /** @brief Clear the grid and mark no row selected. */
    ConfigGridWindow()
    {
        grid = 0;
        selected = -1;
    }

    s16 selected;
    u8 unkaa[2];
    FieldGridSelector* grid;
};

/** Partial binding selector with its grid, four codes, and associated entries. */
struct ConfigBindingWindow : public FieldMenuWindow
{
    /**
     * @brief Create the window displays.
     * @param associated Full resource source word.
     * @return Creation result.
     */
    virtual s32 create_widgets(u32 associated);

    /** @brief Destroy the window base. */
    virtual ~ConfigBindingWindow();

    /** @brief Clear the bindings and entries and set the default row spacing and label position. */
    ConfigBindingWindow()
    {
        source = 0;
        grid = 0;
        dirty = 0;

        for (s32 i = 0; i < 4; i++)
        {
            values[i] = 0;
            entries[i] = 0;
        }

        spacing = 32.0f;
        x = 24.0f;
    }

    u32 source;
    FieldGridSelector* grid;
    u8 unkb0[2];
    u16 values[4];
    u8 unkba[2];
    LibTextWidget* entries[4];
    u8 dirty;
    u8 unkcd[3];
    float spacing;
    float x;
};

/** Window-color editor for one corner: red, green, and blue values with a preview panel. */
struct ConfigColorWindow : public FieldMenuWindow
{
    /**
     * @brief Create the component rows, value widgets, grid, and preview panel.
     * @param associated Full resource source word.
     * @param x Horizontal window position.
     * @param y Vertical window position.
     * @return One after creation, or zero when a display or the grid is absent.
     */
    virtual s32 create_widgets(u32 associated, float x, float y);

    /** @brief Destroy the window base. */
    virtual ~ConfigColorWindow();

    /** @brief Clear the color values, corner, and displays. */
    ConfigColorWindow()
    {
        red = green = blue = 0;
        corner = -1;
        selection = 0;
        preview = 0;
        saved_red = 0;
        saved_green = 0;
        saved_blue = 0;
        preview_colors.values[0] = 0;
        preview_colors.values[1] = 0;
        preview_colors.values[2] = 0;
        preview_colors.values[3] = 0;
    }

    u8 red;
    u8 green;
    u8 blue;
    u8 saved_red;
    u8 saved_green;
    u8 saved_blue;
    s16 corner;
    LibWidgetColors4C5590* colors;
    FieldGridSelector* selection;
    LibPanel* preview;
    LibWidgetColors4C5590 preview_colors;
};

/** Window-color corner selector: a two-by-two grid whose entries open the color editor. */
struct ConfigCornerWindow : public FieldMenuWindow
{
    /**
     * @brief Create the window displays.
     * @param associated Full resource source word.
     * @return Creation result.
     */
    virtual s32 create_widgets(u32 associated);

    /** @brief Destroy the window base. */
    virtual ~ConfigCornerWindow();

    /** @brief Clear the displays, the selection, and the window geometry. */
    ConfigCornerWindow()
    {
        grid = 0;
        frame = 0;
        selected = -1;
        x = 0;
        y = 0;
        width = 0;
        height = 0;
    }

    LibPanel* frame;
    FieldGridSelector* grid;
    s16 selected;
    u8 unkb2[2];
    float x;
    float y;
    float width;
    float height;
};

typedef struct
{
    u8 pad_00[4];
    u32 field_04;
    u8 field_08;
    u8 pad_09;
    u16 field_0a;
    u8 field_0c;
    u8 field_0d;
    u8 pad_0e[2];
    u32 field_10;
    u8 pad_14[0xC];
    u32 field_20;
    u8 pad_24[0x74];
    u32 field_98;
    u32 field_9c;
} ConfigObjectFields;

typedef struct
{
    u8 pad_00[0x24];
    u32 field_24;
} ConfigValue24;

typedef struct
{
    u8 pad_00[0x34];
    u32 field_34;
} ConfigValue34;

typedef struct
{
    u8 pad_00[0x24];
    u32 field_24;
    s8 field_28;
    u8 pad_29[0xF];
    u8 field_38;
} ConfigInputFields;

typedef struct
{
    u8 pad_00[0xAE];
    u8 flag_ae;
    u8 pad_af[0x31];
    float value_e0;
} ConfigDisplay;

typedef struct
{
    u8 pad_00[0xAC];
    ConfigDisplay* display;
} ConfigDisplayOwner;

typedef struct
{
    u8 pad_00[0x3C];
    u8 active;
    u8 pad_3d[0x57];
    u32 color;
} ConfigIcon;

typedef struct ConfigIconNode
{
    ConfigIcon* icon;
    struct ConfigIconNode* next;
} ConfigIconNode;

typedef struct
{
    u8 pad_00[4];
    ConfigIconNode* next;
} ConfigIconList;

typedef struct
{
    u8 pad_00[0x2C];
    ConfigIconList* list;
} ConfigIconOwner;

extern ConfigRuntime* g_menu_runtime;

/** Four-corner gradient for the corner selector's background panel. */
extern LibWidgetColors4C5590 g_config_corner_panel_colors;

extern LibCameraContext* g_display;

void func_2642D0(void* object);

/**
 * @brief Read the extra-row flag when its protected bytes pass the checksum.
 * @param settings Configuration settings.
 * @return Extra-row flag, or zero when the checksum fails.
 */
static inline u8 config_extra(ConfigSettings* settings)
{
    u8* data = &settings->extra;

    if (settings->extra_checksum != lib_compute_checksum(settings->extra_key, data,
        reinterpret_cast<u8*>(&settings->extra_checksum) - data))
    {
        return 0;
    }

    return settings->extra;
}

/**
 * @brief Read the mode when its protected bytes pass the checksum.
 * @param settings Configuration settings.
 * @return Mode byte, or zero when the checksum fails.
 */
static inline u8 config_mode(ConfigSettings* settings)
{
    if (settings->checksum != lib_compute_checksum(settings->key, &settings->unk26,
        reinterpret_cast<u8*>(&settings->checksum) - &settings->unk26))
    {
        return 0;
    }

    return settings->mode;
}

/**
 * @brief Read the enabled flag when its protected bytes pass the checksum.
 * @param settings Configuration settings.
 * @return Enabled flag, or zero when the checksum fails.
 */
static inline u8 config_enabled(ConfigSettings* settings)
{
    if (settings->checksum != lib_compute_checksum(settings->key, &settings->unk26,
        reinterpret_cast<u8*>(&settings->checksum) - &settings->unk26))
    {
        return 0;
    }

    return settings->enabled;
}

/**
 * @brief Read the feature bit as an unsigned byte flag.
 * @param settings Configuration settings.
 * @return Feature bit as zero or one.
 */
static inline u8 config_flag(ConfigSettings* settings)
{
    u32 flag = settings->flag;
    return flag;
}

/**
 * @brief Set the protected mode and regenerate its key and checksum when the stored checksum is valid.
 * @param settings Configuration settings.
 * @param mode New mode byte.
 */
static inline void config_set_mode(ConfigSettings* settings, u8 mode)
{
    s32 length = reinterpret_cast<u8*>(&settings->checksum) - &settings->unk26;

    if (settings->checksum == lib_compute_checksum(settings->key, &settings->unk26, length))
    {
        settings->mode = mode;
        settings->key = resident_next_random_word();
        settings->checksum = lib_compute_checksum(settings->key, &settings->unk26, length);
    }
}

/**
 * @brief Read bit six of settings byte 0x24 as an unsigned byte flag.
 * @param settings Configuration settings.
 * @return Stored bit as zero or one.
 */
static inline u8 config_bit6(ConfigSettings* settings)
{
    u32 flag = settings->unk24_bit6;
    return flag;
}

/**
 * @brief Read the two-bit setting used by option row one.
 * @param settings Configuration settings.
 * @return Stored mode.
 */
static inline u8 config_four_mode(ConfigSettings* settings)
{
    u32 value = settings->unk25_mode;
    return value;
}

/** @brief Initialize a resource widget. */
static inline void initialize_preview_resource(ItemCreationOptionResourceDisplay* display, FieldResourceRecord* record, float x, float y)
{
    init_image_display(display, x, y, record);
}

/** @brief Set an option icon's packed color and mark it active. */
static inline void set_option_color(ConfigIcon* object, u32 color)
{
    object->color = color;
    object->active = 1;
}

/**
 * @brief Align a resource buffer to its 128-byte payload boundary.
 * @param buffer Resource buffer.
 * @return Aligned resource descriptor.
 */
static inline ConfigAlignedResource* aligned_config_resource(void* buffer)
{
    return reinterpret_cast<ConfigAlignedResource*>((reinterpret_cast<u32>(buffer) + 0x7F) & ~0x7F);
}

/** @brief Set the preview drawing origin and mark its state dirty. */
static inline void set_preview_origin(ItemCreationOptionResourceDisplay* display, float x, float y)
{
    display->animation.pivot_x = x;
    display->animation.pivot_y = y;
    display->needs_redraw = 1;
}

/**
 * @brief Set the widget rectangle position and mark its state dirty.
 * @param display Widget to update.
 * @param x Horizontal position.
 * @param y Vertical position.
 */
static inline void set_widget_position(LibWidget* display, float x, float y)
{
    display->rect.x = x;
    display->rect.y = y;
    display->needs_redraw = 1;
}

/** @brief Set the preview drawing scale and mark its state dirty. */
static inline void set_preview_scale(ItemCreationOptionResourceDisplay* display, float x, float y)
{
    display->animation.scale_x = x;
    display->animation.scale_y = y;
    display->needs_redraw = 1;
}

/**
 * @brief Report whether the color selector is inactive.
 * @param selection Color selector whose activity byte is tested.
 * @return One when inactive, or zero when active.
 */
static inline u8 config_selection_inactive(const FieldGridSelector* selection)
{
    return !selection->arrived;
}

/**
 * @brief Pack red, green, and blue bytes into a panel color word with a zero top byte.
 * @param red Red component.
 * @param green Green component.
 * @param blue Blue component.
 * @return Packed color.
 */
static inline u32 pack_color(u8 red, u8 green, u8 blue)
{
    return static_cast<u64>(red) | (static_cast<u64>(green) << 8) | (static_cast<u64>(blue) << 16);
}

/**
 * @brief Compute the 4:3 projection aspect for the current viewport, as the camera does at start-up.
 * @return Aspect value stored in the camera.
 */
static inline float viewport_aspect()
{
    return (4.0f / 3.0f) * ((15.0f / 14.0f) * g_display->display_area.height) / g_display->display_area.width;
}

/**
 * @brief Set a widget's rectangle and mark it for redraw.
 * @param object Widget to update.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param width Rectangle width.
 * @param height Rectangle height.
 */
static inline void set_widget_rectangle(LibWidget* object, float x, float y, float width, float height)
{
    object->rect.x = x;
    object->rect.y = y;
    object->rect.width = width;
    object->rect.height = height;
    object->needs_redraw = 1;
}

/**
 * @brief Add a horizontal offset to a display origin.
 * @param origin Display origin.
 * @param offset Horizontal offset.
 * @return Shifted horizontal coordinate.
 */
static inline float shifted_position(const float& origin, float offset)
{
    return origin + offset;
}

/**
 * @brief Show a color component on its number widget.
 * @param display Number widget.
 * @param value Component value.
 */
static inline void set_component_value(LibNumberWidget* display, u32 value)
{
    display->numeric_value = value;
    display->needs_redraw = 1;
}

/**
 * @brief Set the resource display level and mark its drawing state dirty.
 * @param display Resource display widget.
 * @param level Drawing level.
 */
static inline void set_resource_level(ItemCreationOptionResourceDisplay* display, float level)
{
    display->draw_alpha = level;
    display->needs_redraw = 1;
}

/**
 * @brief Read the two-bit setting used by option row four.
 * @param settings Configuration settings.
 * @return Stored mode.
 */
static inline u8 config_pair_mode(ConfigSettings* settings)
{
    u32 value = settings->unk24;
    return value;
}

/**
 * @brief Resolve the message key for option row four.
 * @param settings Configuration settings.
 * @return Message key for the active choice.
 */
static inline s32 config_pair_key(ConfigSettings* settings)
{
    if (config_pair_mode(settings) == 0)
    {
        return 0x1fae;
    }

    return 0x1faf;
}

/**
 * @brief Report whether the four face buttons keep their default assignments.
 * @param settings Configuration settings.
 * @return True when cross and circle are still assigned to the first two functions.
 */
static inline bool default_face_buttons(ConfigSettings* settings)
{
    bool result = true;

    if (!(settings->bindings[0] & 0x4000) || !(settings->bindings[1] & 0x2000))
    {
        result = false;
    }

    return result;
}

/**
 * @brief Resolve the message key for the voice and subtitle row.
 * @param settings Configuration settings.
 * @return Message key, or -1 for an unknown mode.
 */
static inline s32 voice_mode_key(ConfigSettings* settings)
{
    s32 key = -1;

    switch (config_four_mode(settings))
    {
    case 0:
        key = 0x1fa6;
        break;
    case 2:
        key = 0x1fa7;
        break;
    case 1:
        key = 0x1fa8;
        break;
    case 3:
        key = 0x1fa9;
        break;
    }

    return key;
}

/**
 * @brief Resolve the message key for the battle camera row.
 * @param settings Configuration settings.
 * @return Message key, or -1 for an unknown mode.
 */
static inline s32 battle_camera_key(ConfigSettings* settings)
{
    s32 key = -1;

    switch (settings->unk24_low)
    {
    case 0:
        key = 0x1fac;
        break;
    case 1:
        key = 0x1fad;
        break;
    }

    return key;
}

/**
 * @brief Resolve the message key for the audio output row.
 * @param settings Configuration settings.
 * @return Message key, or zero for an unknown mode.
 */
static inline s32 audio_mode_key(ConfigSettings* settings)
{
    s32 key = 0;

    switch (settings->unk18e)
    {
    case 0:
        key = 0x1fb6;
        break;
    case 1:
        key = 0x1fb7;
        break;
    case 2:
        key = 0x1fb8;
        break;
    case 3:
        key = 0x1fb9;
        break;
    }

    return key;
}

/**
 * @brief Resolve the message key for the Battle Trophy row and record whether the row is available.
 * @param object Configuration options window.
 * @return Message key, or zero when the feature is locked or its settings fail the checksum.
 */
static inline s32 battle_trophy_key(ConfigOptions* object)
{
    ConfigSettings* settings = g_menu_runtime->settings;

    if (config_flag(settings) == 0 || config_enabled(settings) == 0)
    {
        object->unk101 = 0;
        return 0;
    }

    object->unk101 = 1;
    return g_menu_runtime->settings->unk18d ? 0x1fc1 : 0x1fc2;
}

/**
 * @brief Resolve the message key for the battle mode row.
 * @param settings Configuration settings.
 * @return Message key, or zero when the protected extra settings fail their checksum.
 */
static inline s32 battle_mode_key(ConfigSettings* settings)
{
    if (config_extra(settings) == 0)
    {
        return 0;
    }

    return config_mode(g_menu_runtime->settings) == 1 ? 0x1fc5 : 0x1fc6;
}

void func_00348400(void* object, u8 value)
{
    ((ConfigObjectFields*)object)->field_0c = value;
}

u8 func_00348410(void* object)
{
    return ((ConfigObjectFields*)object)->field_0c;
}

void func_00348420(void* object, u8 value)
{
    ((ConfigObjectFields*)object)->field_08 = value;
}

u8 func_00348430(void* object)
{
    return ((ConfigObjectFields*)object)->field_08;
}

void func_00348440(void* object, u16 value)
{
    ((ConfigObjectFields*)object)->field_0a = value;
}

u16 func_00348450(void* object)
{
    return ((ConfigObjectFields*)object)->field_0a;
}

void func_00348480(void* object, u32 value)
{
    ((ConfigObjectFields*)object)->field_9c = value;
}

u32 func_00348490(void* object)
{
    return ((ConfigObjectFields*)object)->field_9c;
}

void func_003484A0(void* object, u32 value)
{
    ((ConfigObjectFields*)object)->field_04 = value;
}

u32 func_003484B0(void* object)
{
    return ((ConfigObjectFields*)object)->field_04;
}

u32 func_003484C0(void* object)
{
    return ((ConfigObjectFields*)object)->field_10;
}

void func_003484D0(void* object)
{
}

void func_003484E0(void* object)
{
}

void func_003484F0(void* object)
{
}

void func_00348500(void* object)
{
}

void func_00348510(void* object)
{
}

void func_00348520(void* object)
{
}

void func_00348530(void* object)
{
}

void func_00348540(void* object)
{
}

void func_00348550(void* object)
{
}

void func_00348560(void* object)
{
}

void func_00348570(void* object)
{
}

void func_00348580(void* object)
{
}

void func_00348590(void* object)
{
}

void func_003485A0(void* object)
{
}

void func_003485B0(void* object)
{
}

void func_003485C0(void* object)
{
}

void func_003485D0(void* object)
{
}

void func_003485E0(void* object)
{
}

s32 func_003485F0(void* object)
{
    return 0;
}

s32 func_00348600(void* object)
{
    return 0;
}

s32 func_00348610(void* object)
{
    return 0;
}

s32 func_00348620(void* object)
{
    return 0;
}

s32 func_00348630(void* object)
{
    return 0;
}

s32 func_00348640(void* object)
{
    return 0;
}

s32 func_00348650(void* object)
{
    return 0;
}

s32 func_00348660(void* object)
{
    return 0;
}

s32 func_00348670(void* object)
{
    return 0;
}

s32 func_00348680(void* object)
{
    return 0;
}

void func_00348690(void* object)
{
}

void func_003486A0(void* object)
{
}

u8 func_003486B0(void* object)
{
    return ((ConfigObjectFields*)object)->field_0d;
}

void func_003486C0(void* object, u8 value)
{
    ((ConfigObjectFields*)object)->field_0d = value;
}

void func_003486D0(void* object)
{
}

void func_003486E0(void* object, s16 selected)
{
    s32 index = 0;
    ConfigIconNode* node = ((ConfigIconOwner*)object)->list->next;

    if (node != 0)
    {
        do
        {
            ConfigIcon* icon = node->icon;

            if (index == selected)
            {
                icon->color = 0x288080;
                icon->active = 1;
            }
            else
            {
                icon->color = 0x808080;
                icon->active = 1;
            }

            node = node->next;
            index++;
        } while (node != 0);
    }
}

void func_00348750(ConfigGridWindow* object)
{
    if (g_menu_runtime->unk10->unk14->get_focus_window() == object)
        object->create_widgets(object->grid->selected);
}

u32 func_003487B0(void* object)
{
    return ((ConfigObjectFields*)object)->field_20;
}

void func_003487C0(ConfigGridWindow* object)
{
    if (static_cast<s16>(object->grid->process_direction(1)) == 1)
    {
        return;
    }
}

void func_00348800(ConfigGridWindow* object)
{
    if (static_cast<s16>(object->grid->process_direction(0)) == 1)
    {
        return;
    }
}

s32 func_00348840(FieldMenuWindow* object)
{
    object->FieldMenuWindow::set_lists_visible(0, 0x7F);
    FieldMenuController* state = g_menu_runtime->unk10->unk14;
    state->set_focus_window(object->get_parent_window());
    field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), object);
    return 2;
}

void func_003488C0(void* object, u32 value)
{
    ((ConfigObjectFields*)object)->field_20 = value;
}

s32 func_003488D0(ConfigGridWindow* object)
{
    u8 handled = 0;
    object->selected = object->grid->selected;

    if (object->selected == 0)
    {
        object->set_state(0xFF, 0x80);
    }
    else
    {
        handled = object->on_cancel();
    }

    return handled == 0 ? 1 : 2;
}

s32 func_00348950(ConfigGridWindow* object, u32 associated, float x, float y, s32 code)
{
    object->FieldMenuWindow::create_container(associated, x, y, code);
    LibPanel* panel = new (0) LibPanel;

    if (panel == 0)
    {
        return 0;
    }

    lib_panel_init_rectangle(panel, 1, 0.0f, 0.0f, 316.0f, 160.0f, 88.0f);
    lib_container_attach_widget(object->window_container, panel);
    func_00352CD0(reinterpret_cast<ConfigListOwner*>(&object->panels), panel);
    LibTextWidget* yes = new (0) LibTextWidget;
    LibTextWidget* no = new (0) LibTextWidget;
    LibTextWidget* prompt = new (0) LibTextWidget;

    if (yes == 0 || no == 0 || prompt == 0)
    {
        return 0;
    }

    lib_text_init_resource_rectangle(yes, associated, 0x7E8, 0, 124.0f, 84.0f, 0.0f, 0.0f);
    lib_text_init_resource_rectangle(no, associated, 0x7E9, 0, 124.0f, 120.0f, 0.0f, 0.0f);
    lib_text_init_resource_rectangle(prompt, associated, 0x1FE4, 0, 24.0f, 16.0f, 0.0f, 0.0f);
    lib_container_attach_widget(object->window_container, yes);
    lib_container_attach_widget(object->window_container, no);
    lib_container_attach_widget(object->window_container, prompt);
    func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->texts), yes);
    func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->texts), no);
    func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->texts), prompt);
    object->grid = new (0) FieldGridSelector;

    if (object->grid == 0)
    {
        return 0;
    }

    object->grid->set_grid_dimensions(1, 2);
    object->grid->set_grid_spacing(0.0f, 36.0f);
    object->grid->layout = 0;
    object->grid->position_grid(1, 124.0f + x, 16.0f + (84.0f + y));
    func_00352600(reinterpret_cast<ConfigListOwner*>(&object->grids), object->grid);
    return 1;
}

ConfigGridWindow::~ConfigGridWindow()
{
}

void func_00348D20(ConfigColorWindow* object)
{
    if (g_menu_runtime->unk10->unk14->get_focus_window() == object && object->corner != -1)
    {
        set_component_value(static_cast<LibNumberWidget*>(func_003529B0(reinterpret_cast<ConfigListOwner*>(&object->numbers), 0)->value), object->red);
        set_component_value(static_cast<LibNumberWidget*>(func_003529B0(reinterpret_cast<ConfigListOwner*>(&object->numbers), 1)->value), object->green);
        set_component_value(static_cast<LibNumberWidget*>(func_003529B0(reinterpret_cast<ConfigListOwner*>(&object->numbers), 2)->value), object->blue);
        lib_panel_set_colors(object->preview, &object->preview_colors);
        ConfigCornerWindow* corners = static_cast<ConfigCornerWindow*>(object->get_parent_window());
        s16 corner = object->corner;
        u32 color = object->preview_colors.values[0];

        if (corner >= 0 && corner < 4)
        {
            LibWidgetColors4C5590 colors;
            s32 i;
            LibWidgetColors4C5590* window_colors = &g_menu_runtime->settings->window_colors;

            for (i = 0; i < 4; i++)
            {
                colors.values[i] = 0;

                if (i == corner)
                {
                    colors.values[i] = color;
                }
                else
                {
                    colors.values[i] = window_colors->values[i];
                }
            }

            lib_panel_set_colors(corners->frame, &colors);
        }
    }
}

void func_00348E60(ConfigColorWindow* object, s16 index, s32 delta)
{
    switch (index)
    {
    case 0:
        object->red += delta;

        if (object->red < 0)
        {
            object->red = 0;
        }

        if (object->red > 255)
        {
            object->red = 255;
        }

        break;
    case 1:
        object->green += delta;

        if (object->green < 0)
        {
            object->green = 0;
        }

        if (object->green > 255)
        {
            object->green = 255;
        }

        break;
    case 2:
        object->blue += delta;

        if (object->blue < 0)
        {
            object->blue = 0;
        }

        if (object->blue > 255)
        {
            object->blue = 255;
        }

        break;
    }

    object->preview_colors.values[0] = pack_color(object->red, object->green, object->blue);
    object->preview_colors.values[1] = pack_color(object->red, object->green, object->blue);
    object->preview_colors.values[2] = pack_color(object->red, object->green, object->blue);
    object->preview_colors.values[3] = pack_color(object->red, object->green, object->blue);
}

void func_00348FE0(ConfigColorWindow* object)
{
    if (config_selection_inactive(object->selection) != 1)
    {
        func_00348E60(object, object->selection->selected, 5);
    }
}

void func_00349030(ConfigColorWindow* object)
{
    if (config_selection_inactive(object->selection) != 1)
    {
        func_00348E60(object, object->selection->selected, 1);
    }
}

void func_00349070(ConfigColorWindow* object)
{
    if (config_selection_inactive(object->selection) != 1)
    {
        func_00348E60(object, object->selection->selected, -5);
    }
}

void func_003490C0(ConfigColorWindow* object)
{
    if (config_selection_inactive(object->selection) != 1)
    {
        func_00348E60(object, object->selection->selected, -1);
    }
}

void func_00349110(ConfigColorWindow* object)
{
    if (static_cast<s16>(object->selection->process_direction(1)) == 1)
    {
        return;
    }
}

void func_00349150(ConfigColorWindow* object)
{
    if (static_cast<s16>(object->selection->process_direction(0)) == 1)
    {
        return;
    }
}

s32 func_00349190(FieldMenuWindow* object)
{
    object->FieldMenuWindow::set_lists_visible(0, 0x7F);
    FieldMenuController* state = g_menu_runtime->unk10->unk14;
    state->set_focus_window(object->get_parent_window());
    field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), object);
    static_cast<FieldMenuWindow*>(object->get_parent_window())->on_focus_returned();
    return 2;
}

u8 func_00349230(ConfigColorWindow* object)
{
    LibWidgetColors4C5590 colors;
    u32 color = 0x80000000 | object->red | (object->green << 8) | (object->blue << 16);

    for (s32 i = 0; i < 4; i++)
    {
        if (i == object->corner)
        {
            colors.values[i] = color;
        }
        else
        {
            colors.values[i] = object->colors->values[i];
        }
    }

    ConfigSettings* settings = g_menu_runtime->settings;
    settings->window_colors.values[0] = colors.values[0];
    settings->window_colors.values[1] = colors.values[1];
    settings->window_colors.values[2] = colors.values[2];
    settings->window_colors.values[3] = colors.values[3];
    lib_panel_set_colors(g_menu_runtime->unk10->unk14->frame_window->frame, &g_menu_runtime->settings->window_colors);
    object->on_cancel();
    return 1;
}

s32 func_00349320(ConfigColorWindow* object, u32 associated, float x, float y)
{
    object->FieldMenuWindow::create_container(associated, x, y, 7);
    object->preview = new (0) LibPanel;

    if (object->preview == 0 || object->corner == -1)
    {
        return 0;
    }

    lib_panel_init_rectangle(object->preview, 1, 0.0f, 0.0f, 128.0f, 96.0f, 88.0f);
    func_00352CD0(reinterpret_cast<ConfigListOwner*>(&object->panels), object->preview);
    lib_container_attach_widget(object->window_container, object->preview);

    for (s32 i = 0; i < 3; i++)
    {
        LibTextWidget* text = new (0) LibTextWidget;

        if (text == 0)
        {
            return 0;
        }

        lib_text_init_resource_rectangle(text, associated, 0x1FDE + i, 0, 12.0f, 12.0f + 24.0f * i, 0.0f, 0.0f);
        func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->texts), text);
        lib_container_attach_widget(object->window_container, text);
    }

    object->colors = &g_menu_runtime->settings->window_colors;
    u32 color = object->colors->values[object->corner];
    object->red = color;
    object->saved_red = color;
    object->green = (color & 0xFF00) >> 8;
    object->saved_green = (color & 0xFF00) >> 8;
    object->blue = (color & 0xFF0000) >> 16;
    object->saved_blue = (color & 0xFF0000) >> 16;
    LibNumberWidget* red_value = new (0) LibNumberWidget;
    LibNumberWidget* green_value = new (0) LibNumberWidget;
    LibNumberWidget* blue_value = new (0) LibNumberWidget;
    object->selection = new (0) FieldGridSelector;

    if (red_value == 0 || green_value == 0 || blue_value == 0 || object->selection == 0)
    {
        return 0;
    }

    red_value->init_numeric_resource_rectangle(40.0f, 12.0f, 72.0f, 24.0f, object->red, 0, 0);
    green_value->init_numeric_resource_rectangle(40.0f, 36.0f, 72.0f, 24.0f, object->green, 0, 0);
    blue_value->init_numeric_resource_rectangle(40.0f, 60.0f, 72.0f, 24.0f, object->blue, 0, 0);
    func_00352920(reinterpret_cast<ConfigListOwner*>(&object->numbers), red_value);
    func_00352920(reinterpret_cast<ConfigListOwner*>(&object->numbers), green_value);
    func_00352920(reinterpret_cast<ConfigListOwner*>(&object->numbers), blue_value);
    lib_container_attach_widget(object->window_container, red_value);
    lib_container_attach_widget(object->window_container, green_value);
    lib_container_attach_widget(object->window_container, blue_value);
    object->selection->set_grid_dimensions(1, 3);
    object->selection->set_grid_spacing(0.0f, 24.0f);
    object->selection->layout = 0;
    object->selection->position_grid(0, 8.0f + x, 12.0f + y);
    func_00352600(reinterpret_cast<ConfigListOwner*>(&object->grids), object->selection);
    object->preview_colors.values[0] = color;
    object->preview_colors.values[1] = color;
    object->preview_colors.values[2] = color;
    object->preview_colors.values[3] = color;
    return 1;
}

ConfigColorWindow::~ConfigColorWindow()
{
}

void func_003497F0(void* object)
{
    ConfigDisplay* display = ((ConfigDisplayOwner*)object)->display;
    display->value_e0 = 128.0f;
    display->flag_ae = 1;
}

void func_00349810(ConfigCornerWindow* object)
{
    if (g_menu_runtime->unk10->unk14->get_focus_window() == object)
    {
        return;
    }
}

void func_00349850(ConfigCornerWindow* object)
{
    if (static_cast<s16>(object->grid->process_direction(2)) == 1)
    {
        return;
    }
}

void func_00349890(ConfigCornerWindow* object)
{
    if (static_cast<s16>(object->grid->process_direction(3)) == 1)
    {
        return;
    }
}

void func_003498D0(ConfigCornerWindow* object)
{
    if (static_cast<s16>(object->grid->process_direction(1)) == 1)
    {
        return;
    }
}

void func_00349910(ConfigCornerWindow* object)
{
    if (static_cast<s16>(object->grid->process_direction(0)) == 1)
    {
        return;
    }
}

s32 func_00349950(FieldMenuWindow* object)
{
    object->FieldMenuWindow::set_lists_visible(0, 0x7F);
    FieldMenuController* state = g_menu_runtime->unk10->unk14;
    state->set_focus_window(object->get_parent_window());
    field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), object);
    static_cast<FieldMenuWindow*>(object->get_parent_window())->on_focus_returned();
    return 2;
}

u8 func_003499F0(ConfigCornerWindow* object)
{
    object->selected = object->grid->selected;
    ConfigColorWindow* color = new (0) ConfigColorWindow;

    if (color == 0)
    {
        return 0;
    }

    color->corner = object->selected;

    switch (object->selected)
    {
    case 0:
        color->create_widgets(object->get_resource_slot(), object->x - 128.0f, object->y);
        break;
    case 1:
        color->create_widgets(object->get_resource_slot(), object->x + object->width, object->y);
        break;
    case 2:
        color->create_widgets(object->get_resource_slot(), object->x - 128.0f, object->y + object->height - 96.0f);
        break;
    case 3:
        color->create_widgets(object->get_resource_slot(), object->x + object->width, object->y + object->height - 96.0f);
        break;
    }

    color->set_parent_window(object);
    g_menu_runtime->unk10->unk14->add_child(color);
    g_menu_runtime->unk10->unk14->set_focus_window(color);
    FieldGridSelector* grid = static_cast<FieldGridSelector*>(func_00352690(reinterpret_cast<ConfigListOwner*>(&object->grids), 0)->value);
    grid->LibMovementState::alpha = 64.0f;
    grid->geometry_dirty = 1;
    return 1;
}

s32 func_00349C70(ConfigCornerWindow* object, u32 associated)
{
    object->x = 192.0f;
    object->y = 264.0f;
    object->width = 320.0f;
    object->height = 160.0f;
    object->FieldMenuWindow::create_container(associated, object->x, object->y, 8);
    LibPanel* background = new (0) LibPanel;
    object->frame = new (0) LibPanel;

    if (background == 0 || object->frame == 0)
    {
        return 0;
    }

    lib_panel_init_rectangle(background, 1, 0.0f, 0.0f, 60.0f + object->width, object->height, 88.0f);
    LibWidgetColors4C5590 colors = g_config_corner_panel_colors;
    lib_panel_set_colors(background, &colors);
    lib_panel_init_rectangle(object->frame, 1, 64.0f, 40.0f, 192.0f, 84.0f, 88.0f);
    func_00352CD0(reinterpret_cast<ConfigListOwner*>(&object->panels), background);
    func_00352CD0(reinterpret_cast<ConfigListOwner*>(&object->panels), object->frame);
    lib_container_attach_widget(object->window_container, background);
    lib_container_attach_widget(object->window_container, object->frame);

    for (s32 i = 0; i < 4; i++)
    {
        LibTextWidget* text = new (0) LibTextWidget;

        if (text == 0)
        {
            return 0;
        }

        switch (i)
        {
        case 0:
            lib_text_init_resource_rectangle(text, associated, 0x1FD9, 0, 16.0f, 16.0f, 0.0f, 0.0f);
            break;
        case 1:
            lib_text_init_resource_rectangle(text, associated, 0x1FDA, 0, 16.0f, 128.0f, 0.0f, 0.0f);
            break;
        case 2:
            lib_text_init_resource_rectangle(text, associated, 0x1FDB, 0, 256.0f, 16.0f, 0.0f, 0.0f);
            break;
        case 3:
            lib_text_init_resource_rectangle(text, associated, 0x1FDC, 0, 256.0f, 128.0f, 0.0f, 0.0f);
            break;
        }

        lib_container_attach_widget(object->window_container, text);
        func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->texts), text);
    }

    object->grid = new (0) FieldGridSelector;

    if (object->grid == 0)
    {
        return 0;
    }

    float x;
    float y;
    y = 16.0f + object->y;
    x = 16.0f + object->x;
    object->grid->set_grid_dimensions(2, 2);
    object->grid->set_grid_spacing(240.0f, 112.0f);
    object->grid->layout = 1;
    object->grid->wrap = 1;
    object->grid->position_grid(0, x, y);
    func_00352600(reinterpret_cast<ConfigListOwner*>(&object->grids), object->grid);
    return 1;
}

ConfigCornerWindow::~ConfigCornerWindow()
{
}

void func_0034A0E0(ConfigBindingWindow* object)
{
    if (g_menu_runtime->unk10->unk14->get_focus_window() == object)
    {
        u16 mask = g_field_context_ref->context->input->pressed[0];

        if (mask & 0x2000)
        {
            func_0034A270(object, 0x2000);
        }
        else if (mask & 0x4000)
        {
            func_0034A270(object, 0x4000);
        }
        else if (mask & 0x1000)
        {
            func_0034A270(object, 0x1000);
        }
        else if (mask & 0x8000)
        {
            func_0034A270(object, 0x8000);
        }

        if (object->dirty == 1)
        {
            for (s32 i = 0; i < 4; i++)
            {
                LibTextWidget* entry = object->entries[i];
                float y = 16.0f + object->spacing * i;
                entry->rect.x = object->x;
                entry->rect.y = y;
                entry->needs_redraw = 1;
            }

            object->dirty = 0;
        }
    }
}

void func_0034A270(ConfigBindingWindow* object, u32 value)
{
    u16 code = static_cast<u16>(value);
    value = static_cast<u16>(object->grid->selected);
    u16 previous = object->values[value];
    s32 found;

    for (found = 0; found < 4; found++)
    {
        if (object->values[found] == code)
        {
            break;
        }
    }

    object->values[value] = object->values[found];
    object->values[found] = previous;
    object->dirty = 1;
    LibTextWidget* previous_entry = object->entries[value];
    object->entries[value] = object->entries[found];
    object->entries[found] = previous_entry;
}

void func_0034A300(ConfigBindingWindow* object)
{
    g_menu_runtime->unk10->unk14->remove_child(object);
    FieldMenuController* state = g_menu_runtime->unk10->unk14;
    state->set_focus_window(object->get_parent_window());
    static_cast<FieldMenuWindow*>(object->get_parent_window())->on_focus_returned();
    g_menu_runtime->settings->bindings[0] = object->values[0];
    g_menu_runtime->settings->bindings[1] = object->values[1];
    g_menu_runtime->settings->bindings[2] = object->values[2];
    g_menu_runtime->settings->bindings[3] = object->values[3];
    static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x1FBC);
    field_play_menu_sound(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), 2);
}

u32 func_0034A420(void* object)
{
    return ((ConfigValue24*)object)->field_24;
}

void func_0034A430(ConfigBindingWindow* object)
{
    if (static_cast<s16>(object->grid->process_direction(1)) == 1)
    {
        return;
    }
}

void func_0034A470(ConfigBindingWindow* object)
{
    if (static_cast<s16>(object->grid->process_direction(0)) == 1)
    {
        return;
    }
}

s32 func_0034A4B0(ConfigBindingWindow* object, u32 associated)
{
    object->FieldMenuWindow::create_container(associated, 240.0f, 208.0f, 8);
    LibPanel* panel = new (0) LibPanel;

    if (panel == 0)
    {
        return 0;
    }

    lib_panel_init_rectangle(panel, 1, 0.0f, 0.0f, 360.0f, 216.0f, 88.0f);
    func_00352CD0(reinterpret_cast<ConfigListOwner*>(&object->panels), panel);
    lib_container_attach_widget(object->window_container, panel);
    object->source = associated;
    object->values[0] = g_menu_runtime->settings->bindings[0];
    object->values[1] = g_menu_runtime->settings->bindings[1];
    object->values[2] = g_menu_runtime->settings->bindings[2];
    object->values[3] = g_menu_runtime->settings->bindings[3];

    for (s32 i = 0; i < 4; i++)
    {
        LibTextWidget* entry = new (0) LibTextWidget;

        if (entry == 0)
        {
            return 0;
        }

        s32 key = 0;

        switch (object->values[i])
        {
        case 0x1000:
            key = 0x7F0;
            break;
        case 0x4000:
            key = 0x7EF;
            break;
        case 0x8000:
            key = 0x7F1;
            break;
        case 0x2000:
            key = 0x7EE;
            break;
        }

        lib_text_init_resource_rectangle(entry, associated, key, 0, object->x, 16.0f + object->spacing * i, 0.0f, 0.0f);
        lib_container_attach_widget(object->window_container, entry);
        func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->texts), entry);
        object->entries[i] = entry;
    }

    for (s32 row = 0; row < 4; row++)
    {
        for (s32 column = 0; column < 3; column++)
        {
            LibTextWidget* text = new (0) LibTextWidget;

            if (text == 0)
            {
                return 0;
            }

            switch (column)
            {
            case 0:
                lib_text_init_resource_rectangle(text, associated, 0x1FDD, 0, 64.0f, 18.0f + object->spacing * row, 0.0f, 0.0f);
                break;
            case 1:
                switch (row)
                {
                case 0:
                    lib_text_init_resource_rectangle(text, associated, 0x7EF, 0, 96.0f, 16.0f + object->spacing * row, 0.0f, 0.0f);
                    break;
                case 1:
                    lib_text_init_resource_rectangle(text, associated, 0x7EE, 0, 96.0f, 16.0f + object->spacing * row, 0.0f, 0.0f);
                    break;
                case 2:
                    lib_text_init_resource_rectangle(text, associated, 0x7F0, 0, 96.0f, 16.0f + object->spacing * row, 0.0f, 0.0f);
                    break;
                case 3:
                    lib_text_init_resource_rectangle(text, associated, 0x7F1, 0, 96.0f, 16.0f + object->spacing * row, 0.0f, 0.0f);
                    break;
                }

                break;
            case 2:
                lib_text_init_resource_rectangle(text, associated, row + 0x1FC8, 0, 136.0f, 16.0f + object->spacing * row, 0.0f, 0.0f);
                break;
            }

            lib_container_attach_widget(object->window_container, text);
            func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->texts), text);
        }
    }

    LibTextWidget* function_heading = new (0) LibTextWidget;
    LibTextWidget* button_heading = new (0) LibTextWidget;

    if (function_heading == 0 || button_heading == 0)
    {
        return 0;
    }

    button_heading->init_resource_rectangle(object->x, -12.0f, 0.0f, 0.0f, associated, 0x1FE2, 1);
    button_heading->set_scale(0.9f, 0.9f);
    button_heading->set_tint(0x806080);
    function_heading->init_resource_rectangle(80.0f, -12.0f, 0.0f, 0.0f, associated, 0x1FE1, 1);
    function_heading->set_scale(0.9f, 0.9f);
    function_heading->set_tint(0x806080);
    lib_container_attach_widget(object->window_container, button_heading);
    lib_container_attach_widget(object->window_container, function_heading);
    func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->texts), button_heading);
    func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->texts), function_heading);
    object->grid = new (0) FieldGridSelector;

    if (object->grid == 0)
    {
        return 0;
    }

    object->grid->set_grid_dimensions(1, 4);
    object->grid->set_grid_spacing(0.0f, object->spacing);
    object->grid->layout = 0;
    object->grid->position_grid(0, 268.0f, 224.0f);
    func_00352600(reinterpret_cast<ConfigListOwner*>(&object->grids), object->grid);
    LibTextWidget* hint = new (0) LibTextWidget;
    lib_text_init_resource_rectangle(hint, associated, 0x1FE3, 0, 96.0f, 16.0f + (16.0f + (1.0f + 4.0f * object->spacing)), 0.0f, 0.0f);
    lib_container_attach_widget(object->window_container, hint);
    func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->texts), hint);
    return 1;
}

ConfigBindingWindow::~ConfigBindingWindow()
{
}

void ConfigOptions::update()
{
    if (g_menu_runtime->unk10->unk14->get_focus_window() == this)
    {
        func_0034AD30(this);
    }
}

void func_0034AD30(ConfigOptions* object)
{
    if (object->unk288 == 0)
    {
        return;
    }

    if (object->unk288 == 1)
    {
        for (ConfigNode* node = object->list0_first.head->next; node != 0; node = node->next)
        {
            LibWidget* widget = static_cast<LibWidget*>(node->value);

            if (widget != 0)
            {
                set_widget_position(widget,widget->rect.x,widget->rect.y + object->unk29c);
            }
        }

        for (ConfigNode* node = object->list0_second.head->next; node != 0; node = node->next)
        {
            LibWidget* widget = static_cast<LibWidget*>(node->value);

            if (widget != 0)
            {
                set_widget_position(widget,widget->rect.x,widget->rect.y + object->unk29c);
            }
        }

        ItemCreationOptionResourceDisplay* display = object->unkf4;

        if (display != 0)
        {
            set_widget_position(display,display->rect.x,display->rect.y + object->unk29c);
        }

        object->unk298 += 1.0f;

        if (!(object->unk298 < 4.0f))
        {
            object->unk288 = 0;
        }

        if (!(object->unk29c < 0.0f))
        {
            object->unk294 -= object->unk290 / 4.0f;
        }
        else
        {
            object->unk294 += object->unk290 / 4.0f;
        }

        LibListIndicator* indicator = object->unk28c;
        indicator->position = object->unk294;
        indicator->needs_redraw = 1;
    }
}

void func_0034AEC0(ConfigOptions* object, u16 direction, s32 amount)
{
    if (object->scroll != 0 && object->scroll->arrived != 0 && object->unk288 == 0)
    {
        if (direction == 0 && object->selected == 0)
        {
            return;
        }

        if (direction == 1 && object->unkb6 == object->selected)
        {
            return;
        }

        if (direction == 0)
        {
            object->selected -= static_cast<u8>(amount);
        }
        else
        {
            object->selected += static_cast<u8>(amount);
        }

        func_0034B180(object, object->selected);
        s32 key = func_00350270(object, object->selected);

        if (key != object->unkb8)
        {
            static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(key);
            object->unkb8 = key;
        }

        field_play_menu_sound(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), 0);
        bool changed = false;

        if (!object->unkb0)
        {
            if (object->selected == 8)
            {
                if (direction == 1)
                {
                    changed = object->unkb0 = true;
                    object->unk29c = -object->unk2a0;
                    object->scroll->set_move_target(object->unk110, 12.0f + (object->positions[object->selected] - 400.0f), 0.05f);
                }
            }
            else
            {
                object->scroll->set_move_target(object->unk110, 12.0f + object->positions[object->selected], 0.05f);
            }
        }
        else if (object->selected == 7)
        {
            if (direction == 0)
            {
                object->unkb0 = false;
                changed = true;
                object->unk29c = object->unk2a0;
                object->scroll->set_move_target(object->unk110, 12.0f + object->positions[object->selected], 0.05f);
            }
        }
        else
        {
            object->scroll->set_move_target(object->unk110, 12.0f + (object->positions[object->selected] - 400.0f), 0.05f);
        }

        if (changed && object->unk288 == 0)
        {
            object->unk288 = 1;
            object->unk298 = 0.0f;
        }
    }
}

void func_0034B180(ConfigOptions* object, u16 selected)
{
    s32 index;

    for (index = 0; index <= object->last_index; index++)
    {
        ConfigNode* node = func_00352C00(reinterpret_cast<ConfigListOwner*>(&object->list), index);

        if (node == 0)
        {
            break;
        }

        ConfigIcon* display = static_cast<ConfigIcon*>(node->value);

        if (display == 0)
        {
            break;
        }

        if (object->unk101 == 0 && index == 12)
        {
            set_option_color(display, 0x505050);
        }
        else if (index == selected)
        {
            set_option_color(display, 0x505080);
        }
        else
        {
            set_option_color(display, 0x806080);
        }
    }
}

void ConfigOptions::on_down()
{
    if (!is_input_locked())
    {
        if (selected == 11)
        {
            if (unk101 != 0)
            {
                func_0034AEC0(this, 1, 1);
            }
            else
            {
                if (unk100 != 0)
                {
                    func_0034AEC0(this, 1, 2);
                }
                else
                {
                    return;
                }
            }
        }
        else if (selected == 12)
        {
            if (unk100 != 0)
            {
                func_0034AEC0(this, 1, 1);
            }
            else
            {
                return;
            }
        }
        else
        {
            func_0034AEC0(this, 1, 1);
        }
    }
}

void ConfigOptions::on_up()
{
    if (!is_input_locked())
    {
        if (selected == 13)
        {
            if (unk101 != 0)
            {
                func_0034AEC0(this, 0, 1);
            }
            else
            {
                func_0034AEC0(this, 0, 2);
            }
        }
        else
        {
            func_0034AEC0(this, 0, 1);
        }
    }
}

void ConfigOptions::on_down_repeat()
{
    on_down();
}

void ConfigOptions::on_up_repeat()
{
    on_up();
}

void func_0034B430(ConfigOptions* object, u16 row)
{
    s32 key = func_00350270(object, row);

    switch (row)
    {
    case 0:
    {
        LibSelectionBox* first = static_cast<LibSelectionBox*>(func_003528E0(reinterpret_cast<ConfigListOwner*>(&object->list1_second), 0)->value);
        LibSelectionBox* second = static_cast<LibSelectionBox*>(func_003528E0(reinterpret_cast<ConfigListOwner*>(&object->list1_second), 1)->value);

        if (key == 0x1fa4)
        {
            first->visible = 1;
            second->visible = 0;
        }
        else
        {
            first->visible = 0;
            second->visible = 1;
        }

        break;
    }
    case 1:
    {
        LibSelectionBox* first = static_cast<LibSelectionBox*>(func_003528E0(reinterpret_cast<ConfigListOwner*>(&object->list2_second), 0)->value);
        LibSelectionBox* second = static_cast<LibSelectionBox*>(func_003528E0(reinterpret_cast<ConfigListOwner*>(&object->list2_second), 1)->value);
        LibSelectionBox* third = static_cast<LibSelectionBox*>(func_003528E0(reinterpret_cast<ConfigListOwner*>(&object->list2_second), 2)->value);
        LibSelectionBox* fourth = static_cast<LibSelectionBox*>(func_003528E0(reinterpret_cast<ConfigListOwner*>(&object->list2_second), 3)->value);

        if (key == 0x1fa6)
        {
            first->visible = 1;
            second->visible = 0;
            third->visible = 0;
            fourth->visible = 0;
        }
        else if (key == 0x1fa7)
        {
            first->visible = 0;
            second->visible = 1;
            third->visible = 0;
            fourth->visible = 0;
        }
        else if (key == 0x1fa8)
        {
            first->visible = 0;
            second->visible = 0;
            third->visible = 1;
            fourth->visible = 0;
        }
        else if (key == 0x1fa9)
        {
            first->visible = 0;
            second->visible = 0;
            third->visible = 0;
            fourth->visible = 1;
        }

        break;
    }
    case 2:
    {
        LibSelectionBox* first = static_cast<LibSelectionBox*>(func_003528E0(reinterpret_cast<ConfigListOwner*>(&object->list3_second), 0)->value);
        LibSelectionBox* second = static_cast<LibSelectionBox*>(func_003528E0(reinterpret_cast<ConfigListOwner*>(&object->list3_second), 1)->value);

        if (key == 0x1faa)
        {
            first->visible = 1;
            second->visible = 0;
        }
        else
        {
            first->visible = 0;
            second->visible = 1;
        }

        break;
    }
    case 3:
    {
        LibSelectionBox* first = static_cast<LibSelectionBox*>(func_003528E0(reinterpret_cast<ConfigListOwner*>(&object->list4_second), 0)->value);
        LibSelectionBox* second = static_cast<LibSelectionBox*>(func_003528E0(reinterpret_cast<ConfigListOwner*>(&object->list4_second), 1)->value);

        if (key == 0x1fac)
        {
            first->visible = 1;
            second->visible = 0;
        }
        else
        {
            first->visible = 0;
            second->visible = 1;
        }

        break;
    }
    case 5:
    {
        LibSelectionBox* first = static_cast<LibSelectionBox*>(func_003528E0(reinterpret_cast<ConfigListOwner*>(&object->list6_second), 0)->value);
        LibSelectionBox* second = static_cast<LibSelectionBox*>(func_003528E0(reinterpret_cast<ConfigListOwner*>(&object->list6_second), 1)->value);

        if (key == 0x1fb0)
        {
            first->visible = 1;
            second->visible = 0;
        }
        else
        {
            first->visible = 0;
            second->visible = 1;
        }

        break;
    }
    case 6:
    {
        LibSelectionBox* first = static_cast<LibSelectionBox*>(func_003528E0(reinterpret_cast<ConfigListOwner*>(&object->list7_second), 0)->value);
        LibSelectionBox* second = static_cast<LibSelectionBox*>(func_003528E0(reinterpret_cast<ConfigListOwner*>(&object->list7_second), 1)->value);

        if (key == 0x1fb2)
        {
            first->visible = 1;
            second->visible = 0;
        }
        else
        {
            first->visible = 0;
            second->visible = 1;
        }

        break;
    }
    case 7:
    {
        LibSelectionBox* first = static_cast<LibSelectionBox*>(func_003528E0(reinterpret_cast<ConfigListOwner*>(&object->list8_second), 0)->value);
        LibSelectionBox* second = static_cast<LibSelectionBox*>(func_003528E0(reinterpret_cast<ConfigListOwner*>(&object->list8_second), 1)->value);

        if (key == 0x1fb4)
        {
            first->visible = 1;
            second->visible = 0;
        }
        else
        {
            first->visible = 0;
            second->visible = 1;
        }

        break;
    }
    case 8:
    {
        LibSelectionBox* first = static_cast<LibSelectionBox*>(func_003528E0(reinterpret_cast<ConfigListOwner*>(&object->list9_second), 0)->value);
        LibSelectionBox* second = static_cast<LibSelectionBox*>(func_003528E0(reinterpret_cast<ConfigListOwner*>(&object->list9_second), 1)->value);
        LibSelectionBox* third = static_cast<LibSelectionBox*>(func_003528E0(reinterpret_cast<ConfigListOwner*>(&object->list9_second), 2)->value);
        LibSelectionBox* fourth = static_cast<LibSelectionBox*>(func_003528E0(reinterpret_cast<ConfigListOwner*>(&object->list9_second), 3)->value);

        if (key == 0x1fb6)
        {
            first->visible = 1;
            second->visible = 0;
            third->visible = 0;
            fourth->visible = 0;

            if (object->unkf4 != 0)
            {
                set_resource_level(object->unkf4, 48.0f);
            }
        }
        else if (key == 0x1fb7)
        {
            first->visible = 0;
            second->visible = 1;
            third->visible = 0;
            fourth->visible = 0;

            if (object->unkf4 != 0)
            {
                set_resource_level(object->unkf4, 48.0f);
            }
        }
        else if (key == 0x1fb9)
        {
            first->visible = 0;
            second->visible = 0;
            third->visible = 1;
            fourth->visible = 0;

            if (object->unkf4 != 0)
            {
                set_resource_level(object->unkf4, 48.0f);
            }
        }
        else if (key == 0x1fb8)
        {
            first->visible = 0;
            second->visible = 0;
            third->visible = 0;
            fourth->visible = 1;

            if (object->unkf4 != 0)
            {
                set_resource_level(object->unkf4, 128.0f);
            }
        }

        break;
    }
    case 9:
    {
        LibSelectionBox* first = static_cast<LibSelectionBox*>(func_003528E0(reinterpret_cast<ConfigListOwner*>(&object->list10_second), 0)->value);
        LibSelectionBox* second = static_cast<LibSelectionBox*>(func_003528E0(reinterpret_cast<ConfigListOwner*>(&object->list10_second), 1)->value);

        if (key == 0x1fbb)
        {
            first->visible = 1;
            second->visible = 0;
        }
        else
        {
            first->visible = 0;
            second->visible = 1;
        }

        break;
    }
    case 10:
    {
        LibSelectionBox* first = static_cast<LibSelectionBox*>(func_003528E0(reinterpret_cast<ConfigListOwner*>(&object->list11_second), 0)->value);
        LibSelectionBox* second = static_cast<LibSelectionBox*>(func_003528E0(reinterpret_cast<ConfigListOwner*>(&object->list11_second), 1)->value);

        if (key == 0x1fbd)
        {
            first->visible = 1;
            second->visible = 0;
        }
        else
        {
            first->visible = 0;
            second->visible = 1;
        }

        break;
    }
    case 11:
    {
        LibSelectionBox* first = static_cast<LibSelectionBox*>(func_003528E0(reinterpret_cast<ConfigListOwner*>(&object->list12_second), 0)->value);
        LibSelectionBox* second = static_cast<LibSelectionBox*>(func_003528E0(reinterpret_cast<ConfigListOwner*>(&object->list12_second), 1)->value);

        if (key == 0x1fbf)
        {
            first->visible = 1;
            second->visible = 0;
        }
        else
        {
            first->visible = 0;
            second->visible = 1;
        }

        break;
    }
    case 12:
    {
        LibSelectionBox* first = static_cast<LibSelectionBox*>(func_003528E0(reinterpret_cast<ConfigListOwner*>(&object->list13_second), 0)->value);
        LibSelectionBox* second = static_cast<LibSelectionBox*>(func_003528E0(reinterpret_cast<ConfigListOwner*>(&object->list13_second), 1)->value);

        if (key == 0)
        {
            first->visible = 0;
            second->visible = 0;
        }
        else if (key == 0x1fc1)
        {
            first->visible = 1;
            second->visible = 0;
        }
        else
        {
            first->visible = 0;
            second->visible = 1;
        }

        break;
    }
    case 13:
    {
        LibSelectionBox* first = static_cast<LibSelectionBox*>(func_003528E0(reinterpret_cast<ConfigListOwner*>(&object->list14_second), 0)->value);
        LibSelectionBox* second = static_cast<LibSelectionBox*>(func_003528E0(reinterpret_cast<ConfigListOwner*>(&object->list14_second), 1)->value);

        if (key == 0x1fc5)
        {
            first->visible = 1;
            second->visible = 0;
        }
        else
        {
            first->visible = 0;
            second->visible = 1;
        }

        break;
    }
    case 4:
    {
        LibSelectionBox* first = static_cast<LibSelectionBox*>(func_003528E0(reinterpret_cast<ConfigListOwner*>(&object->list5_second), 0)->value);
        LibSelectionBox* second = static_cast<LibSelectionBox*>(func_003528E0(reinterpret_cast<ConfigListOwner*>(&object->list5_second), 1)->value);

        if (key == 0x1fae)
        {
            first->visible = 1;
            second->visible = 0;
        }
        else
        {
            first->visible = 0;
            second->visible = 1;
        }

        break;
    }
    }
}

void func_0034BA10(ConfigOptions* object, u16 input)
{
    LibTextWidget* first = static_cast<LibTextWidget*>(func_00352C00(reinterpret_cast<ConfigListOwner*>(&object->list5_first), 0)->value);
    LibTextWidget* second = static_cast<LibTextWidget*>(func_00352C00(reinterpret_cast<ConfigListOwner*>(&object->list5_first), 1)->value);
    ConfigSettings* settings = g_menu_runtime->settings;
    s32 key = config_pair_key(settings);
    bool selected = false;

    if (input == 0x80)
    {
        if (key == 0x1fae)
        {
            selected = true;
        }
        else
        {
            selected = false;
        }
    }

    if (input == 0x20)
    {
        if (key == 0x1faf)
        {
            selected = false;
        }
        else
        {
            selected = true;
        }
    }

    if (selected)
    {
        settings->unk24 = 1;
        first->set_tint(0x505050);
        second->set_tint(0x808080);
    }
    else
    {
        settings->unk24 = 0;
        first->set_tint(0x808080);
        second->set_tint(0x505050);
    }
}

void func_0034BB60(ConfigOptions* object, u16 input)
{
    LibTextWidget* first = static_cast<LibTextWidget*>(func_00352C00(reinterpret_cast<ConfigListOwner*>(&object->list14_first), 0)->value);
    LibTextWidget* second = static_cast<LibTextWidget*>(func_00352C00(reinterpret_cast<ConfigListOwner*>(&object->list14_first), 1)->value);
    s32 key;

    if (config_extra(g_menu_runtime->settings) == 0)
    {
        key = 0;
    }
    else
    {
        key = config_mode(g_menu_runtime->settings) == 1 ? 0x1fc5 : 0x1fc6;
    }

    if (key == 0x1fc5)
    {
        config_set_mode(g_menu_runtime->settings, 0);
        first->set_tint(0x505050);
        second->set_tint(0x808080);
    }
    else
    {
        config_set_mode(g_menu_runtime->settings, 1);
        first->set_tint(0x808080);
        second->set_tint(0x505050);
    }
}

void func_0034BD70(ConfigOptions* object, u16 input)
{
    s32 key;
    ConfigSettings* settings = g_menu_runtime->settings;

    if (config_flag(settings) == 0 || config_enabled(settings) == 0)
    {
        object->unk101 = 0;
        key = 0;
    }
    else
    {
        object->unk101 = 1;
        key = g_menu_runtime->settings->unk18d ? 0x1fc1 : 0x1fc2;
    }

    LibTextWidget* first = static_cast<LibTextWidget*>(func_00352C00(reinterpret_cast<ConfigListOwner*>(&object->list13_first), 0)->value);
    LibTextWidget* second = static_cast<LibTextWidget*>(func_00352C00(reinterpret_cast<ConfigListOwner*>(&object->list13_first), 1)->value);

    if (key == 0)
    {
        first->set_tint(0x505050);
        second->set_tint(0x505050);
    }
    else
    {
        bool selected = false;

        if (input == 0x80)
        {
            if (key == 0x1fc1)
            {
                selected = true;
            }
            else
            {
                selected = false;
            }
        }

        if (input == 0x20)
        {
            if (key == 0x1fc2)
            {
                selected = false;
            }
            else
            {
                selected = true;
            }
        }

        if (selected)
        {
            g_menu_runtime->settings->unk18d = 0;
            first->set_tint(0x505050);
            second->set_tint(0x808080);
        }
        else
        {
            g_menu_runtime->settings->unk18d = 1;
            first->set_tint(0x808080);
            second->set_tint(0x505050);
        }
    }
}

void func_0034BF40(ConfigOptions* object, u16 input)
{
    LibTextWidget* first = static_cast<LibTextWidget*>(func_00352C00(reinterpret_cast<ConfigListOwner*>(&object->list12_first), 0)->value);
    ConfigNode* second_node = func_00352C00(reinterpret_cast<ConfigListOwner*>(&object->list12_first), 1);
    s32 key = g_menu_runtime->settings->widescreen ? 0x1fc0 : 0x1fbf;
    bool selected = false;
    LibTextWidget* second = static_cast<LibTextWidget*>(second_node->value);

    if (input == 0x80)
    {
        if (key == 0x1fbf)
        {
            selected = true;
        }
        else
        {
            selected = false;
        }
    }

    if (input == 0x20)
    {
        if (key == 0x1fc0)
        {
            selected = false;
        }
        else
        {
            selected = true;
        }
    }

    ConfigSettings* settings = g_menu_runtime->settings;

    if (selected)
    {
        settings->widescreen = 1;
        first->set_tint(0x505050);
        second->set_tint(0x808080);
    }
    else
    {
        settings->widescreen = 0;
        first->set_tint(0x808080);
        second->set_tint(0x505050);
    }

    if (object->controller != 0)
    {
        func_00351FD0(object->controller);
    }

    ConfigSettings* active_settings = g_menu_runtime->settings;
    LibCamera* camera = g_menu_runtime->runtime->camera;

    if (active_settings != 0 && camera != 0)
    {
        if (active_settings->widescreen != 0)
        {
            camera->pixel_aspect = (16.0f / 9.0f) * viewport_aspect() / (4.0f / 3.0f);
        }
        else
        {
            camera->pixel_aspect = viewport_aspect();
        }
    }
}

void func_0034C140(ConfigOptions* object, u16 input)
{
    LibTextWidget* first = static_cast<LibTextWidget*>(func_00352C00(reinterpret_cast<ConfigListOwner*>(&object->list11_first), 0)->value);
    bool selected;
    LibTextWidget* second = static_cast<LibTextWidget*>(func_00352C00(reinterpret_cast<ConfigListOwner*>(&object->list11_first), 1)->value);
    selected = false;

    if (input == 0x80)
    {
        if (object->unkf8 == 0x1fbd)
        {
            selected = true;
        }
        else
        {
            selected = false;
        }
    }

    if (input == 0x20)
    {
        if (object->unkf8 == 0x1fbe)
        {
            selected = false;
        }
        else
        {
            selected = true;
        }
    }

    if (selected)
    {
        object->unkf8 = 0x1fbe;
        first->set_tint(0x505050);
        second->set_tint(0x808080);
    }
    else
    {
        object->unkf8 = 0x1fbd;
        first->set_tint(0x808080);
        second->set_tint(0x505050);
    }
}

void func_0034C260(ConfigOptions* object, u16 input)
{
    LibTextWidget* first = static_cast<LibTextWidget*>(func_00352C00(reinterpret_cast<ConfigListOwner*>(&object->list10_first), 0)->value);
    bool selected;
    LibTextWidget* second = static_cast<LibTextWidget*>(func_00352C00(reinterpret_cast<ConfigListOwner*>(&object->list10_first), 1)->value);
    selected = false;

    if (input == 0x80)
    {
        if (object->unkfc == 0x1fbb)
        {
            selected = true;
        }
        else
        {
            selected = false;
        }
    }

    if (input == 0x20)
    {
        if (object->unkfc == 0x1fbc)
        {
            selected = false;
        }
        else
        {
            selected = true;
        }
    }

    if (selected)
    {
        object->unkfc = 0x1fbc;
        first->set_tint(0x505050);
        second->set_tint(0x808080);
    }
    else
    {
        object->unkfc = 0x1fbb;
        first->set_tint(0x808080);
        second->set_tint(0x505050);
    }
}

void func_0034C380(ConfigOptions* object, u16 input)
{
    LibTextWidget* first = static_cast<LibTextWidget*>(func_00352C00(reinterpret_cast<ConfigListOwner*>(&object->list9_first), 0)->value);
    LibTextWidget* second = static_cast<LibTextWidget*>(func_00352C00(reinterpret_cast<ConfigListOwner*>(&object->list9_first), 1)->value);
    LibTextWidget* third = static_cast<LibTextWidget*>(func_00352C00(reinterpret_cast<ConfigListOwner*>(&object->list9_first), 2)->value);
    LibTextWidget* fourth = static_cast<LibTextWidget*>(func_00352C00(reinterpret_cast<ConfigListOwner*>(&object->list9_first), 3)->value);
    ConfigSettings* settings = g_menu_runtime->settings;
    s32 key = 0;

    switch (settings->unk18e)
    {
    case 0:
        key = 0x1fb6;
        break;
    case 1:
        key = 0x1fb7;
        break;
    case 2:
        key = 0x1fb8;
        break;
    case 3:
        key = 0x1fb9;
        break;
    }

    s32 selected = -1;

    if (input == 0x80)
    {
        switch (key)
        {
        case 0x1fb6:
            settings->unk18e = 2;
            selected = 3;
            break;
        case 0x1fb7:
            settings->unk18e = 0;
            selected = 0;
            break;
        case 0x1fb9:
            settings->unk18e = 1;
            selected = 1;
            break;
        case 0x1fb8:
            settings->unk18e = 3;
            selected = 2;
            break;
        }
    }
    else
    {
        switch (key)
        {
        case 0x1fb6:
            settings->unk18e = 1;
            selected = 1;
            break;
        case 0x1fb7:
            settings->unk18e = 3;
            selected = 2;
            break;
        case 0x1fb9:
            settings->unk18e = 2;
            selected = 3;
            break;
        case 0x1fb8:
            settings->unk18e = 0;
            selected = 0;
            break;
        }
    }

    first->set_tint(0x505050);
    second->set_tint(0x505050);
    third->set_tint(0x505050);
    fourth->set_tint(0x505050);

    switch (selected)
    {
    case 0:
        first->set_tint(0x808080);
        break;
    case 1:
        second->set_tint(0x808080);
        break;
    case 2:
        third->set_tint(0x808080);
        break;
    case 3:
        fourth->set_tint(0x808080);
        break;
    }

    func_004587C0(reinterpret_cast<LibSystemSettings*>(settings));
}

void func_0034C600(ConfigOptions* object, u16 input)
{
    LibTextWidget* first = static_cast<LibTextWidget*>(func_00352C00(reinterpret_cast<ConfigListOwner*>(&object->list8_first), 0)->value);
    LibTextWidget* second = static_cast<LibTextWidget*>(func_00352C00(reinterpret_cast<ConfigListOwner*>(&object->list8_first), 1)->value);
    ConfigSettings* settings = g_menu_runtime->settings;
    s32 key = settings->unk24_bit5 ? 0x1fb4 : 0x1fb5;
    bool selected = false;

    if (input == 0x80)
    {
        if (key == 0x1fb4)
        {
            selected = true;
        }
        else
        {
            selected = false;
        }
    }

    if (input == 0x20)
    {
        if (key == 0x1fb5)
        {
            selected = false;
        }
        else
        {
            selected = true;
        }
    }

    if (selected)
    {
        settings->unk24_bit5 = 0;
        resident_pad_set_vibration_enabled(g_input_system, 0, 0);
        resident_pad_set_vibration_enabled(g_input_system, 1, 0);
        first->set_tint(0x505050);
        second->set_tint(0x808080);
    }
    else
    {
        settings->unk24_bit5 = 1;
        resident_pad_set_vibration_enabled(g_input_system, 0, 1);
        resident_pad_set_vibration_enabled(g_input_system, 1, 1);
        start_vibration(g_field_context_ref->context->script, 1, 128, 10.0f, 5.0f);
        first->set_tint(0x808080);
        second->set_tint(0x505050);
    }
}

void func_0034C7C0(ConfigOptions* object, u16 input)
{
    LibTextWidget* first = static_cast<LibTextWidget*>(func_00352C00(reinterpret_cast<ConfigListOwner*>(&object->list7_first), 0)->value);
    LibTextWidget* second = static_cast<LibTextWidget*>(func_00352C00(reinterpret_cast<ConfigListOwner*>(&object->list7_first), 1)->value);
    ConfigSettings* settings = g_menu_runtime->settings;
    s32 key = settings->unk25_bit1 ? 0x1fb3 : 0x1fb2;
    bool selected = false;

    if (input == 0x80)
    {
        if (key == 0x1fb2)
        {
            selected = true;
        }
        else
        {
            selected = false;
        }
    }

    if (input == 0x20)
    {
        if (key == 0x1fb3)
        {
            selected = false;
        }
        else
        {
            selected = true;
        }
    }

    if (selected)
    {
        settings->unk25_bit1 = 1;
        first->set_tint(0x505050);
        second->set_tint(0x808080);
    }
    else
    {
        settings->unk25_bit1 = 0;
        first->set_tint(0x808080);
        second->set_tint(0x505050);
    }
}

void func_0034C900(ConfigOptions* object, u16 input)
{
    LibTextWidget* first = static_cast<LibTextWidget*>(func_00352C00(reinterpret_cast<ConfigListOwner*>(&object->list6_first), 0)->value);
    LibTextWidget* second = static_cast<LibTextWidget*>(func_00352C00(reinterpret_cast<ConfigListOwner*>(&object->list6_first), 1)->value);
    ConfigSettings* settings = g_menu_runtime->settings;
    s32 key = settings->unk24_bit4 ? 0x1fb0 : 0x1fb1;
    bool selected = false;

    if (input == 0x80)
    {
        if (key == 0x1fb1)
        {
            selected = true;
        }
        else
        {
            selected = false;
        }
    }

    if (input == 0x20)
    {
        if (key == 0x1fb0)
        {
            selected = false;
        }
        else
        {
            selected = true;
        }
    }

    if (selected)
    {
        settings->unk24_bit4 = 1;
        first->set_tint(0x808080);
        second->set_tint(0x505050);
    }
    else
    {
        settings->unk24_bit4 = 0;
        first->set_tint(0x505050);
        second->set_tint(0x808080);
    }
}

void func_0034CA40(ConfigOptions* object, u16 input)
{
    LibTextWidget* first = static_cast<LibTextWidget*>(func_00352C00(reinterpret_cast<ConfigListOwner*>(&object->list4_first), 0)->value);
    LibTextWidget* second = static_cast<LibTextWidget*>(func_00352C00(reinterpret_cast<ConfigListOwner*>(&object->list4_first), 1)->value);
    ConfigSettings* settings = g_menu_runtime->settings;
    bool selected;
    s32 key = -1;

    switch (settings->unk24_low)
    {
    case 0:
        key = 0x1fac;
        break;
    case 1:
        key = 0x1fad;
        break;
    }

    selected = false;

    if (input == 0x80)
    {
        if (key == 0x1fad)
        {
            selected = true;
        }
        else
        {
            selected = false;
        }
    }

    if (input == 0x20)
    {
        if (key == 0x1fac)
        {
            selected = false;
        }
        else
        {
            selected = true;
        }
    }

    if (selected)
    {
        settings->unk24_low = 0;
        first->set_tint(0x808080);
        second->set_tint(0x505050);
    }
    else
    {
        settings->unk24_low = 1;
        first->set_tint(0x505050);
        second->set_tint(0x808080);
    }
}

void func_0034CBB0(ConfigOptions* object, u16 input)
{
    LibTextWidget* first = static_cast<LibTextWidget*>(func_00352C00(reinterpret_cast<ConfigListOwner*>(&object->list3_first), 0)->value);
    LibTextWidget* second = static_cast<LibTextWidget*>(func_00352C00(reinterpret_cast<ConfigListOwner*>(&object->list3_first), 1)->value);
    ConfigSettings* settings = g_menu_runtime->settings;
    s32 key = config_bit6(settings) == 0 ? 0x1faa : 0x1fab;
    bool selected = false;

    if (input == 0x80)
    {
        if (key == 0x1fab)
        {
            selected = true;
        }
        else
        {
            selected = false;
        }
    }

    if (input == 0x20)
    {
        if (key == 0x1faa)
        {
            selected = false;
        }
        else
        {
            selected = true;
        }
    }

    if (selected)
    {
        settings->unk24_bit6 = 0;
        first->set_tint(0x808080);
        second->set_tint(0x505050);
    }
    else
    {
        settings->unk24_bit6 = 1;
        first->set_tint(0x505050);
        second->set_tint(0x808080);
    }
}

void func_0034CD00(ConfigOptions* object, u16 input)
{
    ConfigNode* first_node = func_00352C00(reinterpret_cast<ConfigListOwner*>(&object->list2_first), 0);
    ConfigNode* second_node = func_00352C00(reinterpret_cast<ConfigListOwner*>(&object->list2_first), 1);
    ConfigNode* third_node = func_00352C00(reinterpret_cast<ConfigListOwner*>(&object->list2_first), 2);
    ConfigNode* fourth_node = func_00352C00(reinterpret_cast<ConfigListOwner*>(&object->list2_first), 3);
    s32 selected;
    s32 key;
    LibTextWidget* first = static_cast<LibTextWidget*>(first_node->value);
    LibTextWidget* second = static_cast<LibTextWidget*>(second_node->value);
    LibTextWidget* third = static_cast<LibTextWidget*>(third_node->value);
    LibTextWidget* fourth = static_cast<LibTextWidget*>(fourth_node->value);
    ConfigSettings* settings = g_menu_runtime->settings;
    key = -1;

    switch (config_four_mode(settings))
    {
    case 0:
        key = 0x1fa6;
        break;
    case 2:
        key = 0x1fa7;
        break;
    case 1:
        key = 0x1fa8;
        break;
    case 3:
        key = 0x1fa9;
        break;
    }

    selected = -1;

    switch (input)
    {
    case 0x80:
        switch (key)
        {
        case 0x1fa6:
            settings->unk25_mode = 3;
            selected = 3;
            break;
        case 0x1fa7:
            settings->unk25_mode = 0;
            selected = 0;
            break;
        case 0x1fa8:
            settings->unk25_mode = 2;
            selected = 1;
            break;
        case 0x1fa9:
            settings->unk25_mode = 1;
            selected = 2;
            break;
        }

        break;
    case 0x20:
        switch (key)
        {
        case 0x1fa6:
            settings->unk25_mode = 2;
            selected = 1;
            break;
        case 0x1fa7:
            settings->unk25_mode = 1;
            selected = 2;
            break;
        case 0x1fa8:
            settings->unk25_mode = 3;
            selected = 3;
            break;
        case 0x1fa9:
            settings->unk25_mode = 0;
            selected = 0;
            break;
        }

        break;
    }

    first->set_tint(0x505050);
    second->set_tint(0x505050);
    third->set_tint(0x505050);
    fourth->set_tint(0x505050);

    switch (selected)
    {
    case 0:
        first->set_tint(0x808080);
        break;
    case 1:
        second->set_tint(0x808080);
        break;
    case 2:
        third->set_tint(0x808080);
        break;
    case 3:
        fourth->set_tint(0x808080);
        break;
    }
}

void func_0034D040(ConfigOptions* object, u16 input)
{
    LibTextWidget* first = static_cast<LibTextWidget*>(func_00352C00(reinterpret_cast<ConfigListOwner*>(&object->list1_first), 0)->value);
    LibTextWidget* second = static_cast<LibTextWidget*>(func_00352C00(reinterpret_cast<ConfigListOwner*>(&object->list1_first), 1)->value);
    ConfigSettings* settings = g_menu_runtime->settings;
    s32 key = settings->unk24_bit7 ? 0x1fa4 : 0x1fa5;
    bool selected = false;

    if (input == 0x80)
    {
        if (key == 0x1fa5)
        {
            selected = true;
        }
        else
        {
            selected = false;
        }
    }

    if (input == 0x20)
    {
        if (key == 0x1fa4)
        {
            selected = false;
        }
        else
        {
            selected = true;
        }
    }

    if (selected)
    {
        settings->unk24_bit7 = 1;
        first->set_tint(0x808080);
        second->set_tint(0x505050);
    }
    else
    {
        settings->unk24_bit7 = 0;
        first->set_tint(0x505050);
        second->set_tint(0x808080);
    }
}

void func_0034D180(ConfigOptions* object, u32 index, u16 bits)
{
    switch (index)
    {
    case 0:
        func_0034D040(object, bits);
        break;
    case 1:
        func_0034CD00(object, bits);
        break;
    case 2:
        func_0034CBB0(object, bits);
        break;
    case 3:
        func_0034CA40(object, bits);
        break;
    case 5:
        func_0034C900(object, bits);
        break;
    case 6:
        func_0034C7C0(object, bits);
        break;
    case 7:
        func_0034C600(object, bits);
        break;
    case 8:
        func_0034C380(object, bits);
        break;
    case 9:
        func_0034C260(object, bits);
        break;
    case 10:
        func_0034C140(object, bits);
        break;
    case 11:
        func_0034BF40(object, bits);
        break;
    case 12:
        func_0034BD70(object, bits);
        break;
    case 13:
        func_0034BB60(object, bits);
        break;
    case 4:
        func_0034BA10(object, bits);
        break;
    }

    func_0034B430(object, index);

    if (object->unkb2 != index)
    {
        object->unkb2 = index;
    }

    s32 key = func_00350270(object, object->selected);

    if (key != object->unkb8)
    {
        static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(key);
        object->unkb8 = key;
    }
}

void ConfigOptions::on_right()
{
    if (!is_input_locked() && unk288 == 0)
    {
        s32 selected = this->selected;

        if (selected == 12 && unk101 == 0)
        {
            resident_sound_play(g_sound, 3, 0, 0, 127, 64, 0);
        }
        else
        {
            func_0034D180(this, static_cast<u8>(selected), 0x20);
            field_play_menu_sound(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), 0);
        }
    }
}

void ConfigOptions::on_left()
{
    if (!is_input_locked() && unk288 == 0)
    {
        s32 selected = this->selected;

        if (selected == 12 && unk101 == 0)
        {
            resident_sound_play(g_sound, 3, 0, 0, 127, 64, 0);
        }
        else
        {
            func_0034D180(this, static_cast<u8>(selected), 0x80);
            field_play_menu_sound(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), 0);
        }
    }
}

void ConfigOptions::on_focus_returned()
{
    LibMovingWidget* widget = scroll;
    widget->alpha = 128.0f;
    widget->needs_redraw = 1;
    s32 key = func_00350270(this, selected);

    if (key != unkb8)
    {
        static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(key);
        unkb8 = key;
    }
}

u8 ConfigOptions::on_confirm()
{
    bool opened = false;

    switch (selected)
    {
    case 9:
        if (unkfc == 0x1fbc)
        {
            static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x1fc7);
            ConfigBindingWindow* window = new (0) ConfigBindingWindow;
            window->create_widgets(controller->get_resource_slot());
            window->set_parent_window(this);
            controller->add_child(window);
            g_menu_runtime->unk10->unk14->set_focus_window(window);
            opened = true;
        }
        else
        {
            g_menu_runtime->settings->bindings[0] = 0x4000;
            g_menu_runtime->settings->bindings[1] = 0x2000;
            g_menu_runtime->settings->bindings[2] = 0x1000;
            g_menu_runtime->settings->bindings[3] = 0x8000;
            g_menu_runtime->settings->bindings[4] = 0x400;
            g_menu_runtime->settings->bindings[5] = 0x800;
            g_menu_runtime->settings->bindings[6] = 0x100;
            g_menu_runtime->settings->bindings[7] = 0x200;
            return 1;
        }

        break;
    case 10:
    {
        s32 key = func_00350270(this, selected);
        static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(key);

        if (unkf8 == 0x1fbe)
        {
            ConfigCornerWindow* window = new (0) ConfigCornerWindow;
            window->create_widgets(controller->get_resource_slot());
            window->set_parent_window(this);
            controller->add_child(window);
            g_menu_runtime->unk10->unk14->set_focus_window(window);
            opened = true;
        }
        else
        {
            ConfigSettings* settings = g_menu_runtime->settings;
            settings->window_colors.values[0] = 0x80A0A000;
            settings->window_colors.values[1] = 0x80505000;
            settings->window_colors.values[2] = 0x80505000;
            settings->window_colors.values[3] = 0x80101000;
            lib_panel_set_colors(g_menu_runtime->unk10->unk14->frame_window->frame, &g_menu_runtime->settings->window_colors);
            return 1;
        }

        break;
    }
    }

    if (opened == true)
    {
        LibMovingWidget* indicator = scroll;
        indicator->LibMovementState::alpha = 64.0f;
        indicator->needs_redraw = 1;
        return 1;
    }

    return 0;
}

u32 func_0034D8A0(void* object)
{
    return ((ConfigValue34*)object)->field_34;
}

s32 func_0034D8B0(ConfigOptions* object, u32 associated)
{
    if (associated == 0)
    {
        return 0;
    }

    object->container_y = 0.0f;
    object->container_y = object->positions[13];
    s32 key = func_00350270(object, 13);

    for (s32 i = 0; i < 2; i++)
    {
        LibTextWidget* text = new (0) LibTextWidget;
        LibSelectionBox* marker = new (0) LibSelectionBox;

        switch (i)
        {
        case 0:
        {
            float x = object->unk104;
            text->init_resource_rectangle(x, object->container_y, 0.0f, 0.0f, static_cast<s32>(associated), 0x2037, 0);
            lib_selection_box_init(marker, x, object->container_y, lib_text_measure_bounds(text)->width, 24.0f);

            if (key == 0x1fc5)
            {
                text->set_tint(0x808080);
                marker->visible = 1;
            }
            else
            {
                text->set_tint(0x505050);
                marker->visible = 0;
            }

            break;
        }
        case 1:
        {
            float x = object->unk104 + object->unk108;
            text->init_resource_rectangle(x, object->container_y, 0.0f, 0.0f, static_cast<s32>(associated), 0x2038, 0);
            lib_selection_box_init(marker, x, object->container_y, lib_text_measure_bounds(text)->width, 24.0f);

            if (key == 0x1fc6)
            {
                text->set_tint(0x808080);
                marker->visible = 1;
            }
            else
            {
                text->set_tint(0x505050);
                marker->visible = 0;
            }

            break;
        }
        }

        lib_container_attach_widget(object->window_container, text);
        lib_container_attach_widget(object->window_container, marker);
        func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->list14_first), text);
        func_003527D0(reinterpret_cast<ConfigListOwner*>(&object->list14_second), marker);
        func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->list0_first), text);
        func_003527D0(reinterpret_cast<ConfigListOwner*>(&object->list0_second), marker);
    }

    return 1;
}

s32 func_0034DB50(ConfigOptions* object, u32 associated)
{
    if (associated == 0)
    {
        return 0;
    }

    object->container_y = 0.0f;
    object->container_y = object->positions[12];
    s32 key = func_00350270(object, 12);

    for (s32 i = 0; i < 2; i++)
    {
        LibTextWidget* text = new (0) LibTextWidget;
        LibSelectionBox* marker = new (0) LibSelectionBox;

        switch (i)
        {
        case 0:
        {
            float x = object->unk104;
            text->init_resource_rectangle(x, object->container_y, 0.0f, 0.0f, static_cast<s32>(associated), 0x2033, 0);
            lib_selection_box_init(marker, x, object->container_y, lib_text_measure_bounds(text)->width, 24.0f);

            if (key == 0x1fc1)
            {
                text->set_tint(0x808080);
                marker->visible = 1;
            }
            else
            {
                text->set_tint(0x505050);
                marker->visible = 0;
            }

            break;
        }
        case 1:
        {
            float x = object->unk104 + object->unk108;
            text->init_resource_rectangle(x, object->container_y, 0.0f, 0.0f, static_cast<s32>(associated), 0x2034, 0);
            lib_selection_box_init(marker, x, object->container_y, lib_text_measure_bounds(text)->width, 24.0f);

            if (key == 0x1fc2)
            {
                text->set_tint(0x808080);
                marker->visible = 1;
            }
            else
            {
                text->set_tint(0x505050);
                marker->visible = 0;
            }

            break;
        }
        }

        lib_container_attach_widget(object->window_container, text);
        lib_container_attach_widget(object->window_container, marker);
        func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->list13_first), text);
        func_003527D0(reinterpret_cast<ConfigListOwner*>(&object->list13_second), marker);
        func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->list0_first), text);
        func_003527D0(reinterpret_cast<ConfigListOwner*>(&object->list0_second), marker);
    }

    return 1;
}

s32 func_0034DDF0(ConfigOptions* object, u32 associated)
{
    if (associated == 0)
    {
        return 0;
    }

    object->container_y = 0.0f;
    object->container_y = object->positions[11];
    s32 key = func_00350270(object, 11);

    for (s32 i = 0; i < 2; i++)
    {
        LibTextWidget* text = new (0) LibTextWidget;
        LibSelectionBox* marker = new (0) LibSelectionBox;

        switch (i)
        {
        case 0:
        {
            float x = object->unk104;
            text->init_resource_rectangle(x, object->container_y, 0.0f, 0.0f, static_cast<s32>(associated), 0x2031, 0);
            lib_selection_box_init(marker, x, object->container_y, lib_text_measure_bounds(text)->width, 24.0f);

            if (key == 0x1fbf)
            {
                text->set_tint(0x808080);
                marker->visible = 1;
            }
            else
            {
                text->set_tint(0x505050);
                marker->visible = 0;
            }

            break;
        }
        case 1:
        {
            float x = object->unk104 + object->unk108;
            text->init_resource_rectangle(x, object->container_y, 0.0f, 0.0f, static_cast<s32>(associated), 0x2032, 0);
            lib_selection_box_init(marker, x, object->container_y, lib_text_measure_bounds(text)->width, 24.0f);

            if (key == 0x1fc0)
            {
                text->set_tint(0x808080);
                marker->visible = 1;
            }
            else
            {
                text->set_tint(0x505050);
                marker->visible = 0;
            }

            break;
        }
        }

        lib_container_attach_widget(object->window_container, text);
        lib_container_attach_widget(object->window_container, marker);
        func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->list12_first), text);
        func_003527D0(reinterpret_cast<ConfigListOwner*>(&object->list12_second), marker);
        func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->list0_first), text);
        func_003527D0(reinterpret_cast<ConfigListOwner*>(&object->list0_second), marker);
    }

    return 1;
}

s32 func_0034E090(ConfigOptions* object, u32 associated)
{
    if (associated == 0)
    {
        return 0;
    }

    object->container_y = 0.0f;
    object->container_y = object->positions[10];
    s32 key = func_00350270(object, 10);

    for (s32 i = 0; i < 2; i++)
    {
        LibTextWidget* text = new (0) LibTextWidget;
        LibSelectionBox* marker = new (0) LibSelectionBox;

        switch (i)
        {
        case 0:
        {
            float x = object->unk104;
            text->init_resource_rectangle(x, object->container_y, 0.0f, 0.0f, static_cast<s32>(associated), 0x202f, 0);
            lib_selection_box_init(marker, x, object->container_y, lib_text_measure_bounds(text)->width, 24.0f);

            if (key == 0x1fbd)
            {
                text->set_tint(0x808080);
                marker->visible = 1;
            }
            else
            {
                text->set_tint(0x505050);
                marker->visible = 0;
            }

            break;
        }
        case 1:
        {
            float x = object->unk104 + object->unk108;
            text->init_resource_rectangle(x, object->container_y, 0.0f, 0.0f, static_cast<s32>(associated), 0x2030, 0);
            lib_selection_box_init(marker, x, object->container_y, lib_text_measure_bounds(text)->width, 24.0f);

            if (key == 0x1fbe)
            {
                text->set_tint(0x808080);
                marker->visible = 1;
            }
            else
            {
                text->set_tint(0x505050);
                marker->visible = 0;
            }

            break;
        }
        }

        lib_container_attach_widget(object->window_container, text);
        lib_container_attach_widget(object->window_container, marker);
        func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->list11_first), text);
        func_003527D0(reinterpret_cast<ConfigListOwner*>(&object->list11_second), marker);
        func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->list0_first), text);
        func_003527D0(reinterpret_cast<ConfigListOwner*>(&object->list0_second), marker);
    }

    return 1;
}

s32 func_0034E330(ConfigOptions* object, u32 associated)
{
    if (associated == 0)
    {
        return 0;
    }

    object->container_y = 0.0f;
    object->container_y = object->positions[9];
    s32 key = func_00350270(object, 9);

    for (s32 i = 0; i < 2; i++)
    {
        LibTextWidget* text = new (0) LibTextWidget;
        LibSelectionBox* marker = new (0) LibSelectionBox;

        switch (i)
        {
        case 0:
        {
            float x = object->unk104;
            text->init_resource_rectangle(x, object->container_y, 0.0f, 0.0f, static_cast<s32>(associated), 0x202d, 0);
            lib_selection_box_init(marker, x, object->container_y, lib_text_measure_bounds(text)->width, 24.0f);

            if (key == 0x1fbb)
            {
                text->set_tint(0x808080);
                marker->visible = 1;
            }
            else
            {
                text->set_tint(0x505050);
                marker->visible = 0;
            }

            break;
        }
        case 1:
        {
            float x = object->unk104 + object->unk108;
            text->init_resource_rectangle(x, object->container_y, 0.0f, 0.0f, static_cast<s32>(associated), 0x202e, 0);
            lib_selection_box_init(marker, x, object->container_y, lib_text_measure_bounds(text)->width, 24.0f);

            if (key == 0x1fbc)
            {
                text->set_tint(0x808080);
                marker->visible = 1;
            }
            else
            {
                text->set_tint(0x505050);
                marker->visible = 0;
            }

            break;
        }
        }

        lib_container_attach_widget(object->window_container, text);
        lib_container_attach_widget(object->window_container, marker);
        func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->list10_first), text);
        func_003527D0(reinterpret_cast<ConfigListOwner*>(&object->list10_second), marker);
        func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->list0_first), text);
        func_003527D0(reinterpret_cast<ConfigListOwner*>(&object->list0_second), marker);
    }

    return 1;
}

s32 func_0034E5D0(ConfigOptions* object, u32 associated)
{
    if (associated == 0)
    {
        return 0;
    }

    object->container_y = 0.0f;
    object->container_y = object->positions[8];
    s32 key = func_00350270(object, 8);

    for (s32 i = 0; i < 4; i++)
    {
        LibTextWidget* text = new (0) LibTextWidget;
        LibSelectionBox* marker = new (0) LibSelectionBox;
        text->unk88 = -1.0f;
        text->needs_redraw = 1;

        switch (i)
        {
        case 0:
        {
            float x = object->unk104;
            text->init_resource_rectangle(x, object->container_y, 0.0f, 0.0f, static_cast<s32>(associated), 0x2029, 0);
            lib_selection_box_init(marker, x, object->container_y, lib_text_measure_bounds(text)->width, 24.0f);

            if (key == 0x1FB6)
            {
                text->set_tint(0x808080);
                marker->visible = 1;
            }
            else
            {
                text->set_tint(0x505050);
                marker->visible = 0;
            }

            break;
        }
        case 1:
        {
            float x = object->unk104 + object->unk108;
            text->init_resource_rectangle(x, object->container_y, 0.0f, 0.0f, static_cast<s32>(associated), 0x202A, 0);
            lib_selection_box_init(marker, x, object->container_y, lib_text_measure_bounds(text)->width, 24.0f);

            if (key == 0x1FB7)
            {
                text->set_tint(0x808080);
                marker->visible = 1;
            }
            else
            {
                text->set_tint(0x505050);
                marker->visible = 0;
            }

            break;
        }
        case 2:
        {
            float x = object->unk104;
            object->container_y += object->unk10c;
            text->init_resource_rectangle(x, object->container_y, 0.0f, 0.0f, static_cast<s32>(associated), 0x202C, 0);
            lib_selection_box_init(marker, x, object->container_y, lib_text_measure_bounds(text)->width, 24.0f);

            if (key == 0x1FB9)
            {
                text->set_tint(0x808080);
                marker->visible = 1;
            }
            else
            {
                text->set_tint(0x505050);
                marker->visible = 0;
            }

            break;
        }
        case 3:
        {
            float x = object->unk104 + object->unk108;
            text->init_resource_rectangle(x, object->container_y, 0.0f, 0.0f, static_cast<s32>(associated), 0x202B, 0);
            lib_selection_box_init(marker, x, object->container_y, lib_text_measure_bounds(text)->width, 24.0f);
            object->unkf4 = new (0) ItemCreationOptionResourceDisplay;
            void* allocation = field_get_aligned_allocation(g_menu_runtime->resources, 0);
            FieldResourceRecord* record = field_find_resource_record(g_menu_runtime->resources, 13);
            object->unkf4->image_buffer = allocation;
            object->unkf4->image_slot = 0;
            initialize_preview_resource(object->unkf4, record, x, object->container_y);
            lib_container_attach_widget(object->window_container, object->unkf4);

            if (key == 0x1FB8)
            {
                text->set_tint(0x808080);
                marker->visible = 1;
                set_resource_level(object->unkf4, 128.0f);
            }
            else
            {
                text->set_tint(0x505050);
                marker->visible = 0;
                set_resource_level(object->unkf4, 48.0f);
            }

            object->unkf4->enabled = 0;
            text->visible = 1;
            break;
        }
        }

        lib_container_attach_widget(object->window_container, text);
        lib_container_attach_widget(object->window_container, marker);
        func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->list9_first), text);
        func_003527D0(reinterpret_cast<ConfigListOwner*>(&object->list9_second), marker);
        func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->list0_first), text);
        func_003527D0(reinterpret_cast<ConfigListOwner*>(&object->list0_second), marker);
    }

    return 1;
}

LibImageWidget::~LibImageWidget()
{
}

s32 func_0034EB40(ConfigOptions* object, u32 associated)
{
    if (associated == 0)
    {
        return 0;
    }

    object->container_y = 0.0f;
    object->container_y = object->positions[7];
    s32 key = func_00350270(object, 7);

    for (s32 i = 0; i < 2; i++)
    {
        LibTextWidget* text = new (0) LibTextWidget;
        LibSelectionBox* marker = new (0) LibSelectionBox;

        switch (i)
        {
        case 0:
        {
            float x = object->unk104;
            text->init_resource_rectangle(x, object->container_y, 0.0f, 0.0f, static_cast<s32>(associated), 0x2027, 0);
            lib_selection_box_init(marker, x, object->container_y, lib_text_measure_bounds(text)->width, 24.0f);

            if (key == 0x1fb4)
            {
                text->set_tint(0x808080);
                marker->visible = 1;
            }
            else
            {
                text->set_tint(0x505050);
                marker->visible = 0;
            }

            break;
        }
        case 1:
        {
            float x = object->unk104 + object->unk108;
            text->init_resource_rectangle(x, object->container_y, 0.0f, 0.0f, static_cast<s32>(associated), 0x2028, 0);
            lib_selection_box_init(marker, x, object->container_y, lib_text_measure_bounds(text)->width, 24.0f);

            if (key == 0x1fb5)
            {
                text->set_tint(0x808080);
                marker->visible = 1;
            }
            else
            {
                text->set_tint(0x505050);
                marker->visible = 0;
            }

            break;
        }
        }

        lib_container_attach_widget(object->window_container, text);
        lib_container_attach_widget(object->window_container, marker);
        func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->list8_first), text);
        func_003527D0(reinterpret_cast<ConfigListOwner*>(&object->list8_second), marker);
        func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->list0_first), text);
        func_003527D0(reinterpret_cast<ConfigListOwner*>(&object->list0_second), marker);
    }

    return 1;
}

s32 func_0034EDE0(ConfigOptions* object, u32 associated)
{
    if (associated == 0)
    {
        return 0;
    }

    object->container_y = 0.0f;
    object->container_y = object->positions[6];
    s32 key = func_00350270(object, 6);

    for (s32 i = 0; i < 2; i++)
    {
        LibTextWidget* text = new (0) LibTextWidget;
        LibSelectionBox* marker = new (0) LibSelectionBox;

        switch (i)
        {
        case 0:
        {
            float x = object->unk104;
            text->init_resource_rectangle(x, object->container_y, 0.0f, 0.0f, static_cast<s32>(associated), 0x2025, 0);
            lib_selection_box_init(marker, x, object->container_y, lib_text_measure_bounds(text)->width, 32.0f);

            if (key == 0x1FB2)
            {
                text->set_tint(0x808080);
                text->unk88 = -1.0f;
                text->needs_redraw = 1;
                marker->visible = 1;
            }
            else
            {
                text->set_tint(0x505050);
                marker->visible = 0;
            }

            break;
        }
        case 1:
        {
            float x = 264.0f + object->unk104;
            text->init_resource_rectangle(x, object->container_y, 0.0f, 0.0f, static_cast<s32>(associated), 0x2026, 0);
            lib_selection_box_init(marker, x, object->container_y, lib_text_measure_bounds(text)->width, 32.0f);

            if (key == 0x1FB3)
            {
                text->set_tint(0x808080);
                marker->visible = 1;
            }
            else
            {
                text->set_tint(0x505050);
                marker->visible = 0;
            }

            break;
        }
        }

        lib_container_attach_widget(object->window_container, text);
        lib_container_attach_widget(object->window_container, marker);
        func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->list7_first), text);
        func_003527D0(reinterpret_cast<ConfigListOwner*>(&object->list7_second), marker);
        func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->list0_first), text);
        func_003527D0(reinterpret_cast<ConfigListOwner*>(&object->list0_second), marker);
    }

    return 1;
}

s32 func_0034F0A0(ConfigOptions* object, u32 associated)
{
    if (associated == 0)
    {
        return 0;
    }

    object->container_y = 0.0f;
    object->container_y = object->positions[5];
    s32 key = func_00350270(object, 5);

    for (s32 i = 0; i < 2; i++)
    {
        LibTextWidget* text = new (0) LibTextWidget;
        LibSelectionBox* marker = new (0) LibSelectionBox;

        switch (i)
        {
        case 0:
        {
            float x = object->unk104;
            text->init_resource_rectangle(x, object->container_y, 0.0f, 0.0f, static_cast<s32>(associated), 0x2023, 0);
            lib_selection_box_init(marker, x, object->container_y, lib_text_measure_bounds(text)->width, 24.0f);

            if (key == 0x1fb0)
            {
                text->set_tint(0x808080);
                marker->visible = 1;
            }
            else
            {
                text->set_tint(0x505050);
                marker->visible = 0;
            }

            break;
        }
        case 1:
        {
            float x = object->unk104 + object->unk108;
            text->init_resource_rectangle(x, object->container_y, 0.0f, 0.0f, static_cast<s32>(associated), 0x2024, 0);
            lib_selection_box_init(marker, x, object->container_y, lib_text_measure_bounds(text)->width, 24.0f);

            if (key == 0x1fb1)
            {
                text->set_tint(0x808080);
                marker->visible = 1;
            }
            else
            {
                text->set_tint(0x505050);
                marker->visible = 0;
            }

            break;
        }
        }

        lib_container_attach_widget(object->window_container, text);
        lib_container_attach_widget(object->window_container, marker);
        func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->list6_first), text);
        func_003527D0(reinterpret_cast<ConfigListOwner*>(&object->list6_second), marker);
        func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->list0_first), text);
        func_003527D0(reinterpret_cast<ConfigListOwner*>(&object->list0_second), marker);
    }

    return 1;
}

s32 func_0034F340(ConfigOptions* object, u32 associated)
{
    if (associated == 0)
    {
        return 0;
    }

    object->container_y = 0.0f;
    object->container_y = object->positions[3];
    s32 key = func_00350270(object, 3);

    for (s32 i = 0; i < 2; i++)
    {
        LibTextWidget* text = new (0) LibTextWidget;
        LibSelectionBox* marker = new (0) LibSelectionBox;

        switch (i)
        {
        case 0:
        {
            float x = object->unk104;
            text->init_resource_rectangle(x, object->container_y, 0.0f, 0.0f, static_cast<s32>(associated), 0x201f, 0);
            lib_selection_box_init(marker, x, object->container_y, lib_text_measure_bounds(text)->width, 24.0f);

            if (key == 0x1fac)
            {
                text->set_tint(0x808080);
                marker->visible = 1;
            }
            else
            {
                text->set_tint(0x505050);
                marker->visible = 0;
            }

            break;
        }
        case 1:
        {
            float x = object->unk104 + object->unk108;
            text->init_resource_rectangle(x, object->container_y, 0.0f, 0.0f, static_cast<s32>(associated), 0x2020, 0);
            lib_selection_box_init(marker, x, object->container_y, lib_text_measure_bounds(text)->width, 24.0f);

            if (key == 0x1fad)
            {
                text->set_tint(0x808080);
                marker->visible = 1;
            }
            else
            {
                text->set_tint(0x505050);
                marker->visible = 0;
            }

            break;
        }
        }

        lib_container_attach_widget(object->window_container, text);
        lib_container_attach_widget(object->window_container, marker);
        func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->list4_first), text);
        func_003527D0(reinterpret_cast<ConfigListOwner*>(&object->list4_second), marker);
        func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->list0_first), text);
        func_003527D0(reinterpret_cast<ConfigListOwner*>(&object->list0_second), marker);
    }

    return 1;
}

s32 func_0034F5E0(ConfigOptions* object, u32 associated)
{
    if (associated == 0)
    {
        return 0;
    }

    object->container_y = 0.0f;
    object->container_y = object->positions[2];
    s32 key = func_00350270(object, 2);

    for (s32 i = 0; i < 2; i++)
    {
        LibTextWidget* text = new (0) LibTextWidget;
        LibSelectionBox* marker = new (0) LibSelectionBox;

        switch (i)
        {
        case 0:
        {
            float x = object->unk104;
            text->init_resource_rectangle(x, object->container_y, 0.0f, 0.0f, static_cast<s32>(associated), 0x201d, 0);
            lib_selection_box_init(marker, x, object->container_y, lib_text_measure_bounds(text)->width, 24.0f);

            if (key == 0x1faa)
            {
                text->set_tint(0x808080);
                marker->visible = 1;
            }
            else
            {
                text->set_tint(0x505050);
                marker->visible = 0;
            }

            break;
        }
        case 1:
        {
            float x = object->unk104 + object->unk108;
            text->init_resource_rectangle(x, object->container_y, 0.0f, 0.0f, static_cast<s32>(associated), 0x201e, 0);
            lib_selection_box_init(marker, x, object->container_y, lib_text_measure_bounds(text)->width, 24.0f);

            if (key == 0x1fab)
            {
                text->set_tint(0x808080);
                marker->visible = 1;
            }
            else
            {
                text->set_tint(0x505050);
                marker->visible = 0;
            }

            break;
        }
        }

        lib_container_attach_widget(object->window_container, text);
        lib_container_attach_widget(object->window_container, marker);
        func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->list3_first), text);
        func_003527D0(reinterpret_cast<ConfigListOwner*>(&object->list3_second), marker);
        func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->list0_first), text);
        func_003527D0(reinterpret_cast<ConfigListOwner*>(&object->list0_second), marker);
    }

    return 1;
}

s32 func_0034F880(ConfigOptions* object, u32 associated)
{
    if (associated == 0)
    {
        return 0;
    }

    object->container_y = 0.0f;
    object->container_y = object->positions[1];
    s32 key = func_00350270(object, 1);

    for (s32 i = 0; i < 4; i++)
    {
        LibTextWidget* text = new (0) LibTextWidget;
        LibSelectionBox* marker = new (0) LibSelectionBox;

        switch (i)
        {
        case 0:
        {
            float x = object->unk104;
            text->init_resource_rectangle(x, object->container_y, 0.0f, 0.0f, static_cast<s32>(associated), 0x2019, 0);
            lib_selection_box_init(marker, x, object->container_y, lib_text_measure_bounds(text)->width, 24.0f);

            if (key == 0x1FA6)
            {
                text->set_tint(0x808080);
                marker->visible = 1;
            }
            else
            {
                text->set_tint(0x505050);
                marker->visible = 0;
            }

            break;
        }
        case 1:
        {
            float x = object->unk104 + object->unk108;
            text->init_resource_rectangle(x, object->container_y, 0.0f, 0.0f, static_cast<s32>(associated), 0x201A, 0);
            lib_selection_box_init(marker, x, object->container_y, lib_text_measure_bounds(text)->width, 24.0f);

            if (key == 0x1FA7)
            {
                text->set_tint(0x808080);
                marker->visible = 1;
            }
            else
            {
                text->set_tint(0x505050);
                marker->visible = 0;
            }

            break;
        }
        case 2:
        {
            float x = object->unk104;
            object->container_y += object->unk10c;
            text->init_resource_rectangle(x, object->container_y, 0.0f, 0.0f, static_cast<s32>(associated), 0x201B, 0);
            lib_selection_box_init(marker, x, object->container_y, lib_text_measure_bounds(text)->width, 24.0f);

            if (key == 0x1FA8)
            {
                text->set_tint(0x808080);
                marker->visible = 1;
            }
            else
            {
                text->set_tint(0x505050);
                marker->visible = 0;
            }

            break;
        }
        case 3:
        {
            float x = object->unk104 + object->unk108;
            text->init_resource_rectangle(x, object->container_y, 0.0f, 0.0f, static_cast<s32>(associated), 0x201C, 0);
            lib_selection_box_init(marker, x, object->container_y, lib_text_measure_bounds(text)->width, 24.0f);

            if (key == 0x1FA9)
            {
                text->set_tint(0x808080);
                marker->visible = 1;
            }
            else
            {
                text->set_tint(0x505050);
                marker->visible = 0;
            }

            break;
        }
        }

        lib_container_attach_widget(object->window_container, text);
        lib_container_attach_widget(object->window_container, marker);
        func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->list2_first), text);
        func_003527D0(reinterpret_cast<ConfigListOwner*>(&object->list2_second), marker);
        func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->list0_first), text);
        func_003527D0(reinterpret_cast<ConfigListOwner*>(&object->list0_second), marker);
    }

    return 1;
}

s32 func_0034FC70(ConfigOptions* object, u32 associated)
{
    if (associated == 0)
    {
        return 0;
    }

    object->container_y = 0.0f;
    object->container_y = object->positions[0];
    s32 key = func_00350270(object, 0);

    for (s32 i = 0; i < 2; i++)
    {
        LibTextWidget* text = new (0) LibTextWidget;
        LibSelectionBox* marker = new (0) LibSelectionBox;

        switch (i)
        {
        case 0:
        {
            float x = object->unk104;
            text->init_resource_rectangle(x, object->container_y, 0.0f, 0.0f, static_cast<s32>(associated), 0x2017, 0);
            lib_selection_box_init(marker, x, object->container_y, lib_text_measure_bounds(text)->width, 24.0f);

            if (key == 0x1fa4)
            {
                text->set_tint(0x808080);
                marker->visible = 1;
            }
            else
            {
                text->set_tint(0x505050);
                marker->visible = 0;
            }

            break;
        }
        case 1:
        {
            float x = object->unk104 + object->unk108;
            text->init_resource_rectangle(x, object->container_y, 0.0f, 0.0f, static_cast<s32>(associated), 0x2018, 0);
            lib_selection_box_init(marker, x, object->container_y, lib_text_measure_bounds(text)->width, 24.0f);

            if (key == 0x1fa5)
            {
                text->set_tint(0x808080);
                marker->visible = 1;
            }
            else
            {
                text->set_tint(0x505050);
                marker->visible = 0;
            }

            break;
        }
        }

        lib_container_attach_widget(object->window_container, text);
        lib_container_attach_widget(object->window_container, marker);
        func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->list1_first), text);
        func_003527D0(reinterpret_cast<ConfigListOwner*>(&object->list1_second), marker);
        func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->list0_first), text);
        func_003527D0(reinterpret_cast<ConfigListOwner*>(&object->list0_second), marker);
    }

    return 1;
}

s32 func_0034FF10(ConfigOptions* object, u32 associated)
{
    if (associated == 0)
    {
        return 0;
    }

    object->container_y = 0.0f;
    object->container_y = object->positions[4];
    s32 key = func_00350270(object, 4);

    for (s32 i = 0; i < 2; i++)
    {
        LibTextWidget* text = new (0) LibTextWidget;
        LibSelectionBox* marker = new (0) LibSelectionBox;

        switch (i)
        {
        case 0:
        {
            float x = object->unk104;
            text->init_resource_rectangle(x, object->container_y, 0.0f, 0.0f, static_cast<s32>(associated), 0x2021, 0);
            lib_selection_box_init(marker, x, object->container_y, lib_text_measure_bounds(text)->width, 24.0f);

            if (key == 0x1fae)
            {
                text->set_tint(0x808080);
                marker->visible = 1;
            }
            else
            {
                text->set_tint(0x505050);
                marker->visible = 0;
            }

            break;
        }
        case 1:
        {
            float x = object->unk104 + object->unk108;
            text->init_resource_rectangle(x, object->container_y, 0.0f, 0.0f, static_cast<s32>(associated), 0x2022, 0);
            lib_selection_box_init(marker, x, object->container_y, lib_text_measure_bounds(text)->width, 24.0f);

            if (key == 0x1faf)
            {
                text->set_tint(0x808080);
                marker->visible = 1;
            }
            else
            {
                text->set_tint(0x505050);
                marker->visible = 0;
            }

            break;
        }
        }

        lib_container_attach_widget(object->window_container, text);
        lib_container_attach_widget(object->window_container, marker);
        func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->list5_first), text);
        func_003527D0(reinterpret_cast<ConfigListOwner*>(&object->list5_second), marker);
        func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->list0_first), text);
        func_003527D0(reinterpret_cast<ConfigListOwner*>(&object->list0_second), marker);
    }

    return 1;
}

s32 func_003501B0(ConfigOptions* object)
{
    if (default_face_buttons(g_menu_runtime->settings) == false)
    {
        return 0x1FBC;
    }

    ConfigSettings* settings = g_menu_runtime->settings;

    if (!((settings->bindings[2] & 0x1000) && (settings->bindings[3] & 0x8000) && (settings->bindings[4] & 0x400) &&
          (settings->bindings[5] & 0x800) && (settings->bindings[6] & 0x100) && (settings->bindings[7] & 0x200)))
    {
        return 0x1FBC;
    }

    return 0x1FBB;
}

s32 func_00350270(ConfigOptions* object, u16 selected)
{
    s32 key = 0;

    switch (selected)
    {
    case 0:
        key = g_menu_runtime->settings->unk24_bit7 ? 0x1fa4 : 0x1fa5;
        break;
    case 1:
        key = voice_mode_key(g_menu_runtime->settings);
        break;
    case 2:
        key = config_bit6(g_menu_runtime->settings) == 0 ? 0x1faa : 0x1fab;
        break;
    case 3:
        key = battle_camera_key(g_menu_runtime->settings);
        break;
    case 5:
        key = g_menu_runtime->settings->unk24_bit4 ? 0x1fb0 : 0x1fb1;
        break;
    case 6:
        key = g_menu_runtime->settings->unk25_bit1 ? 0x1fb3 : 0x1fb2;
        break;
    case 7:
        key = g_menu_runtime->settings->unk24_bit5 ? 0x1fb4 : 0x1fb5;
        break;
    case 8:
        key = audio_mode_key(g_menu_runtime->settings);
        break;
    case 9:
        if (object->unkfc == -1)
        {
            key = func_003501B0(object);
            object->unkfc = key;
            return key;
        }

        return object->unkfc;
    case 10:
        if (object->unkf8 == -1)
        {
            LibWidgetColors4C5590* colors = &g_menu_runtime->settings->window_colors;

            if (colors->values[0] != 0x80A0A000 || colors->values[1] != 0x80505000 || colors->values[2] != 0x80505000 ||
                colors->values[3] != 0x80101000)
            {
                key = 0x1fbe;
            }
            else
            {
                key = 0x1fbd;
            }

            object->unkf8 = key;
            return key;
        }

        return object->unkf8;
    case 11:
        key = g_menu_runtime->settings->widescreen ? 0x1fc0 : 0x1fbf;
        break;
    case 12:
        key = battle_trophy_key(object);
        break;
    case 13:
        key = battle_mode_key(g_menu_runtime->settings);
        break;
    case 4:
        key = config_pair_key(g_menu_runtime->settings);
        break;
    }

    return key;
}

u8 ConfigOptions::on_cancel()
{
    if (g_menu_runtime->runtime == 0)
    {
        return 0;
    }

    bool active = g_menu_runtime->runtime->unk2d != 0;

    if (active == 1)
    {
        set_state(1, 0x80);
    }
    else
    {
        ConfigGridWindow* window = new (0) ConfigGridWindow;
        window->create_container(get_resource_slot(), 156.0f, 160.0f, 13);
        window->set_parent_window(this);
        g_menu_runtime->unk10->unk14->add_child(window);
        g_menu_runtime->unk10->unk14->set_focus_window(window);
    }

    return 2;
}

s32 ConfigOptions::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 16.0f, 72.0f, 11);
    unk28c = new (0) LibListIndicator;
    lib_list_indicator_init(unk28c, 586.0f, 16.0f, 368.0f, unk290, unk294);
    lib_container_attach_widget(window_container, unk28c);
    LibScissorWidget* frame = new (0) LibScissorWidget;
    LibScissorWidget* cover = new (0) LibScissorWidget;
    lib_scissor_init_rectangle(frame, 8.0f, 8.0f, 576.0f, 384.0f);
    lib_container_attach_widget(window_container, frame);
    last_index = 13;
    s32 extra_key;

    if (config_extra(g_menu_runtime->settings) == 0)
    {
        extra_key = 0;
    }
    else
    {
        extra_key = config_mode(g_menu_runtime->settings) == 1 ? 0x1FC5 : 0x1FC6;
    }

    if (extra_key == 0)
    {
        unk100 = 0;
    }
    else
    {
        unk100 = 1;
    }

    if (extra_key == 0)
    {
        unkb6 = last_index - 1;
    }
    else
    {
        unkb6 = last_index;
    }

    unk10c = 28.0f;
    s32 position = 0;
    float spacing = 22.0f;

    for (s32 i = 0; i < 8; i++, position++)
    {
        LibTextWidget* text = new (0) LibTextWidget;

        switch (i)
        {
        case 0:
            positions[position] = 16.0f;
            break;
        case 2:
            positions[position] = 50.0 + positions[i - 1] + spacing;
            break;
        default:
            positions[position] = 22.0f + positions[i - 1] + spacing;
            break;
        }

        text->init_resource_rectangle(24.0f, positions[position], 0.0f, 0.0f, static_cast<s32>(associated), i + 0x2008, 1);
        text->set_tint(0x806080);
        text->unk88 = -1.0f;
        text->needs_redraw = 1;
        lib_container_attach_widget(window_container, text);
        func_00352AF0(reinterpret_cast<ConfigListOwner*>(&list0_first), text);
        func_00352AF0(reinterpret_cast<ConfigListOwner*>(&list), text);
    }

    for (s32 i = 0; i < 6; i++, position++)
    {
        if (i == 5 && unk100 == 0)
        {
            break;
        }

        LibTextWidget* text = new (0) LibTextWidget;

        switch (i)
        {
        case 0:
            positions[position] = 416.0f;
            break;
        case 1:
            positions[position] = 22.0f + (42.0f + (positions[position - 1] + unk10c));
            break;
        case 6:
            positions[position] = (22.0f + (positions[position - 1] + unk10c)) - 6.0f;
            break;
        default:
            positions[position] = 22.0f + (positions[position - 1] + unk10c);
            break;
        }

        float y = positions[position];

        if (i == 5)
        {
            text->init_resource_rectangle(24.0f, y, 0.0f, 0.0f, static_cast<s32>(associated), 0x2016, 1);
        }
        else
        {
            text->init_resource_rectangle(24.0f, y, 0.0f, 0.0f, static_cast<s32>(associated), i + 0x2010, 1);
        }

        text->set_tint(0x806080);
        text->unk88 = -1.0f;
        text->needs_redraw = 1;
        lib_container_attach_widget(window_container, text);
        func_00352AF0(reinterpret_cast<ConfigListOwner*>(&list0_first), text);
        func_00352AF0(reinterpret_cast<ConfigListOwner*>(&list), text);
    }

    s32 enabled_key;
    ConfigSettings* settings = g_menu_runtime->settings;

    if (config_flag(settings) == 0 || config_enabled(settings) == 0)
    {
        unk101 = 0;
        enabled_key = 0;
    }
    else
    {
        unk101 = 1;
        enabled_key = g_menu_runtime->settings->unk18d != 0 ? 0x1FC1 : 0x1FC2;
    }

    if (enabled_key == 0)
    {
        LibTextWidget* text = static_cast<LibTextWidget*>(func_00352C00(reinterpret_cast<ConfigListOwner*>(&list), 11)->value);
        text->set_tint(0x505050);
    }

    func_0034FC70(this, associated);
    func_0034F880(this, associated);
    func_0034F5E0(this, associated);
    func_0034F340(this, associated);
    func_0034FF10(this, associated);
    func_0034F0A0(this, associated);
    func_0034EDE0(this, associated);
    func_0034EB40(this, associated);
    func_0034E5D0(this, associated);
    func_0034E330(this, associated);
    func_0034E090(this, associated);
    func_0034DDF0(this, associated);
    func_0034DB50(this, associated);

    if (unk100 != 0)
    {
        func_0034D8B0(this, associated);
    }

    lib_scissor_init_reset(cover, 1);
    lib_container_attach_widget(window_container, cover);
    unk110 = 24.0f;
    scroll = new (0) LibMovingWidget;
    lib_moving_widget_init_position(scroll, unk110, 12.0f + positions[0]);
    lib_container_attach_widget(window_container, scroll);
    func_0034B180(this, 0);
    s32 key = func_00350270(this, selected);

    if (key != unkb8)
    {
        static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(key);
        unkb8 = key;
    }

    if (controller != 0)
    {
        func_00351FD0(controller);
    }

    return 1;
}

ConfigOptions::~ConfigOptions()
{
}

ConfigOptions::ConfigOptions()
{
    set_direction_presses(1);
    controller = 0;
    scroll = 0;
    unkb0 = false;
    last_index = 0;
    unkb6 = 0;
    s32 index;

    for (index = 0; index < 14; index++)
    {
        positions[index] = 0;
    }

    unkf4 = 0;
    unkf8 = -1;
    unkfc = -1;
    unk100 = 0;
    unkb8 = 0;
    unk104 = 218.0f;
    unk108 = 172.0f;
    unk10c = 0.0f;
    unk110 = 0.0f;
    selected = 0;
    unkb2 = 1;
    unk288 = 0;
    unk28c = 0;
    unk290 = 50.0f;
    unk294 = 0.0f;
    unk298 = 0.0f;
    unk29c = 0.0f;
    unk2a0 = 100.0f;
    unk101 = 0;
}

s32 func_003514E0(ConfigFrameWindow* object, u32 associated)
{
    object->FieldMenuWindow::create_container(associated, 16.0f, 72.0f, 11);
    object->frame = new (0) LibPanel;
    lib_panel_init_rectangle(object->frame, 0, 0.0f, 0.0f, 608.0f, 400.0f, 88.0f);
    lib_container_attach_widget(object->window_container, object->frame);
    return 1;
}

ConfigFrameWindow::~ConfigFrameWindow()
{
}

void func_00351610(ConfigMessageWindow* object, s32 key)
{
    if (key >= 0x1FA4 && key < 0x1FC8)
    {
        object->scroll_phase = 0;
        object->initial_pause_frames = 0;
        lib_text_set_resource(object->text, object->source, key, 1);
        object->extent = lib_text_measure_bounds(object->text)->width;

        if (key == 0x1FB8 || key == 0x1FBA)
        {
            object->key = key;
            object->active = 1;
        }
        else
        {
            object->active = 0;
        }
    }
}

void func_003516B0(ConfigMessageWindow* object)
{
    LibTextWidget* text = object->text;
    float x = text->rect.x;
    float y = text->rect.y;
    float width = text->rect.width;
    float height = text->rect.height;

    if (object->scroll_phase == 0)
    {
        set_widget_rectangle(text, object->initial_text_x, y, width, height);
        object->initial_pause_frames++;

        if (!((float)object->initial_pause_frames <= 120.0f))
        {
            object->initial_pause_frames = 0;
            object->scroll_phase = 1;
        }

        return;
    }

    x -= 108.0f * g_frame_seconds;

    if (x < object->clip_x - object->extent)
    {
        x = 2.0f + (object->clip_x + object->clip_width);

        if (object->active == 1)
        {
            if (object->key == 0x1FB8)
            {
                object->show_help(0x1FBA);
            }
            else
            {
                object->show_help(0x1FB8);
            }

            object->scroll_phase = 1;
        }
    }

    set_widget_rectangle(object->text, x, y, width, height);
}

s32 func_00351820(ConfigMessageWindow* object, u32 associated)
{
    object->source = associated;

    if (object->source == 0)
    {
        return 0;
    }

    object->FieldMenuWindow::create_container(associated, 16.0f, 16.0f, 19);
    object->text = new (0) LibTextWidget;
    LibScissorWidget* clip = new (0) LibScissorWidget;
    LibScissorWidget* reset_clip = new (0) LibScissorWidget;

    if (object->text == 0 || clip == 0 || reset_clip == 0)
    {
        return 0;
    }

    LibTextWidget* label = new (0) LibTextWidget;
    lib_text_init_resource_rectangle(label, associated, 0x1F40, 0, 16.0f, 6.0f, 0.0f, 0.0f);
    lib_container_attach_widget(object->window_container, label);
    func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->texts), label);
    LibTextWidget* hint = new (0) LibTextWidget;
    lib_text_init_resource_rectangle(hint, associated, 0x1F41, 0, 36.0f, 40.0f, 0.0f, 0.0f);
    hint->set_scale(0.65f, 0.65f);
    lib_container_attach_widget(object->window_container, hint);
    func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->texts), hint);
    object->label_width = lib_text_measure_bounds(label)->width;
    object->clip_x = 18.0f + object->label_width;
    object->clip_width = 640.0f - (16.0f + shifted_position(object->clip_x, 32.0f));
    object->initial_text_x = 24.0f + object->label_width;
    lib_scissor_init_rectangle(clip, object->clip_x, 0.0f, object->clip_width, 56.0f);
    lib_container_attach_widget(object->window_container, clip);
    func_00352C40(reinterpret_cast<ConfigListOwner*>(&object->scissors), clip);
    lib_text_init_resource_rectangle(object->text, associated, 0x1FA4, 0, object->initial_text_x, 6.0f, 0.0f, 0.0f);
    lib_container_attach_widget(object->window_container, object->text);
    func_00352AF0(reinterpret_cast<ConfigListOwner*>(&object->texts), object->text);
    lib_scissor_init_reset(reset_clip, 1);
    lib_container_attach_widget(object->window_container, reset_clip);
    func_00352C40(reinterpret_cast<ConfigListOwner*>(&object->scissors), reset_clip);
    object->show_help(0x1FA4);
    return 1;
}

ConfigMessageWindow::~ConfigMessageWindow()
{
}

s32 func_00351C30(ConfigPreviewWindow* object, u32 associated)
{
    object->FieldMenuWindow::create_container(associated, 16.0f, 16.0f, 20);
    object->resources[0] = new (0) ItemCreationOptionResourceDisplay;
    object->resources[1] = new (0) ItemCreationOptionResourceDisplay;
    object->resources[2] = new (0) ItemCreationOptionResourceDisplay;
    void* allocation = field_get_aligned_allocation(g_menu_runtime->resources, 11);
    object->resources[0]->image_buffer = allocation;
    object->resources[1]->image_buffer = allocation;
    object->resources[2]->image_buffer = allocation;
    object->resources[0]->image_slot = 11;
    object->resources[1]->image_slot = 11;
    object->resources[2]->image_slot = 11;
    initialize_preview_resource(object->resources[0], field_find_resource_record(g_menu_runtime->resources, 5), 0.0f, 0.0f);
    initialize_preview_resource(object->resources[1], field_find_resource_record(g_menu_runtime->resources, 6), 256.0f, 0.0f);
    initialize_preview_resource(object->resources[2], field_find_resource_record(g_menu_runtime->resources, 7), 512.0f, 0.0f);
    lib_container_attach_widget(object->window_container, object->resources[0]);
    lib_container_attach_widget(object->window_container, object->resources[1]);
    lib_container_attach_widget(object->window_container, object->resources[2]);
    object->display = new (0) ItemCreationOptionResourceDisplay;
    object->display->image_buffer = field_get_aligned_allocation(g_menu_runtime->resources, 12);
    object->display->image_slot = 12;
    initialize_preview_resource(object->display, field_find_resource_record(g_menu_runtime->resources, 0), 120.0f, 104.0f);
    ItemCreationOptionResourceDisplay* display = object->display;
    display->animation.scale_y = 1.4f;
    display->animation.scale_x = 1.4f;
    display->needs_redraw = 1;
    lib_container_attach_widget(object->window_container, object->display);
    return 1;
}

ConfigPreviewWindow::~ConfigPreviewWindow()
{
}

void func_00351FD0(ConfigController* object)
{
    ConfigPreviewWindow* window = object->preview_window;

    if (window != 0)
    {
        s32 flag = 0;
        FieldRuntimeSections* sections = (FieldRuntimeSections*)resident_get_entry_table(resident_get_system());

        if (sections != 0)
        {
            ConfigPreviewSection* values = reinterpret_cast<ConfigPreviewSection*>(resident_find_entry(sections, 1));

            if (values != 0)
            {
                flag = values->flag;
            }
        }

        if (window->display != 0)
        {
            set_preview_origin(window->display, 128.0f, 128.0f);
            set_widget_position(window->display, 320.0f, 240.0f);

            if (flag != 0)
            {
                set_preview_scale(window->display, 1.05f, 1.4f);
            }
            else
            {
                set_preview_scale(window->display, 1.4f, 1.4f);
            }
        }
    }
}

void func_003520B0(void* object)
{
}

void func_003520C0(ConfigControlReceiver* object)
{
    if (object->resource)
    {
        lib_release_resource_slot(g_field_runtime, object->resource);
    }

    lib_object_detach_owner(object);
    object->release();
}

void func_00352110(void* object)
{
    resident_enqueue_object(g_resident_release_queues, object);
}

s32 func_00352130(ConfigController* object)
{
    ConfigPreviewWindow* preview = new (0) ConfigPreviewWindow;
    ConfigMessageWindow* message = new (0) ConfigMessageWindow;
    ConfigOptions* options = new (0) ConfigOptions;
    object->frame_window = new (0) ConfigFrameWindow;
    object->preview_window = preview;
    preview->create_widgets(object->resource);
    preview->set_parent_window(0);
    object->FieldMenuController::add_child(preview);
    message->create_widgets(object->resource);
    message->set_parent_window(preview);
    object->help = message;
    object->FieldMenuController::add_child(message);
    object->frame_window->create_widgets(object->resource);
    object->FieldMenuController::add_child(object->frame_window);
    options->controller = object;
    options->create_widgets(object->resource);
    options->set_parent_window(message);
    object->FieldMenuController::add_child(options);
    object->focus = options;
    object->ready = 1;
    return 1;
}

s32 func_00352330(ConfigControlReceiver* object, void* buffer)
{
    if (buffer == 0)
    {
        return 0;
    }

    ConfigAlignedResource* aligned = aligned_config_resource(buffer);
    s32 size = aligned->size + 0x80;
    void* saved_heap = resident_get_allocation_heap();
    void* heap = g_field_context_ref->context->resident_heap;
    void* memory = resident_heap_allocate(heap, size);

    if (memory != 0)
    {
        resident_heap_release(memory);
        resident_exchange_allocation_heap(heap);
    }

    object->resource = lib_load_resource_slot(g_field_runtime, aligned);
    resident_exchange_allocation_heap(saved_heap);
    return object->init_windows();
}

s32 func_003523F0(void* object)
{
    return 1;
}

ConfigController::~ConfigController()
{
}

ConfigController::ConfigController()
{
    resource = 0;
    ready = 0;
    preview_window = 0;
}

/** @brief Called once the position reaches the target; the base version does nothing. */
void LibMovementState::on_arrived()
{
}

s32 func_003524B0(void* object)
{
    return 0;
}

s32 func_003524C0(void* object)
{
    return 0;
}

void func_003524D0(void* object)
{
}

void func_003524E0(void* object)
{
}

void func_003524F0(void* object)
{
}

s32 func_00352500(void* object)
{
    return 4;
}

u8 func_00352510(void* object)
{
    return ((ConfigInputFields*)object)->field_38;
}

void func_00352520(void* object, u32 value)
{
    ((ConfigInputFields*)object)->field_24 = value;
}

void func_00352530(void* object, s8 value)
{
    ((ConfigInputFields*)object)->field_28 = value;
}

s8 func_00352540(void* object)
{
    return ((ConfigInputFields*)object)->field_28;
}

s32 func_00352550(void* object)
{
    return 0;
}

s32 func_00352560(void* object)
{
    return 0;
}

void func_00352570(void* object)
{
}

s32 func_00352580(void* object)
{
    return 0;
}

void func_00352590(void* object)
{
}

void func_003525A0(void* object)
{
}

void func_003525B0(void* object)
{
}

s32 func_003525C0(void* object)
{
    return 0;
}

s32 func_003525D0(void* object)
{
    return 0;
}

s32 func_003525E0(void* object)
{
    return 0;
}

void func_003525F0(void* object)
{
}

void func_00352600(ConfigListOwner* list, void* value)
{
    ConfigNode* node = new (0) ConfigNode;

    if (node != 0)
    {
        ConfigNode* tail;
        node->value = value;
        node->next = 0;
        tail = list->head;

        while (tail->next != 0)
        {
            tail = tail->next;
        }

        tail->next = node;
        list->count++;
    }
}

ConfigNode* func_00352690(ConfigListOwner* owner, s32 index)
{
    ConfigNode* node = owner->head->next;
    s32 i;

    for (i = 0; i < index; i++)
    {
        if (node == 0)
        {
            return 0;
        }

        node = node->next;
    }

    return node;
}

ConfigList182210::ConfigList182210()
{
    head = new (0) ConfigNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

ConfigList182210::~ConfigList182210()
{
    func_00352860(this);

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

void func_003527D0(ConfigListOwner* list, void* value)
{
    ConfigNode* node = new (0) ConfigNode;

    if (node != 0)
    {
        ConfigNode* tail;
        node->value = value;
        node->next = 0;
        tail = list->head;

        while (tail->next != 0)
        {
            tail = tail->next;
        }

        tail->next = node;
        list->count++;
    }
}

void func_00352860(ConfigList182210* object)
{
    ConfigNode* node = object->head->next;

    if (node == 0)
    {
        return;
    }

    while (node != 0)
    {
        ConfigNode* next = node->next;
        delete node;
        node = next;
    }

    object->head->next = 0;
    object->count = 0;
}

ConfigNode* func_003528E0(ConfigListOwner* owner, s32 index)
{
    ConfigNode* node = owner->head->next;
    s32 i;

    for (i = 0; i < index; i++)
    {
        if (node == 0)
        {
            return 0;
        }

        node = node->next;
    }

    return node;
}

void func_00352920(ConfigListOwner* list, void* value)
{
    ConfigNode* node = new (0) ConfigNode;

    if (node != 0)
    {
        ConfigNode* tail;
        node->value = value;
        node->next = 0;
        tail = list->head;

        while (tail->next != 0)
        {
            tail = tail->next;
        }

        tail->next = node;
        list->count++;
    }
}

ConfigNode* func_003529B0(ConfigListOwner* owner, s32 index)
{
    ConfigNode* node = owner->head->next;
    s32 i;

    for (i = 0; i < index; i++)
    {
        if (node == 0)
        {
            return 0;
        }

        node = node->next;
    }

    return node;
}

ConfigList182200::ConfigList182200()
{
    head = new (0) ConfigNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

ConfigList182200::~ConfigList182200()
{
    func_00352B80(this);

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

void func_00352AF0(ConfigListOwner* list, void* value)
{
    ConfigNode* node = new (0) ConfigNode;

    if (node != 0)
    {
        ConfigNode* tail;
        node->value = value;
        node->next = 0;
        tail = list->head;

        while (tail->next != 0)
        {
            tail = tail->next;
        }

        tail->next = node;
        list->count++;
    }
}

void func_00352B80(ConfigList182200* object)
{
    ConfigNode* node = object->head->next;

    if (node == 0)
    {
        return;
    }

    while (node != 0)
    {
        ConfigNode* next = node->next;
        delete node;
        node = next;
    }

    object->head->next = 0;
    object->count = 0;
}

ConfigNode* func_00352C00(ConfigListOwner* owner, s32 index)
{
    ConfigNode* node = owner->head->next;
    s32 i;

    for (i = 0; i < index; i++)
    {
        if (node == 0)
        {
            return 0;
        }

        node = node->next;
    }

    return node;
}

void func_00352C40(ConfigListOwner* list, void* value)
{
    ConfigNode* node = new (0) ConfigNode;

    if (node != 0)
    {
        ConfigNode* tail;
        node->value = value;
        node->next = 0;
        tail = list->head;

        while (tail->next != 0)
        {
            tail = tail->next;
        }

        tail->next = node;
        list->count++;
    }
}

void func_00352CD0(ConfigListOwner* list, void* value)
{
    ConfigNode* node = new (0) ConfigNode;

    if (node != 0)
    {
        ConfigNode* tail;
        node->value = value;
        node->next = 0;
        tail = list->head;

        while (tail->next != 0)
        {
            tail = tail->next;
        }

        tail->next = node;
        list->count++;
    }
}
