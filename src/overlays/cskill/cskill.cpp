#include "overlays/lib/dma_callbacks_inlines.h"
#include "include_asm.h"
#include "sdk/main/libc_00137250.h"
#include "clamp.h"
#include "overlays/cskill/text.h"
#include "main/resident_data.h"
#include "overlays/1067-00/grid_marker.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/character.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/multiline_text.h"
#include "overlays/lib/moving_widget.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/lib/list_indicator_inlines.h"
#include "overlays/lib/marker_widget_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "overlays/1067-00/packet_drawer.h"
#include "overlays/1067-00/window_base.h"
#include "overlays/1067-00/resource_widgets.h"
#include "overlays/1067-00/menu_runtime.h"

#define SKILL_FLAG_ENCODING_MASK 0x7DE3F7E3
#define SKILL_TACTICAL_CHECKSUM_SEED 0x8D3C43F9
#define SKILL_TACTICAL_STATE_XOR_KEY 0x77

/** GIF tag FLG value for REGLIST mode: each loop holds one 64-bit value per listed register. */
#define GIF_TAG_REGLIST ((u64)1 << 58)

#define GIF_REGISTER_NOP 0xF
#define SKILL_GAUGE_RESERVED_QUADWORDS 26
#define SKILL_GAUGE_PRIM 0x24C
#define SKILL_GAUGE_SHADOW_COLOR 0x70101010
#define SKILL_GAUGE_EMPTY_COLOR 0x800838C0

/** Message keys in the skill menu bank (resource 89). */
enum SkillMessageKey
{
    SKILL_MSG_TITLE = 0x1770,
    SKILL_MSG_BATTLE_SETUP_HELP = 0x1771,
    SKILL_MSG_SYMBOLOGY_TARGET_HELP = 0x1774,
    SKILL_MSG_SYMBOLOGY_ENABLE_HELP = 0x1775,
    SKILL_MSG_STATUS = 0x1776,
    SKILL_MSG_BATTLE = 0x1777,
    SKILL_MSG_TACTICAL = 0x1778,
    SKILL_MSG_CP = 0x1787,
    SKILL_MSG_NONE = 0x178A,
    SKILL_MSG_SWITCH_ON_OFF = 0x1791,
    SKILL_MSG_DETAILED_SETUP = 0x1792,
    SKILL_MSG_CONFIRM_END_SETUP = 0x1793,
    SKILL_MSG_SKILL = 0x1794,
    SKILL_MSG_BLANK = 0x1795,
    SKILL_MSG_INITIATE = 0x1797,
    SKILL_MSG_YES = 0x1798,
    SKILL_MSG_NO = 0x1799,
    SKILL_MSG_MP = 0x179A,
    SKILL_MSG_SYMBOLOGY_LEVEL = 0x179B,
    SKILL_MSG_MASTERY = 0x179C,
    SKILL_MSG_MP_EXPENDITURE = 0x179D,
    SKILL_MSG_HP_COST = 0x17C3,
    SKILL_MSG_MP_COST = 0x17C4,
    SKILL_MSG_SYMBOLOGY_TITLE = 0x17C7,
    SKILL_MSG_SYMBOLOGY_LABEL = 0x17C8,
    SKILL_MSG_NAME_BASE = 0x18FF,
    SKILL_MSG_SKILL_DESCRIPTION_BASE = 0x19C7,
    SKILL_MSG_INVALID_DESCRIPTION = 0x1A62,
    SKILL_MSG_STATUS_HELP_BASE = 0x1A91,
    SKILL_MSG_TACTICAL_NAME_BASE = 0x1A9C,
    SKILL_MSG_TACTICAL_HELP_BASE = 0x1AA3,
    SKILL_MSG_AURA_NAME_BASE = 0x1AAA,
    SKILL_MSG_AURA_HELP_BASE = 0x1AB0,
    SKILL_MSG_DAMAGE_CONVERSION_NAME_BASE = 0x1AB8,
    SKILL_MSG_DAMAGE_CONVERSION_HELP_BASE = 0x1ABA
};

/** One-based symbology IDs used by the character spell table and message bank. */
enum SkillSymbologyId
{
    SKILL_SYMBOLOGY_FAIRIE_LIGHT = 3,
    SKILL_SYMBOLOGY_HEALING = 18,
    SKILL_SYMBOLOGY_ANTIDOTE = 19,
    SKILL_SYMBOLOGY_CURE_CONDITION = 20,
    SKILL_SYMBOLOGY_RESTORATION = 27
};

/** One-based Anti-Attack Aura types in the character's saved tactical state. */
enum SkillAuraType
{
    SKILL_AURA_STANDARD = 1,
    SKILL_AURA_TWO_WAY,
    SKILL_AURA_RING_WAVE,
    SKILL_AURA_HOMING,
    SKILL_AURA_WIDE_AREA_HOMING,
    SKILL_AURA_REGENERATION,
    SKILL_AURA_STAR_GUARD
};

/** Absolute saved Damage Conversion state values. */
enum SkillDamageConversionDirection
{
    SKILL_DAMAGE_CONVERSION_PRESERVE_HP = 1,
    SKILL_DAMAGE_CONVERSION_PRESERVE_MP
};

/** Display modes for the paired tactical detail grids. */
enum SkillTacticalDetailMode
{
    SKILL_TACTICAL_DETAILS_AURA,
    SKILL_TACTICAL_DETAILS_CONVERSION,
    SKILL_TACTICAL_DETAILS_HIDDEN
};

/** Indices in the character's protected tactical skill-state array. */
enum SkillTacticalMode
{
    SKILL_TACTICAL_TAUNT,
    SKILL_TACTICAL_SCAN_ENEMY,
    SKILL_TACTICAL_BERSERK,
    SKILL_TACTICAL_COMBAT_TRAINING,
    SKILL_TACTICAL_ANTI_ATTACK_AURA,
    SKILL_TACTICAL_DAMAGE_CONVERSION,
    SKILL_TACTICAL_CURE_CONDITION,
    SKILL_TACTICAL_MODE_COUNT
};

/** Partial 0xC4-byte character record with checksum-protected flags, HP and MP. */
typedef struct SkillCharacterStats
{
    s16 character_id;
    s16 stat_limit_type;
    u8 unk04[4];
    u32 encoded_flags;
    s32 encoded_experience;
    u32 encoded_base_hp;
    u32 encoded_max_hp;
    u32 encoded_hp;
    u32 encoded_base_mp;
    u32 encoded_max_mp;
    u32 encoded_mp;
    u8 unk28[0x60];
    u32 flags_experience_checksum;
    u32 hp_checksum;
    u32 mp_checksum;
    u8 unk94[0x14];
    u32 checksum_salt;
    u8 unkac[0x18];

    /**
     * @brief Decode the protected flag word.
     * @return Flags, or five when the check word is invalid.
     */
    u32 get_flags() const
    {
        s32 experience = encoded_experience;

        if (flags_experience_checksum != (checksum_salt ^ (experience ^ (encoded_flags + checksum_salt))))
        {
            return 5;
        }

        return encoded_flags ^ SKILL_FLAG_ENCODING_MASK;
    }
} SkillCharacterStats;

/** Partial menu resource header; resource buffers begin on a 128-byte boundary. */
struct SkillAlignedResource
{
    u8 unk00[0x40];
    s32 size;
};

/** Four-float position with a zero-initializing default constructor. */
typedef struct SkillVector4
{
    /** @brief Initialize every position component to zero. */
    SkillVector4()
    {
        x = y = z = w = 0.0f;
    }

    /**
     * @brief Initialize a position from its components.
     * @param x_value Horizontal component.
     * @param y_value Vertical component.
     * @param z_value Depth component.
     * @param w_value Fourth component.
     */
    SkillVector4(float x_value, float y_value, float z_value, float w_value)
    {
        x = x_value;
        y = y_value;
        z = z_value;
        w = w_value;
    }

    float x;
    float y;
    float z;
    float w;
} SkillVector4;

struct SkillCharacterEquipment;

/** Selected spell description, mastery, and MP expenditure. */
struct SkillSymbologyHelpWindow : public FieldMenuWindow
{
    /** @brief Initialize the window links and display state. */
    SkillSymbologyHelpWindow();

    /** @brief Release the window base and its display lists. */
    virtual ~SkillSymbologyHelpWindow();

    /**
     * @brief Initialize the window displays.
     * @param associated Full resource source word.
     * @return Initialization result.
     */
    virtual s32 create_widgets(u32 associated);

    FieldRecordSelection* selection;
    LibMultilineText* description;
    LibTextWidget* mastery_label;
    LibNumberWidget* mastery_value;
    LibTextWidget* mp_cost_label;
    LibNumberWidget* mp_cost_value;
};

/** Partial symbology character display with name, MP, and character navigation. */
struct SkillSymbologyCharacterWindow : public FieldMenuWindow
{
    /** @brief Initialize the window links and display state. */
    SkillSymbologyCharacterWindow();

    /** @brief Release the window base and its display lists. */
    virtual ~SkillSymbologyCharacterWindow();

    /**
     * @brief Refresh the selected character's MP display.
     */
    virtual void update();

    /**
     * @brief Initialize the window displays.
     * @param associated Full resource source word.
     * @return Initialization result.
     */
    virtual s32 create_widgets(u32 associated);

    FieldRecordSelection* selection;
    LibStringLabel* character_name;
    LibTextWidget* mp_label;
    LibNumberWidget* mp_value;
    LibTextWidget* symbology_level_label;
    LibNumberWidget* symbology_level_value;
    ItemCreationClass174C40* left_character_icon;
    ItemCreationClass174C40* right_character_icon;
    ItemCreationOptionResourceDisplay* condition_markers[3];
    struct CharacterMarkerPair
    {
        ItemCreationOptionResourceDisplay* available;
        ItemCreationOptionResourceDisplay* unavailable;
    } character_markers[8];
    u8 character_slots[8];
    u8 show_party;
};

/** Resource window owning the paired resource displays. */
struct SkillResourceWindow : FieldMenuWindow
{
    /** @brief Initialize the window and clear its initial state. */
    SkillResourceWindow()
    {
        unka8 = 0;
    }

    /** @brief Destroy the window base and its display lists. */
    virtual ~SkillResourceWindow();

    /** @brief Leave the resource-window drawing state unchanged. */
    virtual void update();

    /**
     * @brief Initialize the display widgets.
     * @param associated Full resource source word.
     * @return Initialization result.
     */
    virtual s32 create_widgets(u32 associated);

    u32 unka8;
};

/** Message window associated with the status display. */
struct SkillStatusMessageWindow : FieldMenuWindow
{
    /** @brief Initialize the window and clear its initial state. */
    SkillStatusMessageWindow()
    {
    }

    /** @brief Destroy the window base and its display lists. */
    virtual ~SkillStatusMessageWindow();

    /**
     * @brief Handle a window message key.
     * @param key Signed message key.
     */
    virtual void show_help(s32 key);

    /**
     * @brief Initialize the display widgets.
     * @param associated Full resource source word.
     * @return Initialization result.
     */
    virtual s32 create_widgets(u32 associated);
};

/** Message window associated with the mode display. */
struct SkillModeMessageWindow : FieldMenuWindow
{
    /** @brief Initialize the window and clear its initial state. */
    SkillModeMessageWindow()
    {
    }

    /** @brief Destroy the window base and its display lists. */
    virtual ~SkillModeMessageWindow();

    /**
     * @brief Handle a window message key.
     * @param key Signed message key.
     */
    virtual void show_help(s32 key);

    /**
     * @brief Initialize the display widgets.
     * @param associated Full resource source word.
     * @return Initialization result.
     */
    virtual s32 create_widgets(u32 associated);
};

struct SkillStatusAttachment;

/** Detailed tactical settings with Aura and Damage Conversion grids. */
struct SkillTacticalDetailWindow : public FieldMenuWindow
{
    /** @brief Initialize both detail grids, the conversion labels and empty selection state. */
    SkillTacticalDetailWindow();

    /** @brief Release the conversion labels and destroy the window base. */
    virtual ~SkillTacticalDetailWindow();

    /** @brief Move the active grid in direction zero. */
    virtual void on_up_repeat();

    /** @brief Move the active grid in direction one. */
    virtual void on_down_repeat();

    /** @brief Cancel the active grid. */
    virtual void on_left_repeat();

    /**
     * @brief Process the active grid selection.
     * @return Selection event code.
     */
    virtual u8 on_confirm();

    /**
     * @brief Restore the associated window.
     * @return Two after restoring the window, or three when absent.
     */
    virtual u8 on_cancel();

    /**
     * @brief Leave the grid selection unchanged.
     * @return Zero.
     */
    virtual s32 on_l2_repeat();

    /**
     * @brief Leave the grid selection unchanged.
     * @return Zero.
     */
    virtual s32 on_r2_repeat();

    /**
     * @brief Initialize both grids.
     * @param associated Full resource source word.
     * @return One on success; zero on allocation failure.
     */
    virtual s32 create_widgets(u32 associated);

    FieldGridSelector* aura_grid;
    FieldGridSelector* conversion_grid;
    FieldGridUnderline* aura_cursor;
    FieldGridUnderline* conversion_cursor;
    s16 mode;
    u8 unkba[2];
    FieldRecordSelection* records;
    float aura_row_spacing;
    float conversion_row_spacing;
    SkillList183C38 conversion_labels;
    u8 aura_indices[7];
    u8 conversion_selected[2];
    u8 unkdd[3];
    LibSelectionBox* aura_selection_marker;
    LibSelectionBox* conversion_selection_marker;
    float aura_x;
    float aura_y;
    float conversion_x;
    float conversion_y;
    u8 aura_row_count;
    u8 unkf9[3];
    SkillController* owner;
};

/** Mode window with its selection, positions, display lists, and row values. */
struct SkillModeSelection : public FieldMenuWindow
{
    /**
     * @brief Initialize the mode rows, owned list, and controller link.
     * @param owner Window controller.
     */
    SkillModeSelection(SkillController* owner);

    /** @brief Destroy the mode list and base display lists. */
    virtual ~SkillModeSelection();

    /** @brief Update the active mode window and its list indicator. */
    virtual void update();

    /**
     * @brief Ignore the supplied message key.
     * @param key Unused signed message key.
     */
    virtual void show_help(s32 key);

    /** @brief Move the mode selection in direction zero. */
    virtual void on_up_repeat();

    /** @brief Move the mode selection in direction one. */
    virtual void on_down_repeat();

    /**
     * @brief Process the selected mode entry.
     * @return Mode selection event code.
     */
    virtual u8 on_confirm();

    /**
     * @brief Cancel skill selection and restore battle setup focus.
     * @return Zero when inactive, otherwise two.
     */
    virtual u8 on_cancel();

    /**
     * @brief Move to the preceding page of mode entries.
     * @return Zero after processing.
     */
    virtual s32 on_l1_repeat();

    /**
     * @brief Move to the following page of mode entries.
     * @return Zero after processing.
     */
    virtual s32 on_r1_repeat();

    /**
     * @brief Leave the mode window unchanged.
     * @return Zero.
     */
    virtual s32 on_l2_repeat();

    /**
     * @brief Leave the mode window unchanged.
     * @return Zero.
     */
    virtual s32 on_r2_repeat();

    /**
     * @brief Initialize the window displays.
     * @param associated Full resource source word.
     * @return Initialization result.
     */
    virtual s32 create_widgets(u32 associated);

    u8 state;
    u8 animation_mode;
    u8 unkaa[2];
    float scroll_step;
    float scroll_frames_remaining;
    FieldGridSelector* selection;
    SkillVector4 name_column_position;
    SkillVector4 cp_column_position;
    FieldTextUnderline* selection_marker;
    FieldRecordSelection* record_selection;
    u32 unke0;
    s16 mode;
    u8 unke6[2];
    s32 skill_name_keys[42];
    u8 unk190[42];
    u8 row_cp_costs[42];
    u8 row_enabled[42];
    u8 unk20e[2];
    SkillList183C48 cp_rows;
    float row_spacing;
    float list_x;
    float row_height;
    LibListIndicator* scroll_indicator;
    float scroll_range;
    u32 candidate_skill_ids[42];
    s32 item_count;
    s32 count;
    LibTextWidget* cp_heading;
    u8 visible;
    u8 unk2e5[3];
    SkillController* owner;
};
/** Partial window with a grid-choice callback after its Field virtual interface. */
struct SkillGridChoice : public FieldMenuWindow
{
    /** @brief Initialize an empty grid choice with no selected entry. */
    SkillGridChoice();

    /** @brief Release the window base and optionally its storage. */
    virtual ~SkillGridChoice();

    /**
     * @brief Create the choice panel, text widgets, and two-entry grid.
     * @param associated Full resource source word.
     * @param x Horizontal coordinate.
     * @param y Vertical coordinate.
     * @param code Base display code.
     * @return One after setup, or zero when an allocation fails.
     */
    virtual s32 create_container(u32 associated, float x, float y, s32 code);

    /** @brief Refresh the current grid choice. */
    virtual void update();

    /**
     * @brief Leave the current choice message unchanged.
     * @param text_key Unused message key.
     */
    virtual void show_help(s32 text_key);

    /** @brief Move the choice grid in direction zero. */
    virtual void on_up_repeat();

    /** @brief Move the choice grid in direction one. */
    virtual void on_down_repeat();

    /**
     * @brief Process the current choice.
     * @return Choice event code.
     */
    virtual u8 on_confirm();

    /**
     * @brief Cancel the choice window.
     * @return Two after queuing cancellation.
     */
    virtual u8 on_cancel();

    /**
     * @brief Handle the current grid choice.
     * @param selected Selected grid index.
     */
    virtual void create_widgets(s16 selected);

    FieldGridSelector* selection;
    s16 selected;
};

struct SkillSecondarySelection : FieldMenuWindow
{
    /** @brief Initialize the window and clear its initial state. */
    SkillSecondarySelection()
    {
        owner = 0;
        selection = 0;
        previous = 0;
        code = 0;
        state = 0;
        status = 0;
        status_skills = 0;
        status_rows = 0;
        mode_query = 0;
        cursor = 0;
    }

    /** @brief Destroy the window base and its display lists. */
    virtual ~SkillSecondarySelection();

    /** @brief Refresh the visible window state. */
    virtual void update();

    /**
     * @brief Handle a window message key.
     * @param key Signed message key.
     */
    virtual void show_help(s32 key);

    /** @brief Refresh the associated owner and reset the selection state. */
    virtual void on_focus_returned();

    /** @brief Move the selection in direction zero. */
    virtual void on_up_repeat();

    /** @brief Move the selection in direction one. */
    virtual void on_down_repeat();

    /**
     * @brief Process the selected window.
     * @return Selection event code.
     */
    virtual u8 on_confirm();

    /**
     * @brief Open the grid choice.
     * @return Selection event code.
     */
    virtual u8 on_cancel();

    /**
     * @brief Cycle the status record in direction zero.
     * @return Selection event code.
     */
    virtual s32 on_l2_repeat();

    /**
     * @brief Cycle the status record in direction one.
     * @return Selection event code.
     */
    virtual s32 on_r2_repeat();

    /**
     * @brief Initialize the display widgets.
     * @param associated Full resource source word.
     * @return Initialization result.
     */
    virtual s32 create_widgets(u32 associated);

    SkillController* owner;
    FieldGridSelector* selection;
    s16 code;
    s16 previous;
    s16 direction;
    u8 state;
    u8 unkb7;
    SkillCharacterWindow* status;
    FieldGridUnderline* cursor;
    SkillStatusSkillWindow* status_skills;
    SkillBattleSetupWindow* status_rows;
    SkillTacticalWindow* mode_query;
};

/** HP, MP, Attack, and Defense skill levels and next-level SP costs. */
struct SkillStatusSkillWindow : public FieldMenuWindow
{
    /** @brief Initialize the window links and display state. */
    SkillStatusSkillWindow();

    /** @brief Release the window base and its display lists. */
    virtual ~SkillStatusSkillWindow();

    /** @brief Refresh status-skill help and the next HP or MP increase. */
    virtual void update();

    /**
     * @brief Move the four-row grid in direction zero and update its row colors and cursor.
     */
    virtual void on_up_repeat();

    /**
     * @brief Move the four-row grid in direction one and update its row colors and cursor.
     */
    virtual void on_down_repeat();

    /** @brief Process the selected entry. */
    virtual u8 on_confirm();

    /**
     * @brief Reset the four row colors and return to the associated window.
     * @return Two after switching windows, or zero while the grid is inactive.
     */
    virtual u8 on_cancel();

    /**
     * @brief Retreat the selected record through the active controller.
     * @return Byte event code zero or four.
     */
    virtual s32 on_l2_repeat();

    /**
     * @brief Advance the selected record through the active controller.
     * @return Byte event code zero or four.
     */
    virtual s32 on_r2_repeat();

    /**
     * @brief Initialize the window displays.
     * @param associated Full resource source word.
     * @return Initialization result.
     */
    virtual s32 create_widgets(u32 associated);

    FieldRecordSelection* records;
    FieldGridSelector* selection;
    FieldMenuWindow* message;
    SkillCharacterWindow* status;
    float row_spacing;
    float first_row_y;
    LibTextWidget* level_heading;
    LibTextWidget* next_level_heading;
    LibMarker* heading_separator;
    FieldGridUnderline* cursor;
    LibNumberWidget* skill_levels[4];
    LibNumberWidget* next_level_costs[4];
    LibTextWidget* max_level_labels[4];
    u8 visible;
};

/** Runtime callback state containing the active controller interface. */
struct SkillRuntimeCallbacks
{
    u8 unk00[0x14];
    FieldMenuController* controller;
    u8 unk18[2];
    u16 menu_kind;
};

/** Partial resident runtime view. */
struct SkillRuntime
{
    u8 unk00[4];
    SkillCharacterStats* characters;
    u8 unk08[4];
    FieldMenuOwner* owner;
    SkillRuntimeCallbacks* callbacks;
    u8 unk14[0xC];
    FieldBufferSlots* resources;
};

/** Linked node containing a pair of float values. */
typedef struct SkillPairListNode
{
    float first;
    float second;
    struct SkillPairListNode* next;

    /** @brief Initialize both stored values to zero. */
    SkillPairListNode()
    {
        second = 0.0f;
        first = 0.0f;
    }

    /** @brief Destroy a paired-value node. */
    ~SkillPairListNode()
    {
    }
} SkillPairListNode;

typedef struct SkillCharacterWindow : public FieldMenuWindow
{
    /**
     * @brief Initialize the status display and controller link.
     * @param owner Window controller.
     */
    SkillCharacterWindow(SkillController* owner);

    /** @brief Destroy the status window and its base display lists. */
    virtual ~SkillCharacterWindow();

    /** @brief Refresh the active status message. */
    virtual void update();

    /**
     * @brief Ignore the supplied message key.
     * @param key Unused signed message key.
     */
    virtual void show_help(s32 key);

    /**
     * @brief Initialize the window displays.
     * @param associated Full resource source word.
     * @return Initialization result.
     */
    virtual s32 create_widgets(u32 associated);

    FieldRecordSelection* selection;
    LibStringLabel* character_name;
    LibTextWidget* sp_label;
    LibTextWidget* level_label;
    LibTextWidget* mastery_label;
    LibTextWidget* next_level_label;
    LibTextWidget* cp_label;
    LibNumberWidget* assigned_cp_value;
    LibTextWidget* cp_separator;
    LibNumberWidget* available_cp_value;
    LibNumberWidget* sp_value;
    LibNumberWidget* mastery_values[3];
    LibTextWidget* max_level_label;
    u32 unke4[3];
    s32 cached_sp;
    u8 changed;
    u8 unkf5[3];
    SkillStatusSkillWindow* status_skills;
    SkillBattleSetupWindow* status_rows;
    SkillTacticalWindow* mode_query;
    SkillModeSelection* mode_window;
    SkillTacticalDetailWindow* tactical_details;
    LibWidget* first_display;
    LibWidget* second_display;
    ItemCreationOptionResourceDisplay* icons[8];
    u8 codes[8];
    u8 active;
    u8 unk13d[3];
    SkillController* owner;
} SkillCharacterWindow;

/** Character name, equipment and protected skill setup in the 0x114-byte save record. */
struct SkillCharacterEquipment
{
    s16 encoded_base_luck;
    s16 encoded_effective_luck;
    s16 encoded_luck;
    s16 encoded_base_stamina;
    s16 encoded_effective_stamina;
    s16 encoded_stamina;
    s16 encoded_equipment_slot_count;
    s16 encoded_slot_limit;
    s16 encoded_equipment_ids[4];
    s16 encoded_sp;
    s16 encoded_cp;
    u8 unk1c[4];
    char character_name[24];
    u8 battle_strategy;
    u8 previous_battle_strategy;
    u8 unk3a;
    u8 encoded_anti_attack_aura_mask;
    u8 encoded_status_skill_levels[5];
    u8 encoded_battle_skill_indices[6];
    u8 encoded_tactical_skill_states[7];
    s16 encoded_symbology_states[32];
    s16 encoded_battle_skill_mastery[42];
    u8 elemental_damage_responses[4];
    u8 attack_element_mask;
    u8 character_resource_variant;
    u32 luck_checksum;
    u32 stamina_checksum;
    u32 equipment_checksum;
    u32 sp_cp_checksum;
    u32 symbology_states_checksum;
    u32 battle_skill_mastery_checksum;
    u32 tactical_skill_states_checksum;
    u32 battle_skill_indices_checksum;
    u32 status_skill_levels_checksum;
    u32 checksum_salt;
    u32 unk110;
};

/** Coordinate selector with an owned pair list after its movement state. */
struct SkillCoordinateSelector : public LibMovingWidget
{
    /** @brief Initialize an empty coordinate list with no selected entry. */
    SkillCoordinateSelector()
    {
        selected = -1;
    }

    /** @brief Destroy the coordinate list and movement bases. */
    virtual ~SkillCoordinateSelector();

    /**
     * @brief Report the intrusive object kind.
     * @return Three.
     */
    virtual s32 get_default_list_kind();

    /** @brief Leave the default update hook unchanged. */
    virtual void update();

    /** @brief Leave the default notification hook unchanged. */
    virtual void render();

    SkillPairList184258 nodes;
    s32 selected;
};

/** Options window with a selector and its owned display list. */
struct SkillOptionsWindow : public FieldMenuWindow
{
    /** @brief Initialize an empty options window and its display list. */
    SkillOptionsWindow();

    /** @brief Release the display list and window base. */
    virtual ~SkillOptionsWindow();

    /** @brief Release the listed displays and window attachments. */
    virtual void destroy_window();

    /** @brief Refresh option display values. */
    virtual void update();

    /**
     * @brief Handle an unused message key.
     * @param key Message key.
     */
    virtual void show_help(s32 key);

    /** @brief Move the selector to the preceding row. */
    virtual void on_up_repeat();

    /** @brief Move the selector to the following row. */
    virtual void on_down_repeat();

    /** @brief Move the selector to the preceding entry. */
    virtual void on_left_repeat();

    /** @brief Move the selector to the following entry. */
    virtual void on_right_repeat();

    /**
     * @brief Apply the selected options.
     * @return Action status.
     */
    virtual u8 on_confirm();

    /**
     * @brief Restore the associated window.
     * @return Two after cancellation.
     */
    virtual u8 on_cancel();

    /**
     * @brief Create the option displays.
     * @param associated Full resource source word.
     * @return Setup status.
     */
    virtual s32 create_widgets(u32 associated);

    FieldRecordSelection* records;
    SkillCoordinateSelector* child;
    float x;
    float y;
    float row_height;
    SkillList184268 nested;
    LibNumberWidget* hp_values[8];
    LibNumberWidget* mp_values[8];
    LibNumberWidget* max_hp_values[8];
    LibNumberWidget* max_mp_values[8];
    LibStringLabel* labels[8];
    ItemCreationOptionResourceDisplay* indicators[8];
    ItemCreationOptionResourceDisplay* badges[8][4];
    s32 selected_kind;
    s32 selected_index;
};

/** Gauge origin, zeroed on construction. */
struct SkillGaugeOrigin
{
    /** @brief Start at the origin. */
    SkillGaugeOrigin()
    {
        x = y = 0.0f;
    }

    float x;
    float y;
};

/** Draw the paired HP and MP gauges for one character. */
struct SkillHpMpGaugeDrawer : public FieldPacketBuilder
{
    /** @brief Clear the origin, spacing and character link. */
    SkillHpMpGaugeDrawer()
    {
        origin.x = 0.0f;
        origin.y = 0.0f;
        row_spacing = 0.0f;
        character_id = 0;
        characters = 0;
    }

    /** @brief Release the drawing packet and base. */
    virtual ~SkillHpMpGaugeDrawer();

    /**
     * @brief Rebuild the drawing packet.
     * @param first Unused draw flag.
     * @param depth Unused drawing depth.
     * @param value Unused drawing value.
     */
    virtual void draw_packet(u32 first, u32 depth, float value);

    /** @brief Build the paired HP and MP gauge drawing packet. */
    void build_packet();

    SkillGaugeOrigin origin;
    float row_spacing;
    s16 character_id;
    u8 unk3e[2];
    SkillCharacterStats* characters;
};

/** Tactical skill selection with character links, row modes, and saved character rows. */
typedef struct SkillTacticalWindow : public FieldMenuWindow
{
    /** @brief Initialize tactical row positions, character links, and selection state. */
    SkillTacticalWindow();

    /** @brief Release the window base and its display lists. */
    virtual ~SkillTacticalWindow();

    /**
     * @brief Refresh the selection rows and clear the associated active window's grid-list flags.
     */
    virtual void update();

    /**
     * @brief Enable the selection display and show the current row's mode description.
     */
    virtual void on_focus_returned();

    /**
     * @brief Dispatch direction zero and refresh when the grid reports a change.
     */
    virtual void on_up_repeat();

    /**
     * @brief Dispatch direction one and refresh when the grid reports a change.
     */
    virtual void on_down_repeat();

    /**
     * @brief Apply an eligible selected mode and hide its status displays.
     * @return Zero when inactive or ineligible, three when unavailable, or one after applying the mode.
     */
    virtual u8 on_confirm();

    /**
     * @brief Save the mode-query choice, clear its pending state, and restore the associated window.
     * @return Zero while inactive, or two after completing the transition.
     */
    virtual u8 on_cancel();

    /**
     * @brief Store the cursor for the selected slot and apply its mode.
     * @return Zero when inactive or empty, three when the mode reports three, or one otherwise.
     */
    virtual u8 on_square();

    /**
     * @brief Save the mode-query choice and retreat to the preceding record.
     * @return Event code zero or four.
     */
    virtual s32 on_l2_repeat();

    /**
     * @brief Save the mode-query choice and advance the selected record.
     * @return Event code zero or four.
     */
    virtual s32 on_r2_repeat();

    /**
     * @brief Initialize the window displays.
     * @param associated Full resource source word.
     * @return Initialization result.
     */
    virtual s32 create_widgets(u32 associated);

    FieldGridSelector* selection;
    s16 unkac[5];
    s16 unkb6;
    float row_x;
    float row_y;
    float row_spacing;
    FieldRecordSelection* records;
    SkillTacticalPromptWindow* attachment;
    FieldGridUnderline* cursor;
    u8 active;
    u8 unkd1[3];
    s32 character_rows[12];
    s32 row_count;
    s16 row_modes[6];
    SkillController* parent;
} SkillTacticalWindow;

/** HP and MP gauge transform with drawing and DMA notification interfaces. */
struct SkillHpMpGauge : public FieldPacketDrawerTransform, public SkillHpMpGaugeDrawer
{
    /** @brief Initialize the gauge bases with release not yet queued. */
    SkillHpMpGauge()
    {
        queued_for_release = 0;
    }

    /** @brief Release the drawing and transform bases. */
    virtual ~SkillHpMpGauge();

    /** @brief Submit the drawing packet for DMA notification. */
    virtual void render();

    /** @brief Leave the default update state unchanged. */
    virtual void update();

    /**
     * @brief Report the transform kind.
     * @return Fourteen.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach and queue the gauge for release. */
    virtual void destroy();

    /** @brief Draw in the default bucket. */
    virtual void set_default_draw_bucket();

    /**
     * @brief Update gauge visibility and rebuild changed packets.
     * @param first Update enabled.
     * @param second Mark the packet changed.
     * @param third Allow drawing.
     */
    virtual void update_and_draw(bool first, bool second, bool third);

    /**
     * @brief Complete DMA notification processing.
     * @param value Unused notification value.
     */
    virtual void on_packet_complete(u32 value);

    /**
     * @brief Initialize the gauge transform.
     * @param code Transform code.
     * @param first First transform flag.
     * @param source Transform source.
     * @param x Unused first coordinate.
     * @param y Unused second coordinate.
     * @param z Third coordinate.
     * @return One.
     */
    virtual s32 initialize(s32 code, s32 first, void* source, float x, float y, float z);

    u8 queued_for_release;
};

typedef struct ListItem0035CCE0
{
    u8 unk00[0x18];
    SkillVector4 position;
    u8 unk28[0x14];
    u8 unk3c;
    u8 unk3d[2];
    u8 unk3f;
    u8 unk40[0x54];
    u32 unk94;
} ListItem0035CCE0;

/** Spell selection grid with two columns and 30 scrolling spell entries. */
typedef struct SkillSymbologyWindow : public FieldMenuWindow
{
    /** @brief Initialize the window links and display state. */
    SkillSymbologyWindow();

    /** @brief Release the window base and its display lists. */
    virtual ~SkillSymbologyWindow();

    /** @brief Refresh the window displays. */
    virtual void update();

    /**
     * @brief Set the selected display object's status to one.
     */
    virtual void on_focus_returned();

    /** @brief Move back two grid entries, scrolling the paired rows at the top edge. */
    virtual void on_up_repeat();

    /** @brief Advance two grid entries, scrolling the paired rows at the bottom edge. */
    virtual void on_down_repeat();

    /** @brief Move back one grid entry, scrolling the paired rows at the top edge. */
    virtual void on_left_repeat();

    /** @brief Advance one grid entry, scrolling the paired rows at the bottom edge. */
    virtual void on_right_repeat();

    /**
     * @brief Validate the selected entry and open its options window.
     * @return Zero while inactive, three for a rejected entry, or one after opening its options.
     */
    virtual u8 on_confirm();

    /**
     * @brief Open a grid-choice window or mark the receiver when its source is busy.
     * @return Two after opening or marking the source, otherwise zero without a loader or allocation.
     */
    virtual u8 on_cancel();

    /** @brief Refresh the selection display. */
    virtual u8 on_square();

    /**
     * @brief Move the paired display lists toward scroll position zero.
     * @return Zero.
     */
    virtual s32 on_l1();

    /**
     * @brief Advance the paired display lists toward scroll position 16.
     * @return Zero.
     */
    virtual s32 on_r1();

    /**
     * @brief Move to the previous symbology character when the spell grid is enabled.
     * @return Character change event, or zero when navigation is unavailable.
     */
    virtual s32 on_l2_repeat();

    /**
     * @brief Advance to the next symbology character when the spell grid is enabled.
     * @return Character change event, or zero when navigation is unavailable.
     */
    virtual s32 on_r2_repeat();

    /**
     * @brief Initialize the window displays.
     * @param associated Full resource source word.
     * @return Initialization result.
     */
    virtual s32 create_widgets(u32 associated);

    SkillSymbologyCharacterWindow* character_window;
    FieldRecordSelection* records;
    FieldGridSelector* selection;
    LibListIndicator* scroll_indicator;
    ItemCreationOptionResourceDisplay* spell_icons[30];
    LibTextWidget* spell_labels[30];
    FieldTextUnderline* cursor;
    s32 selected;
    s32 position;
    s32 shift;
} SkillSymbologyWindow;

typedef struct ListNode0035CCE0
{
    ListItem0035CCE0* value;
    struct ListNode0035CCE0* next;
} ListNode0035CCE0;

/** Six battle skill slots with paired labels, CP values, and selection state. */
typedef struct SkillBattleSetupWindow : public FieldMenuWindow
{
    /**
     * @brief Initialize both display lists, the value tables and controller link.
     * @param owner Window controller.
     */
    SkillBattleSetupWindow(SkillController* owner);

    /** @brief Release both owned display lists and the window base. */
    virtual ~SkillBattleSetupWindow();

    /** @brief Refresh the active row message. */
    virtual void update();

    /**
     * @brief Ignore the supplied message key.
     * @param key Unused signed message key.
     */
    virtual void show_help(s32 key);

    /** @brief Refresh the row positions and selected cursor. */
    virtual void on_focus_returned();

    /** @brief Move the row selection in direction zero. */
    virtual void on_up_repeat();

    /** @brief Move the row selection in direction one. */
    virtual void on_down_repeat();

    /**
     * @brief Open skill selection for the current battle slot.
     * @return Selection event one.
     */
    virtual u8 on_confirm();

    /**
     * @brief Restore the associated window.
     * @return Two after restoring the window.
     */
    virtual u8 on_cancel();

    /**
     * @brief Cycle the status record in direction zero.
     * @return Record-change event code.
     */
    virtual s32 on_l2_repeat();

    /**
     * @brief Cycle the status record in direction one.
     * @return Record-change event code.
     */
    virtual s32 on_r2_repeat();

    /**
     * @brief Initialize the window displays.
     * @param associated Full resource source word.
     * @return Initialization result.
     */
    virtual s32 create_widgets(u32 associated);

    SkillStatusAttachment* attachment;
    FieldGridSelector* selection;
    FieldGridUnderline* display;
    float row_x;
    float row_y;
    float row_spacing;
    float selection_x;
    float selection_y;
    float support_row_gap;
    u8 unkcc[8];
    FieldRecordSelection* record_selection;
    SkillList183C38 slot_separators;
    SkillList183C38 skill_name_labels;
    s32 skill_name_keys[6];
    LibTextWidget* cp_heading;
    LibNumberWidget* cp_values[6];
    float clip_width;
    s32 cp_costs[6];
    s32 skill_levels[6];
    s32 mastery_values[6];
    s32 next_level_remaining[6];
    u8 visible;
    u8 selection_active;
    u8 unk18a[2];
    SkillController* owner;
} SkillBattleSetupWindow;

/** Menu heading and help text with a delayed horizontal scroll. */
typedef struct SkillHelpWindow : public FieldMenuWindow
{
    /** @brief Initialize the window links and help_text state. */
    SkillHelpWindow();

    /** @brief Release the window base and its help_text lists. */
    virtual ~SkillHelpWindow();

    /**
     * @brief Scroll the help text horizontally after the initial delay.
     */
    virtual void update();

    /**
     * @brief Set the menu help text and measure its scrolling width.
     * @param key Text resource key.
     */
    virtual void show_help(s32 key);

    /**
     * @brief Initialize the window displays.
     * @param associated Full resource source word.
     * @return Initialization result.
     */
    virtual s32 create_widgets(u32 associated);

    LibTextWidget* help_text;
    s32 text_width;
    u8 unkb0;
    u8 unkb1;
    s16 scroll_delay_frames;
    u8 scrolling;
    u8 unkb5[3];
    float unkb8;
    u32 unkbc;
    u32 unkc0;
    float title_width;
    float text_start_x;
    float clip_left;
    float clip_width;
    s32 menu_kind;
} SkillHelpWindow;

/** Partial storage widget embedded in the battle setup display. */
class SkillStatusPanel : public LibWidget
{
public:
    /** @brief Release the widget storage and destroy its base. */
    virtual ~SkillStatusPanel();

    /**
     * @brief Report the intrusive widget kind.
     * @return Three.
     */
    virtual s32 get_default_list_kind();

    /** @brief Leave the default update hook unchanged. */
    virtual void update();

    /** @brief Leave the default notification hook unchanged. */
    virtual void render();

    /** @brief Update the widget drawing state. */
    virtual void update_widget();

    /** @brief Draw the widget. */
    virtual void draw();

    LibStorageBlock0C storage;
};

/** Text widget embedded in the battle status attachment. */
struct SkillStatusText : public LibTextWidget
{
    /** @brief Release the text drawing storage and widget base. */
    virtual ~SkillStatusText();

    /** @brief Draw the text widget. */
    virtual void draw();
};

/** Fading container with an embedded panel and text widget. */
struct SkillStatusAttachment : public LibContainer
{
    /** @brief Construct the embedded widgets and clear the resource and fade state. */
    SkillStatusAttachment()
    {
        resource_source = 0;
        fade_state = 0;
    }

    /** @brief Release the embedded widgets and container. */
    virtual ~SkillStatusAttachment();

    /** @brief Advance the fade toward full opacity. */
    virtual void update_state();

    /**
     * @brief Allocate drawing storage and attach the embedded widgets.
     * @return One on success, or zero on failure.
     */
    u8 initialize();

    /** @brief Disable the attachment's active transform flag. */
    void deactivate()
    {
        visible = 0;
    }

    u32 resource_source;
    SkillStatusPanel panel;
    u8 unk140[4];
    SkillStatusText text;
    u16 fade_state;
};

/** Skill CP, Fury and HP/MP costs, with the attack damage multiplier. */
struct SkillCostWindow : FieldMenuWindow
{
    /**
     * @brief Initialize the skill cost displays and controller link.
     * @param owner Window controller.
     */
    SkillCostWindow(SkillController* owner);

    /** @brief Destroy the skill cost window and its base display lists. */
    virtual ~SkillCostWindow();

    /**
     * @brief Set the skill cost title key.
     * @param key Signed message key.
     */
    virtual void show_help(s32 key);

    /**
     * @brief Initialize the window displays.
     * @param associated Full resource source word.
     * @return Initialization result.
     */
    virtual s32 create_widgets(u32 associated);

    LibTextWidget* title;
    u32 unkac;
    LibTextWidget* multiplier_label;
    LibTextWidget* damage_label;
    LibTextWidget* decimal_point;
    LibNumberWidget* multiplier_units;
    LibNumberWidget* multiplier_tenths;
    LibNumberWidget* multiplier_hundredths;
    LibTextWidget* cp_label;
    LibNumberWidget* cp_value;
    LibTextWidget* fury_label;
    LibNumberWidget* fury_value;
    LibTextWidget* hp_mp_label;
    LibNumberWidget* hp_mp_value;
    SkillController* owner;
};

/** Tactical skill prompt with Yes/No state and control hints. */
struct SkillTacticalPromptWindow : FieldMenuWindow
{
    /** @brief Initialize the window and clear its initial state. */
    SkillTacticalPromptWindow()
    {
        initiate_label = 0;
        yes_label = 0;
        no_label = 0;
        toggle_icon = 0;
        toggle_hint = 0;
        details_icon = 0;
        details_hint = 0;
    }

    /** @brief Destroy the window base and its initiate_label lists. */
    virtual ~SkillTacticalPromptWindow();

    /**
     * @brief Handle a window message key.
     * @param key Signed message key.
     */
    virtual void show_help(s32 key);

    /**
     * @brief Initialize the initiate_label widgets.
     * @param associated Full resource source word.
     * @return Initialization result.
     */
    virtual s32 create_widgets(u32 associated);

    LibTextWidget* initiate_label;
    LibTextWidget* yes_label;
    LibTextWidget* no_label;
    ItemCreationClass174C40* toggle_icon;
    LibTextWidget* toggle_hint;
    ItemCreationClass174C40* details_icon;
    LibTextWidget* details_hint;
};

/** GIF tag whose register list names ten registers, four bits each. */
struct SkillGaugeBarTag
{
    u64 tag;

    union
    {
        u64 registers;

        struct
        {
            u64 register0 : 4;
            u64 register1 : 4;
            u64 register2 : 4;
            u64 register3 : 4;
            u64 register4 : 4;
            u64 register5 : 4;
            u64 register6 : 4;
            u64 register7 : 4;
            u64 register8 : 4;
            u64 register9 : 4;
            u64 unused : 24;
        } fields;
    };
};

/** One corner of a gauge's filled part: RGBAQ, then XYZ2. */
struct SkillGaugeBarVertex
{
    u32 rgba;
    u32 q;
    u64 position;
};

/** Packed GIF tag, PRIM and four coloured vertices drawing a gauge's filled part, padded to whole quadwords. */
struct SkillGaugeBarPacket
{
    SkillGaugeBarTag tag;
    u64 prim;
    SkillGaugeBarVertex vertices[4];
    u64 padding;
};

/** One gauge's drawing data: the shadow, edge and empty strips, then the filled part. */
struct SkillGaugePacket
{
    ResidentRectanglePacket strips[3];
    SkillGaugeBarPacket bar;
};

extern SkillRuntime* g_menu_runtime;
extern LibCameraContext* g_display;

/**
 * @brief Set display flags for the selected window lists.
 * @param object Window base.
 * @param flag Flag value.
 * @param lists List-selection bit mask.
 */
void func_002CE530(FieldMenuWindow* object, u32 flag, u32 lists);

extern u64 D_4ED330[];

extern LibVector4 g_default_bounding_sphere;

extern const char D_364EF8[];

extern u32 D_364D80[];

extern u32 D_364D90[][4];

void func_2CEAF0(void* object, s32 flag);

void* func_2BC410(void* object, s16 flag);

void* func_002BC280(void* object, s16 flag);

void func_44B210(void* record);

void* func_4618F0(void* record, s16 flag);

void* func_4C48B0(void* record, s16 flag);

void func_44B110(void* object, s32 arg1, s32 arg2, void* arg3, float value, s32 flag);

void func_2CEBE0(void* object);

void func_4CE4C0(void* destination, const void* source);

void func_4D00B0(void* object);

// TODO: This is LibMarker::set_bright_color, which lib and 1067 call with a u32 colour, but these calls
// sign-extend the colour to 64 bits, so they only match through a u64 prototype.
/**
 * @brief Brighten and clamp marker RGB channels and mark the widget for refresh.
 * @param object Marker widget base.
 * @param color Packed RGB color.
 */
void lib_marker_set_bright_color(LibMarker* object, u64 color);

void func_0034BD30(SkillModeSelection* record, s32 index);

s32 func_4C6A40(void* item);

/**
 * @brief Read skill costs and the encoded major-attack damage scale.
 * @param code Global skill ID (1-154).
 * @param entry Character stats used to calculate percentage costs.
 * @param detail Character equipment and skill setup.
 * @param minor_mp_cost Minor attack MP cost.
 * @param minor_hp_cost Minor attack HP cost.
 * @param cp_cost CP required to equip the skill.
 * @param minor_fury_cost Minor attack Fury cost.
 * @param major_damage_scale Major damage multiplier times 1024, minus one.
 * @param major_fury_cost Major attack Fury cost.
 * @param major_mp_cost Major attack MP cost.
 * @param major_hp_cost Major attack HP cost.
 * @return Nonzero for a valid skill ID.
 */
u8 func_4095C0(s32 code, FieldRecord* entry, SkillCharacterEquipment* detail, s32* minor_mp_cost, s32* minor_hp_cost,
                         s32* cp_cost, s32* minor_fury_cost, s32* major_damage_scale, s32* major_fury_cost,
                         s32* major_mp_cost, s32* major_hp_cost);

/**
 * @brief Locate the aligned resource header.
 * @param buffer Completed resource buffer.
 * @return Aligned header.
 */
static inline SkillAlignedResource* aligned_skill_resource(void* buffer)
{
    return reinterpret_cast<SkillAlignedResource*>((reinterpret_cast<u32>(buffer) + 0x7F) & ~0x7F);
}

/**
 * @brief Delete an owned object and clear its stored pointer.
 * @param pointer Owned pointer.
 */
template <class T>
static inline void skill_delete_owned(T*& pointer)
{
    if (pointer != 0)
    {
        delete pointer;
        pointer = 0;
    }
}

/**
 * @brief Refresh the owner message window when its kind requires it.
 * @param owner Controller owner.
 */
static inline void refresh_owner_message(SkillController* owner)
{
    if (owner->menu_kind == 2)
    {
        FieldMenuWindow* window = owner->window;

        if (window != 0)
        {
            skill_refresh_costs(window);
        }
    }
}

/**
 * @brief Convert an entry resource key to its message index.
 * @param key Entry resource key.
 * @return Message index, or zero for the special entry.
 */
static inline s32 message_from_key(s32 key)
{
    s32 message;
    s32 index = key - SKILL_MSG_NONE;

    if (index == 0)
    {
        message = 0;
    }
    else
    {
        message = key - SKILL_MSG_NAME_BASE;
    }

    return message;
}

/**
 * @brief Update the optional controller owner's row message.
 * @param owner Optional controller owner.
 * @param row Selected row.
 * @param key Selected entry resource key.
 */
static inline void set_row_message(SkillController* owner, s16 row, s32 key)
{
    if (owner != 0)
    {
        if (row == 2 || row == 3)
        {
            owner->row_mode = 1;
        }
        else
        {
            owner->row_mode = 0;
        }

        s32 message = key - SKILL_MSG_NAME_BASE;

        if (message < 0)
        {
            message = 0;
        }

        owner->message = message;
        refresh_owner_message(owner);
    }
}

/**
 * @brief Show the selected grid entry's message through the controller's owning window.
 * @param controller Active Field controller interface.
 * @param selection Grid containing the current entry index.
 * @param first_key Resource key for entry zero.
 */
static inline void show_grid_message(FieldMenuController* controller, FieldGridSelector* selection, s32 first_key)
{
    SkillController* owner = static_cast<SkillController*>(controller);
    owner->window->show_help(selection->selected + first_key);
}

/**
 * @brief Dispatch a movement direction when the grid is active.
 * @param selection Grid receiver.
 * @param direction Signed direction code.
 */
static inline void move_active_grid(FieldGridSelector* selection, s16 direction)
{
    u8 inactive = !selection->arrived;

    if (inactive != 1)
    {
        selection->process_direction(direction);
    }
}

/**
 * @brief Advance or retreat the record selection and refresh its linked windows.
 * @param status Status window.
 * @param forward Nonzero to advance.
 * @return Byte event code zero or four.
 */
static inline s32 cycle_status_record(SkillCharacterWindow* status, s32 forward)
{
    if (status->changed == 1)
    {
        return 0;
    }

    status->selection->active = 0;
    status->changed = 1;
    advance_selection(status->selection, forward);

    if (status->active != 0)
    {
        func_00358310(status);
    }

    if (status->status_skills != 0)
    {
        func_003559F0(status->status_skills);
    }

    if (status->status_rows != 0)
    {
        skill_refresh_battle_skill_rows(status->status_rows);
    }

    if (status->mode_query != 0)
    {
        skill_refresh_tactical_rows(status->mode_query);
    }

    if (status->mode_window != 0)
    {
        func_00350890(status->mode_window, status->mode_window->mode);
    }

    if (status->tactical_details != 0)
    {
        skill_refresh_tactical_detail_choices(status->tactical_details);
    }

    return (u8)(status->selection->count == 1 ? 0 : 4);
}

/**
 * @brief Read the salt shared by the character's protected checksums.
 * @param record Protected record.
 * @return Checksum salt.
 */
static inline u32 character_checksum_salt(SkillCharacterStats* record)
{
    return record->checksum_salt;
}

/**
 * @brief Set the skill cost labels visibility.
 * @param object Skill cost window.
 * @param visible Display visibility byte.
 */
static inline void cost_labels(SkillCostWindow* object, u8 visible)
{
    object->multiplier_label->visible = visible;
    object->damage_label->visible = visible;
    object->cp_label->visible = visible;
    object->fury_label->visible = visible;
    object->hp_mp_label->visible = visible;
}

/**
 * @brief Set the skill cost values visibility.
 * @param object Skill cost window.
 * @param visible Display visibility byte.
 */
static inline void cost_values(SkillCostWindow* object, u8 visible)
{
    object->multiplier_label->visible = visible;
    object->multiplier_units->visible = visible;
    object->decimal_point->visible = visible;
    object->multiplier_tenths->visible = visible;
    object->multiplier_hundredths->visible = visible;
    object->cp_value->visible = visible;
    object->fury_value->visible = visible;
    object->hp_mp_value->visible = visible;
}

/**
 * @brief Set the skill cost values color.
 * @param object Skill cost window.
 * @param color Packed display color.
 */
static inline void cost_colors(SkillCostWindow* object, u32 color)
{
    object->multiplier_label->set_tint(color);
    object->multiplier_units->set_tint(color);
    object->decimal_point->set_tint(color);
    object->multiplier_tenths->set_tint(color);
    object->multiplier_hundredths->set_tint(color);
    object->cp_value->set_tint(color);
    object->fury_value->set_tint(color);
    object->hp_mp_value->set_tint(color);
}

/**
 * @brief Hide the attack damage multiplier and label.
 * @param object Skill cost window.
 */
static inline void hide_damage_multiplier(SkillCostWindow* object)
{
    object->damage_label->visible = 0;
    object->multiplier_label->visible = 0;
    object->multiplier_units->visible = 0;
    object->decimal_point->visible = 0;
    object->multiplier_tenths->visible = 0;
    object->multiplier_hundredths->visible = 0;
}

/**
 * @brief Update a numeric image and mark it changed.
 * @param image Numeric image.
 * @param value Image value.
 */
static inline void set_cost_value(LibNumberWidget* image, s32 value)
{
    image->numeric_value = value;
    image->needs_redraw = 1;
}

/**
 * @brief Refresh the optional controller owner's message for the selected mode entry.
 * @param object Mode selection window.
 */
static inline void refresh_mode_message(SkillModeSelection* object)
{
    s16 selected = object->selection->selected;
    SkillController* owner = static_cast<SkillController*>(g_menu_runtime->callbacks->controller);

    if (owner != 0)
    {
        s32 message = object->skill_name_keys[selected] - SKILL_MSG_NAME_BASE;

        if (message < 0)
        {
            message = 0;
        }

        owner->message = message;
        refresh_owner_message(owner);
    }
}

/**
 * @brief Set the low byte of each linked display flag.
 * @param list Display list.
 * @param flag Full flag word.
 */
static inline void set_list_display_flags(SkillList183C38* list, u32 flag)
{
    for (SkillListNode* node = list->head->next; node != 0; node = node->next)
    {
        static_cast<LibWidget*>(node->value)->visible = flag & 0xFF;
    }
}

/** @brief Decode current MP, marking valid flags when its checksum fails. */
static inline u32 character_mp(SkillCharacterStats* record)
{
    u32 first = record->encoded_base_mp;
    u32 salt = record->encoded_max_mp;
    u32 key = character_checksum_salt(record);
    u32 encoded = record->encoded_mp;
    u32 checksum = record->mp_checksum;

    if (checksum != ((first + salt) ^ encoded ^ key))
    {
        u32 flags = record->encoded_flags;
        s32 flag_salt = record->encoded_experience;

        if (record->flags_experience_checksum == ((flags + key) ^ flag_salt ^ key))
        {
            record->encoded_flags = ((flags ^ SKILL_FLAG_ENCODING_MASK) | 1) ^ SKILL_FLAG_ENCODING_MASK;
            s32 current_salt = record->encoded_experience;
            record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ current_salt) ^ record->checksum_salt;
        }

        return 0;
    }

    return encoded ^ SKILL_FLAG_ENCODING_MASK;
}

/**
 * @brief Decode current HP, marking valid flags when its checksum fails.
 * @param record Character stats.
 * @return HP, or zero after corruption.
 */
static inline u32 character_hp(SkillCharacterStats* record)
{
    u32 first = record->encoded_base_hp;
    u32 salt = record->encoded_max_hp;
    u32 key = character_checksum_salt(record);
    u32 encoded = record->encoded_hp;
    u32 checksum = record->hp_checksum;

    if (checksum != ((first + salt) ^ encoded ^ key))
    {
        u32 flags = record->encoded_flags;
        s32 flag_salt = record->encoded_experience;

        if (record->flags_experience_checksum == ((flags + key) ^ flag_salt ^ key))
        {
            record->encoded_flags = ((flags ^ SKILL_FLAG_ENCODING_MASK) | 1) ^ SKILL_FLAG_ENCODING_MASK;
            s32 current_salt = record->encoded_experience;
            record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ current_salt) ^ record->checksum_salt;
        }

        return 0;
    }

    return encoded ^ SKILL_FLAG_ENCODING_MASK;
}

/**
 * @brief Add flag bits when the protected flags checksum is valid.
 * @param record Character statistics.
 * @param flags Flag bits to add.
 * @return Updated decoded flags, or five when the checksum is invalid.
 */
static inline u32 add_character_flags(SkillCharacterStats* record, u32 flags)
{
    if (record->flags_experience_checksum != (((record->encoded_flags + record->checksum_salt) ^ record->encoded_experience) ^ record->checksum_salt))
    {
        return 5;
    }

    u32 value = record->encoded_flags;
    record->encoded_flags = ((value ^ SKILL_FLAG_ENCODING_MASK) | flags) ^ SKILL_FLAG_ENCODING_MASK;
    record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ record->encoded_experience) ^ record->checksum_salt;
    return record->encoded_flags ^ SKILL_FLAG_ENCODING_MASK;
}

/**
 * @brief Retain selected flag bits when the protected flags checksum is valid.
 * @param record Character statistics.
 * @param flags Mask of flag bits to retain.
 * @return Updated decoded flags, or five when the checksum is invalid.
 */
static inline u32 mask_character_flags(SkillCharacterStats* record, u32 flags)
{
    if (record->flags_experience_checksum != (((record->encoded_flags + record->checksum_salt) ^ record->encoded_experience) ^ record->checksum_salt))
    {
        return 5;
    }

    u32 value = record->encoded_flags;
    record->encoded_flags = ((value ^ SKILL_FLAG_ENCODING_MASK) & flags) ^ SKILL_FLAG_ENCODING_MASK;
    record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ record->encoded_experience) ^ record->checksum_salt;
    return record->encoded_flags ^ SKILL_FLAG_ENCODING_MASK;
}

/**
 * @brief Clamp a requested HP or MP value to the record's stat limit.
 * @param record Character statistics; stat_limit_type selects the limit.
 * @param value Requested value.
 * @return value limited to 0..99999 for limit type 0, 0..99999999 for type 1, or unchanged otherwise.
 */
static inline s32 clamp_character_stat(SkillCharacterStats* record, s32 value)
{
    value += 32113;

    if (record->stat_limit_type == 0)
    {
        value = clamp(value, 32113, 132112);
    }

    if (record->stat_limit_type == 1)
    {
        value = clamp(value, 32113, 100032112);
    }

    value -= 32113;
    return value;
}

/**
 * @brief Checksum the seven protected tactical state bytes.
 * @param states Encoded states.
 * @return Checksum value.
 */
static inline u32 tactical_skill_states_checksum(const u8* states)
{
    u32 checksum = SKILL_TACTICAL_CHECKSUM_SEED;

    for (s32 entry = 0; entry < SKILL_TACTICAL_MODE_COUNT; entry++)
    {
        checksum ^= *states++;
        checksum = checksum * 2 + 0x31;
    }

    return checksum;
}

/**
 * @brief Decode a saved tactical state after validating its checksum.
 * @param record Character equipment and skill setup.
 * @param index Known tactical skill index.
 * @return Signed state, or zero for an invalid checksum.
 */
static inline s32 saved_tactical_state(SkillCharacterEquipment* record, s32 index)
{
    if (record->tactical_skill_states_checksum != tactical_skill_states_checksum(record->encoded_tactical_skill_states))
    {
        return 0;
    }

    if (index < 0)
    {
        return 0;
    }

    if (static_cast<u32>(index) >= SKILL_TACTICAL_MODE_COUNT)
    {
        return 0;
    }

    return reinterpret_cast<const s8*>(record->encoded_tactical_skill_states)[index] ^ SKILL_TACTICAL_STATE_XOR_KEY;
}

/**
 * @brief Decode the saved state for a tactical mode read from a row table.
 * @param record Character equipment and skill setup.
 * @param mode Tactical mode.
 * @return Signed state, or zero for an invalid checksum or mode.
 */
static inline s32 tactical_mode_state(SkillCharacterEquipment* record, s32 mode)
{
    if (record->tactical_skill_states_checksum != tactical_skill_states_checksum(record->encoded_tactical_skill_states))
    {
        return 0;
    }

    if (mode < 0)
    {
        return 0;
    }

    if (static_cast<u32>(mode) >= SKILL_TACTICAL_MODE_COUNT)
    {
        return 0;
    }

    return (s8)record->encoded_tactical_skill_states[mode] ^ SKILL_TACTICAL_STATE_XOR_KEY;
}

/**
 * @brief Append an available Aura type to the detail grid choices.
 * @param object Tactical detail window.
 * @param available Decoded availability mask.
 * @param aura One-based Aura type.
 */
static inline void append_available_aura(SkillTacticalDetailWindow* object, u8 available, u8 aura)
{
    if (available & (1 << (aura - 1)))
    {
        object->aura_indices[object->aura_row_count++] = aura;
    }
}

s32 func_40AE00(s32 character, s32 code);

s32 func_4087A0(s32 skill, s32 level, SkillCharacterEquipment* record);

s32 func_408200(s32 skill, s32 unused, s32 level, SkillCharacterStats* caster, s32* power, s32* second, s32* third,
                           s32* fourth, s32* fifth, s32* sixth, s32* seventh);

s32 func_4086D0(SkillCharacterEquipment* record, s32 level, s32 kind);

/**
 * @brief Decode base HP after validating its checksum.
 * @param record Character stats.
 * @return Base HP, or zero after marking a corrupted record.
 */
static inline u32 character_base_hp(SkillCharacterStats* record)
{
    if (record->hp_checksum != ((record->encoded_base_hp + record->encoded_max_hp) ^ record->encoded_hp ^ record->checksum_salt))
    {
        add_character_flags(record, 1);
        return 0;
    }

    return record->encoded_base_hp ^ SKILL_FLAG_ENCODING_MASK;
}

/**
 * @brief Decode maximum HP after validating its checksum.
 * @param record Character stats.
 * @return Maximum HP, or zero after marking a corrupted record.
 */
static inline u32 checked_max_hp(SkillCharacterStats* record)
{
    if (record->hp_checksum != ((record->encoded_base_hp + record->encoded_max_hp) ^ record->encoded_hp ^ record->checksum_salt))
    {
        add_character_flags(record, 1);
        return 0;
    }

    return record->encoded_max_hp ^ SKILL_FLAG_ENCODING_MASK;
}

/**
 * @brief Decode base MP after validating its checksum.
 * @param record Character stats.
 * @return Base MP, or zero after marking a corrupted record.
 */
static inline u32 character_base_mp(SkillCharacterStats* record)
{
    if (record->mp_checksum != ((record->encoded_base_mp + record->encoded_max_mp) ^ record->encoded_mp ^ record->checksum_salt))
    {
        add_character_flags(record, 1);
        return 0;
    }

    return record->encoded_base_mp ^ SKILL_FLAG_ENCODING_MASK;
}

/**
 * @brief Decode maximum MP after validating its checksum.
 * @param record Character stats.
 * @return Maximum MP, or zero after marking a corrupted record.
 */
static inline u32 checked_max_mp(SkillCharacterStats* record)
{
    if (record->mp_checksum != ((record->encoded_base_mp + record->encoded_max_mp) ^ record->encoded_mp ^ record->checksum_salt))
    {
        add_character_flags(record, 1);
        return 0;
    }

    return record->encoded_max_mp ^ SKILL_FLAG_ENCODING_MASK;
}

/**
 * @brief Read a record selection's current index.
 * @param selection Character record selection.
 * @return Current index.
 */
static inline s32 selection_current(FieldRecordSelection* selection)
{
    return selection->current;
}

/**
 * @brief Locate a record selection's equipment array.
 * @param selection Character record selection.
 * @return First equipment record.
 */
static inline SkillCharacterEquipment* selection_equipment(FieldRecordSelection* selection)
{
    return static_cast<SkillCharacterEquipment*>(selection->equipment);
}

/**
 * @brief Locate the selected character's equipment and skill setup.
 * @param selection Character record selection.
 * @return Selected record.
 */
static inline SkillCharacterEquipment* selected_equipment(FieldRecordSelection* selection)
{
    return &static_cast<SkillCharacterEquipment*>(selection->equipment)[selection->current];
}

/**
 * @brief Locate the selected character's equipment, reading the index before the array.
 * @param selection Character record selection.
 * @return Selected record.
 */
static inline SkillCharacterEquipment* current_equipment(FieldRecordSelection* selection)
{
    s32 current = selection_current(selection);
    SkillCharacterEquipment* equipment = selection_equipment(selection);
    return &equipment[current];
}

/**
 * @brief Locate the selected character's protected stats.
 * @param selection Character record selection.
 * @return Selected stats record.
 */
static inline SkillCharacterStats* selected_stats(FieldRecordSelection* selection)
{
    return &reinterpret_cast<SkillCharacterStats*>(selection->records)[selection->current];
}

/**
 * @brief Checksum the five protected status skill level bytes.
 * @param levels Encoded levels.
 * @return Checksum value.
 */
static inline u32 status_skill_levels_checksum(const u8* levels)
{
    u32 checksum = SKILL_TACTICAL_CHECKSUM_SEED;

    for (s32 entry = 0; entry < 5; entry++)
    {
        checksum ^= *levels++;
        checksum = checksum * 2 + 0x31;
    }

    return checksum;
}

/**
 * @brief Decode a status skill level after validating the protected level array.
 * @param record Character equipment and skill setup.
 * @param index Status skill index.
 * @return Level, or zero for a failed checksum or an invalid index.
 */
static inline s32 status_skill_level(SkillCharacterEquipment* record, s32 index)
{
    if (record->status_skill_levels_checksum != status_skill_levels_checksum(record->encoded_status_skill_levels))
    {
        return 0;
    }

    if (index < 0)
    {
        return 0;
    }

    if (static_cast<u32>(index) >= 5)
    {
        return 0;
    }

    return record->encoded_status_skill_levels[index] ^ SKILL_TACTICAL_STATE_XOR_KEY;
}

/**
 * @brief Store a status skill level, limited to 0..10, when the protected level array is valid.
 * @param record Character equipment and skill setup.
 * @param index Status skill index.
 * @param level New level.
 */
static inline void set_status_skill_level(SkillCharacterEquipment* record, s32 index, s32 level)
{
    if (record->status_skill_levels_checksum != status_skill_levels_checksum(record->encoded_status_skill_levels))
    {
        return;
    }

    if (index < 0 || static_cast<u32>(index) >= 5)
    {
        return;
    }

    level += 32113;
    level = clamp(level, 32113, 32123);
    level -= 32113;
    record->encoded_status_skill_levels[index] = level ^ SKILL_TACTICAL_STATE_XOR_KEY;
    record->status_skill_levels_checksum = status_skill_levels_checksum(record->encoded_status_skill_levels);
}

/**
 * @brief Decode SP after validating the SP/CP checksum.
 * @param record Character equipment and skill setup.
 * @return SP, or zero after corruption.
 */
static inline s32 character_sp(SkillCharacterEquipment* record)
{
    if (record->sp_cp_checksum != (((record->encoded_cp + record->checksum_salt) ^ record->encoded_sp) ^ record->checksum_salt))
    {
        return 0;
    }

    return record->encoded_sp ^ 0x7E93;
}

/**
 * @brief Decode CP after validating the SP/CP checksum.
 * @param record Character equipment and skill setup.
 * @return CP, or zero after corruption.
 */
static inline s32 character_cp(SkillCharacterEquipment* record)
{
    u32 key = record->checksum_salt;
    s32 encoded = record->encoded_cp;
    return (record->sp_cp_checksum != (key ^ (record->encoded_sp ^ (encoded + key)))) ? 0 : (encoded ^ 0x7E93);
}

/**
 * @brief Decode CP after validating the SP/CP checksum, reading the checksum first.
 * @param record Character equipment and skill setup.
 * @return CP, or zero after corruption.
 */
static inline s32 checked_character_cp(SkillCharacterEquipment* record)
{
    if (record->sp_cp_checksum != (record->checksum_salt ^ (record->encoded_sp ^ (record->encoded_cp + record->checksum_salt))))
    {
        return 0;
    }

    return record->encoded_cp ^ 0x7E93;
}

/**
 * @brief Checksum the six protected battle skill index bytes.
 * @param indices Encoded indices.
 * @return Checksum value.
 */
static inline u32 battle_skill_indices_checksum(const u8* indices)
{
    u32 checksum = SKILL_TACTICAL_CHECKSUM_SEED;

    for (s32 entry = 0; entry < 6; entry++)
    {
        checksum ^= *indices++;
        checksum = checksum * 2 + 0x31;
    }

    return checksum;
}

/**
 * @brief Decode a battle slot's one-based skill index after validating the protected index array.
 * @param record Character equipment and skill setup.
 * @param slot Battle slot.
 * @return One-based skill index, or zero for an empty slot, a failed checksum, or an invalid slot.
 */
static inline s32 battle_skill_index(SkillCharacterEquipment* record, s32 slot)
{
    if (record->battle_skill_indices_checksum != battle_skill_indices_checksum(record->encoded_battle_skill_indices))
    {
        return 0;
    }

    if (slot < 0)
    {
        return 0;
    }

    if (static_cast<u32>(slot) >= 6)
    {
        return 0;
    }

    return record->encoded_battle_skill_indices[slot] ^ SKILL_TACTICAL_STATE_XOR_KEY;
}

/**
 * @brief Show the assigned CP sum, clamped at zero, and the selected character's available CP.
 * @param status Character status window.
 * @param sum Assigned CP sum.
 */
static inline void refresh_battle_cp_values(SkillCharacterWindow* status, s32 sum)
{
    if (status->assigned_cp_value != 0)
    {
        if (sum < 0)
        {
            sum = 0;
        }

        set_cost_value(status->assigned_cp_value, sum);
    }

    if (status->selection != 0)
    {
        SkillCharacterEquipment* record = selected_equipment(status->selection);

        if (record != 0)
        {
            s32 cp = checked_character_cp(record);
            set_cost_value(status->available_cp_value, cp);
        }
    }
}

/**
 * @brief Store SP, limited to 0..9999, when the SP/CP checksum is valid.
 * @param record Character equipment and skill setup.
 * @param sp New SP.
 */
static inline void set_character_sp(SkillCharacterEquipment* record, s32 sp)
{
    if (record->sp_cp_checksum != (((record->encoded_cp + record->checksum_salt) ^ record->encoded_sp) ^ record->checksum_salt))
    {
        return;
    }

    sp += 32113;
    sp = clamp(sp, 32113, 42112);
    sp -= 32113;
    record->encoded_sp = sp ^ 0x7E93;
    record->sp_cp_checksum = ((record->encoded_cp + record->checksum_salt) ^ record->encoded_sp) ^ record->checksum_salt;
}

/**
 * @brief Store a clamped base HP when the HP checksum is valid, otherwise flag the record.
 * @param record Character stats.
 * @param value Requested base HP.
 */
static inline void set_character_base_hp(SkillCharacterStats* record, s32 value)
{
    if (record->hp_checksum != ((record->encoded_base_hp + record->encoded_max_hp) ^ record->encoded_hp ^ record->checksum_salt))
    {
        skill_add_character_flags(record, 1);
        return;
    }

    value = skill_clamp_character_hp(record, value);

    if (value < 0)
    {
        value = 0;
    }

    record->encoded_base_hp = value ^ SKILL_FLAG_ENCODING_MASK;
    record->hp_checksum = (record->encoded_base_hp + record->encoded_max_hp) ^ record->encoded_hp ^ record->checksum_salt;
}

/**
 * @brief Store a clamped maximum HP and lower current HP to it, or flag a corrupted record.
 * @param record Character stats.
 * @param value Requested maximum HP.
 */
static inline void set_character_max_hp(SkillCharacterStats* record, s32 value)
{
    if (record->hp_checksum != ((record->encoded_base_hp + record->encoded_max_hp) ^ record->encoded_hp ^ record->checksum_salt))
    {
        skill_add_character_flags(record, 1);
        return;
    }

    value = skill_clamp_character_hp(record, value);

    if (value < 0)
    {
        value = 0;
    }

    record->encoded_max_hp = value ^ SKILL_FLAG_ENCODING_MASK;
    record->hp_checksum = (record->encoded_base_hp + record->encoded_max_hp) ^ record->encoded_hp ^ record->checksum_salt;

    if (value < (s32)skill_character_hp(record))
    {
        skill_set_character_hp(record, value);
    }
}

/**
 * @brief Store a clamped base MP when the MP checksum is valid, otherwise flag the record.
 * @param record Character stats.
 * @param value Requested base MP.
 */
static inline void set_character_base_mp(SkillCharacterStats* record, s32 value)
{
    if (record->mp_checksum != ((record->encoded_base_mp + record->encoded_max_mp) ^ record->encoded_mp ^ record->checksum_salt))
    {
        skill_add_character_flags(record, 1);
        return;
    }

    value = skill_clamp_character_mp(record, value);
    record->encoded_base_mp = value ^ SKILL_FLAG_ENCODING_MASK;
    record->mp_checksum = (record->encoded_base_mp + record->encoded_max_mp) ^ record->encoded_mp ^ record->checksum_salt;
}

/**
 * @brief Store a clamped maximum MP and lower current MP to it, or flag a corrupted record.
 * @param record Character stats.
 * @param value Requested maximum MP.
 */
static inline void set_character_max_mp(SkillCharacterStats* record, s32 value)
{
    if (record->mp_checksum != ((record->encoded_base_mp + record->encoded_max_mp) ^ record->encoded_mp ^ record->checksum_salt))
    {
        skill_add_character_flags(record, 1);
        return;
    }

    value = skill_clamp_character_mp(record, value);
    record->encoded_max_mp = value ^ SKILL_FLAG_ENCODING_MASK;
    record->mp_checksum = (record->encoded_base_mp + record->encoded_max_mp) ^ record->encoded_mp ^ record->checksum_salt;

    if (value < (s32)skill_character_mp(record))
    {
        skill_set_character_mp(record, value);
    }
}

/**
 * @brief Checksum the seven protected tactical state bytes.
 * @param states Encoded states.
 * @return Checksum value.
 */
static inline u32 tactical_states_checksum(const u8* states)
{
    u32 checksum = SKILL_TACTICAL_CHECKSUM_SEED;

    for (s32 entry = 0; entry < SKILL_TACTICAL_MODE_COUNT; entry++)
    {
        checksum ^= *states++;
        checksum = checksum * 2 + 0x31;
    }

    return checksum;
}

/**
 * @brief Store a tactical state when the protected state array is valid.
 * @param record Character equipment and skill setup.
 * @param index Tactical skill index.
 * @param state Signed state to store.
 */
static inline void set_tactical_state(SkillCharacterEquipment* record, s32 index, s32 state)
{
    if (record->tactical_skill_states_checksum == tactical_states_checksum(record->encoded_tactical_skill_states) && index >= 0 && static_cast<u32>(index) < SKILL_TACTICAL_MODE_COUNT)
    {
        reinterpret_cast<s8*>(record->encoded_tactical_skill_states)[index] = state ^ SKILL_TACTICAL_STATE_XOR_KEY;
        record->tactical_skill_states_checksum = tactical_states_checksum(record->encoded_tactical_skill_states);
    }
}

/**
 * @brief Decode a tactical menu state after validating the protected skill-state array.
 * @param record Character equipment and skill setup.
 * @param row Menu row relative to the Berserk entry.
 * @return Decoded state, or zero for a failed checksum or an invalid underlying skill index.
 */
static inline s32 tactical_menu_state(SkillCharacterEquipment* record, s32 row)
{
    u32 checksum = SKILL_TACTICAL_CHECKSUM_SEED;

    for (s32 entry = 0; entry < SKILL_TACTICAL_MODE_COUNT; entry++)
    {
        checksum ^= record->encoded_tactical_skill_states[entry];
        checksum = checksum * 2 + 0x31;
    }

    if (record->tactical_skill_states_checksum != checksum)
    {
        return 0;
    }

    s32 index = row + SKILL_TACTICAL_BERSERK;

    if (index < 0)
    {
        return 0;
    }

    if (static_cast<u32>(index) >= SKILL_TACTICAL_MODE_COUNT)
    {
        return 0;
    }

    return static_cast<s8>(record->encoded_tactical_skill_states[row + SKILL_TACTICAL_BERSERK]) ^ SKILL_TACTICAL_STATE_XOR_KEY;
}

/**
 * @brief Build the available tactical modes, hide unused labels, and restore the character's row.
 * @param window Tactical selection window.
 */
static inline void collect_tactical_rows(SkillTacticalWindow* window)
{
    window->row_count = 0;
    u8 character = window->records->slots[window->records->current];

    for (s32 row = 0; row < 5; row++)
    {
        window->row_modes[row] = 0;
    }

    for (s32 skill = 0; skill < 5; skill++)
    {
        SkillCharacterEquipment* record = &static_cast<SkillCharacterEquipment*>(window->records->equipment)[window->records->current];

        if (tactical_menu_state(record, skill) != 0)
        {
            window->row_modes[window->row_count] = skill + SKILL_TACTICAL_BERSERK;
            window->row_count++;
        }
    }

    if (window->row_count != 0)
    {
        window->selection->set_grid_dimensions(1, window->row_count);
    }
    else
    {
        window->selection->set_grid_dimensions(1, 1);
    }

    for (s32 row = 0; row < 5; row++)
    {
        LibTextWidget* label = static_cast<LibTextWidget*>(func_0035CAE0(reinterpret_cast<SkillList*>(&window->texts), row)->value);
        label->visible = 0;
    }

    FieldGridSelector* selection = window->selection;
    selection->index = window->character_rows[character];
    sync_grid_selection(selection);
    window->selection->snap_grid_to_cell();
}

/**
 * @brief Clear tactical choice state and its available row count.
 * @param window Tactical selection window.
 */
static inline void clear_tactical_choices(SkillTacticalWindow* window)
{
    for (s32 i = 0; i < 5; i++)
    {
        window->unkac[i] = 0;
    }

    window->row_count = 0;
}

/**
 * @brief Refresh the mode-query cursor opacity for the active window.
 * @param object Mode-query window.
 */
static inline void refresh_query_cursor(SkillTacticalWindow* object)
{
    if (g_menu_runtime->callbacks->controller->get_focus_window() == object)
    {
        s32 opacity = object->row_count ? 128 : 0;
        LibWidget* cursor = object->cursor;
        cursor->draw_alpha = (float)opacity;
        cursor->needs_redraw = 1;
    }
    else
    {
        LibWidget* cursor = object->cursor;
        cursor->draw_alpha = 0.0f;
        cursor->needs_redraw = 1;
    }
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
 * @brief Set the primary status label and value visibility.
 * @param object Status window.
 * @param visible Display visibility byte.
 */
static inline void status_primary_group(SkillCharacterWindow* object, u8 visible)
{
    object->sp_label->visible = visible;
    object->sp_value->visible = visible;
}

/**
 * @brief Set detailed status visibility and hide its fallback label.
 * @param object Status window.
 * @param visible Display visibility byte.
 */
static inline void status_detail_group(SkillCharacterWindow* object, u8 visible)
{
    object->level_label->visible = visible;
    object->mastery_label->visible = visible;
    object->next_level_label->visible = visible;
    object->mastery_values[0]->visible = visible;
    object->mastery_values[1]->visible = visible;
    object->mastery_values[2]->visible = visible;
    object->max_level_label->visible = 0;
    object->cp_label->visible = visible;
    object->assigned_cp_value->visible = visible;
    object->cp_separator->visible = visible;
    object->available_cp_value->visible = visible;
}

/**
 * @brief Decode maximum HP after validating its checksum.
 * @param record Character stats.
 * @return Maximum HP, or zero after corruption.
 */
static inline u32 character_max_hp(SkillCharacterStats* record)
{
    u32 first = record->encoded_base_hp;
    u32 salt = record->encoded_max_hp;
    u32 key = character_checksum_salt(record);
    u32 encoded = record->encoded_hp;
    u32 checksum = record->hp_checksum;

    if (checksum != ((first + salt) ^ encoded ^ key))
    {
        u32 flags = record->encoded_flags;
        s32 flag_salt = record->encoded_experience;

        if (record->flags_experience_checksum == ((flags + key) ^ flag_salt ^ key))
        {
            record->encoded_flags = ((flags ^ SKILL_FLAG_ENCODING_MASK) | 1) ^ SKILL_FLAG_ENCODING_MASK;
            s32 current_salt = record->encoded_experience;
            record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ current_salt) ^ record->checksum_salt;
        }

        return 0;
    }

    return salt ^ SKILL_FLAG_ENCODING_MASK;
}

/**
 * @brief Decode maximum MP after validating its checksum.
 * @param record Character stats.
 * @return Maximum MP, or zero after corruption.
 */
static inline u32 character_max_mp(SkillCharacterStats* record)
{
    u32 first = record->encoded_base_mp;
    u32 salt = record->encoded_max_mp;
    u32 key = character_checksum_salt(record);
    u32 encoded = record->encoded_mp;
    u32 checksum = record->mp_checksum;

    if (checksum != ((first + salt) ^ encoded ^ key))
    {
        u32 flags = record->encoded_flags;
        s32 flag_salt = record->encoded_experience;

        if (record->flags_experience_checksum == ((flags + key) ^ flag_salt ^ key))
        {
            record->encoded_flags = ((flags ^ SKILL_FLAG_ENCODING_MASK) | 1) ^ SKILL_FLAG_ENCODING_MASK;
            s32 current_salt = record->encoded_experience;
            record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ current_salt) ^ record->checksum_salt;
        }

        return 0;
    }

    return salt ^ SKILL_FLAG_ENCODING_MASK;
}

/**
 * @brief Decode the record flag word after validating its check word.
 * @param record Protected entry record.
 * @return Decoded flags, or five when the check word is invalid.
 */
static inline u32 character_flags(SkillCharacterStats* record)
{
    u32 key = record->checksum_salt;
    u32 value = record->encoded_flags;
    s32 salt = record->encoded_experience;

    if (record->flags_experience_checksum != ((value + key) ^ salt ^ key))
    {
        return 5;
    }

    return value ^ SKILL_FLAG_ENCODING_MASK;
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

/** @brief Run the window's per-frame work; the base window does nothing. */
void FieldMenuWindow::update()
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

/** @brief Handle left on the pad, repeating while held; the base window ignores it. */
void FieldMenuWindow::on_left_repeat()
{
}

/** @brief Handle right on the pad, repeating while held; the base window ignores it. */
void FieldMenuWindow::on_right_repeat()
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

void skill_refresh_costs(FieldMenuWindow* receiver)
{
    SkillCostWindow* object = static_cast<SkillCostWindow*>(receiver);

    if (object->owner == 0)
    {
        return;
    }

    s32 minor_mp_cost = -1, minor_hp_cost = -1, cp_cost = -1, minor_fury_cost = -1, major_damage_scale = -1, major_fury_cost = -1, major_mp_cost = -1,
        major_hp_cost = -1;
    s32 code = object->owner->message;
    FieldRecord* entry = object->owner->entry;
    SkillCharacterEquipment* detail = object->owner->detail;
    s32 mode = object->owner->row_mode;

    if (code == 0)
    {
        cost_labels(object, 0);
        cost_values(object, 0);
        return;
    }

    cost_labels(object, 1);

    if (func_4095C0(code, entry, detail, &minor_mp_cost, &minor_hp_cost, &cp_cost, &minor_fury_cost, &major_damage_scale, &major_fury_cost, &major_mp_cost,
                    &major_hp_cost) != 0)
    {
        major_damage_scale++;
        float scaled = (float)major_damage_scale / 1024.0f;
        scaled *= 100.0f;
        s32 percent = (s32)scaled;
        s32 units = percent / 100;
        s32 tenths = (percent % 100) / 10;
        s32 hundredths = percent % 10;
        s32 value;

        if (mode != 0)
        {
            if (major_mp_cost == 0)
            {
                lib_text_set_resource(object->hp_mp_label, object->get_resource_slot(), SKILL_MSG_HP_COST, 0);
                value = major_hp_cost;
            }
            else
            {
                lib_text_set_resource(object->hp_mp_label, object->get_resource_slot(), SKILL_MSG_MP_COST, 0);
                value = major_mp_cost;
            }

            set_cost_value(object->multiplier_units, units);
            set_cost_value(object->multiplier_tenths, tenths);
            set_cost_value(object->multiplier_hundredths, hundredths);
            set_cost_value(object->cp_value, cp_cost);
            set_cost_value(object->fury_value, major_fury_cost);
            set_cost_value(object->hp_mp_value, value);
            cost_colors(object, 0x508050);
        }
        else
        {
            if (minor_mp_cost == 0)
            {
                lib_text_set_resource(object->hp_mp_label, object->get_resource_slot(), SKILL_MSG_HP_COST, 0);
                value = minor_hp_cost;
            }
            else
            {
                lib_text_set_resource(object->hp_mp_label, object->get_resource_slot(), SKILL_MSG_MP_COST, 0);
                value = minor_mp_cost;
            }

            set_cost_value(object->multiplier_units, 1);
            set_cost_value(object->multiplier_tenths, 0);
            set_cost_value(object->multiplier_hundredths, 0);
            set_cost_value(object->cp_value, cp_cost);
            set_cost_value(object->fury_value, minor_fury_cost);
            set_cost_value(object->hp_mp_value, value);
            cost_colors(object, 0x288080);
        }

        cost_values(object, 1);
    }
    else
    {
        cost_values(object, 0);
    }

    if (code == 97 || code == 98 || code == 100 || code == 99)
    {
        hide_damage_multiplier(object);
    }

    if (code >= 131 && code < 155)
    {
        hide_damage_multiplier(object);
        object->fury_label->visible = 0;
        object->fury_value->visible = 0;
        object->hp_mp_label->visible = 0;
        object->hp_mp_value->visible = 0;
    }
}

void SkillCostWindow::show_help(s32 key)
{
    if (this->title != 0)
    {
        u32 source = this->get_resource_slot();
        lib_text_set_resource(this->title, source, key, 0);
    }
}

s32 SkillCostWindow::create_widgets(u32 associated)
{
    if (static_cast<signed long long>(static_cast<s32>(associated)) == 0)
    {
        return 0;
    }

    FieldMenuWindow::create_container(associated, 16.0f, 384.0f, 16);
    LibPanel* frame = new (0) LibPanel;
    this->title = new (0) LibTextWidget;
    this->multiplier_label = new (0) LibTextWidget;
    this->damage_label = new (0) LibTextWidget;
    this->multiplier_units = new (0) LibNumberWidget;
    this->decimal_point = new (0) LibTextWidget;
    this->multiplier_tenths = new (0) LibNumberWidget;
    this->multiplier_hundredths = new (0) LibNumberWidget;
    this->cp_label = new (0) LibTextWidget;
    this->cp_value = new (0) LibNumberWidget;
    this->fury_label = new (0) LibTextWidget;
    this->fury_value = new (0) LibNumberWidget;
    this->hp_mp_label = new (0) LibTextWidget;
    this->hp_mp_value = new (0) LibNumberWidget;
    lib_panel_init_rectangle(frame, 0, 0.0f, 0.0f, 608.0f, 80.0f, 88.0f);
    lib_container_attach_widget(this->window_container, frame);
    this->title->init_resource_rectangle(16.0f, 16.0f, 0.0f, 0.0f, associated, SKILL_MSG_BLANK, 0);
    LibTextWidget* heading = this->title;
    heading->unk88 = -1.0f;
    heading->needs_redraw = 1;
    lib_container_attach_widget(this->window_container, this->title);
    this->damage_label->init_resource_rectangle(442.0f, 18.0f, 0.0f, 0.0f, associated, 0x17C1, 1);
    this->damage_label->set_tint(0x248CFA);
    this->damage_label->set_scale(0.7f, 0.7f);
    LibTextWidget* damage = this->damage_label;
    damage->unk88 = 2.0f;
    damage->needs_redraw = 1;
    this->damage_label->visible = 0;
    lib_container_attach_widget(this->window_container, this->damage_label);
    this->multiplier_label->init_resource_rectangle(423.0f, 46.0f, 0.0f, 0.0f, associated, 0x17C0, 1);
    this->multiplier_label->set_tint(0x248CFA);
    this->multiplier_label->set_scale(0.7f, 0.7f);
    LibTextWidget* multiplier = this->multiplier_label;
    multiplier->unk88 = 2.0f;
    multiplier->needs_redraw = 1;
    this->multiplier_label->visible = 0;
    lib_container_attach_widget(this->window_container, this->multiplier_label);
    lib_numeric_widget_init_rectangle(this->multiplier_units, 9, associated, 1, 436.0f, 42.0f, 12.0f, 20.0f);
    this->multiplier_units->set_scale(0.85f, 0.85f);
    this->multiplier_units->set_tint(0x288080);
    this->multiplier_units->set_horizontal_align(1);
    this->multiplier_units->set_vertical_align(1);
    this->multiplier_units->visible = 0;
    lib_container_attach_widget(this->window_container, this->multiplier_units);
    this->decimal_point->init_resource_rectangle(448.0f, 45.0f, 0.0f, 0.0f, associated, 0x17C5, 1);
    this->decimal_point->set_tint(0x248CFA);
    this->decimal_point->set_scale(0.7f, 0.7f);
    LibTextWidget* point = this->decimal_point;
    point->unk88 = 2.0f;
    point->needs_redraw = 1;
    this->decimal_point->visible = 0;
    lib_container_attach_widget(this->window_container, this->decimal_point);
    lib_numeric_widget_init_rectangle(this->multiplier_tenths, 8, associated, 1, 454.0f, 42.0f, 12.0f, 20.0f);
    this->multiplier_tenths->set_scale(0.85f, 0.85f);
    this->multiplier_tenths->set_tint(0x288080);
    this->multiplier_tenths->set_horizontal_align(1);
    this->multiplier_tenths->set_vertical_align(1);
    this->multiplier_tenths->visible = 0;
    lib_container_attach_widget(this->window_container, this->multiplier_tenths);
    lib_numeric_widget_init_rectangle(this->multiplier_hundredths, 7, associated, 1, 466.0f, 42.0f, 12.0f, 20.0f);
    this->multiplier_hundredths->set_scale(0.85f, 0.85f);
    this->multiplier_hundredths->set_tint(0x288080);
    this->multiplier_hundredths->set_horizontal_align(1);
    this->multiplier_hundredths->set_vertical_align(1);
    this->multiplier_hundredths->visible = 0;
    lib_container_attach_widget(this->window_container, this->multiplier_hundredths);
    this->cp_label->init_resource_rectangle(572.0f, 18.0f, 0.0f, 0.0f, associated, SKILL_MSG_CP, 1);
    this->cp_label->set_tint(0x248CFA);
    this->cp_label->set_scale(0.7f, 0.7f);
    LibTextWidget* cp = this->cp_label;
    cp->unk88 = 2.0f;
    cp->needs_redraw = 1;
    this->cp_label->visible = 0;
    lib_container_attach_widget(this->window_container, this->cp_label);
    this->fury_label->init_resource_rectangle(532.0f, 18.0f, 0.0f, 0.0f, associated, 0x17C2, 1);
    this->fury_label->set_tint(0x248CFA);
    this->fury_label->set_scale(0.7f, 0.7f);
    LibTextWidget* fury = this->fury_label;
    fury->unk88 = 2.0f;
    fury->needs_redraw = 1;
    this->fury_label->visible = 0;
    lib_container_attach_widget(this->window_container, this->fury_label);
    this->hp_mp_label->init_resource_rectangle(498.0f, 18.0f, 0.0f, 0.0f, associated, SKILL_MSG_HP_COST, 1);
    this->hp_mp_label->set_tint(0x248CFA);
    this->hp_mp_label->set_scale(0.7f, 0.7f);
    LibTextWidget* hp_mp = this->hp_mp_label;
    hp_mp->unk88 = 2.0f;
    hp_mp->needs_redraw = 1;
    this->hp_mp_label->visible = 0;
    lib_container_attach_widget(this->window_container, this->hp_mp_label);
    lib_text_measure_bounds(this->damage_label);
    float cp_width = lib_text_measure_bounds(this->cp_label)->width;
    lib_numeric_widget_init_rectangle(this->cp_value, 0x58, associated, 1, 572.0f, 42.0f, cp_width, 20.0f);
    this->cp_value->set_scale(0.85f, 0.85f);
    this->cp_value->set_tint(0x288080);
    this->cp_value->set_horizontal_align(1);
    this->cp_value->set_vertical_align(1);
    this->cp_value->visible = 0;
    lib_container_attach_widget(this->window_container, this->cp_value);
    float fury_width = lib_text_measure_bounds(this->fury_label)->width;
    lib_numeric_widget_init_rectangle(this->fury_value, 0x58, associated, 1, 540.0f, 42.0f, fury_width, 20.0f);
    this->fury_value->set_scale(0.85f, 0.85f);
    this->fury_value->set_tint(0x288080);
    this->fury_value->set_horizontal_align(1);
    this->fury_value->set_vertical_align(1);
    this->fury_value->visible = 0;
    lib_container_attach_widget(this->window_container, this->fury_value);
    float hp_mp_width = lib_text_measure_bounds(this->hp_mp_label)->width;
    lib_numeric_widget_init_rectangle(this->hp_mp_value, 0x22B8, associated, 1, 498.0f, 42.0f, hp_mp_width, 20.0f);
    this->hp_mp_value->set_scale(0.85f, 0.85f);
    this->hp_mp_value->set_tint(0x288080);
    this->hp_mp_value->set_horizontal_align(1);
    this->hp_mp_value->set_vertical_align(1);
    this->hp_mp_value->visible = 0;
    lib_container_attach_widget(this->window_container, this->hp_mp_value);
    return 1;
}

SkillCostWindow::~SkillCostWindow()
{
}

SkillCostWindow::SkillCostWindow(SkillController* controller)
{
    title = 0;
    unkac = 0;
    cp_label = 0;
    cp_value = 0;
    multiplier_label = 0;
    damage_label = 0;
    multiplier_units = 0;
    decimal_point = 0;
    multiplier_tenths = 0;
    multiplier_hundredths = 0;
    fury_label = 0;
    fury_value = 0;
    hp_mp_label = 0;
    hp_mp_value = 0;
    owner = 0;
    owner = controller;
}

void skill_set_tactical_prompt_state(SkillTacticalPromptWindow* object, s32 state)
{
    if (state == 0)
    {
        object->initiate_label->visible = 0;
        object->toggle_hint->visible = 0;
        object->details_hint->visible = 0;
        object->yes_label->visible = 0;
        object->no_label->visible = 0;
        object->toggle_icon->visible = 0;
        object->details_icon->visible = 0;
    }
    else if (state > 0)
    {
        object->yes_label->visible = 1;
        object->no_label->visible = 0;
    }
    else
    {
        object->yes_label->visible = 0;
        object->no_label->visible = 1;
    }
}

s32 SkillTacticalPromptWindow::create_widgets(u32 associated)
{
    this->FieldMenuWindow::create_container(associated, 320.0f, 176.0f, 15);
    this->initiate_label = new (0) LibTextWidget;
    this->yes_label = new (0) LibTextWidget;
    this->no_label = new (0) LibTextWidget;
    this->toggle_icon = new (0) ItemCreationClass174C40;
    this->toggle_hint = new (0) LibTextWidget;
    this->details_icon = new (0) ItemCreationClass174C40;
    this->details_hint = new (0) LibTextWidget;
    this->initiate_label->init_resource_rectangle(64.0f, 38.0f, 0.0f, 0.0f, (s32)associated, SKILL_MSG_INITIATE, 0);
    this->yes_label->init_resource_rectangle(140.0f, 38.0f, 0.0f, 0.0f, (s32)associated, SKILL_MSG_YES, 0);
    this->no_label->init_resource_rectangle(140.0f, 38.0f, 0.0f, 0.0f, (s32)associated, SKILL_MSG_NO, 0);
    this->yes_label->visible = 0;
    this->no_label->visible = 0;
    lib_indexed_resource_init(this->toggle_icon, 64.0f, 86.0f, 35);
    this->toggle_hint->init_resource_rectangle(100.0f, 90.0f, 0.0f, 0.0f, (s32)associated, SKILL_MSG_SWITCH_ON_OFF, 0);
    lib_indexed_resource_init(this->details_icon, 64.0f, 122.0f, 32);
    this->details_hint->init_resource_rectangle(100.0f, 126.0f, 0.0f, 0.0f, (s32)associated, SKILL_MSG_DETAILED_SETUP, 0);
    lib_container_attach_widget(this->window_container, this->initiate_label);
    lib_container_attach_widget(this->window_container, this->yes_label);
    lib_container_attach_widget(this->window_container, this->no_label);
    lib_container_attach_widget(this->window_container, this->toggle_icon);
    lib_container_attach_widget(this->window_container, this->toggle_hint);
    lib_container_attach_widget(this->window_container, this->details_icon);
    lib_container_attach_widget(this->window_container, this->details_hint);
    return 1;
}

/** @brief Release the resource widget's storage and destroy its base. */
LibImageWidget::~LibImageWidget()
{
}

SkillTacticalPromptWindow::~SkillTacticalPromptWindow()
{
}

void skill_refresh_tactical_detail_help(SkillTacticalDetailWindow* object)
{
    if (object->mode == SKILL_TACTICAL_DETAILS_AURA)
    {
        FieldGridSelector* selection = object->aura_grid;
        SkillController* owner = static_cast<SkillController*>(g_menu_runtime->callbacks->controller);
        owner->window->show_help(object->aura_indices[selection->selected] + SKILL_MSG_AURA_HELP_BASE);
    }
    else if (object->mode == SKILL_TACTICAL_DETAILS_CONVERSION)
    {
        show_grid_message(g_menu_runtime->callbacks->controller, object->conversion_grid, SKILL_MSG_DAMAGE_CONVERSION_HELP_BASE);
    }
}

void skill_select_tactical_detail_mode(SkillTacticalDetailWindow* object, s16 mode)
{
    object->mode = mode;

    if (object->mode == SKILL_TACTICAL_DETAILS_AURA)
    {
        FieldGridUnderline* aura_cursor = object->aura_cursor;
        aura_cursor->draw_alpha = 128.0f;
        aura_cursor->needs_redraw = 1;
        set_grid_visible(object->aura_grid, 1);
        object->set_lists_visible(1, 2);
        FieldGridUnderline* conversion_cursor = object->conversion_cursor;
        conversion_cursor->draw_alpha = 0.0f;
        conversion_cursor->needs_redraw = 1;
        set_grid_visible(object->conversion_grid, 0);

        for (s32 row = 0; row < 2; row++)
        {
            SkillListNode* node = func_0035CAE0(reinterpret_cast<SkillList*>(&object->conversion_labels), row);
            LibTextWidget* label = static_cast<LibTextWidget*>(node->value);
            label->visible = 0;
        }

        skill_refresh_aura_rows(object, 1);
        skill_refresh_tactical_detail_help(object);
    }
    else if (object->mode == SKILL_TACTICAL_DETAILS_CONVERSION)
    {
        FieldGridUnderline* conversion_cursor = object->conversion_cursor;
        conversion_cursor->draw_alpha = 128.0f;
        conversion_cursor->needs_redraw = 1;
        set_grid_visible(object->conversion_grid, 1);

        for (s32 row = 0; row < 2; row++)
        {
            SkillListNode* node = func_0035CAE0(reinterpret_cast<SkillList*>(&object->conversion_labels), row);
            LibTextWidget* label = static_cast<LibTextWidget*>(node->value);
            label->visible = 1;
        }

        FieldGridUnderline* aura_cursor = object->aura_cursor;
        aura_cursor->draw_alpha = 0.0f;
        aura_cursor->needs_redraw = 1;
        set_grid_visible(object->aura_grid, 0);
        object->set_lists_visible(0, 2);
        skill_refresh_damage_conversion_rows(object, 1);
        skill_refresh_tactical_detail_help(object);
    }
    else if (object->mode == SKILL_TACTICAL_DETAILS_HIDDEN)
    {
        FieldGridUnderline* aura_cursor = object->aura_cursor;
        aura_cursor->draw_alpha = 0.0f;
        aura_cursor->needs_redraw = 1;
        set_grid_visible(object->aura_grid, 0);
        object->set_lists_visible(0, 2);
        object->aura_selection_marker->enabled = 0;
        FieldGridUnderline* conversion_cursor = object->conversion_cursor;
        conversion_cursor->draw_alpha = 0.0f;
        conversion_cursor->needs_redraw = 1;
        set_grid_visible(object->conversion_grid, 0);

        for (s32 row = 0; row < 2; row++)
        {
            SkillListNode* node = func_0035CAE0(reinterpret_cast<SkillList*>(&object->conversion_labels), row);
            LibTextWidget* label = static_cast<LibTextWidget*>(node->value);
            label->visible = 0;
        }

        object->conversion_selection_marker->enabled = 0;
    }
}

void skill_refresh_damage_conversion_rows(SkillTacticalDetailWindow* object, s32 reset)
{
    if (object->mode == SKILL_TACTICAL_DETAILS_CONVERSION)
    {
        for (s32 row = 0; row < 2; row++)
        {
            SkillListNode* node = func_0035CAE0(reinterpret_cast<SkillList*>(&object->conversion_labels), row);
            u8& selected = object->conversion_selected[row];
            LibTextWidget* label = static_cast<LibTextWidget*>(node->value);

            if (selected == 1)
            {
                label->tint = 0x808080;
                label->needs_redraw = 1;
                object->conversion_selection_marker->enabled = 1;
                LibTextExtent* bounds = lib_text_measure_bounds(label);
                LibWidget* marker = object->conversion_selection_marker;
                float width = bounds->width;
                float y = object->conversion_y + object->conversion_row_spacing * static_cast<float>(row);
                float x = object->conversion_x;
                marker->rect.x = x;
                marker->rect.y = y;
                marker->rect.width = width;
                marker->rect.height = 24.0f;
                marker->needs_redraw = 1;

                if (reset)
                {
                    FieldGridSelector* grid = object->conversion_grid;
                    grid->index = row;
                    sync_grid_selection(grid);
                    object->conversion_grid->snap_grid_to_cell();
                }
            }
            else
            {
                label->tint = 0x505050;
                label->needs_redraw = 1;
            }

            if (row == object->conversion_grid->selected)
            {
                LibTextExtent* bounds = lib_text_measure_bounds(label);
                lib_marker_set_bright_color(object->conversion_cursor, static_cast<s32>(selected ? 0x808080 : 0x505050));
                object->conversion_cursor->move_grid_underline(row, bounds->width);
            }
        }
    }
}

void skill_refresh_aura_rows(SkillTacticalDetailWindow* object, s32 reset)
{
    if (object->mode == SKILL_TACTICAL_DETAILS_AURA)
    {
        for (s32 row = 0; row < 7; row++)
        {
            SkillListNode* node = func_0035CAE0(reinterpret_cast<SkillList*>(&object->texts), row);
            LibTextWidget* label = static_cast<LibTextWidget*>(node->value);
            label->visible = 0;
        }

        SkillCharacterEquipment* record = &static_cast<SkillCharacterEquipment*>(object->records->equipment)[object->records->current];
        s32 state = saved_tactical_state(record, SKILL_TACTICAL_ANTI_ATTACK_AURA);

        for (s32 row = 0; row < 7; row++)
        {
            s32 aura;
            SkillListNode* node = func_0035CAE0(reinterpret_cast<SkillList*>(&object->texts), row);
            LibTextWidget* label = static_cast<LibTextWidget*>(node->value);
            u8 value = object->aura_indices[row];
            aura = -1;

            if (value != 0)
            {
                aura = value & 0xFF;
                s32 source = static_cast<s32>(object->get_resource_slot());
                lib_text_set_resource(label, source, SKILL_MSG_AURA_NAME_BASE + aura - 1, 0);
                label->visible = 1;
                label->tint = 0x505050;
                label->needs_redraw = 1;

                if (state == aura || state == -aura)
                {
                    object->aura_selection_marker->enabled = 1;
                    LibTextExtent* bounds = lib_text_measure_bounds(label);
                    LibWidget* marker = object->aura_selection_marker;
                    float width = bounds->width;
                    float y = object->aura_y + object->aura_row_spacing * static_cast<float>(row);
                    float x = object->aura_x;
                    marker->rect.x = x;
                    marker->rect.y = y;
                    marker->rect.width = width;
                    marker->rect.height = 24.0f;
                    marker->needs_redraw = 1;
                    label->tint = 0x808080;
                    label->needs_redraw = 1;

                    if (reset)
                    {
                        FieldGridSelector* grid = object->aura_grid;
                        grid->index = row;
                        sync_grid_selection(grid);
                        object->aura_grid->snap_grid_to_cell();
                    }
                }
            }

            if (row == object->aura_grid->selected)
            {
                LibTextExtent* bounds = lib_text_measure_bounds(label);
                object->aura_cursor->move_grid_underline(static_cast<s16>(row), bounds->width);
                s32 color = (state == aura || state == -aura) ? 0x808080 : 0x505050;
                lib_marker_set_bright_color(object->aura_cursor, color);
            }
        }
    }
}

s32 SkillTacticalDetailWindow::on_r2_repeat()
{
    return 0;
}

s32 SkillTacticalDetailWindow::on_l2_repeat()
{
    return 0;
}

u8 SkillTacticalDetailWindow::on_cancel()
{
    FieldMenuWindow* window = static_cast<FieldMenuWindow*>(this->get_parent_window());

    if (window == 0)
    {
        return 3;
    }

    LibWidget* first = this->owner->status->first_display;

    if (first != 0)
    {
        first->visible = 1;
    }

    LibWidget* second = this->owner->status->second_display;

    if (second != 0)
    {
        second->visible = 1;
    }

    skill_select_tactical_detail_mode(this, SKILL_TACTICAL_DETAILS_HIDDEN);
    window->on_focus_returned();
    g_menu_runtime->callbacks->controller->set_focus_window(window);
    return 2;
}

/**
 * @brief Give a window the input focus.
 * @param value Window that receives the button hooks.
 */
void FieldMenuController::set_focus_window(void* value)
{
    focus = value;
}

u8 SkillTacticalDetailWindow::on_confirm()
{
    if (this->mode == SKILL_TACTICAL_DETAILS_AURA)
    {
        FieldGridSelector* grid = this->aura_grid;
        u8 inactive = !grid->arrived;

        if (inactive == 1)
        {
            return 0;
        }

        s32 aura = this->aura_indices[grid->selected];

        if (saved_tactical_state(&static_cast<SkillCharacterEquipment*>(this->records->equipment)[this->records->current], SKILL_TACTICAL_ANTI_ATTACK_AURA) < 0)
        {
            aura = -aura;
        }

        set_tactical_state(&static_cast<SkillCharacterEquipment*>(this->records->equipment)[this->records->current], SKILL_TACTICAL_ANTI_ATTACK_AURA, aura);
    }
    else if (this->mode == SKILL_TACTICAL_DETAILS_CONVERSION)
    {
        FieldGridSelector* grid = this->conversion_grid;
        u8 inactive = !grid->arrived;

        if (inactive == 1)
        {
            return 0;
        }

        switch (grid->selected)
        {
        case 0:
        {
                if (saved_tactical_state(&static_cast<SkillCharacterEquipment*>(this->records->equipment)[this->records->current], SKILL_TACTICAL_DAMAGE_CONVERSION) < 0)
            {
                set_tactical_state(&static_cast<SkillCharacterEquipment*>(this->records->equipment)[this->records->current], SKILL_TACTICAL_DAMAGE_CONVERSION, -SKILL_DAMAGE_CONVERSION_PRESERVE_HP);
            }
            else
            {
                set_tactical_state(&static_cast<SkillCharacterEquipment*>(this->records->equipment)[this->records->current], SKILL_TACTICAL_DAMAGE_CONVERSION, SKILL_DAMAGE_CONVERSION_PRESERVE_HP);
            }
            break;
        }
        case 1:
        {
                if (saved_tactical_state(&static_cast<SkillCharacterEquipment*>(this->records->equipment)[this->records->current], SKILL_TACTICAL_DAMAGE_CONVERSION) < 0)
            {
                set_tactical_state(&static_cast<SkillCharacterEquipment*>(this->records->equipment)[this->records->current], SKILL_TACTICAL_DAMAGE_CONVERSION, -SKILL_DAMAGE_CONVERSION_PRESERVE_MP);
            }
            else
            {
                set_tactical_state(&static_cast<SkillCharacterEquipment*>(this->records->equipment)[this->records->current], SKILL_TACTICAL_DAMAGE_CONVERSION, SKILL_DAMAGE_CONVERSION_PRESERVE_MP);
            }
            break;
        }
        }
    }

    skill_refresh_tactical_detail_choices(this);
    return 1;
}

void SkillTacticalDetailWindow::on_left_repeat()
{
    if (this->mode == SKILL_TACTICAL_DETAILS_AURA)
    {
        u8 inactive = !this->aura_grid->arrived;

        if (inactive == 1)
        {
            return;
        }
    }
    else if (this->mode == SKILL_TACTICAL_DETAILS_CONVERSION)
    {
        u8 inactive = !this->conversion_grid->arrived;

        if (inactive == 1)
        {
            return;
        }
    }

    this->on_cancel();
}

void SkillTacticalDetailWindow::on_down_repeat()
{
    if (this->mode == SKILL_TACTICAL_DETAILS_AURA)
    {
        if (this->aura_row_count <= 1)
        {
            return;
        }

        FieldGridSelector* selection = this->aura_grid;
        u8 inactive = !selection->arrived;

        if (inactive == 1)
        {
            return;
        }

        if (selection->process_direction(1) != 1)
        {
            skill_refresh_aura_rows(this, 0);
            skill_refresh_tactical_detail_help(this);
        }
    }
    else if (this->mode == SKILL_TACTICAL_DETAILS_CONVERSION)
    {
        FieldGridSelector* selection = this->conversion_grid;
        u8 inactive = !selection->arrived;

        if (inactive == 1)
        {
            return;
        }

        if (selection->process_direction(1) != 1)
        {
            skill_refresh_damage_conversion_rows(this, 0);
            skill_refresh_tactical_detail_help(this);
        }
    }
}

void SkillTacticalDetailWindow::on_up_repeat()
{
    if (this->mode == SKILL_TACTICAL_DETAILS_AURA)
    {
        if (this->aura_row_count <= 1)
        {
            return;
        }

        FieldGridSelector* selection = this->aura_grid;
        u8 inactive = !selection->arrived;

        if (inactive == 1)
        {
            return;
        }

        if (selection->process_direction(0) != 1)
        {
            skill_refresh_aura_rows(this, 0);
            skill_refresh_tactical_detail_help(this);
        }
    }
    else if (this->mode == SKILL_TACTICAL_DETAILS_CONVERSION)
    {
        FieldGridSelector* selection = this->conversion_grid;
        u8 inactive = !selection->arrived;

        if (inactive == 1)
        {
            return;
        }

        if (selection->process_direction(0) != 1)
        {
            skill_refresh_damage_conversion_rows(this, 0);
            skill_refresh_tactical_detail_help(this);
        }
    }
}

/**
 * @brief Initialize the damage-conversion grid and register its cursor.
 * @param record Window containing the damage-conversion grid.
 * @return One after setup, or zero when the damage-conversion grid is absent.
 */
s32 skill_initialize_damage_conversion_grid(SkillTacticalDetailWindow* record)
{
    float x;
    float y;

    if (record->conversion_grid == 0)
    {
        return 0;
    }

    x = record->window_container->translation.x + record->conversion_x;
    y = record->window_container->translation.y + record->conversion_y;
    record->conversion_cursor = new (0) FieldGridUnderline;
    record->conversion_cursor->init_grid_underline(record->conversion_grid, 0x808080, record->conversion_x, record->conversion_y, 96.0f, 1.0f);
    lib_container_attach_widget(record->window_container, record->conversion_cursor);
    func_0035C440(reinterpret_cast<SkillList*>(&record->markers), record->conversion_cursor);
    record->conversion_grid->set_grid_dimensions(1, 2);
    record->conversion_grid->set_grid_spacing(0.0f, record->conversion_row_spacing);
    record->conversion_grid->layout = 0;
    record->conversion_grid->wrap = 1;
    record->conversion_grid->position_grid(0, x, y);
    set_grid_visible(record->conversion_grid, 0);
    func_0035C4D0(reinterpret_cast<SkillList*>(&record->grids), record->conversion_grid);
    return 1;
}

/**
 * @brief Initialize the anti-attack aura grid and register its cursor.
 * @param record Window containing the anti-attack aura grid.
 * @return One after setup, or zero when the aura grid is absent.
 */
s32 skill_initialize_aura_grid(SkillTacticalDetailWindow* record)
{
    float x;
    float y;

    if (record->aura_grid == 0)
    {
        return 0;
    }

    x = record->window_container->translation.x + record->aura_x;
    y = record->window_container->translation.y + record->aura_y;
    record->aura_cursor = new (0) FieldGridUnderline;
    record->aura_cursor->init_grid_underline(record->aura_grid, 0x808080, record->aura_x, record->aura_y, 48.0f, 1.0f);
    lib_container_attach_widget(record->window_container, record->aura_cursor);
    func_0035C440(reinterpret_cast<SkillList*>(&record->markers), record->aura_cursor);
    record->aura_grid->set_grid_dimensions(1, 7);
    record->aura_grid->set_grid_spacing(0.0f, record->aura_row_spacing);
    record->aura_grid->layout = 0;
    record->aura_grid->wrap = 1;
    record->aura_grid->position_grid(0, x, y);
    set_grid_visible(record->aura_grid, 0);
    func_0035C4D0(reinterpret_cast<SkillList*>(&record->grids), record->aura_grid);
    return 1;
}

void skill_refresh_tactical_detail_choices(SkillTacticalDetailWindow* object)
{
    SkillTacticalWindow* tactical = object->owner->mode_query;

    if (static_cast<FieldObjectRoot*>(tactical) == g_menu_runtime->callbacks->controller)
    {
        SkillTacticalPromptWindow* prompt = tactical->attachment;

        if (prompt != 0)
        {
            LibContainer* container = prompt->window_container;

            if (container != 0)
            {
                container->visible = 0;
            }
        }

        return;
    }

    for (s32 row = 0; row < 7; row++)
    {
        object->aura_indices[row] = 0;
    }

    object->conversion_selected[0] = 0;
    object->conversion_selected[1] = 0;
    object->records = g_menu_runtime->callbacks->controller->selected_records();

    if (object->records != 0)
    {
        object->aura_row_count = 0;
        SkillCharacterEquipment* record = &static_cast<SkillCharacterEquipment*>(object->records->equipment)[object->records->current];
        u8 available = record->encoded_anti_attack_aura_mask ^ SKILL_TACTICAL_STATE_XOR_KEY;
        append_available_aura(object, available, SKILL_AURA_STANDARD);
        append_available_aura(object, available, SKILL_AURA_TWO_WAY);
        append_available_aura(object, available, SKILL_AURA_RING_WAVE);
        append_available_aura(object, available, SKILL_AURA_HOMING);
        append_available_aura(object, available, SKILL_AURA_WIDE_AREA_HOMING);
        append_available_aura(object, available, SKILL_AURA_REGENERATION);
        append_available_aura(object, available, SKILL_AURA_STAR_GUARD);

        if (object->aura_row_count == 0)
        {
            object->aura_row_count = 1;
        }

        object->aura_grid->set_grid_dimensions(1, object->aura_row_count);
        SkillCharacterEquipment* conversion_record = &static_cast<SkillCharacterEquipment*>(object->records->equipment)[object->records->current];
        s32 state = saved_tactical_state(conversion_record, SKILL_TACTICAL_DAMAGE_CONVERSION);

        if (state == SKILL_DAMAGE_CONVERSION_PRESERVE_HP || state == -SKILL_DAMAGE_CONVERSION_PRESERVE_HP)
        {
            object->conversion_selected[0] = 1;
        }
        else if (state == SKILL_DAMAGE_CONVERSION_PRESERVE_MP || state == -SKILL_DAMAGE_CONVERSION_PRESERVE_MP)
        {
            object->conversion_selected[1] = 1;
        }

        skill_refresh_aura_rows(object, 1);
        skill_refresh_damage_conversion_rows(object, 1);
    }
}

/** @brief Initialize the selection box storage and select kind five. */
inline LibSelectionBox::LibSelectionBox()
{
    kind = 5;
}

u8 skill_initialize_tactical_detail_labels(SkillTacticalDetailWindow* object)
{
    object->aura_row_spacing = 26.0f;
    object->aura_x = 64.0f;
    object->aura_y = 14.0f;

    for (s32 index = 0; index < 7; index++)
    {
        LibTextWidget* item = new (0) LibTextWidget;

        if (item == 0)
        {
            return 0;
        }

        s32 slot = static_cast<s32>(object->get_resource_slot());
        lib_text_init_resource_rectangle(item, slot, index + SKILL_MSG_AURA_NAME_BASE, 0, object->aura_x, object->aura_y + object->aura_row_spacing * (float)index, 0.0f, 0.0f);
        item->unk88 = -1.0f;
        item->needs_redraw = 1;
        lib_container_attach_widget(object->window_container, item);
        func_0035C9D0(reinterpret_cast<SkillList*>(&object->texts), item);
    }

    object->aura_selection_marker = new (0) LibSelectionBox;
    lib_selection_box_init(object->aura_selection_marker, object->aura_x, object->aura_y, 72.0f, 24.0f);
    object->aura_selection_marker->enabled = 0;
    lib_container_attach_widget(object->window_container, object->aura_selection_marker);
    object->conversion_row_spacing = 48.0f;
    object->conversion_x = 116.0f;
    object->conversion_y = 8.0f + (104.0f - object->conversion_row_spacing);

    for (s32 index = 0; index < 2; index++)
    {
        LibTextWidget* item = new (0) LibTextWidget;

        if (item == 0)
        {
            return 0;
        }

        s32 slot = static_cast<s32>(object->get_resource_slot());
        lib_text_init_resource_rectangle(item, slot, index + SKILL_MSG_DAMAGE_CONVERSION_NAME_BASE, 0, object->conversion_x, object->conversion_y + object->conversion_row_spacing * (float)index, 0.0f, 0.0f);
        item->unk88 = -1.0f;
        item->needs_redraw = 1;
        lib_container_attach_widget(object->window_container, item);
        func_0035C9D0(reinterpret_cast<SkillList*>(&object->conversion_labels), item);
    }

    object->conversion_selection_marker = new (0) LibSelectionBox;
    lib_selection_box_init(object->conversion_selection_marker, object->conversion_x, object->conversion_y, 96.0f, 24.0f);
    object->conversion_selection_marker->enabled = 0;
    lib_container_attach_widget(object->window_container, object->conversion_selection_marker);
    return 1;
}

s32 SkillTacticalDetailWindow::create_widgets(u32 associated)
{
    this->FieldMenuWindow::create_container(associated, 320.0f, 176.0f, 15);
    LibScissorWidget* first = new (0) LibScissorWidget;
    LibScissorWidget* second = new (0) LibScissorWidget;
    this->aura_grid = new (0) FieldGridSelector;
    this->conversion_grid = new (0) FieldGridSelector;

    if (first == 0 || second == 0 || this->aura_grid == 0 || this->conversion_grid == 0)
    {
        return 0;
    }

    lib_scissor_init_rectangle(first, 14.0f, 14.0f, 278.0f, 182.0f);
    lib_container_attach_widget(this->window_container, first);
    func_0035CB20(reinterpret_cast<SkillList*>(&this->scissors), first);

    if ((u8)skill_initialize_tactical_detail_labels(this) == 0)
    {
        return 0;
    }

    lib_scissor_init_reset(second, 1);
    lib_container_attach_widget(this->window_container, second);
    func_0035CB20(reinterpret_cast<SkillList*>(&this->scissors), second);

    if ((u8)skill_initialize_aura_grid(this) == 0 ||
        (u8)skill_initialize_damage_conversion_grid(this) == 0)
    {
        return 0;
    }

    skill_refresh_tactical_detail_choices(this);
    skill_refresh_aura_rows(this, 1);
    skill_refresh_damage_conversion_rows(this, 1);
    skill_select_tactical_detail_mode(this, SKILL_TACTICAL_DETAILS_HIDDEN);
    return 1;
}

SkillTacticalDetailWindow::~SkillTacticalDetailWindow()
{
}

SkillTacticalDetailWindow::SkillTacticalDetailWindow()
{
    aura_grid = 0;
    aura_cursor = 0;
    aura_row_spacing = 0.0f;
    conversion_grid = 0;
    conversion_cursor = 0;
    conversion_row_spacing = 0.0f;
    mode = -1;
    records = 0;
    aura_x = 0.0f;
    aura_y = 0.0f;
    conversion_x = 0.0f;
    conversion_y = 0.0f;
    aura_selection_marker = 0;
    conversion_selection_marker = 0;
    aura_row_count = 0;
}

/**
 * @brief Show a mode entry's skill description in the controller window and its mastery in the status window.
 * @param object Mode selection window.
 * @param index Entry row.
 */

void func_0034BD30(SkillModeSelection* object, s32 index)
{
    SkillController* controller;
    SkillCharacterWindow* status;
    s32 character;
    s32* keys = object->skill_name_keys;
    s32* key = index + keys;

    if (*key == 0)
    {
        return;
    }

    controller = static_cast<SkillController*>(g_menu_runtime->callbacks->controller);
    status = static_cast<SkillCharacterWindow*>(object->get_next_window());

    if (controller == 0 || status == 0)
    {
        return;
    }

    if (*key == SKILL_MSG_NONE)
    {
        controller->window->show_help(SKILL_MSG_BLANK);
    }
    else if (*key + 200 >= SKILL_MSG_INVALID_DESCRIPTION)
    {
        controller->window->show_help(SKILL_MSG_INVALID_DESCRIPTION);
    }
    else
    {
        controller->window->show_help(*key + 200);
    }

    FieldRecordSelection* selection = object->record_selection;
    SkillCharacterEquipment* detail = &static_cast<SkillCharacterEquipment*>(selection->equipment)[selection->current];
    character = selection->slots[selection->current];
    s32 kind = -1;
    s32 value = -1;
    s32 mastery = -1;
    s32 remainder = -1;
    s32 entry = func_40AE00(character, *key - SKILL_MSG_NAME_BASE);

    if (lib_resolve_detail_entry(detail, character, entry, &kind, &value, &mastery, &remainder) == 0)
    {
        skill_refresh_mastery_display(status, -1, -1, -1);
    }
    else
    {
        skill_refresh_mastery_display(status, mastery, value, remainder);
    }
}

/**
 * @brief Refresh skill-name and CP row visibility, colors, and selection help.
 * @param record Skill selection window.
 */
void skill_refresh_selection_rows(SkillModeSelection* record)
{
    s32 index;

    for (index = 0; index < 42; index++)
    {
        ListItem0035CCE0* name_label = (ListItem0035CCE0*)func_0035CAE0(reinterpret_cast<SkillList*>(&record->texts), index)->value;
        ListItem0035CCE0* cp_label = (ListItem0035CCE0*)func_0035C890(reinterpret_cast<SkillList*>(&record->cp_rows), index)->value;

        if (record->skill_name_keys[index] == 0 && index > 0)
        {
            name_label->unk3f = 0;
            cp_label->unk3f = 0;
        }
        else if (index == record->selection->selected)
        {
            if (record->row_enabled[index] != 0)
            {
                name_label->unk94 = 0x288080;
                name_label->unk3c = 1;
                cp_label->unk94 = 0x288080;
                cp_label->unk3c = 1;
            }
            else
            {
                name_label->unk94 = 0x505050;
                name_label->unk3c = 1;
                cp_label->unk94 = 0x505050;
                cp_label->unk3c = 1;
            }

            func_0034BD30(record, index);
            lib_text_measure_bounds(reinterpret_cast<LibTextWidget*>(name_label));
            func_4C6A40(name_label);
        }
        else if (record->row_enabled[index] != 0)
        {
            name_label->unk94 = 0x808080;
            name_label->unk3c = 1;
            cp_label->unk94 = 0x288080;
            cp_label->unk3c = 1;
        }
        else
        {
            name_label->unk94 = 0x505050;
            name_label->unk3c = 1;
            cp_label->unk94 = 0x505050;
            cp_label->unk3c = 1;
        }
    }
}

/**
 * @brief Move a row widget vertically by the window's scroll step and mark it changed.
 * @param object Mode selection window.
 * @param node List node holding the row widget.
 */
static inline void scroll_row(SkillModeSelection* object, SkillListNode* node)
{
    LibWidget* row = static_cast<LibWidget*>(node->value);
    float x = row->rect.x;
    float y = row->rect.y;
    float z = row->rect.width;
    float w = row->rect.height;
    y += object->scroll_step;
    row->rect.x = x;
    row->rect.y = y;
    row->rect.width = z;
    row->rect.height = w;
    row->needs_redraw = 1;
}

float skill_step_mode_scroll(SkillModeSelection* object)
{
    SkillListNode* name = reinterpret_cast<SkillListNode*>(object->texts.head->next);
    SkillListNode* cp = object->cp_rows.head->next;

    while (name != 0)
    {
        scroll_row(object, name);
        name = name->next;

        if (cp != 0)
        {
            scroll_row(object, cp);
            cp = cp->next;
        }
    }

    return object->scroll_frames_remaining -= 1.0f;
}

/**
 * @brief Position skill-name and CP rows at the given scroll offset.
 * @param record Skill selection window.
 * @param scroll_offset Vertical scroll offset.
 */
void skill_position_selection_rows(SkillModeSelection* record, float scroll_offset)
{
    s32 index = 0;
    ListNode0035CCE0* name_node = reinterpret_cast<ListNode0035CCE0*>(record->texts.head)->next;
    ListNode0035CCE0* cp_node = reinterpret_cast<ListNode0035CCE0*>(record->cp_rows.head)->next;

    while (name_node != 0)
    {
        ListItem0035CCE0* item = name_node->value;
        float z;
        float w;
        float second_z;
        float second_w;
        float row;
        float x;
        float y;
        float second_x;
        float second_y;
        row = (float)index;
        x = record->name_column_position.x;
        y = record->name_column_position.y;
        z = record->name_column_position.z;
        w = record->name_column_position.w;
        y -= scroll_offset;
        y += record->row_spacing * row;
        item->position.x = x;
        item->position.y = y;
        item->position.z = z;
        item->position.w = w;
        item->unk3c = 1;
        item = name_node->value;
        item->unk94 = 0x808080;
        item->unk3c = 1;
        name_node = name_node->next;

        if (cp_node != 0)
        {
            second_x = record->cp_column_position.x;
            second_y = record->cp_column_position.y;
            second_z = record->cp_column_position.z;
            second_w = record->cp_column_position.w;
            second_y -= scroll_offset;
            second_y += record->row_spacing * row;
            item = cp_node->value;
            item->position.x = second_x;
            item->position.y = second_y;
            item->position.z = second_z;
            item->position.w = second_w;
            item->unk3c = 1;
            item = cp_node->value;
            item->unk94 = 0x288080;
            item->unk3c = 1;
            cp_node = cp_node->next;
        }

        index++;
    }
}

/**
 * @brief Attach the selection marker to the selected skill and refresh its color.
 * @param record Skill selection window.
 */
void skill_refresh_selection_marker(SkillModeSelection* record)
{
    SkillListNode* node = func_0035CAE0(reinterpret_cast<SkillList*>(&record->texts), record->selection->selected);

    if (record->selection_marker != 0)
    {
        if (record->state != 0 && record->animation_mode == 2)
        {
            record->selection_marker->visible = 0;
        }
        else
        {
            record->selection_marker->visible = 1;
        }
    }

    if (node != 0)
    {
        if (record->selection_marker == 0)
        {
            record->selection_marker = new (0) FieldTextUnderline;
            record->selection_marker->init_text_underline(static_cast<LibTextWidget*>(node->value), 0x288080);
            lib_container_attach_widget(record->window_container, record->selection_marker);
        }

        record->selection_marker->set_underline_target(static_cast<LibTextWidget*>(node->value));

        if (record->row_enabled[record->selection->selected] != 0)
        {
            lib_marker_set_bright_color(record->selection_marker, 0x288080);
        }
        else
        {
            lib_marker_set_bright_color(record->selection_marker, 0x505050);
        }

        update_text_underline(record->selection_marker);
    }
}

/**
 * @brief Update the active mode window and its list indicator.
 */
void SkillModeSelection::update()
{
    if (g_menu_runtime->callbacks->controller->get_focus_window() != this)
    {
        return;
    }

    switch (this->state)
    {
    case 0:
    {
        s32 key = this->skill_name_keys[this->selection->selected];

        if (key == 0)
        {
            return;
        }

        s32 message = message_from_key(key);
        SkillController* owner = static_cast<SkillController*>(g_menu_runtime->callbacks->controller);

        if (owner != 0)
        {
            if (message < 0)
            {
                message = 0;
            }

            owner->message = message;
            refresh_owner_message(owner);
        }

        break;
    }
    case 1:
        if (this->animation_mode == 2)
        {
            this->scroll_step *= -1.0f;
        }

        this->state = 2;
    case 2:
        skill_step_mode_scroll(this);

        if (this->scroll_frames_remaining <= 0.0f)
        {
            this->state = 3;
        }
        else
        {
            break;
        }
    case 3:
        this->animation_mode = 0;
        this->scroll_step = 0.0f;
        this->scroll_frames_remaining = 0.0f;
        this->state = 0;
        break;
    }

    if (this->count > 0)
    {
        this->scroll_indicator->visible = 1;
        LibListIndicator* marker = this->scroll_indicator;
        marker->extent = 100.0f * (6.0f / this->scroll_range);
        marker->needs_redraw = 1;
        marker = this->scroll_indicator;
        marker->position = 100.0f * ((float)this->selection->row_count / this->scroll_range);
        marker->needs_redraw = 1;
    }
    else
    {
        this->scroll_indicator->visible = 0;
    }

    skill_refresh_selection_marker(this);
}

/**
 * @brief Return the window with the input focus.
 * @return Focus window.
 */
void* FieldMenuController::get_focus_window()
{
    return focus;
}

s32 SkillModeSelection::on_r2_repeat()
{
    return 0;
}

s32 SkillModeSelection::on_l2_repeat()
{
    return 0;
}

/**
 * @brief Clear the skill rows and their saved row metadata.
 * @param window Skill selection window.
 */
static inline void clear_selection_rows(SkillModeSelection* window)
{
    for (s32 index = 0; index < 42; index++)
    {
        window->skill_name_keys[index] = 0;
        window->unk190[index] = 0;
        window->row_cp_costs[index] = 0;
        window->candidate_skill_ids[index] = 0;
        window->item_count = 0;
    }
}

/**
 * @brief Cancel skill selection and restore the battle setup window.
 * @return Zero when inactive, otherwise event two.
 */
u8 SkillModeSelection::on_cancel()
{
    u8 inactive = !this->selection->arrived;

    if (inactive == 1)
    {
        return 0;
    }

    this->mode = -1;
    clear_selection_rows(this);
    this->state = 0;

    if (this->selection != 0)
    {
        reset_grid_selection(this->selection);
    }

    if (this->selection != 0)
    {
        FieldTextUnderline* marker = this->selection_marker;

        if (marker != 0)
        {
            marker->draw_alpha = 0;
            marker->needs_redraw = 1;
        }

        set_grid_visible(this->selection, 0);
    }

    FieldMenuWindow* associated = static_cast<FieldMenuWindow*>(this->get_parent_window());
    associated->on_focus_returned();
    g_menu_runtime->callbacks->controller->set_focus_window(associated);
    SkillController* owner = this->owner;

    if (owner != 0)
    {
        owner->message = 0;
        refresh_owner_message(owner);
    }

    ListItem0035CCE0* label = static_cast<ListItem0035CCE0*>(func_0035CAE0(reinterpret_cast<SkillList*>(&this->texts), this->selection->selected)->value);

    if (label != 0)
    {
        label->unk94 = 0x808080;
        label->unk3c = 1;
    }

    skill_set_selection_visibility(this, 0, 0);

    if (this->owner->status->first_display != 0 && this->owner->selected_records()->count > 1)
    {
        this->owner->status->first_display->visible = 1;
        this->owner->status->second_display->visible = 1;
    }

    return 2;
}

/**
 * @brief Return the character record selection.
 * @return Owned record selection.
 */
FieldRecordSelection* SkillController::selected_records()
{
    return record_selection;
}

/**
 * @brief Store a battle skill slot's one-based skill index when the protected slot array is valid.
 * @param record Character equipment and skill setup.
 * @param slot Battle skill slot, zero through five.
 * @param value One-based skill index, or zero to clear the slot.
 */
static inline void set_battle_skill_index(SkillCharacterEquipment* record, s32 slot, s32 value)
{
    u8* entry;
    u32 checksum = SKILL_TACTICAL_CHECKSUM_SEED;
    entry = record->encoded_battle_skill_indices;

    for (s32 i = 0; i < 6; i++)
    {
        checksum ^= *entry++;
        checksum = checksum * 2 + 0x31;
    }

    if (record->battle_skill_indices_checksum == checksum && slot >= 0 && static_cast<u32>(slot) < 6 && value + 0x7D70 < 0x7D9B)
    {
        record->encoded_battle_skill_indices[slot] = value ^ SKILL_TACTICAL_STATE_XOR_KEY;
        checksum = SKILL_TACTICAL_CHECKSUM_SEED;
        entry = record->encoded_battle_skill_indices;

        for (s32 i = 0; i < 6; i++)
        {
            checksum ^= *entry++;
            checksum = checksum * 2 + 0x31;
        }

        record->battle_skill_indices_checksum = checksum;
    }
}

u8 SkillModeSelection::on_confirm()
{
    FieldGridSelector* grid = this->selection;
    u8 inactive = !grid->arrived;

    if (inactive == 1)
    {
        return 0;
    }

    s16 row = grid->selected;
    s32 key = this->skill_name_keys[row];

    if (key == 0)
    {
        return 3;
    }

    s32 skill;

    if (key - SKILL_MSG_NONE == 0)
    {
        skill = -1;
    }
    else
    {
        skill = key - SKILL_MSG_NAME_BASE;
    }

    s32 character;
    s32 cp_cost = this->row_cp_costs[row];
    FieldRecordSelection* records = this->record_selection;
    character = records->slots[records->current];
    SkillBattleSetupWindow* battle = static_cast<SkillBattleSetupWindow*>(this->get_parent_window());

    if (battle == 0)
    {
        return 0;
    }

    s32 assigned = battle->cp_costs[this->mode];

    if (assigned == -1)
    {
        assigned = 0;
    }

    assigned = skill_refresh_battle_cp_displays(battle, 1) - assigned;
    SkillCharacterEquipment* record = &static_cast<SkillCharacterEquipment*>(this->record_selection->equipment)[this->record_selection->current];

    if (cp_cost + assigned > character_cp(record))
    {
        return 3;
    }

    if (skill >= 0)
    {
        s32 mapped = func_40AE00(character, skill);

        if (mapped == -1)
        {
            return 3;
        }

        switch (this->mode)
        {
        case 0:
        {
            set_battle_skill_index(selected_equipment(this->record_selection), 0, mapped + 1);
            break;
        }
        case 1:
        {
            set_battle_skill_index(selected_equipment(this->record_selection), 1, mapped + 1);
            break;
        }
        case 2:
        {
            set_battle_skill_index(selected_equipment(this->record_selection), 2, mapped + 1);
            break;
        }
        case 3:
        {
            set_battle_skill_index(selected_equipment(this->record_selection), 3, mapped + 1);
            break;
        }
        case 4:
        {
            set_battle_skill_index(selected_equipment(this->record_selection), 4, mapped + 1);
            break;
        }
        case 5:
        {
            set_battle_skill_index(selected_equipment(this->record_selection), 5, mapped + 1);
            break;
        }
        }
    }
    else
    {
        cp_cost = -1;

        switch (this->mode)
        {
        case 0:
            set_battle_skill_index(&static_cast<SkillCharacterEquipment*>(this->record_selection->equipment)[this->record_selection->current], 0, 0);
            break;
        case 1:
            set_battle_skill_index(&static_cast<SkillCharacterEquipment*>(this->record_selection->equipment)[this->record_selection->current], 1, 0);
            break;
        case 2:
            set_battle_skill_index(&static_cast<SkillCharacterEquipment*>(this->record_selection->equipment)[this->record_selection->current], 2, 0);
            break;
        case 3:
            set_battle_skill_index(&static_cast<SkillCharacterEquipment*>(this->record_selection->equipment)[this->record_selection->current], 3, 0);
            break;
        case 4:
            set_battle_skill_index(&static_cast<SkillCharacterEquipment*>(this->record_selection->equipment)[this->record_selection->current], 4, 0);
            break;
        case 5:
            set_battle_skill_index(&static_cast<SkillCharacterEquipment*>(this->record_selection->equipment)[this->record_selection->current], 5, 0);
            break;
        }
    }

    if (character == 2)
    {
        func_40AE00(2, 0x94);
        FieldRecordSelection* selection = this->record_selection;
        s8 index = selection->current;
        lib_character_recalculate_stats(reinterpret_cast<LibCharacterRecord*>(&selection->records[index]),
                                        reinterpret_cast<LibCharacterEquipment*>(&static_cast<SkillCharacterEquipment*>(selection->equipment)[index]), 0, -1);
    }

    skill_refresh_battle_skill_rows(battle);
    battle->cp_costs[this->mode] = cp_cost;
    skill_refresh_battle_cp_displays(battle, 1);
    SkillController* owner = static_cast<SkillController*>(g_menu_runtime->callbacks->controller);

    if (owner != 0)
    {
        s32 value = skill_refresh_battle_cp_displays(owner->status_rows, 1);
        SkillCharacterWindow* status = owner->status;
        LibNumberWidget* item = status->assigned_cp_value;

        if (item != 0)
        {
            if (value < 0)
            {
                value = 0;
            }

            item->numeric_value = value;
            item->needs_redraw = 1;
        }

        FieldRecordSelection* selection = status->selection;

        if (selection != 0)
        {
            SkillCharacterEquipment* record = &static_cast<SkillCharacterEquipment*>(selection->equipment)[selection->current];

            if (record != 0)
            {
                s32 value = character_cp(record);
                item = status->available_cp_value;
                item->numeric_value = value;
                item->needs_redraw = 1;
            }
        }
    }

    this->mode = -1;
    clear_selection_rows(this);
    this->state = 0;

    if (this->selection != 0)
    {
        reset_grid_selection(this->selection);
    }

    if (this->selection != 0)
    {
        FieldTextUnderline* marker = this->selection_marker;

        if (marker != 0)
        {
            marker->draw_alpha = 0;
            marker->needs_redraw = 1;
        }

        set_grid_visible(this->selection, 0);
    }

    FieldMenuWindow* associated = static_cast<FieldMenuWindow*>(this->get_parent_window());
    associated->on_focus_returned();
    g_menu_runtime->callbacks->controller->set_focus_window(associated);
    ListItem0035CCE0* label = static_cast<ListItem0035CCE0*>(func_0035CAE0(reinterpret_cast<SkillList*>(&this->texts), this->selection->selected)->value);

    if (label != 0)
    {
        label->unk94 = 0x808080;
        label->unk3c = 1;
    }

    SkillController* controller = this->owner;

    if (controller != 0)
    {
        FieldMenuWindow* window = controller->window;

        if (window != 0)
        {
            skill_refresh_costs(window);
        }
    }

    skill_set_selection_visibility(this, 0, 0);

    if (this->owner->status->first_display != 0 && this->owner->selected_records()->count > 1)
    {
        this->owner->status->first_display->visible = 1;
        this->owner->status->second_display->visible = 1;
    }

    return 1;
}

s32 SkillModeSelection::on_r1_repeat()
{
    FieldGridSelector* selection = this->selection;
    u8 inactive = !selection->LibMovementState::arrived;

    if (inactive == 1)
    {
        return 0;
    }

    if ((s32)this->state > 0)
    {
        return 0;
    }

    s16 first = selection->row_count;
    s16 selected = selection->selected;
    s32 count = this->item_count;
    s32 first_index;
    s32 last_index = count - 1;

    if (selected >= last_index)
    {
        return 0;
    }

    if (count < 2)
    {
        return 0;
    }

    s32 visible_index;

    if (count < 6)
    {
        visible_index = last_index;
        first_index = 0;
    }
    else
    {
        visible_index = selected - first;
        first_index = first + 6;
        s32 end = first_index + 6;

        if (end >= count)
        {
            visible_index += end - count;
            first_index = count - 6;

            if (visible_index >= 6)
            {
                visible_index = 5;
            }
        }
    }

    this->scroll_step = -this->row_spacing * (float)(first_index - first);
    this->animation_mode = 2;
    skill_step_mode_scroll(this);
    this->selection->row_count = first_index;
    selection = this->selection;
    selection->index = visible_index;
    sync_grid_selection(selection);
    this->selection->snap_grid_to_cell();
    skill_refresh_selection_rows(this);
    skill_refresh_selection_marker(this);
    refresh_mode_message(this);
    refresh_mode_message(this);
    skill_refresh_selection_marker(this);
    resident_sound_play(g_sound, 0, 0, 0, 127, 64, 0);
    return 0;
}

s32 SkillModeSelection::on_l1_repeat()
{
    u8 inactive = !this->selection->LibMovementState::arrived;

    if (inactive == 1)
    {
        return 0;
    }

    if ((s32)this->state > 0)
    {
        return 0;
    }

    s16 first = this->selection->row_count;
    s16 selected = this->selection->selected;

    if (selected <= 0 && first <= 0)
    {
        return 0;
    }

    s32 first_index = first - 6;
    s32 visible_index = selected - first;

    if (first_index < 0)
    {
        visible_index += first_index;
        first_index = 0;

        if (visible_index < 0)
        {
            visible_index = 0;
        }
    }

    this->scroll_step = this->row_spacing * (float)(first - first_index);
    this->animation_mode = 1;
    skill_step_mode_scroll(this);
    this->selection->row_count = first_index;
    FieldGridSelector* selection = this->selection;
    selection->index = visible_index;
    sync_grid_selection(selection);
    this->selection->snap_grid_to_cell();
    skill_refresh_selection_rows(this);
    skill_refresh_selection_marker(this);
    refresh_mode_message(this);
    refresh_mode_message(this);
    skill_refresh_selection_marker(this);
    resident_sound_play(g_sound, 0, 0, 0, 127, 64, 0);
    return 0;
}

void SkillModeSelection::on_down_repeat()
{
    FieldGridSelector* selection = this->selection;
    u8 inactive = !selection->LibMovementState::arrived;

    if (inactive == 1)
    {
        return;
    }

    if (this->state > 0)
    {
        return;
    }

    if (selection->selected + 1 >= this->item_count)
    {
        return;
    }

    u8 result = selection->process_direction(1);

    if (result == 1)
    {
        return;
    }

    if (result == 3)
    {
        this->state = 1;
        this->scroll_step = this->row_spacing / 4.0f;
        this->scroll_frames_remaining = 4.0f;
        this->animation_mode = 2;
    }

    skill_refresh_selection_rows(this);
    skill_refresh_selection_marker(this);
    refresh_mode_message(this);
    refresh_mode_message(this);
}

void SkillModeSelection::on_up_repeat()
{
    FieldGridSelector* selection = this->selection;
    u8 inactive = !selection->LibMovementState::arrived;

    if (inactive == 1)
    {
        return;
    }

    if (this->state > 0)
    {
        return;
    }

    s16 selected = selection->selected;

    if (selection->row_count == 0 && selected == 0)
    {
        return;
    }

    u8 result = selection->process_direction(0);

    if (result == 1)
    {
        return;
    }

    if (result == 2)
    {
        this->state = 1;
        this->scroll_step = this->row_spacing / 4.0f;
        this->scroll_frames_remaining = 4.0f;
        this->animation_mode = 1;
    }

    skill_refresh_selection_rows(this);
    skill_refresh_selection_marker(this);
    refresh_mode_message(this);
    refresh_mode_message(this);
}

/**
 * @brief Configure the selection grid position and register its display state.
 * @param record Receiver with the display owner and selection grid.
 * @param row_count Number of grid rows; zero leaves the grid unchanged.
 * @return One for zero rows or completed setup, otherwise zero without a display owner.
 */
s32 skill_initialize_selection_grid(SkillModeSelection* record, s16 row_count)
{
    float x;
    float y;

    if (row_count == 0)
    {
        return 1;
    }

    if (record->window_container == 0)
    {
        return 0;
    }

    x = record->window_container->translation.x + record->list_x;
    y = 16.0f + record->window_container->translation.y;
    record->selection->set_grid_dimensions(1, row_count);
    record->selection->set_grid_spacing(0.0f, record->row_spacing);
    record->selection->layout = 0;
    record->selection->wrap = 0;
    record->selection->max_scroll = 36;
    record->selection->position_grid(0, x, y);
    func_0035C4D0(reinterpret_cast<SkillList*>(&record->grids), record->selection);

    if (record->selection != 0)
    {
        FieldTextUnderline* recipient = record->selection_marker;

        if (recipient != 0)
        {
            recipient->draw_alpha = 0;
            recipient->needs_redraw = 1;
        }

        set_grid_visible((FieldGridSelector*)record->selection, 0);
    }

    return 1;
}

/**
 * @brief Check whether a skill differs from the one saved in the mode's battle slot.
 * @param object Mode window.
 * @param mode Character skill mode.
 * @param code Skill code.
 * @return Zero when the slot already holds the skill, otherwise one.
 */
static inline u8 skill_not_assigned(SkillModeSelection* object, s32 mode, s32 code)
{
    s32 slot;
    SkillCharacterEquipment* record = selected_equipment(object->record_selection);

    if (record != 0)
    {
        if (object->mode == 5)
        {
            slot = 4;
        }
        else
        {
            slot = 5;
        }

        if (func_40AE00(mode, code) == battle_skill_index(record, slot) - 1)
        {
            return 0;
        }
    }

    return 1;
}

s32 func_0034E380(SkillModeSelection* object, s32 mode, s32 index)
{
    s32 count = index;

    if (skill_not_assigned(object, mode, 0x8F))
    {
        object->candidate_skill_ids[count++] = 0x8F;
    }

    if (mode != 2)
    {
        if (skill_not_assigned(object, mode, 0x90))
        {
            object->candidate_skill_ids[count++] = 0x90;
        }

        if (skill_not_assigned(object, mode, 0x91))
        {
            object->candidate_skill_ids[count++] = 0x91;
        }
    }

    if (skill_not_assigned(object, mode, 0x92))
    {
        object->candidate_skill_ids[count++] = 0x92;
    }

    if (mode == 2 || mode == 9)
    {
        if (skill_not_assigned(object, mode, 0x94))
        {
            object->candidate_skill_ids[count++] = 0x94;
        }

        if (skill_not_assigned(object, mode, 0x95))
        {
            object->candidate_skill_ids[count++] = 0x95;
        }
    }

    if (skill_not_assigned(object, mode, 0x96))
    {
        object->candidate_skill_ids[count++] = 0x96;
    }

    if (skill_not_assigned(object, mode, 0x97))
    {
        object->candidate_skill_ids[count++] = 0x97;
    }

    if (skill_not_assigned(object, mode, 0x98))
    {
        object->candidate_skill_ids[count++] = 0x98;
    }

    if (skill_not_assigned(object, mode, 0x99))
    {
        object->candidate_skill_ids[count++] = 0x99;
    }

    if (skill_not_assigned(object, mode, 0x9A))
    {
        object->candidate_skill_ids[count++] = 0x9A;
    }

    return count;
}

s32 func_0034F1A0(SkillModeSelection* object, s32 mode, s32 index)
{
    s32 count = 0;
    count += index;

    switch (mode)
    {
    case 1:
        object->candidate_skill_ids[count++] = 30;
        object->candidate_skill_ids[count++] = 31;
        object->candidate_skill_ids[count++] = 32;
        object->candidate_skill_ids[count++] = 33;
        object->candidate_skill_ids[count++] = 34;
        object->candidate_skill_ids[count++] = 35;
        object->candidate_skill_ids[count++] = 36;
        object->candidate_skill_ids[count++] = 37;
        object->candidate_skill_ids[count++] = 38;
        object->candidate_skill_ids[count++] = 39;
        break;
    case 2:
        object->candidate_skill_ids[count++] = 1;
        object->candidate_skill_ids[count++] = 2;
        object->candidate_skill_ids[count++] = 3;
        object->candidate_skill_ids[count++] = 5;
        object->candidate_skill_ids[count++] = 7;
        object->candidate_skill_ids[count++] = 9;
        object->candidate_skill_ids[count++] = 10;
        object->candidate_skill_ids[count++] = 11;
        object->candidate_skill_ids[count++] = 12;
        object->candidate_skill_ids[count++] = 13;
        object->candidate_skill_ids[count++] = 14;
        object->candidate_skill_ids[count++] = 15;
        object->candidate_skill_ids[count++] = 18;
        object->candidate_skill_ids[count++] = 19;
        object->candidate_skill_ids[count++] = 20;
        object->candidate_skill_ids[count++] = 21;
        object->candidate_skill_ids[count++] = 22;
        object->candidate_skill_ids[count++] = 23;
        object->candidate_skill_ids[count++] = 24;
        object->candidate_skill_ids[count++] = 25;
        object->candidate_skill_ids[count++] = 26;
        object->candidate_skill_ids[count++] = 27;
        object->candidate_skill_ids[count++] = 28;
        object->candidate_skill_ids[count++] = 29;
        object->candidate_skill_ids[count++] = 17;
        break;
    case 3:
        object->candidate_skill_ids[count++] = 41;
        object->candidate_skill_ids[count++] = 42;
        object->candidate_skill_ids[count++] = 43;
        object->candidate_skill_ids[count++] = 44;
        object->candidate_skill_ids[count++] = 45;
        object->candidate_skill_ids[count++] = 46;
        object->candidate_skill_ids[count++] = 47;
        object->candidate_skill_ids[count++] = 48;
        object->candidate_skill_ids[count++] = 49;
        object->candidate_skill_ids[count++] = 50;
        break;
    case 4:
        object->candidate_skill_ids[count++] = 52;
        object->candidate_skill_ids[count++] = 53;
        object->candidate_skill_ids[count++] = 54;
        object->candidate_skill_ids[count++] = 55;
        object->candidate_skill_ids[count++] = 56;
        object->candidate_skill_ids[count++] = 57;
        object->candidate_skill_ids[count++] = 58;
        object->candidate_skill_ids[count++] = 59;
        object->candidate_skill_ids[count++] = 60;
        object->candidate_skill_ids[count++] = 61;
        break;
    case 5:
        object->candidate_skill_ids[count++] = 63;
        object->candidate_skill_ids[count++] = 64;
        object->candidate_skill_ids[count++] = 65;
        object->candidate_skill_ids[count++] = 66;
        object->candidate_skill_ids[count++] = 67;
        object->candidate_skill_ids[count++] = 68;
        object->candidate_skill_ids[count++] = 69;
        object->candidate_skill_ids[count++] = 70;
        object->candidate_skill_ids[count++] = 71;
        object->candidate_skill_ids[count++] = 72;
        break;
    case 6:
        object->candidate_skill_ids[count++] = 74;
        object->candidate_skill_ids[count++] = 75;
        object->candidate_skill_ids[count++] = 76;
        object->candidate_skill_ids[count++] = 77;
        object->candidate_skill_ids[count++] = 78;
        object->candidate_skill_ids[count++] = 79;
        object->candidate_skill_ids[count++] = 80;
        object->candidate_skill_ids[count++] = 81;
        object->candidate_skill_ids[count++] = 82;
        object->candidate_skill_ids[count++] = 83;
        break;
    case 7:
        object->candidate_skill_ids[count++] = 85;
        object->candidate_skill_ids[count++] = 86;
        object->candidate_skill_ids[count++] = 87;
        object->candidate_skill_ids[count++] = 88;
        object->candidate_skill_ids[count++] = 89;
        object->candidate_skill_ids[count++] = 90;
        object->candidate_skill_ids[count++] = 91;
        object->candidate_skill_ids[count++] = 92;
        object->candidate_skill_ids[count++] = 93;
        object->candidate_skill_ids[count++] = 94;
        break;
    case 8:
        object->candidate_skill_ids[count++] = 96;
        object->candidate_skill_ids[count++] = 97;
        object->candidate_skill_ids[count++] = 98;
        object->candidate_skill_ids[count++] = 99;
        object->candidate_skill_ids[count++] = 100;
        object->candidate_skill_ids[count++] = 101;
        object->candidate_skill_ids[count++] = 102;
        object->candidate_skill_ids[count++] = 103;
        object->candidate_skill_ids[count++] = 104;
        object->candidate_skill_ids[count++] = 105;
        break;
    case 9:
        object->candidate_skill_ids[count++] = 1;
        object->candidate_skill_ids[count++] = 5;
        object->candidate_skill_ids[count++] = 107;
        object->candidate_skill_ids[count++] = 108;
        object->candidate_skill_ids[count++] = 109;
        object->candidate_skill_ids[count++] = 110;
        object->candidate_skill_ids[count++] = 111;
        object->candidate_skill_ids[count++] = 112;
        object->candidate_skill_ids[count++] = 113;
        object->candidate_skill_ids[count++] = 114;
        object->candidate_skill_ids[count++] = 115;
        object->candidate_skill_ids[count++] = 116;
        break;
    case 10:
        object->candidate_skill_ids[count++] = 118;
        object->candidate_skill_ids[count++] = 119;
        object->candidate_skill_ids[count++] = 120;
        object->candidate_skill_ids[count++] = 121;
        object->candidate_skill_ids[count++] = 122;
        object->candidate_skill_ids[count++] = 123;
        object->candidate_skill_ids[count++] = 124;
        object->candidate_skill_ids[count++] = 125;
        object->candidate_skill_ids[count++] = 126;
        object->candidate_skill_ids[count++] = 127;
        break;
    }

    return count;
}

s32 func_0034FB40(SkillModeSelection* object, s32 mode, s32 index)
{
    s32 count = 0;
    count += index;

    switch (mode)
    {
    case 2:
        object->candidate_skill_ids[count++] = 4;
        object->candidate_skill_ids[count++] = 6;
        object->candidate_skill_ids[count++] = 8;
        object->candidate_skill_ids[count++] = 16;
        break;
    case 9:
        object->candidate_skill_ids[count++] = 1;
        object->candidate_skill_ids[count++] = 4;
        object->candidate_skill_ids[count++] = 5;
        object->candidate_skill_ids[count++] = 6;
        object->candidate_skill_ids[count++] = 16;
        break;
    }

    return count;
}

s32 func_0034FC30(SkillModeSelection* object, s32 mode, s32 index)
{
    s32 count = 0;
    count += index;

    switch (mode)
    {
    case 1:
        object->candidate_skill_ids[count++] = 30;
        object->candidate_skill_ids[count++] = 31;
        object->candidate_skill_ids[count++] = 32;
        object->candidate_skill_ids[count++] = 33;
        object->candidate_skill_ids[count++] = 34;
        object->candidate_skill_ids[count++] = 35;
        object->candidate_skill_ids[count++] = 36;
        object->candidate_skill_ids[count++] = 37;
        object->candidate_skill_ids[count++] = 38;
        object->candidate_skill_ids[count++] = 39;
        break;
    case 2:
        object->candidate_skill_ids[count++] = 1;
        object->candidate_skill_ids[count++] = 2;
        object->candidate_skill_ids[count++] = 3;
        object->candidate_skill_ids[count++] = 5;
        object->candidate_skill_ids[count++] = 7;
        object->candidate_skill_ids[count++] = 9;
        object->candidate_skill_ids[count++] = 10;
        object->candidate_skill_ids[count++] = 11;
        object->candidate_skill_ids[count++] = 12;
        object->candidate_skill_ids[count++] = 13;
        object->candidate_skill_ids[count++] = 14;
        object->candidate_skill_ids[count++] = 15;
        object->candidate_skill_ids[count++] = 18;
        object->candidate_skill_ids[count++] = 19;
        object->candidate_skill_ids[count++] = 20;
        object->candidate_skill_ids[count++] = 21;
        object->candidate_skill_ids[count++] = 22;
        object->candidate_skill_ids[count++] = 23;
        object->candidate_skill_ids[count++] = 24;
        object->candidate_skill_ids[count++] = 25;
        object->candidate_skill_ids[count++] = 26;
        object->candidate_skill_ids[count++] = 27;
        object->candidate_skill_ids[count++] = 28;
        object->candidate_skill_ids[count++] = 29;
        break;
    case 3:
        object->candidate_skill_ids[count++] = 41;
        object->candidate_skill_ids[count++] = 42;
        object->candidate_skill_ids[count++] = 43;
        object->candidate_skill_ids[count++] = 44;
        object->candidate_skill_ids[count++] = 45;
        object->candidate_skill_ids[count++] = 46;
        object->candidate_skill_ids[count++] = 47;
        object->candidate_skill_ids[count++] = 48;
        object->candidate_skill_ids[count++] = 49;
        object->candidate_skill_ids[count++] = 50;
        break;
    case 4:
        object->candidate_skill_ids[count++] = 52;
        object->candidate_skill_ids[count++] = 53;
        object->candidate_skill_ids[count++] = 54;
        object->candidate_skill_ids[count++] = 55;
        object->candidate_skill_ids[count++] = 56;
        object->candidate_skill_ids[count++] = 57;
        object->candidate_skill_ids[count++] = 58;
        object->candidate_skill_ids[count++] = 59;
        object->candidate_skill_ids[count++] = 60;
        object->candidate_skill_ids[count++] = 61;
        break;
    case 5:
        object->candidate_skill_ids[count++] = 63;
        object->candidate_skill_ids[count++] = 64;
        object->candidate_skill_ids[count++] = 65;
        object->candidate_skill_ids[count++] = 66;
        object->candidate_skill_ids[count++] = 67;
        object->candidate_skill_ids[count++] = 68;
        object->candidate_skill_ids[count++] = 69;
        object->candidate_skill_ids[count++] = 70;
        object->candidate_skill_ids[count++] = 71;
        object->candidate_skill_ids[count++] = 72;
        break;
    case 6:
        object->candidate_skill_ids[count++] = 74;
        object->candidate_skill_ids[count++] = 75;
        object->candidate_skill_ids[count++] = 76;
        object->candidate_skill_ids[count++] = 77;
        object->candidate_skill_ids[count++] = 78;
        object->candidate_skill_ids[count++] = 79;
        object->candidate_skill_ids[count++] = 80;
        object->candidate_skill_ids[count++] = 81;
        object->candidate_skill_ids[count++] = 82;
        object->candidate_skill_ids[count++] = 83;
        break;
    case 7:
        object->candidate_skill_ids[count++] = 85;
        object->candidate_skill_ids[count++] = 86;
        object->candidate_skill_ids[count++] = 87;
        object->candidate_skill_ids[count++] = 88;
        object->candidate_skill_ids[count++] = 89;
        object->candidate_skill_ids[count++] = 90;
        object->candidate_skill_ids[count++] = 91;
        object->candidate_skill_ids[count++] = 92;
        object->candidate_skill_ids[count++] = 93;
        object->candidate_skill_ids[count++] = 94;
        break;
    case 8:
        object->candidate_skill_ids[count++] = 96;
        object->candidate_skill_ids[count++] = 97;
        object->candidate_skill_ids[count++] = 98;
        object->candidate_skill_ids[count++] = 99;
        object->candidate_skill_ids[count++] = 100;
        object->candidate_skill_ids[count++] = 101;
        object->candidate_skill_ids[count++] = 102;
        object->candidate_skill_ids[count++] = 103;
        object->candidate_skill_ids[count++] = 104;
        object->candidate_skill_ids[count++] = 105;
        break;
    case 9:
        object->candidate_skill_ids[count++] = 1;
        object->candidate_skill_ids[count++] = 5;
        object->candidate_skill_ids[count++] = 107;
        object->candidate_skill_ids[count++] = 108;
        object->candidate_skill_ids[count++] = 109;
        object->candidate_skill_ids[count++] = 110;
        object->candidate_skill_ids[count++] = 111;
        object->candidate_skill_ids[count++] = 112;
        object->candidate_skill_ids[count++] = 113;
        object->candidate_skill_ids[count++] = 114;
        object->candidate_skill_ids[count++] = 115;
        object->candidate_skill_ids[count++] = 116;
        break;
    case 10:
        object->candidate_skill_ids[count++] = 118;
        object->candidate_skill_ids[count++] = 119;
        object->candidate_skill_ids[count++] = 120;
        object->candidate_skill_ids[count++] = 121;
        object->candidate_skill_ids[count++] = 122;
        object->candidate_skill_ids[count++] = 123;
        object->candidate_skill_ids[count++] = 124;
        object->candidate_skill_ids[count++] = 125;
        object->candidate_skill_ids[count++] = 126;
        object->candidate_skill_ids[count++] = 127;
        break;
    }

    return count;
}

s32 func_003505C0(SkillModeSelection* object, s32 mode, s32 index)
{
    s32 count = 0;
    count += index;

    switch (mode)
    {
    case 2:
        object->candidate_skill_ids[count++] = 4;
        object->candidate_skill_ids[count++] = 6;
        object->candidate_skill_ids[count++] = 8;
        object->candidate_skill_ids[count++] = 16;
        break;
    case 9:
        object->candidate_skill_ids[count++] = 1;
        object->candidate_skill_ids[count++] = 4;
        object->candidate_skill_ids[count++] = 5;
        object->candidate_skill_ids[count++] = 6;
        object->candidate_skill_ids[count++] = 16;
        break;
    }

    return count;
}

void skill_build_mode_candidates(SkillModeSelection* object, s32 mode, s16 kind)
{
    s32 count = 0;

    switch (kind)
    {
    case 0:
    case 2:
        object->candidate_skill_ids[0] = 0x81;
        object->candidate_skill_ids[1] = 0x82;
        count = 2;
    case 1:
    case 3:
        s32 index = 0;
        index += count;
        object->candidate_skill_ids[index++] = 0x85;
        object->candidate_skill_ids[index++] = 0x86;
        object->candidate_skill_ids[index++] = 0x87;
        object->candidate_skill_ids[index++] = 0x88;
        object->candidate_skill_ids[index++] = 0x89;
        object->candidate_skill_ids[index++] = 0x8A;
        object->candidate_skill_ids[index++] = 0x8B;
        object->candidate_skill_ids[index++] = 0x8C;
        object->candidate_skill_ids[index++] = 0x8D;
        object->candidate_skill_ids[index++] = 0x8E;
        count = index;
        break;
    }

    switch (kind)
    {
    case 0:
        count = func_003505C0(object, mode, count);
    case 1:
        func_0034FC30(object, mode, count);
        break;
    case 2:
        count = func_0034FB40(object, mode, count);
    case 3:
        func_0034F1A0(object, mode, count);
        break;
    case 4:
    case 5:
        func_0034E380(object, mode, count);
        break;
    }
}

/**
 * @brief Set how many rows a selection list scrolls over.
 * @param list Selection list.
 * @param rows Row count.
 */
static inline void set_visible_rows(FieldGridSelector* list, s32 rows)
{
    list->max_scroll = rows;
}

/**
 * @brief Rebuild the mode rows for a signed mode code.
 * @param object Mode-selection window.
 * @param mode Signed mode.
 * @return One on success, or zero on failure.
 */
s32 func_00350890(SkillModeSelection* object, s16 mode)
{
    if (object->visible == 0)
    {
        return 0;
    }

    object->mode = -1;
    clear_selection_rows(object);
    object->state = 0;

    if (object->selection != 0)
    {
        reset_grid_selection(object->selection);
    }

    SkillCharacterEquipment* record = selected_equipment(object->record_selection);
    s32 character = object->record_selection->slots[object->record_selection->current];
    object->mode = mode;
    skill_build_mode_candidates(object, character, object->mode);
    LibTextWidget* label;
    LibNumberWidget* cp_row = 0;
    // TODO: A second variable for the later cost rows is a guess; with one shared variable it doesn't match.
    LibNumberWidget* row_cost;
    s32 count;

    for (count = 0; count < 42; count++)
    {
        label = static_cast<LibTextWidget*>(func_0035CAE0(reinterpret_cast<SkillList*>(&object->texts), count)->value);
        label->visible = 0;
        cp_row = static_cast<LibNumberWidget*>(func_0035C890(reinterpret_cast<SkillList*>(&object->cp_rows), count)->value);
        cp_row->visible = 0;
    }

    object->scroll_range = 0.0f;
    count = 0;
    label = static_cast<LibTextWidget*>(func_0035CAE0(reinterpret_cast<SkillList*>(&object->texts), count)->value);
    label->visible = object->visible;
    object->skill_name_keys[count] = SKILL_MSG_NONE;
    object->row_cp_costs[count] = 0;
    lib_text_set_resource(label, object->get_resource_slot(), object->skill_name_keys[count], 0);
    cp_row->visible = 0;
    count++;
    s32 found;
    s32 skill_id = -1;
    s32 mastery = -1;
    s32 level = -1;
    s32 remaining = -1;
    FieldRecord* entry = &object->record_selection->records[object->record_selection->current];
    SkillCharacterEquipment* detail = selected_equipment(object->record_selection);
    s32 minor_mp = 0;
    s32 minor_hp = 0;
    s32 cp_cost = 0;
    s32 minor_fury = 0;
    s32 major_damage_scale = 0;
    s32 selected_row = 0;
    SkillBattleSetupWindow* setup = static_cast<SkillBattleSetupWindow*>(object->get_parent_window());

    for (s32 index = 0; index < 42; index++)
    {
        found = lib_resolve_detail_entry(detail, character, index, &skill_id, &mastery, &level, &remaining);
        bool excluded = true;

        if (found != 0)
        {
            for (s32 candidate = 0; candidate < 42; candidate++)
            {
                if (object->candidate_skill_ids[candidate] == skill_id)
                {
                    excluded = false;
                    break;
                }
            }
        }

        if (excluded)
        {
            continue;
        }

        func_4095C0(skill_id, entry, detail, &minor_mp, &minor_hp, &cp_cost, &minor_fury, &major_damage_scale, 0, 0, 0);
        label = static_cast<LibTextWidget*>(func_0035CAE0(reinterpret_cast<SkillList*>(&object->texts), count)->value);
        row_cost = static_cast<LibNumberWidget*>(func_0035C890(reinterpret_cast<SkillList*>(&object->cp_rows), count)->value);
        label->visible = object->visible;

        if (found == 0)
        {
            object->skill_name_keys[count] = SKILL_MSG_NONE;
            object->row_cp_costs[count] = 0xFF;
            object->row_enabled[count] = 0;
            lib_text_set_resource(label, object->get_resource_slot(), object->skill_name_keys[count], 0);
            label->draw_scale = 0.9f;
            label->needs_redraw = 1;
            continue;
        }

        row_cost->visible = object->visible;
        object->skill_name_keys[count] = skill_id + SKILL_MSG_NAME_BASE;
        lib_text_set_resource(label, object->get_resource_slot(), object->skill_name_keys[count], 0);
        object->row_cp_costs[count] = cp_cost;
        set_cost_value(row_cost, cp_cost);
        label->draw_scale = 0.9f;
        label->needs_redraw = 1;
        float scale = 214.0f / lib_text_measure_bounds(label)->width;
        scale = ee_min(scale, 1.0f);
        label->draw_scale = 0.9f * scale;
        label->needs_redraw = 1;
        s32 code = func_40AE00(character, skill_id);
        s32 equipped = battle_skill_index(record, mode);

        if (equipped != 0 && equipped - 1 == code)
        {
            selected_row = count;
        }

        count++;
    }

    if (count != 0)
    {
        object->scroll_range = (float)count;
    }

    object->item_count = count;
    s32 sum = skill_refresh_battle_cp_displays(setup, 1);
    s32 current_cost = setup->cp_costs[object->mode];
    current_cost = (current_cost == -1) ? 0 : current_cost;
    s32 base = sum - current_cost;
    s32 available = checked_character_cp(record);
    object->row_enabled[0] = 1;

    for (s32 row = 1; row < count; row++)
    {
        label = static_cast<LibTextWidget*>(func_0035CAE0(reinterpret_cast<SkillList*>(&object->texts), row)->value);
        row_cost = static_cast<LibNumberWidget*>(func_0035C890(reinterpret_cast<SkillList*>(&object->cp_rows), row)->value);

        if (available < base + object->row_cp_costs[row])
        {
            object->row_enabled[row] = 0;
            label->set_tint(0x505050);
            row_cost->set_tint(0x505050);
        }
        else
        {
            object->row_enabled[row] = 1;
        }
    }

    FieldGridSelector* selection;

    if (selected_row >= 3 && count > 6)
    {
        if (selected_row + 3 < count)
        {
            selection = object->selection;
            selection->row_count = selected_row - 3;
            selection = object->selection;
            selection->index = 3;
            sync_grid_selection(selection);
            object->selection->snap_grid_to_cell();
        }
        else
        {
            selection = object->selection;
            selection->row_count = count - 6;
            selection = object->selection;
            selection->index = selected_row - count + 6;
            sync_grid_selection(selection);
            object->selection->snap_grid_to_cell();
        }
    }
    else
    {
        selection = object->selection;
        selection->index = selected_row;
        sync_grid_selection(selection);
        object->selection->snap_grid_to_cell();
    }

    if (count != 0)
    {
        if (count < 6)
        {
            object->count = count;
        }
        else
        {
            object->count = count - 6;
        }

        set_visible_rows(object->selection, object->count);
    }

    skill_position_selection_rows(object, object->row_spacing * (float)object->selection->row_count);
    skill_refresh_selection_rows(object);
    skill_refresh_selection_marker(object);
    refresh_battle_cp_values(static_cast<SkillController*>(g_menu_runtime->callbacks->controller)->status, sum);
    return 1;
}

s32 skill_create_mode_rows(SkillModeSelection* object)
{
    for (s32 row = 0; row < 42; row++)
    {
        LibTextWidget* text = new (0) LibTextWidget;

        if (text == 0)
        {
            return 0;
        }

        float y = object->row_height + object->row_spacing * (float)row;
        text->init_resource_rectangle(4.0f + object->list_x, y, 180.0f, 22.0f, (s32)object->get_resource_slot(), SKILL_MSG_NONE, 0);
        text->unk88 = -1.0f;
        text->needs_redraw = 1;
        text->set_scale(0.92f, 0.92f);
        lib_container_attach_widget(object->window_container, text);
        func_0035C9D0(reinterpret_cast<SkillList*>(&object->texts), text);
        LibNumberWidget* cost = new (0) LibNumberWidget;

        if (cost == 0)
        {
            return 0;
        }

        y = (8.0f + object->row_height) + object->row_spacing * (float)row;
        lib_numeric_widget_init_rectangle(cost, 0, (s32)object->get_resource_slot(), 1, 250.0f, y, 16.0f, 8.0f);
        cost->set_scale(0.9f, 0.9f);
        cost->set_tint(0x288080);
        cost->set_horizontal_align(1);
        cost->set_vertical_align(1);
        cost->visible = 0;
        lib_container_attach_widget(object->window_container, cost);
        func_0035C780(reinterpret_cast<SkillList*>(&object->cp_rows), cost);
    }

    SkillListNode* node = reinterpret_cast<SkillListNode*>(object->texts.head->next);
    const LibUiRect* position = &static_cast<LibWidget*>(node->value)->rect;

    if (node == 0 || position == 0)
    {
        return 0;
    }

    float y = position->y;
    float z = position->width;
    float w = position->height;
    float x = position->x;
    object->name_column_position.x = x;
    object->name_column_position.y = y;
    object->name_column_position.z = z;
    object->name_column_position.w = w;
    node = object->cp_rows.head->next;
    position = &static_cast<LibWidget*>(node->value)->rect;

    if (node == 0 || position == 0)
    {
        return 0;
    }

    y = position->y;
    z = position->width;
    w = position->height;
    x = position->x;
    object->cp_column_position.x = x;
    object->cp_column_position.y = y;
    object->cp_column_position.z = z;
    object->cp_column_position.w = w;
    return 1;
}

/**
 * @brief Set skill rows, CP heading, and grid activity.
 * @param object Skill selection window.
 * @param flag Display visibility word.
 * @param active Grid activity value.
 */
void skill_set_selection_visibility(SkillModeSelection* object, u32 flag, s32 active)
{
    object->visible = flag;
    object->set_lists_visible(flag, 2);

    if (object->selection != 0)
    {
        LibWidget* recipient = reinterpret_cast<LibWidget*>(object->selection_marker);

        if (recipient != 0)
        {
            if (active != 0)
            {
                recipient->draw_alpha = 128.0f;
                recipient->needs_redraw = 1;
            }
            else
            {
                recipient->draw_alpha = 0.0f;
                recipient->needs_redraw = 1;
            }
        }

        set_grid_visible(object->selection, active);
    }

    SkillListNode* node = object->cp_rows.head->next;
    s32 index = 0;

    for (; node != 0; node = node->next, index++)
    {
        if (index == 0)
        {
            static_cast<LibWidget*>(node->value)->visible = 0;
        }
        else
        {
            static_cast<LibWidget*>(node->value)->visible = flag & 0xFF;
        }
    }

    object->cp_heading->visible = flag;

    if ((u8)flag == 1 && (u8)active == 1)
    {
        skill_refresh_selection_rows(object);
    }

    if ((u8)flag == 0)
    {
        object->scroll_indicator->visible = 0;
    }
}

#include "overlays/lib/list_indicator_inlines.h"

s32 SkillModeSelection::create_widgets(u32 associated)
{
    this->FieldMenuWindow::create_container(associated, 320.0f, 176.0f, 15);
    this->cp_heading = new (0) LibTextWidget;
    this->cp_heading->init_resource_rectangle(248.0f, 9.0f, 0.0f, 0.0f, static_cast<s32>(associated), SKILL_MSG_CP, 1);
    lib_container_attach_widget(this->window_container, this->cp_heading);
    this->cp_heading->set_tint(0x288CFF);
    this->cp_heading->set_scale(0.6f, 0.6f);

    {
        LibTextWidget* display = this->cp_heading;
        display->unk88 = 2.0f;
        display->needs_redraw = 1;
    }

    this->cp_heading->visible = 0;
    LibScissorWidget* first = new (0) LibScissorWidget;
    LibScissorWidget* second = new (0) LibScissorWidget;
    this->selection = new (0) FieldGridSelector;

    if (first == 0 || second == 0 || this->selection == 0)
    {
        return 0;
    }

    lib_scissor_init_rectangle(first, 14.0f, 20.0f, 278.0f, 176.0f);
    lib_container_attach_widget(this->window_container, first);
    func_0035CB20(reinterpret_cast<SkillList*>(&this->scissors), first);

    if ((u8)skill_create_mode_rows(this) == 0)
    {
        return 0;
    }

    this->scroll_indicator = new (0) LibListIndicator;
    lib_list_indicator_init(this->scroll_indicator, 280.0f, 18.0f, 178.0f, 100.0f, 0.0f);
    lib_container_attach_widget(this->window_container, this->scroll_indicator);
    this->scroll_indicator->visible = 0;
    lib_scissor_init_reset(second, 1);
    lib_container_attach_widget(this->window_container, second);
    func_0035CB20(reinterpret_cast<SkillList*>(&this->scissors), second);

    if ((u8)skill_initialize_selection_grid(this, 6) == 0)
    {
        return 0;
    }

    return 1;
}

SkillModeSelection::~SkillModeSelection()
{
}

SkillModeSelection::SkillModeSelection(SkillController* controller)
{
    selection = 0;
    row_spacing = 29.0f;
    list_x = 20.0f;
    row_height = 24.0f;
    record_selection = 0;
    state = 0;
    scroll_step = 0;
    scroll_frames_remaining = 0;
    unke0 = 0;
    selection_marker = 0;
    mode = -1;
    clear_selection_rows(this);
    state = 0;

    if (selection != 0)
    {
        reset_grid_selection(selection);
    }

    scroll_indicator = 0;
    scroll_range = 0;
    owner = 0;
    owner = controller;
    visible = 0;
    cp_heading = 0;
}

s32 SkillModeMessageWindow::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 320.0f, 176.0f, 0xF);
    LibPanel* widget = new (0) LibPanel;

    if (widget == 0)
    {
        return 0;
    }

    lib_panel_init_rectangle(widget, 0, 0.0f, 0.0f, 304.0f, 208.0f, 88.0f);
    lib_container_attach_widget(this->window_container, widget);
    return 1;
}

SkillModeMessageWindow::~SkillModeMessageWindow()
{
}

void SkillTacticalWindow::update()
{
    func_00351BE0(this);

    if (g_menu_runtime->callbacks->controller->get_focus_window() == this)
    {
        FieldMenuWindow* window = static_cast<FieldMenuWindow*>(this->get_next_window());
        window->set_lists_visible(0, 4);
    }
}

void SkillTacticalWindow::on_focus_returned()
{
    FieldGridSelector* selection = this->selection;
    selection->LibMovementState::alpha = 128.0f;
    selection->geometry_dirty = 1;
    LibContainer* display = this->attachment->window_container;

    if (display != 0)
    {
        display->visible = 1;
    }

    SkillController* owner = static_cast<SkillController*>(g_menu_runtime->callbacks->controller);
    FieldMenuWindow* window = owner->window;

    if (this->row_count > 0)
    {
        window->show_help(this->row_modes[this->selection->selected] + SKILL_MSG_TACTICAL_HELP_BASE);
    }
    else
    {
        window->show_help(SKILL_MSG_BLANK);
    }
}

/**
 * @brief Show the tactical prompt's initiate label with the yes or no answer for a saved state.
 * @param prompt Tactical prompt window.
 * @param state Saved tactical state; positive shows yes.
 */
static inline void show_tactical_prompt(SkillTacticalPromptWindow* prompt, s32 state)
{
    prompt->initiate_label->visible = 1;

    if (state > 0)
    {
        prompt->yes_label->visible = 1;
        prompt->no_label->visible = 0;
    }
    else
    {
        prompt->yes_label->visible = 0;
        prompt->no_label->visible = 1;
    }
}

/**
 * @brief Find a tactical row's mode label.
 * @param object Tactical selection window.
 * @param index Row index.
 * @return Label text widget.
 */
static inline LibTextWidget* tactical_row_label(SkillTacticalWindow* object, s32 index)
{
    return static_cast<LibTextWidget*>(func_0035CAE0(reinterpret_cast<SkillList*>(&object->texts), index)->value);
}

void func_00351BE0(SkillTacticalWindow* object)
{
    for (s32 index = 0; index < 5; index++)
    {
        static_cast<LibWidget*>(func_0035CAE0(reinterpret_cast<SkillList*>(&object->texts), index)->value)->visible = 0;
    }

    if (object->row_count > 0)
    {
        lib_marker_set_bright_color(object->cursor, 0x808080);

        for (s32 index = 0; index < object->row_count; index++)
        {
            LibTextWidget* text = tactical_row_label(object, index);
            text->visible = object->active;
            s32 value = tactical_mode_state(&static_cast<SkillCharacterEquipment*>(object->records->equipment)[object->records->current], object->row_modes[index]);

            if (value > 0)
            {
                text->set_tint(0x808080);
            }
            else
            {
                text->set_tint(0x505050);
            }

            if (index == object->selection->selected)
            {
                if (object == g_menu_runtime->callbacks->controller->get_focus_window())
                {
                    if (value > 0)
                    {
                        text->set_tint(0x288080);
                        lib_marker_set_bright_color(object->cursor, 0x288080);
                    }
                    else
                    {
                        lib_marker_set_bright_color(object->cursor, 0x505050);
                    }

                    object->cursor->move_grid_underline((s16)index, lib_text_measure_bounds(text)->width);
                }
            }

            if (object == g_menu_runtime->callbacks->controller->get_focus_window())
            {
                SkillController* owner = static_cast<SkillController*>(g_menu_runtime->callbacks->controller);
                FieldMenuWindow* window = owner->window;

                if (object->row_count > 0)
                {
                    window->show_help(object->row_modes[object->selection->selected] + SKILL_MSG_TACTICAL_HELP_BASE);
                }
                else
                {
                    window->show_help(SKILL_MSG_BLANK);
                }
            }
        }

        s32 mode = object->row_modes[object->selection->selected];
        s32 value = tactical_mode_state(&static_cast<SkillCharacterEquipment*>(object->records->equipment)[object->records->current], mode);

        if (object == g_menu_runtime->callbacks->controller->get_focus_window())
        {
            if (mode == SKILL_TACTICAL_CURE_CONDITION || mode == SKILL_TACTICAL_BERSERK || mode == SKILL_TACTICAL_COMBAT_TRAINING)
            {
                SkillTacticalPromptWindow* prompt = object->attachment;
                show_tactical_prompt(prompt, value);
                prompt->details_icon->visible = 0;
                prompt->details_hint->visible = 0;
                prompt->toggle_icon->visible = 1;
                prompt->toggle_hint->visible = 1;
                prompt->details_icon->visible = 0;
                prompt->details_hint->visible = 0;
            }

            if (mode == SKILL_TACTICAL_DAMAGE_CONVERSION)
            {
                SkillTacticalPromptWindow* prompt = object->attachment;
                show_tactical_prompt(prompt, value);
                prompt->toggle_icon->visible = 1;
                prompt->toggle_hint->visible = 1;
                prompt->details_icon->visible = 1;
                prompt->details_hint->visible = 1;
            }

            if (mode == SKILL_TACTICAL_ANTI_ATTACK_AURA)
            {
                SkillTacticalPromptWindow* prompt = object->attachment;
                show_tactical_prompt(prompt, value);
                prompt->toggle_icon->visible = 1;
                prompt->toggle_hint->visible = 1;
                prompt->details_icon->visible = 1;
                prompt->details_hint->visible = 1;
            }
        }
        else
        {
            if (object == g_menu_runtime->callbacks->controller->get_focus_window())
            {
                skill_set_tactical_prompt_state(object->attachment, value);
            }
            else
            {
                skill_set_tactical_prompt_state(object->attachment, 0);
            }
        }
    }
}

void SkillTacticalWindow::on_down_repeat()
{
    FieldGridSelector* selection = this->selection;
    u8 inactive = !selection->arrived;

    if (inactive == 1)
    {
        return;
    }

    if (this->row_count < 2)
    {
        return;
    }

    if (selection->process_direction(1) != 1)
    {
        func_00351BE0(this);
    }
}

void SkillTacticalWindow::on_up_repeat()
{
    FieldGridSelector* selection = this->selection;
    u8 inactive = !selection->arrived;

    if (inactive == 1)
    {
        return;
    }

    if (this->row_count < 2)
    {
        return;
    }

    if (selection->process_direction(0) != 1)
    {
        func_00351BE0(this);
    }
}

void skill_open_tactical_details(SkillTacticalWindow* object)
{
    u8 mode;

    switch (object->row_modes[object->selection->selected])
    {
    case SKILL_TACTICAL_ANTI_ATTACK_AURA:
        mode = SKILL_TACTICAL_DETAILS_AURA;
        break;
    case SKILL_TACTICAL_DAMAGE_CONVERSION:
        mode = SKILL_TACTICAL_DETAILS_CONVERSION;
        break;
    default:
        return;
    }

    SkillTacticalDetailWindow* window = static_cast<SkillTacticalDetailWindow*>(object->get_next_window());
    skill_select_tactical_detail_mode(window, mode);
    FieldGridSelector* selection = object->selection;
    selection->LibMovementState::alpha = 64.0f;
    selection->geometry_dirty = 1;
    LibContainer* display = object->attachment->window_container;

    if (display != 0)
    {
        display->visible = 0;
    }

    g_menu_runtime->callbacks->controller->set_focus_window(window);
}

/**
 * @brief Decode one tactical skill state if the checksum holds.
 * @param states Encoded states.
 * @param stored_checksum Stored checksum.
 * @param index Mode index.
 * @return Decoded state, or zero.
 */
static inline s32 tactical_skill_state(const u8* states, const u32& stored_checksum, s32 index)
{
    u32 checksum = SKILL_TACTICAL_CHECKSUM_SEED;

    for (s32 entry = 0; entry < SKILL_TACTICAL_MODE_COUNT; entry++)
    {
        checksum ^= states[entry];
        checksum = checksum * 2 + 0x31;
    }

    if (stored_checksum != checksum)
    {
        return 0;
    }

    if (index < 0)
    {
        return 0;
    }

    if (static_cast<u32>(index) >= SKILL_TACTICAL_MODE_COUNT)
    {
        return 0;
    }

    return static_cast<s8>(states[index]) ^ SKILL_TACTICAL_STATE_XOR_KEY;
}

/**
 * @brief Encode one tactical skill state and refresh the checksum.
 * @param states Encoded states.
 * @param stored_checksum Stored checksum.
 * @param index Mode index.
 * @param state New state.
 */
static inline void set_tactical_skill_state(u8* states, u32& stored_checksum, s32 index, s32 state)
{
    u8* entry_byte = states;
    u32 checksum = SKILL_TACTICAL_CHECKSUM_SEED;

    for (s32 entry = 0; entry < SKILL_TACTICAL_MODE_COUNT; entry++)
    {
        checksum ^= *entry_byte++;
        checksum = checksum * 2 + 0x31;
    }

    if (stored_checksum == checksum && index >= 0 && static_cast<u32>(index) < SKILL_TACTICAL_MODE_COUNT)
    {
        states[index] = state ^ SKILL_TACTICAL_STATE_XOR_KEY;
        checksum = SKILL_TACTICAL_CHECKSUM_SEED;
        entry_byte = states;

        for (s32 entry = 0; entry < SKILL_TACTICAL_MODE_COUNT; entry++)
        {
            checksum ^= *entry_byte++;
            checksum = checksum * 2 + 0x31;
        }

        stored_checksum = checksum;
    }
}

u8 func_003523A0(SkillTacticalWindow* object)
{
    s32 mode = object->row_modes[object->selection->selected];
    SkillCharacterEquipment* record = current_equipment(object->records);
    s32 state = tactical_skill_state(record->encoded_tactical_skill_states, record->tactical_skill_states_checksum, mode);

    if (state != 0)
    {
        s32 next_state = -state;
        set_tactical_skill_state(record->encoded_tactical_skill_states, record->tactical_skill_states_checksum, mode, next_state);
    }

    skill_refresh_tactical_rows(object);

    if (state != 0)
    {
        skill_set_tactical_prompt_state(object->attachment, -state);
    }

    return 1;
}

s32 SkillTacticalWindow::on_r2_repeat()
{
    FieldGridSelector* selection = this->selection;
    u8 inactive = !selection->arrived;

    if (inactive == 1)
    {
        return 0;
    }

    SkillController* owner = static_cast<SkillController*>(g_menu_runtime->callbacks->controller);
    SkillCharacterWindow* status = owner->status;

    if (owner == 0 || status == 0)
    {
        return 0;
    }

    this->character_rows[(u8)this->records->slots[this->records->current]] = selection->index;
    return cycle_status_record(status, 1);
}

s32 SkillTacticalWindow::on_l2_repeat()
{
    FieldGridSelector* selection = this->selection;
    u8 inactive = !selection->arrived;

    if (inactive == 1)
    {
        return 0;
    }

    SkillController* owner = static_cast<SkillController*>(g_menu_runtime->callbacks->controller);
    SkillCharacterWindow* status = owner->status;

    if (owner == 0 || status == 0)
    {
        return 0;
    }

    this->character_rows[(u8)this->records->slots[this->records->current]] = selection->index;
    return cycle_status_record(status, 0);
}

u8 SkillTacticalWindow::on_cancel()
{
    u8 inactive = !this->selection->arrived;

    if (inactive == 1)
    {
        return 0;
    }

    this->character_rows[(u8)this->records->slots[this->records->current]] = this->selection->index;
    clear_tactical_choices(this);
    LibContainer* display = this->attachment->window_container;

    if (display != 0)
    {
        display->visible = 0;
    }

    FieldMenuWindow* associated = static_cast<FieldMenuWindow*>(this->get_parent_window());
    associated->on_focus_returned();
    g_menu_runtime->callbacks->controller->set_focus_window(associated);
    this->active = 1;
    func_00351BE0(this);

    if (g_menu_runtime->callbacks->controller->get_focus_window() == this)
    {
        s32 opacity = this->row_count ? 128 : 0;
        LibWidget* cursor = this->cursor;
        cursor->draw_alpha = (float)opacity;
        cursor->needs_redraw = 1;
    }
    else
    {
        LibWidget* cursor = this->cursor;
        cursor->draw_alpha = 0.0f;
        cursor->needs_redraw = 1;
    }

    set_grid_visible(this->selection, 0);
    return 2;
}

u8 SkillTacticalWindow::on_square()
{
    FieldGridSelector* selection = this->selection;
    u8 inactive = !selection->arrived;

    if (inactive == 1)
    {
        return 0;
    }

    if (this->row_count == 0)
    {
        return 0;
    }

    this->character_rows[(u8)this->records->slots[this->records->current]] = selection->index;

    if (func_003523A0(this) == 3)
    {
        return 3;
    }

    return 1;
}

u8 SkillTacticalWindow::on_confirm()
{
    FieldGridSelector* selection = this->selection;
    u8 inactive = !selection->arrived;
    s16 index;
    s16 mode;
    LibWidget* display;

    if (inactive == 1)
    {
        return 0;
    }

    index = selection->selected;

    if (this->row_count == 0)
    {
        return 3;
    }

    mode = this->row_modes[index];

    if (mode == SKILL_TACTICAL_ANTI_ATTACK_AURA || mode == SKILL_TACTICAL_DAMAGE_CONVERSION)
    {
        skill_open_tactical_details(this);
        display = this->parent->status->first_display;

        if (display != 0)
        {
            display->visible = 0;
        }

        display = this->parent->status->second_display;

        if (display != 0)
        {
            display->visible = 0;
        }

        return 1;
    }

    return 0;
}

/**
 * @brief Refresh the tactical modes, selected character's row, and associated displays.
 * @param object Tactical selection window.
 */
void skill_refresh_tactical_rows(SkillTacticalWindow* object)
{
    object->records = g_menu_runtime->callbacks->controller->selected_records();

    if (object->records == 0 || object->attachment == 0)
    {
        return;
    }

    clear_tactical_choices(object);
    collect_tactical_rows(object);

    if (object->row_count > 0)
    {
        for (s32 row = 0; row < object->row_count; row++)
        {
            LibTextWidget* label = static_cast<LibTextWidget*>(func_0035CAE0(reinterpret_cast<SkillList*>(&object->texts), row)->value);
            u32 source = object->get_resource_slot();
            lib_text_set_resource(label, source, object->row_modes[row] + SKILL_MSG_TACTICAL_NAME_BASE, 0);
            label->visible = object->active;
        }

        if (object->active != 0)
        {
            if (g_menu_runtime->callbacks->controller->get_focus_window() == object)
            {
                if (object->parent->tactical_details != 0)
                {
                    skill_refresh_tactical_detail_choices(object->parent->tactical_details);
                }

                if (object->attachment != 0)
                {
                    if (object->row_count != 0)
                    {
                        LibContainer* display = object->attachment->window_container;

                        if (display != 0)
                        {
                            display->visible = 1;
                        }
                    }
                    else
                    {
                        LibContainer* display = object->attachment->window_container;

                        if (display != 0)
                        {
                            display->visible = 0;
                        }
                    }
                }

                object->cursor->visible = 1;
                s32 opacity = object->row_count ? 128 : 0;
                LibWidget* cursor = object->cursor;
                cursor->draw_alpha = (float)opacity;
                cursor->needs_redraw = 1;
                func_00351BE0(object);
            }
            else
            {
                object->cursor->visible = 0;
            }
        }
    }
    else
    {
        skill_set_tactical_prompt_state(object->attachment, 0);
        object->cursor->visible = 0;
        SkillController* owner = static_cast<SkillController*>(g_menu_runtime->callbacks->controller);
        FieldMenuWindow* window = owner->window;

        if (object->row_count > 0)
        {
            window->show_help(object->row_modes[object->selection->selected] + SKILL_MSG_TACTICAL_HELP_BASE);
        }
        else
        {
            window->show_help(SKILL_MSG_BLANK);
        }
    }
}

/**
 * @brief Create the five hidden tactical mode labels.
 * @param window Tactical selection window.
 */
static inline void create_tactical_labels(SkillTacticalWindow* window)
{
    for (s32 row = 0; row < 5; row++)
    {
        LibTextWidget* label = new (0) LibTextWidget;
        label->unk88 = -1.0f;
        label->needs_redraw = 1;
        s32 source = static_cast<s32>(window->get_resource_slot());
        label->init_resource_rectangle(window->row_x, window->row_y + window->row_spacing * (float)row,
            0.0f, 0.0f, source, row + 0x1A9E, 0);
        label->visible = 0;
        lib_container_attach_widget(window->window_container, label);
        func_0035C9D0(reinterpret_cast<SkillList*>(&window->texts), label);
    }
}

s32 SkillTacticalWindow::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 16.0f, 176.0f, 15);
    LibScissorWidget* clip = new (0) LibScissorWidget;
    LibScissorWidget* reset = new (0) LibScissorWidget;
    selection = new (0) FieldGridSelector;

    if (clip == 0 || reset == 0 || selection == 0)
    {
        return 0;
    }

    lib_scissor_init_rectangle(clip, 8.0f, 8.0f, 288.0f, 192.0f);
    lib_container_attach_widget(window_container, clip);
    func_0035CB20(reinterpret_cast<SkillList*>(&scissors), clip);
    create_tactical_labels(this);
    lib_scissor_init_reset(reset, 1);
    lib_container_attach_widget(window_container, reset);
    func_0035CB20(reinterpret_cast<SkillList*>(&scissors), reset);
    cursor = new (0) FieldGridUnderline;
    cursor->init_grid_underline(selection, 0x288080, row_x, row_y, 144.0f, 1.0f);
    lib_container_attach_widget(window_container, cursor);
    func_0035C440(reinterpret_cast<SkillList*>(&markers), cursor);
    const float* position = &window_container->translation.x;
    float grid_x = 24.0f + position[0];
    float grid_y = position[1] + row_y;
    selection->set_grid_dimensions(1, 5);
    selection->set_grid_spacing(0.0f, row_spacing);
    selection->layout = 0;
    selection->wrap = 1;
    selection->position_grid(0, grid_x, grid_y);
    set_grid_visible(selection, 0);
    func_0035C4D0(reinterpret_cast<SkillList*>(&grids), selection);
    skill_refresh_tactical_rows(this);
    return 1;
}

SkillTacticalWindow::~SkillTacticalWindow()
{
}

/** @brief Initialize tactical row positions, character links, and selection state. */
SkillTacticalWindow::SkillTacticalWindow()
{
    selection = 0;
    attachment = 0;
    cursor = 0;
    row_x = 32.0f;
    row_y = 20.0f;
    row_spacing = 36.0f;
    unkb6 = 0;
    row_count = 0;
    records = g_menu_runtime->callbacks->controller->selected_records();
    clear_tactical_choices(this);

    for (s32 i = 0; i < 5; i++)
    {
        row_modes[i] = 0;
    }

    for (s32 i = 0; i < 12; i++)
    {
        character_rows[i] = 0;
    }

    active = 0;
}

/**
 * @brief Refresh equipped CP values and their visibility.
 * @param owner Battle setup window.
 * @param mode Nonzero to show CP displays.
 * @return Equipped CP sum when shown, otherwise zero.
 */
s32 skill_refresh_battle_cp_displays(SkillBattleSetupWindow* owner, s32 mode)
{
    s32 sum = 0;
    s32 i;
    owner->cp_heading->visible = mode;

    if (mode != 0)
    {
        for (i = 0; i < 6; i++)
        {
            s32 value = owner->cp_costs[i];
            LibNumberWidget* item = owner->cp_values[i];
            item->numeric_value = value;
            item->needs_redraw = 1;

            if (value == -1)
            {
                owner->cp_values[i]->visible = 0;
                value = 0;
            }
            else
            {
                owner->cp_values[i]->visible = 1;
            }

            sum += value;
        }
    }
    else
    {
        for (i = 0; i < 6; i++)
        {
            owner->cp_values[i]->visible = 0;
        }
    }

    return sum;
}

/**
 * @brief Show battle setup displays and set selection activity.
 * @param object Battle setup window.
 * @param flag Display flag word.
 * @param active Nonzero to activate the selection grid.
 */
void skill_set_battle_setup_visibility(SkillBattleSetupWindow* object, u32 flag, s32 active)
{
    object->visible = flag;
    object->selection_active = active;
    object->set_lists_visible(flag, 0x42);
    set_list_display_flags(&object->slot_separators, flag);
    set_list_display_flags(&object->skill_name_labels, flag);

    if (active != 0)
    {
        LibWidget* display = object->display;
        display->draw_alpha = 128.0f;
        display->needs_redraw = 1;
    }
    else
    {
        LibWidget* display = object->display;
        display->draw_alpha = 0.0f;
        display->needs_redraw = 1;
    }

    set_grid_visible(object->selection, active);
    skill_refresh_battle_cp_displays(object, flag);
}

void SkillBattleSetupWindow::on_focus_returned()
{
    FieldGridSelector* selection = this->selection;
    selection->LibMovementState::alpha = 128.0f;
    selection->geometry_dirty = 1;
    skill_refresh_battle_selection(this);
    SkillController* owner = static_cast<SkillController*>(g_menu_runtime->callbacks->controller);
    SkillCharacterWindow* status = owner->status;

    if (owner != 0 && status != 0)
    {
        s32 index = this->selection->selected;

        if (this->skill_name_keys[index] == SKILL_MSG_NONE)
        {
            skill_refresh_mastery_display(status, -1, -1, -1);
        }
        else
        {
            skill_refresh_mastery_display(status, this->skill_levels[index], this->mastery_values[index], this->next_level_remaining[index]);
        }
    }
}

/**
 * @brief Show the equipped battle skill's description, or clear it for an empty slot.
 * @param object Battle setup window.
 */
void skill_refresh_battle_message(SkillBattleSetupWindow* object)
{
    SkillController* owner = static_cast<SkillController*>(g_menu_runtime->callbacks->controller);
    FieldGridSelector* selection = object->selection;
    FieldMenuWindow* window = owner->window;

    if (selection == 0 || owner == 0 || window == 0)
    {
        return;
    }

    s16 row = selection->selected;
    s32 key = object->skill_name_keys[row];

    if (key == SKILL_MSG_NONE)
    {
        owner->message = 0;
        refresh_owner_message(owner);
        window->show_help(SKILL_MSG_BLANK);
    }
    else
    {
        set_row_message(owner, row, key);
        s32 text = key + 0xC8;

        if (text >= SKILL_MSG_INVALID_DESCRIPTION)
        {
            window->show_help(SKILL_MSG_INVALID_DESCRIPTION);
        }
        else
        {
            window->show_help(text);
        }
    }
}

void SkillBattleSetupWindow::update()
{
    if (g_menu_runtime->callbacks->controller->get_focus_window() == this)
    {
        skill_refresh_battle_message(this);
    }
}

/**
 * @brief Color the selected battle row and position its highlight.
 * @param record Battle setup window.
 */
void skill_refresh_battle_selection(SkillBattleSetupWindow* record)
{
    s32 index;

    for (index = 0; index < 6; index++)
    {
        ListItem0035CCE0* slot_label = (ListItem0035CCE0*)func_0035CAE0(reinterpret_cast<SkillList*>(&record->texts), index)->value;
        ListItem0035CCE0* separator = (ListItem0035CCE0*)func_0035CAE0(reinterpret_cast<SkillList*>(&record->slot_separators), index)->value;

        if (index == record->selection->selected)
        {
            LibTextExtent* metrics;
            slot_label->unk94 = 0x288080;
            slot_label->unk3c = 1;
            separator->unk94 = 0x288080;
            separator->unk3c = 1;
            metrics = lib_text_measure_bounds(reinterpret_cast<LibTextWidget*>(slot_label));
            record->display->place_underline(slot_label->position.x,
                                             1.0f + (24.0f + slot_label->position.y), 16.0f + metrics->width);
        }
        else
        {
            slot_label->unk94 = 0x808080;
            slot_label->unk3c = 1;
            separator->unk94 = 0x808080;
            separator->unk3c = 1;
        }
    }
}

s32 SkillBattleSetupWindow::on_r2_repeat()
{
    u8 inactive = !this->selection->arrived;

    if (inactive == 1)
    {
        return 0;
    }

    SkillController* owner = static_cast<SkillController*>(g_menu_runtime->callbacks->controller);
    SkillCharacterWindow* status = owner->status;

    if (owner == 0 || status == 0)
    {
        return 0;
    }

    return cycle_status_record(status, 1);
}

s32 SkillBattleSetupWindow::on_l2_repeat()
{
    u8 inactive = !this->selection->arrived;

    if (inactive == 1)
    {
        return 0;
    }

    SkillController* owner = static_cast<SkillController*>(g_menu_runtime->callbacks->controller);
    SkillCharacterWindow* status = owner->status;

    if (owner == 0 || status == 0)
    {
        return 0;
    }

    return cycle_status_record(status, 0);
}

void SkillBattleSetupWindow::on_down_repeat()
{
    FieldGridSelector* selection = this->selection;
    u8 inactive = !selection->arrived;

    if (inactive == 1)
    {
        return;
    }

    if (selection != 0 && selection->selected == 3)
    {
        selection->set_grid_origin(this->selection_x, this->selection_y + this->support_row_gap);
    }

    if (this->selection->process_direction(1) == 1)
    {
        return;
    }

    if (this->attachment != 0)
    {
        this->attachment->deactivate();
    }

    skill_refresh_battle_selection(this);
    SkillController* owner = static_cast<SkillController*>(g_menu_runtime->callbacks->controller);
    SkillCharacterWindow* status = owner->status;

    if (owner != 0)
    {
        if (status != 0)
        {
            s32 index = this->selection->selected;

            if (this->skill_name_keys[index] == SKILL_MSG_NONE)
            {
                skill_refresh_mastery_display(status, -1, -1, -1);
            }
            else
            {
                skill_refresh_mastery_display(status, this->skill_levels[index], this->mastery_values[index], this->next_level_remaining[index]);
            }
        }
    }
}

void SkillBattleSetupWindow::on_up_repeat()
{
    FieldGridSelector* selection = this->selection;
    u8 inactive = !selection->arrived;

    if (inactive == 1)
    {
        return;
    }

    if (selection != 0 && selection->selected == 4)
    {
        selection->set_grid_origin(this->selection_x, this->selection_y);
    }

    if (this->selection->process_direction(0) == 1)
    {
        return;
    }

    if (this->attachment != 0)
    {
        this->attachment->deactivate();
    }

    skill_refresh_battle_selection(this);
    SkillController* owner = static_cast<SkillController*>(g_menu_runtime->callbacks->controller);
    SkillCharacterWindow* status = owner->status;

    if (owner != 0)
    {
        if (status != 0)
        {
            s32 index = this->selection->selected;

            if (this->skill_name_keys[index] == SKILL_MSG_NONE)
            {
                skill_refresh_mastery_display(status, -1, -1, -1);
            }
            else
            {
                skill_refresh_mastery_display(status, this->skill_levels[index], this->mastery_values[index], this->next_level_remaining[index]);
            }
        }
    }
}

u8 SkillBattleSetupWindow::on_cancel()
{
    u8 inactive = !this->selection->arrived;

    if (inactive == 1)
    {
        return 0;
    }

    SkillController* owner = this->owner;

    if (owner != 0)
    {
        owner->message = 0;
        refresh_owner_message(owner);
    }

    for (s32 index = 0; index < 6; index++)
    {
        ListItem0035CCE0* slot_label = static_cast<ListItem0035CCE0*>(func_0035CAE0(reinterpret_cast<SkillList*>(&this->texts), index)->value);

        if (slot_label != 0)
        {
            slot_label->unk94 = 0x808080;
            slot_label->unk3c = 1;
        }

        ListItem0035CCE0* separator = static_cast<ListItem0035CCE0*>(func_0035CAE0(reinterpret_cast<SkillList*>(&this->slot_separators), index)->value);

        if (separator != 0)
        {
            separator->unk94 = 0x808080;
            separator->unk3c = 1;
        }
    }

    SkillModeSelection* mode = static_cast<SkillModeSelection*>(this->get_next_window());

    if (mode != 0 && this->selection != 0)
    {
        skill_set_selection_visibility(mode, 0, 0);
    }

    skill_set_battle_setup_visibility(this, 1, 0);
    FieldMenuWindow* associated = static_cast<FieldMenuWindow*>(this->get_parent_window());
    associated->on_focus_returned();
    g_menu_runtime->callbacks->controller->set_focus_window(associated);
    return 2;
}

/**
 * @brief Open skill selection for the current battle slot and hide character navigation.
 * @return Selection event one.
 */
u8 SkillBattleSetupWindow::on_confirm()
{
    if (this->attachment != 0)
    {
        this->attachment->deactivate();
    }

    SkillModeSelection* mode = static_cast<SkillModeSelection*>(this->get_next_window());

    if (mode != 0 && this->selection != 0)
    {
        skill_set_selection_visibility(mode, 1, 1);
        func_00350890(mode, this->selection->selected);
    }

    FieldMenuController* controller = g_menu_runtime->callbacks->controller;
    controller->set_focus_window(static_cast<FieldMenuWindow*>(this->get_next_window()));
    FieldGridSelector* grid = this->selection;
    grid->alpha = 64.0f;
    grid->geometry_dirty = 1;
    s16 row = this->selection->selected;
    u8 row_mode = 0;

    if (this->owner != 0)
    {
        if (row == 2 || row == 3)
        {
            row_mode = 1;
        }

        this->owner->row_mode = row_mode;
    }

    SkillCharacterWindow* status = this->owner->status;

    if (status->first_display != 0)
    {
        status->first_display->visible = 0;
        this->owner->status->second_display->visible = 0;
    }

    return 1;
}

s32 skill_refresh_battle_skill_rows(SkillBattleSetupWindow* object)
{
    for (s32 i = 0; i < 6; i++)
    {
        object->skill_name_keys[i] = SKILL_MSG_NONE;
        object->cp_costs[i] = -1;
    }

    s32 sum = 0;
    s32 character = object->record_selection->slots[object->record_selection->current];
    s32 saved_index = -1;
    s32 skill_id = -1;
    s32 mastery = -1;
    s32 level = -1;
    s32 remaining = -1;
    FieldRecord* entry = &object->record_selection->records[object->record_selection->current];
    SkillCharacterEquipment* record = selected_equipment(object->record_selection);
    LibTextWidget* label;
    s32 minor_mp = 0;
    s32 minor_hp = 0;
    s32 cp_cost = 0;
    s32 minor_fury = 0;
    s32 major_damage_scale = 0;

    for (s32 i = 0; i <= 5; i++)
    {
        label = static_cast<LibTextWidget*>(func_0035CAE0(reinterpret_cast<SkillList*>(&object->skill_name_labels), i)->value);
        saved_index = battle_skill_index(record, i);

        if (saved_index == 0)
        {
            object->skill_name_keys[i] = SKILL_MSG_NONE;
            lib_text_set_resource(label, object->get_resource_slot(), object->skill_name_keys[i], 0);
            label->draw_scale = 0.9f;
            label->needs_redraw = 1;
            object->cp_costs[i] = -1;
        }
        else if (lib_resolve_detail_entry(record, character, --saved_index, &skill_id, &mastery, &level, &remaining) == 0)
        {
            object->skill_name_keys[i] = SKILL_MSG_NONE;
            lib_text_set_resource(label, object->get_resource_slot(), object->skill_name_keys[i], 0);
            label->draw_scale = 0.9f;
            label->needs_redraw = 1;
            object->cp_costs[i] = -1;
        }
        else
        {
            func_4095C0(skill_id, entry, record, &minor_mp, &minor_hp, &cp_cost, &minor_fury, &major_damage_scale, 0, 0, 0);
            object->skill_name_keys[i] = skill_id + SKILL_MSG_NAME_BASE;

            switch (i)
            {
            case 0:
            case 1:
            case 2:
            case 3:
                lib_text_set_resource(label, object->get_resource_slot(), object->skill_name_keys[i], 0);
                break;
            case 4:
            case 5:
                lib_text_set_resource(label, object->get_resource_slot(), object->skill_name_keys[i], 0);
                break;
            }

            if (label != 0)
            {
                label->draw_scale = 0.9f;
                label->needs_redraw = 1;
                float scale = 178.0f / lib_text_measure_bounds(label)->width;
                scale = ee_min(scale, 1.0f);
                label->draw_scale = 0.9f * scale;
                label->needs_redraw = 1;
            }

            object->skill_levels[i] = level;
            object->mastery_values[i] = mastery;
            object->next_level_remaining[i] = remaining;
            object->cp_costs[i] = cp_cost;
            sum += cp_cost;
        }
    }

    skill_refresh_battle_cp_displays(object, object->visible);

    if (object->visible != 0)
    {
        SkillCharacterWindow* status = static_cast<SkillController*>(g_menu_runtime->callbacks->controller)->status;

        if (object->selection_active != 0)
        {
            SkillController* owner = static_cast<SkillController*>(g_menu_runtime->callbacks->controller);
            SkillCharacterWindow* owner_status = owner->status;

            if (owner != 0 && owner_status != 0)
            {
                s32 index = object->selection->selected;

                if (object->skill_name_keys[index] == SKILL_MSG_NONE)
                {
                    skill_refresh_mastery_display(owner_status, -1, -1, -1);
                }
                else
                {
                    skill_refresh_mastery_display(owner_status, object->skill_levels[index], object->mastery_values[index], object->next_level_remaining[index]);
                }
            }

            refresh_battle_cp_values(status, sum);
        }
        else
        {
            refresh_battle_cp_values(status, sum);
            skill_refresh_mastery_display(status, -1, -1, -1);
        }
    }

    return 1;
}

s32 func_003547C0(SkillBattleSetupWindow* object)
{
    s32 key;

    for (key = 0x1780; key < 0x1786; key++)
    {
        LibTextWidget* text = new (0) LibTextWidget;

        if (text == 0)
        {
            return 0;
        }

        s32 index = key - 0x1780;

        if (index < 4)
        {
            s32 source = static_cast<s32>(object->get_resource_slot());
            text->init_resource_rectangle(object->row_x + 1.5f * (float)(key & 1), (object->row_y + object->row_spacing * (float)index) - 1.0f, 0.0f, 0.0f, source, index + 0x1780, 0);
        }
        else
        {
            s32 source = static_cast<s32>(object->get_resource_slot());
            text->init_resource_rectangle(object->row_x - 30.0f, 4.0f + ((object->row_y + (object->support_row_gap + object->row_spacing * (float)index)) - 1.0f), 0.0f, 0.0f, source, index + 0x1780, 0);
        }

        lib_container_attach_widget(object->window_container, text);
        func_0035C9D0(reinterpret_cast<SkillList*>(&object->texts), text);
    }

    for (s32 index = 0; index < 6; index++)
    {
        LibTextWidget* text = new (0) LibTextWidget;

        if (index < 4)
        {
            s32 source = static_cast<s32>(object->get_resource_slot());
            text->init_resource_rectangle(shifted_position(object->row_x, 21.0f), -4.0f + (object->row_y + object->row_spacing * (float)index), 0.0f, 0.0f, source, 0x1796, 0);
        }
        else
        {
            s32 source = static_cast<s32>(object->get_resource_slot());
            text->init_resource_rectangle(shifted_position(object->row_x, 21.0f), -4.0f + (object->row_y + (object->support_row_gap + object->row_spacing * (float)index)), 0.0f, 0.0f, source, 0x1796, 0);
        }

        lib_container_attach_widget(object->window_container, text);
        func_0035C9D0(reinterpret_cast<SkillList*>(&object->slot_separators), text);
        text->visible = 0;
    }

    s32 resource = 0;

    for (s32 index = 0; index < 4; index++)
    {
        if (index >= 2)
        {
            resource = 1;
        }

        ItemCreationClass174C40* image = new (0) ItemCreationClass174C40;
        lib_indexed_resource_init(image, object->row_x - 32.0f, (object->row_y + (float)index * object->row_spacing) - 4.0f, resource + 32);
        image->set_scale(0.9f, 0.9f);
        lib_container_attach_widget(object->window_container, image);
        func_0035C560(reinterpret_cast<SkillList*>(&object->images), image);
    }

    for (s32 index = 0; index < 6; index++)
    {
        object->skill_name_keys[index] = SKILL_MSG_NONE;
        object->cp_costs[index] = -1;
    }

    for (s32 index = 0; index < 6; index++)
    {
        LibTextWidget* text = new (0) LibTextWidget;

        if (text == 0)
        {
            return 0;
        }

        object->skill_name_keys[index] = SKILL_MSG_NONE;

        if (index < 4)
        {
            s32 key = object->skill_name_keys[index];
            s32 source = static_cast<s32>(object->get_resource_slot());
            text->init_resource_rectangle(shifted_position(object->row_x, 34.0f), object->row_y + object->row_spacing * (float)index, 0.0f, 0.0f, source, key, 0);
        }
        else
        {
            s32 key = object->skill_name_keys[index];
            s32 source = static_cast<s32>(object->get_resource_slot());
            text->init_resource_rectangle(shifted_position(object->row_x, 34.0f), object->row_y + (object->support_row_gap + object->row_spacing * (float)index), 0.0f, 0.0f, source, key, 0);
        }

        text->unk88 = -1.0f;
        text->needs_redraw = 1;
        text->set_scale(0.9f, 0.9f);
        lib_container_attach_widget(object->window_container, text);
        func_0035C9D0(reinterpret_cast<SkillList*>(&object->skill_name_labels), text);
    }

    return skill_refresh_battle_skill_rows(object);
}

/**
 * @brief Create the battle slot displays, selection grid, and status attachment.
 * @param associated Full resource source word.
 * @return One on success, or zero on allocation or setup failure.
 */
s32 SkillBattleSetupWindow::create_widgets(u32 associated)
{
    if (this->owner == 0)
    {
        return 0;
    }

    this->FieldMenuWindow::create_container(associated, 16.0f, 176.0f, 16);
    LibScissorWidget* clip = new (0) LibScissorWidget;
    LibScissorWidget* reset_clip = new (0) LibScissorWidget;
    this->selection = new (0) FieldGridSelector;

    if (clip == 0 || reset_clip == 0 || this->selection == 0)
    {
        return 0;
    }

    this->row_x = 44.0f;
    this->row_y = 24.0f;
    this->row_spacing = 28.0f;
    this->support_row_gap = 8.0f;
    float cp_x = 10.0f + this->clip_width;
    this->cp_heading = new (0) LibTextWidget;
    u32 source = this->get_resource_slot();
    this->cp_heading->init_resource_rectangle(cp_x, 8.0f, 0.0f, 0.0f, (s32)source, SKILL_MSG_CP, 1);
    LibTextWidget* heading = this->cp_heading;
    heading->tint = 0x288CFF;
    heading->needs_redraw = 1;
    heading = this->cp_heading;
    heading->set_scale(0.6f, 0.6f);
    heading = this->cp_heading;
    heading->unk88 = 2.0f;
    heading->needs_redraw = 1;
    lib_container_attach_widget(this->window_container, this->cp_heading);
    LibTextExtent* bounds = lib_text_measure_bounds(this->cp_heading);

    for (s32 row = 0; row < 6; row++)
    {
        this->cp_values[row] = new (0) LibNumberWidget;
        float y;

        if (row < 4)
        {
            y = 3.0f + (this->row_y + this->row_spacing * (float)row);
        }
        else
        {
            y = 3.0f + (this->row_y + (this->support_row_gap + this->row_spacing * (float)row));
        }

        s32 resource = (s32)this->get_resource_slot();
        lib_numeric_widget_init_rectangle(this->cp_values[row], 0, resource, 1,
                                          cp_x, y, bounds->width, 19.2f);
        LibNumberWidget* value = this->cp_values[row];
        value->set_scale(0.9f, 0.9f);
        value = this->cp_values[row];
        value->tint = 0x288080;
        value->needs_redraw = 1;
        value = this->cp_values[row];
        value->horizontal_align = 1;
        value->needs_redraw = 1;
        value = this->cp_values[row];
        value->vertical_align = 1;
        value->needs_redraw = 1;
        lib_container_attach_widget(this->window_container, this->cp_values[row]);
    }

    lib_scissor_init_rectangle(clip, 8.0f, 8.0f, this->clip_width, 192.0f);
    lib_container_attach_widget(this->window_container, clip);
    func_0035CB20(reinterpret_cast<SkillList*>(&this->scissors), clip);

    if ((u8)func_003547C0(this) == 0)
    {
        return 0;
    }

    lib_scissor_init_reset(reset_clip, 1);
    lib_container_attach_widget(this->window_container, reset_clip);
    func_0035CB20(reinterpret_cast<SkillList*>(&this->scissors), reset_clip);
    FieldGridUnderline* display = new (0) FieldGridUnderline;
    this->display = display;
    display = this->display;
    display->init_grid_underline(this->selection, 0x288080, this->row_x, this->row_y, 144.0f, 1.0f);
    lib_container_attach_widget(this->window_container, this->display);
    func_0035C440(reinterpret_cast<SkillList*>(&this->markers), this->display);
    SkillStatusAttachment* attachment = new (0) SkillStatusAttachment;
    this->attachment = attachment;
    attachment = this->attachment;

    if (attachment == 0)
    {
        return 0;
    }

    if (attachment->initialize() == 0)
    {
        return 0;
    }

    this->attachment->set_codes_and_z(0, 9, 0.0f, this->window_container->depth + 0x20, 0);
    this->attachment->resource_source = associated;
    lib_queue_display_object(g_field_runtime, static_cast<LibCallbackTransform*>(this->attachment));
    SkillController* controller = static_cast<SkillController*>(g_menu_runtime->callbacks->controller);
    controller->status_attachment = this->attachment;
    const float* position = &this->window_container->translation.x;
    this->selection->set_grid_dimensions(1, 6);
    this->selection->set_grid_spacing(0.0f, this->row_spacing);
    this->selection->layout = 0;
    this->selection_x = (position[0] + this->row_x) - 6.0f;
    float row_y = this->row_y;
    float selection_y = row_y + (position[1] + row_y);
    this->selection_y = selection_y;
    this->selection->position_grid(0, this->selection_x, selection_y - 14.0f);
    set_grid_visible(this->selection, 0);
    func_0035C4D0(reinterpret_cast<SkillList*>(&this->grids), this->selection);
    return 1;
}

SkillStatusPanel::~SkillStatusPanel()
{
}

/** @brief Destroy the embedded intrusive links. */
LibListReceiver::~LibListReceiver()
{
}

SkillBattleSetupWindow::~SkillBattleSetupWindow()
{
}

SkillBattleSetupWindow::SkillBattleSetupWindow(SkillController* controller)
{
    attachment = 0;
    selection = 0;
    row_x = 0.0f;
    row_y = 0.0f;
    row_spacing = 0.0f;
    selection_x = 0.0f;
    selection_y = 0.0f;
    support_row_gap = 0.0f;
    record_selection = 0;
    display = 0;
    cp_heading = 0;
    clip_width = 258.0f;

    for (s32 index = 0; index < 6; index++)
    {
        skill_name_keys[index] = 0;
        cp_costs[index] = -1;
        cp_values[index] = 0;
        skill_levels[index] = -1;
        mastery_values[index] = -1;
        next_level_remaining[index] = -1;
    }

    visible = 0;
    selection_active = 0;
    owner = 0;
    owner = controller;
}

void SkillStatusSkillWindow::update()
{
    SkillController* controller = static_cast<SkillController*>(g_menu_runtime->callbacks->controller);

    if (controller != 0 && controller->get_focus_window() != this)
    {
        return;
    }

    s32 row = this->selection->selected;

    if (row == 2 || row == 3)
    {
        this->message->show_help(row + SKILL_MSG_STATUS_HELP_BASE);
        return;
    }

    s32 level = status_skill_level(&static_cast<SkillCharacterEquipment*>(this->records->equipment)[this->records->current], row);

    if (level == 10)
    {
        g_field_runtime->message_arguments[0] = 0;
        this->message->show_help(row ? 0x1ABD : 0x1ABC);
    }
    else
    {
        SkillCharacterEquipment* record = &static_cast<SkillCharacterEquipment*>(this->records->equipment)[this->records->current];
        s32 increase = 0;

        switch (row)
        {
        case 0:
            increase = func_4086D0(record, level + 1, 1);
            break;
        case 1:
            increase = func_4086D0(record, level + 1, 2);
            break;
        }

        g_field_runtime->message_arguments[0] = increase;
        this->message->show_help(this->selection->selected + SKILL_MSG_STATUS_HELP_BASE);
    }
}

/**
 * @brief Set status-skill display visibility and selection activity.
 * @param object Status-skill window.
 * @param flag Full display flag word.
 * @param active Nonzero to activate the selection grid.
 */
void skill_set_status_skill_visibility(SkillStatusSkillWindow* object, u32 flag, s32 active)
{
    object->visible = flag;
    object->set_lists_visible(flag, 10);
    object->level_heading->visible = flag;
    object->next_level_heading->visible = flag;
    object->heading_separator->visible = flag;
    object->cursor->visible = flag;

    if (active != 0)
    {
        LibWidget* cursor = object->cursor;
        cursor->draw_alpha = 128.0f;
        cursor->needs_redraw = 1;
    }
    else
    {
        LibWidget* cursor = object->cursor;
        cursor->draw_alpha = 0.0f;
        cursor->needs_redraw = 1;
    }

    set_grid_visible(object->selection, active);

    if (active != 0)
    {
        object->message->show_help(SKILL_MSG_STATUS_HELP_BASE + object->selection->selected);
    }

    if ((u8)flag == 0)
    {
        for (s32 index = 0; index < 4; index++)
        {
            object->skill_levels[index]->visible = 0;
            object->next_level_costs[index]->visible = 0;
            object->max_level_labels[index]->visible = 0;
        }
    }
}

void func_003559F0(SkillStatusSkillWindow* object)
{
    s32 index;

    for (index = 0; index < 4; index++)
    {
        object->skill_levels[index]->visible = 0;
        object->next_level_costs[index]->visible = 0;
        object->max_level_labels[index]->visible = 0;
    }

    for (index = 0; index < 4; index++)
    {
        s32 level = status_skill_level(selected_equipment(object->records), index);
        FieldRecordSelection* records = object->records;
        s32 cost = func_4087A0(index + 1, status_skill_level(selected_equipment(records), index), selected_equipment(records));
        LibNumberWidget* value = object->skill_levels[index];
        value->numeric_value = level;
        value->needs_redraw = 1;
        object->skill_levels[index]->visible = object->visible;

        if (cost == -1)
        {
            object->next_level_costs[index]->visible = 0;
            object->max_level_labels[index]->visible = object->visible;
        }
        else
        {
            LibNumberWidget* next = object->next_level_costs[index];
            next->numeric_value = cost;
            next->needs_redraw = 1;
            object->next_level_costs[index]->visible = object->visible;
            object->max_level_labels[index]->visible = 0;
        }
    }
}

void SkillStatusSkillWindow::on_down_repeat()
{
    FieldGridSelector* selection = this->selection;
    u8 inactive = !selection->arrived;

    if (inactive == 1)
    {
        return;
    }

    if (selection->process_direction(1) == 1)
    {
        return;
    }

    for (s32 index = 0; index < 4; index++)
    {
        LibTextWidget* item = static_cast<LibTextWidget*>(func_0035CAE0(reinterpret_cast<SkillList*>(&this->texts), index)->value);

        if (index == this->selection->selected)
        {
            item->tint = 0x288080;
            item->needs_redraw = 1;
            LibTextExtent* metrics = lib_text_measure_bounds(item);
            this->cursor->move_grid_underline((s16)index, metrics->width);
        }
        else
        {
            item->tint = 0x808080;
            item->needs_redraw = 1;
        }
    }
}

void SkillStatusSkillWindow::on_up_repeat()
{
    FieldGridSelector* selection = this->selection;
    u8 inactive = !selection->arrived;

    if (inactive == 1)
    {
        return;
    }

    if (selection->process_direction(0) == 1)
    {
        return;
    }

    for (s32 index = 0; index < 4; index++)
    {
        LibTextWidget* item = static_cast<LibTextWidget*>(func_0035CAE0(reinterpret_cast<SkillList*>(&this->texts), index)->value);

        if (index == this->selection->selected)
        {
            item->tint = 0x288080;
            item->needs_redraw = 1;
            LibTextExtent* metrics = lib_text_measure_bounds(item);
            this->cursor->move_grid_underline((s16)index, metrics->width);
        }
        else
        {
            item->tint = 0x808080;
            item->needs_redraw = 1;
        }
    }
}

s32 SkillStatusSkillWindow::on_r2_repeat()
{
    u8 inactive = !this->selection->arrived;

    if (inactive == 1)
    {
        return 0;
    }

    SkillController* owner = static_cast<SkillController*>(g_menu_runtime->callbacks->controller);
    SkillCharacterWindow* status = owner->status;

    if (owner == 0 || status == 0)
    {
        return 0;
    }

    return cycle_status_record(status, 1);
}

s32 SkillStatusSkillWindow::on_l2_repeat()
{
    u8 inactive = !this->selection->arrived;

    if (inactive == 1)
    {
        return 0;
    }

    SkillController* owner = static_cast<SkillController*>(g_menu_runtime->callbacks->controller);
    SkillCharacterWindow* status = owner->status;

    if (owner == 0 || status == 0)
    {
        return 0;
    }

    return cycle_status_record(status, 0);
}

u8 SkillStatusSkillWindow::on_cancel()
{
    u8 inactive = !this->selection->arrived;

    if (inactive == 1)
    {
        return 0;
    }

    for (s32 index = 0; index < 4; index++)
    {
        LibTextWidget* item = static_cast<LibTextWidget*>(func_0035CAE0(reinterpret_cast<SkillList*>(&this->texts), index)->value);
        item->tint = 0x808080;
        item->needs_redraw = 1;
    }

    skill_set_status_skill_visibility(this, 1, 0);
    static_cast<FieldMenuWindow*>(this->get_parent_window())->on_focus_returned();
    FieldMenuController* controller = g_menu_runtime->callbacks->controller;
    controller->set_focus_window(this->get_parent_window());
    return 2;
}

u8 SkillStatusSkillWindow::on_confirm()
{
    bool inactive = this->selection->LibMovementState::arrived ? false : true;

    if (inactive == 1)
    {
        return 0;
    }

    s16 row = this->selection->selected;
    s32 level = status_skill_level(&static_cast<SkillCharacterEquipment*>(this->records->equipment)[this->records->current], row);
    s32 cost = func_4087A0(row + 1, level, 0);
    s32 sp = character_sp(selected_equipment(this->records));

    if (cost == -1)
    {
        return 3;
    }

    if (level == 10)
    {
        LibTextWidget* label = this->max_level_labels[row];
        label->visible = 1;
    }

    if (cost <= sp)
    {
        sp -= cost;
        set_status_skill_level(selected_equipment(this->records), row, level + 1);
        set_character_sp(selected_equipment(this->records), sp);
        SkillCharacterWindow* status = this->status;
        set_cost_value(status->sp_value, character_sp(selected_equipment(status->selection)));
        SkillCharacterEquipment* record = selected_equipment(this->records);

        switch (row)
        {
        case 0:
        {
            s32 increase = func_4086D0(record, level + 1, 1);

            if (increase != 0)
            {
                s32 base = character_base_hp(selected_stats(this->records));
                s32 max = checked_max_hp(selected_stats(this->records));
                set_character_base_hp(selected_stats(this->records), base + increase);
                set_character_max_hp(selected_stats(this->records), max + increase);
            }

            break;
        }
        case 1:
        {
            s32 increase = func_4086D0(record, level + 1, 2);

            if (increase != 0)
            {
                s32 base = character_base_mp(selected_stats(this->records));
                s32 max = checked_max_mp(selected_stats(this->records));
                set_character_base_mp(selected_stats(this->records), base + increase);
                set_character_max_mp(selected_stats(this->records), max + increase);
            }

            break;
        }
        }

        func_003559F0(this);
        resident_sound_play(g_sound, 0x12, 0, 0, 127, 64, 0);
        return 0;
    }

    return 3;
}

s32 skill_set_character_mp(SkillCharacterStats* record, s32 value)
{
    if (record->mp_checksum != ((record->encoded_base_mp + record->encoded_max_mp) ^ record->encoded_mp ^ record->checksum_salt))
    {
        add_character_flags(record, 1);
        return 0;
    }

    value = clamp_character_stat(record, value);
    s32 max_mp = record->encoded_max_mp ^ SKILL_FLAG_ENCODING_MASK;

    if (value > max_mp)
    {
        value = max_mp;
    }

    if (value == 0)
    {
        add_character_flags(record, 1);
    }

    if (value != 0 && (record->encoded_hp ^ SKILL_FLAG_ENCODING_MASK) != 0)
    {
        mask_character_flags(record, ~1);
    }

    record->encoded_mp = value ^ SKILL_FLAG_ENCODING_MASK;
    record->mp_checksum = (record->encoded_base_mp + record->encoded_max_mp) ^ record->encoded_mp ^ record->checksum_salt;
    return value;
}

u32 skill_character_mp(SkillCharacterStats* record)
{
    return character_mp(record);
}

s32 skill_clamp_character_mp(SkillCharacterStats* record, s32 value)
{
    return clamp_character_stat(record, value);
}

s32 skill_set_character_hp(SkillCharacterStats* record, s32 value)
{
    if (record->hp_checksum != ((record->encoded_base_hp + record->encoded_max_hp) ^ record->encoded_hp ^ record->checksum_salt))
    {
        add_character_flags(record, 1);
        return 0;
    }

    value = clamp_character_stat(record, value);
    s32 max_hp = record->encoded_max_hp ^ SKILL_FLAG_ENCODING_MASK;

    if (value > max_hp)
    {
        value = max_hp;
    }

    if (value == 0)
    {
        add_character_flags(record, 1);
    }

    if (value != 0 && (record->encoded_mp ^ SKILL_FLAG_ENCODING_MASK) != 0)
    {
        mask_character_flags(record, ~1);
    }

    record->encoded_hp = value ^ SKILL_FLAG_ENCODING_MASK;
    record->hp_checksum = (record->encoded_base_hp + record->encoded_max_hp) ^ record->encoded_hp ^ record->checksum_salt;
    return value;
}

u32 skill_character_hp(SkillCharacterStats* record)
{
    return character_hp(record);
}

s32 skill_clamp_character_hp(SkillCharacterStats* record, s32 value)
{
    return clamp_character_stat(record, value);
}

u32 skill_add_character_flags(SkillCharacterStats* record, u32 flags)
{
    return add_character_flags(record, flags);
}

void skill_ensure_status_skill_levels(SkillStatusSkillWindow* object)
{
    for (s32 index = 0; index < 4; index++)
    {
        if (status_skill_level(selected_equipment(object->records), index) == 0)
        {
            set_status_skill_level(selected_equipment(object->records), index, 1);
        }
    }
}

s32 skill_create_status_skill_rows(SkillStatusSkillWindow* object)
{
    for (s32 key = 0x1779; key < 0x177F; key++)
    {
        LibTextWidget* text = new (0) LibTextWidget;

        if (text == 0)
        {
            return 0;
        }

        switch (key)
        {
        case 0x1779:
            text->init_resource_rectangle(158.0f, 14.0f, 0.0f, 0.0f, (s32)object->get_resource_slot(), 0x1779, 1);
            text->set_tint(0x6C6C6C);
            object->level_heading = text;
            break;
        case 0x177A:
            text->init_resource_rectangle(224.0f, 14.0f, 0.0f, 0.0f, (s32)object->get_resource_slot(), 0x177A, 1);
            text->set_tint(0x6C6C6C);
            object->next_level_heading = text;
            break;
        case 0x177B:
        case 0x177C:
        case 0x177D:
        case 0x177E:
            s32 source = (s32)object->get_resource_slot();
            text->init_resource_rectangle(32.0f, object->first_row_y + 32.0f * (float)(key - 0x177B), 0.0f, 0.0f, source, key, 0);
            func_0035C9D0(reinterpret_cast<SkillList*>(&object->texts), text);
            break;
        default:
            return 0;
        }

        lib_container_attach_widget(object->window_container, text);
    }

    object->heading_separator = new (0) LibMarker;

    if (object->heading_separator == 0)
    {
        return 0;
    }

    lib_marker_init_rectangle(object->heading_separator, 16.0f, 42.0f, 272.0f, 3.25f);
    lib_container_attach_widget(object->window_container, object->heading_separator);
    skill_ensure_status_skill_levels(object);

    for (s32 index = 0; index < 4; index++)
    {
        LibNumberWidget* level = new (0) LibNumberWidget;
        lib_numeric_widget_init_rectangle(level, status_skill_level(&static_cast<SkillCharacterEquipment*>(object->records->equipment)[object->records->current], index), 0, 0, 120.0f, object->first_row_y + 32.0f * (float)index, 64.0f, 24.0f);
        lib_container_attach_widget(object->window_container, level);
        object->skill_levels[index] = level;
    }

    for (s32 index = 0; index < 4; index++)
    {
        LibNumberWidget* cost = new (0) LibNumberWidget;
        s32 value = func_4087A0(index + 1, status_skill_level(&static_cast<SkillCharacterEquipment*>(object->records->equipment)[object->records->current], index), 0);
        lib_numeric_widget_init_rectangle(cost, value, 0, 0, 208.0f, object->first_row_y + 32.0f * (float)index, 64.0f, 24.0f);
        lib_container_attach_widget(object->window_container, cost);
        object->next_level_costs[index] = cost;
        object->max_level_labels[index] = new (0) LibTextWidget;
        object->max_level_labels[index]->init_resource_rectangle(224.0f, object->first_row_y + 32.0f * (float)index, 0.0f, 0.0f, (s32)object->get_resource_slot(), 0x17C6, 0);
        object->max_level_labels[index]->set_tint(0x508050);
        lib_container_attach_widget(object->window_container, object->max_level_labels[index]);
        object->max_level_labels[index]->visible = 0;

        if (value == -1)
        {
            object->next_level_costs[index]->visible = 0;
            object->max_level_labels[index]->visible = 1;
        }
    }

    return 1;
}

s32 SkillStatusSkillWindow::create_widgets(u32 associated)
{
    this->records = g_menu_runtime->callbacks->controller->selected_records();
    this->FieldMenuWindow::create_container(associated, 16.0f, 176.0f, 16);
    LibScissorWidget* clip = new (0) LibScissorWidget;
    LibScissorWidget* reset_clip = new (0) LibScissorWidget;
    this->selection = new (0) FieldGridSelector;

    if (clip == 0 || reset_clip == 0 || this->selection == 0 || this->records == 0)
    {
        return 0;
    }

    lib_scissor_init_rectangle(clip, 8.0f, 8.0f, 288.0f, 192.0f);
    lib_container_attach_widget(this->window_container, clip);
    func_0035CB20(reinterpret_cast<SkillList*>(&this->scissors), clip);

    if ((u8)skill_create_status_skill_rows(this) == 0)
    {
        return 0;
    }

    lib_scissor_init_reset(reset_clip, 1);
    lib_container_attach_widget(this->window_container, reset_clip);
    func_0035CB20(reinterpret_cast<SkillList*>(&this->scissors), reset_clip);
    this->cursor = new (0) FieldGridUnderline;
    this->cursor->init_grid_underline(this->selection, 0x288080, 32.0f, this->first_row_y, 144.0f, 1.0f);
    lib_container_attach_widget(this->window_container, this->cursor);
    func_0035C440(reinterpret_cast<SkillList*>(&this->markers), this->cursor);
    const float* position = &this->window_container->translation.x;
    this->selection->set_grid_dimensions(1, 4);
    this->selection->set_grid_spacing(0.0f, this->row_spacing);
    this->selection->layout = 0;
    this->selection->position_grid(0, 32.0f + position[0], position[1] + this->first_row_y);
    set_grid_visible(this->selection, 1);
    func_0035C4D0(reinterpret_cast<SkillList*>(&this->grids), this->selection);
    return 1;
}

SkillStatusSkillWindow::~SkillStatusSkillWindow()
{
}

SkillStatusSkillWindow::SkillStatusSkillWindow()
{
    records = 0;
    selection = 0;
    message = 0;
    status = 0;
    row_spacing = 32.0f;
    first_row_y = 62.0f;
    level_heading = 0;
    next_level_heading = 0;
    heading_separator = 0;
    cursor = 0;
    visible = 0;

    for (s32 i = 0; i < 4; i++)
    {
        skill_levels[i] = 0;
        next_level_costs[i] = 0;
        max_level_labels[i] = 0;
    }
}

s32 SkillStatusMessageWindow::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 16.0f, 176.0f, 0x11);
    LibPanel* widget = new (0) LibPanel;

    if (widget == 0)
    {
        return 0;
    }

    lib_panel_init_rectangle(widget, 0, 0.0f, 0.0f, 304.0f, 208.0f, 88.0f);
    func_0035CBB0(reinterpret_cast<SkillList*>(&this->panels), widget);
    lib_container_attach_widget(this->window_container, widget);
    return 1;
}

SkillStatusMessageWindow::~SkillStatusMessageWindow()
{
}

/**
 * @brief Display the selected skill's level, mastery, and remaining progress.
 * @param owner Character status window.
 * @param level Skill level, or -1 to hide.
 * @param mastery Stored mastery value, displayed minus one, or -1 to hide.
 * @param remaining Progress to the next level, or -1 to hide.
 */
void skill_refresh_mastery_display(SkillCharacterWindow* owner, s32 level, s32 mastery, s32 remaining)
{
    if (mastery == -1)
    {
        owner->mastery_values[1]->visible = 0;
    }
    else
    {
        LibNumberWidget* item = owner->mastery_values[1];
        item->numeric_value = mastery - 1;
        item->needs_redraw = 1;
        owner->mastery_values[1]->visible = 1;
    }

    if (level == -1)
    {
        owner->mastery_values[0]->visible = 0;
    }
    else
    {
        LibNumberWidget* item = owner->mastery_values[0];
        item->numeric_value = level;
        item->needs_redraw = 1;
        owner->mastery_values[0]->visible = 1;
    }

    if (remaining == -1)
    {
        owner->mastery_values[2]->visible = 0;
        owner->max_level_label->visible = 0;
    }
    else if (level == 10)
    {
        owner->mastery_values[2]->visible = 0;
        owner->max_level_label->visible = 1;
    }
    else
    {
        LibNumberWidget* item = owner->mastery_values[2];
        item->numeric_value = remaining;
        item->needs_redraw = 1;
        owner->mastery_values[2]->visible = 1;
        owner->max_level_label->visible = 0;
    }
}

void SkillCharacterWindow::update()
{
    SkillCharacterWindow* record = this;

    if (record->changed == 1)
    {
        if (record->selection->active == 1)
        {
            func_00358200(record);
            record->changed = 0;
        }
    }
}

void func_00358200(SkillCharacterWindow* record)
{
    SkillCharacterEquipment* detail;
    u32 key;
    s32 value;
    LibStringLabel* name_display;
    LibNumberWidget* item;

    name_display = record->character_name;
    name_display->text = static_cast<SkillCharacterEquipment*>(record->selection->equipment)[record->selection->current].character_name;
    name_display->needs_redraw = 1;
    detail = &static_cast<SkillCharacterEquipment*>(record->selection->equipment)[record->selection->current];
    key = detail->checksum_salt;
    value = (detail->sp_cp_checksum != (((detail->encoded_cp + key) ^ detail->encoded_sp) ^ key)) ? 0 : (detail->encoded_sp ^ 0x7E93);
    item = record->sp_value;
    item->numeric_value = value;
    item->needs_redraw = 1;

    if (record->selection != 0)
    {
        detail = &static_cast<SkillCharacterEquipment*>(record->selection->equipment)[record->selection->current];

        if (detail != 0)
        {
            key = detail->checksum_salt;
            value = (detail->sp_cp_checksum != (((detail->encoded_cp + key) ^ detail->encoded_sp) ^ key)) ? 0 : (detail->encoded_cp ^ 0x7E93);
            item = record->available_cp_value;
            item->numeric_value = value;
            item->needs_redraw = 1;
        }
    }
}

void func_00358310(SkillCharacterWindow* object)
{
    if (object->active != 0 && object->selection != 0)
    {
        u16 code = object->selection->slots[object->selection->current];
        s32 selected = 0;

        for (s32 i = 0; i < 8; i++)
        {
            LibWidget* icon = object->icons[i];

            if (icon != 0)
            {
                icon->visible = 0;
            }
        }

        for (s32 i = 0; i < 8; i++)
        {
            if (code == object->codes[i])
            {
                break;
            }

            selected++;
        }

        LibWidget* icon = object->icons[selected];

        if (icon != 0)
        {
            icon->visible = 1;
        }

        SkillController* record = object->owner;

        if (record != 0)
        {
            FieldRecordSelection* selection = object->selection;
            s8 index = selection->current;
            SkillCharacterEquipment* detail = &static_cast<SkillCharacterEquipment*>(selection->equipment)[index];
            FieldRecord* entry = &selection->records[index];
            record->entry = entry;
            record->detail = detail;
            record->code = code;
        }
    }
}

/**
 * @brief Read a character slot code.
 * @param selection Character record selection.
 * @param index Slot index.
 * @return Slot code.
 */
static inline u16 selection_slot(FieldRecordSelection* selection, s16 index)
{
    return selection->slots[index];
}

/**
 * @brief Initialize a numeric display's rectangle and value from a resource source.
 * @param display Numeric display.
 * @param x Left edge.
 * @param y Top edge.
 * @param width Rectangle width.
 * @param height Rectangle height.
 * @param value Displayed value.
 * @param associated Full resource source word.
 */
static inline void init_numeric_display(LibNumberWidget* display, float x, float y, float width, float height, s32 value, u32 associated)
{
    display->init_numeric_resource_rectangle(x, y, width, height, value, static_cast<s32>(associated), 0);
}

s32 SkillCharacterWindow::create_widgets(u32 associated)
{
    this->selection = g_menu_runtime->callbacks->controller->selected_records();
    FieldMenuWindow::create_container(associated, 216.0f, 72.0f, 16);
    LibPanel* panel = new (0) LibPanel;
    this->character_name = new (0) LibStringLabel;
    this->sp_label = new (0) LibTextWidget;
    this->level_label = new (0) LibTextWidget;
    this->mastery_label = new (0) LibTextWidget;
    this->next_level_label = new (0) LibTextWidget;
    this->sp_value = new (0) LibNumberWidget;
    this->mastery_values[1] = new (0) LibNumberWidget;
    this->mastery_values[0] = new (0) LibNumberWidget;
    this->mastery_values[2] = new (0) LibNumberWidget;
    this->max_level_label = new (0) LibTextWidget;
    this->cp_label = new (0) LibTextWidget;
    this->assigned_cp_value = new (0) LibNumberWidget;
    this->cp_separator = new (0) LibTextWidget;
    this->available_cp_value = new (0) LibNumberWidget;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 408.0f, 104.0f, 88.0f);
    func_0035CBB0(reinterpret_cast<SkillList*>(&this->panels), panel);
    lib_container_attach_widget(this->window_container, panel);
    this->character_name->init_text_rectangle(152.0f, 18.0f, 0.0f, 0.0f,
                                              static_cast<SkillCharacterEquipment*>(this->selection->equipment)[this->selection->current].character_name, 0);
    func_0035C5F0(reinterpret_cast<SkillList*>(&this->string_labels), this->character_name);
    lib_container_attach_widget(this->window_container, this->character_name);
    this->sp_label->init_resource_rectangle(236.0f, 72.0f, 0.0f, 0.0f, associated, 0x178B, 1);
    LibTextWidget* label = this->sp_label;
    label->tint = 0x806080;
    label->needs_redraw = 1;
    lib_container_attach_widget(this->window_container, this->sp_label);
    this->cached_sp = character_sp(&static_cast<SkillCharacterEquipment*>(this->selection->equipment)[this->selection->current]);
    init_numeric_display(this->sp_value, 308.0f, 72.0f, 72.0f, 24.0f, character_sp(&static_cast<SkillCharacterEquipment*>(this->selection->equipment)[this->selection->current]), associated);
    lib_container_attach_widget(this->window_container, this->sp_value);
    this->mastery_label->init_resource_rectangle(235.0f, 48.0f, 0.0f, 0.0f, associated, 0x178E, 1);
    label = this->mastery_label;
    label->tint = 0x806080;
    label->needs_redraw = 1;
    this->mastery_label->visible = 0;
    lib_container_attach_widget(this->window_container, this->mastery_label);
    this->level_label->init_resource_rectangle(104.0f, 72.0f, 0.0f, 0.0f, associated, 0x178C, 1);
    label = this->level_label;
    label->tint = 0x806080;
    label->needs_redraw = 1;
    this->level_label->visible = 0;
    lib_container_attach_widget(this->window_container, this->level_label);
    this->next_level_label->init_resource_rectangle(236.0f, 72.0f, 0.0f, 0.0f, associated, 0x178D, 1);
    label = this->next_level_label;
    label->tint = 0x806080;
    label->needs_redraw = 1;
    this->next_level_label->visible = 0;
    lib_container_attach_widget(this->window_container, this->next_level_label);
    this->mastery_values[0]->init_numeric_resource_rectangle(152.0f, 72.0f, 72.0f, 24.0f, 1, associated, 0);
    lib_container_attach_widget(this->window_container, this->mastery_values[0]);
    this->mastery_values[0]->visible = 0;
    this->mastery_values[1]->init_numeric_resource_rectangle(308.0f, 48.0f, 72.0f, 24.0f, 1, associated, 0);
    lib_container_attach_widget(this->window_container, this->mastery_values[1]);
    this->mastery_values[1]->visible = 0;
    this->mastery_values[2]->init_numeric_resource_rectangle(308.0f, 72.0f, 72.0f, 24.0f, 10, associated, 0);
    lib_container_attach_widget(this->window_container, this->mastery_values[2]);
    this->mastery_values[2]->visible = 0;
    this->max_level_label->init_resource_rectangle(332.0f, 72.0f, 72.0f, 24.0f, associated, 0x17C6, 1);
    lib_container_attach_widget(this->window_container, this->max_level_label);
    this->max_level_label->visible = 0;
    label = this->max_level_label;
    label->tint = 0x508050;
    label->needs_redraw = 1;
    this->cp_label->init_resource_rectangle(104.0f, 48.0f, 0.0f, 0.0f, associated, 0x1788, 1);
    lib_container_attach_widget(this->window_container, this->cp_label);
    label = this->cp_label;
    label->tint = 0x806080;
    label->needs_redraw = 1;
    this->cp_label->visible = 0;
    this->assigned_cp_value->init_numeric_resource_rectangle(154.0f, 48.0f, 72.0f, 24.0f, 0, associated, 0);
    lib_container_attach_widget(this->window_container, this->assigned_cp_value);
    LibNumberWidget* value = this->assigned_cp_value;
    value->horizontal_align = 0;
    value->needs_redraw = 1;
    this->assigned_cp_value->visible = 0;
    this->cp_separator->init_resource_rectangle(152.0f, 48.0f, 72.0f, 24.0f, associated, 0x1789, 1);
    lib_container_attach_widget(this->window_container, this->cp_separator);
    label = this->cp_separator;
    label->horizontal_align = 1;
    label->needs_redraw = 1;
    this->cp_separator->visible = 0;
    this->available_cp_value->init_numeric_resource_rectangle(152.0f, 48.0f, 72.0f, 24.0f, character_cp(&static_cast<SkillCharacterEquipment*>(this->selection->equipment)[this->selection->current]), associated, 0);
    lib_container_attach_widget(this->window_container, this->available_cp_value);
    value = this->available_cp_value;
    value->horizontal_align = 2;
    value->needs_redraw = 1;
    this->available_cp_value->visible = 0;

    if (this->selection->count > 1)
    {
        ItemCreationClass174C40* left = new (0) ItemCreationClass174C40;
        ItemCreationClass174C40* right = new (0) ItemCreationClass174C40;

        if (left == 0 || right == 0)
        {
            return 0;
        }

        lib_indexed_resource_init(left, 104.0f, 8.0f, 10);
        lib_indexed_resource_init(right, 360.0f, 8.0f, 11);
        left->set_scale(1.0f, 1.0f);
        right->set_scale(1.0f, 1.0f);
        lib_container_attach_widget(this->window_container, left);
        lib_container_attach_widget(this->window_container, right);
        this->first_display = left;
        this->second_display = right;
    }

    u8 hidden = 1;

    for (s32 index = 0; index < 8; index++)
    {
        s32 code = selection_slot(this->selection, index);

        if (code != 0)
        {
            this->codes[index] = code;
            this->icons[index] = new (0) ItemCreationOptionResourceDisplay;
            void* resource = field_get_aligned_allocation(g_menu_runtime->resources, code & 0xFF);
            FieldResourceRecord* record = field_find_resource_record(g_menu_runtime->resources, 4);
            this->icons[index]->image_buffer = resource;
            this->icons[index]->image_slot = code;
            this->icons[index]->init_image_display(20.0f, 14.0f, record);

            if (hidden)
            {
                hidden = 0;
                this->icons[index]->visible = 0;
            }
            else
            {
                this->icons[index]->visible = 1;
            }

            lib_container_attach_widget(this->window_container, this->icons[index]);
        }
    }

    this->active = 1;
    SkillController* owner = this->owner;

    if (owner != 0)
    {
        FieldRecordSelection* selection = this->selection;
        s32 current = selection->current;
        FieldRecord* entry = &selection->records[current];
        u8 code = selection->slots[current];
        SkillCharacterEquipment* detail = &static_cast<SkillCharacterEquipment*>(selection->equipment)[current];
        owner->entry = entry;
        owner->detail = detail;
        owner->code = code;
    }

    func_00358310(this);
    this->sp_label->visible = 0;
    this->sp_value->visible = 0;
    this->level_label->visible = 1;
    this->mastery_label->visible = 1;
    this->next_level_label->visible = 1;
    this->mastery_values[0]->visible = 1;
    this->mastery_values[1]->visible = 1;
    this->mastery_values[2]->visible = 1;
    this->max_level_label->visible = 0;
    this->cp_label->visible = 1;
    this->assigned_cp_value->visible = 1;
    this->cp_separator->visible = 1;
    this->available_cp_value->visible = 1;
    return 1;
}

SkillCharacterWindow::~SkillCharacterWindow()
{
}

SkillCharacterWindow::SkillCharacterWindow(SkillController* controller)
{
    selection = 0;
    character_name = 0;
    sp_value = 0;
    mastery_values[0] = 0;
    mastery_values[1] = 0;
    mastery_values[2] = 0;
    unke4[0] = 0;
    unke4[1] = 0;
    unke4[2] = 0;
    status_skills = 0;
    status_rows = 0;
    mode_query = 0;
    mode_window = 0;
    tactical_details = 0;
    changed = 0;
    cp_label = 0;
    assigned_cp_value = 0;
    cp_separator = 0;
    available_cp_value = 0;

    for (s32 index = 0; index < 8; index++)
    {
        icons[index] = 0;
        codes[index] = 0;
    }

    active = 0;
    first_display = 0;
    second_display = 0;
    owner = 0;
    owner = controller;
}

/** Partial secondary selection control and its state byte. */
void SkillSecondarySelection::on_focus_returned()
{
    FieldGridSelector* selection = this->selection;
    selection->LibMovementState::alpha = 128.0f;
    selection->geometry_dirty = 1;
    SkillController* owner = static_cast<SkillController*>(g_menu_runtime->callbacks->controller);
    func_0035AF00(owner, this->code, 1);
    this->state = 0;
}

void SkillSecondarySelection::update()
{
    if (g_menu_runtime->callbacks->controller->get_focus_window() != this)
    {
        return;
    }

    u8 inactive = !this->selection->arrived;

    if (inactive == 1)
    {
        return;
    }

    if (this->state != 1)
    {
        return;
    }

    s32 key = this->code + SKILL_MSG_BATTLE_SETUP_HELP;
    FieldMenuWindow* window = static_cast<FieldMenuWindow*>(g_menu_runtime->callbacks->controller->get_help_window());
    window->show_help(key);
    s16 selected = this->code;

    for (s32 index = 0; index <= 2; index++)
    {
        ListItem0035CCE0* item = static_cast<ListItem0035CCE0*>(func_0035CAE0(reinterpret_cast<SkillList*>(&this->texts), index)->value);

        if (index == selected)
        {
            item->unk94 = 0x288080;
            item->unk3c = 1;
            LibTextExtent* metrics = lib_text_measure_bounds(reinterpret_cast<LibTextWidget*>(item));
            this->cursor->move_grid_underline((s16)index, metrics->width);
        }
        else
        {
            item->unk94 = 0x808080;
            item->unk3c = 1;
        }
    }

    this->state = 0;
}

/**
 * @brief Show a help line; the base window does nothing.
 * @param text_key Message key or relative index.
 */
void FieldMenuWindow::show_help(s32 text_key)
{
}

/**
 * @brief Return the window that shows help lines.
 * @return Help window.
 */
void* FieldMenuController::get_help_window()
{
    return help;
}

s32 SkillSecondarySelection::on_r2_repeat()
{
    if (this->is_input_locked())
    {
        return 0;
    }

    u8 inactive = !this->selection->arrived;

    if (inactive == 1)
    {
        return 0;
    }

    return cycle_status_record(this->status, 1);
}

s32 SkillSecondarySelection::on_l2_repeat()
{
    if (this->is_input_locked())
    {
        return 0;
    }

    u8 inactive = !this->selection->arrived;

    if (inactive == 1)
    {
        return 0;
    }

    return cycle_status_record(this->status, 0);
}

u8 SkillSecondarySelection::on_cancel()
{
    FieldMenuOwner* owner = g_menu_runtime->owner;

    if (owner == 0)
    {
        return 0;
    }

    u8 from_main_menu = owner->opened_main_menu();

    if (from_main_menu == 1)
    {
        this->set_state(1, 0x80);
    }
    else
    {
        SkillGridChoice* choice = new (0) SkillGridChoice;

        if (choice == 0)
        {
            return 0;
        }

        choice->create_container(this->get_resource_slot(), 192.0f, 160.0f, 5);
        choice->set_parent_window(this);
        g_menu_runtime->callbacks->controller->add_child(choice);
        g_menu_runtime->callbacks->controller->set_focus_window(choice);
    }

    return 2;
}

u8 SkillSecondarySelection::on_confirm()
{
    u8 inactive = !this->selection->arrived;

    if (inactive == 1)
    {
        return 0;
    }

    u16 code = this->selection->selected;
    SkillController* selected_owner = this->owner;
    selected_owner->selected = code;
    func_0035AF00(selected_owner, selected_owner->selected, 1);

    switch (code)
    {
    case 1:
    {
        func_003559F0(this->status_skills);
        SkillStatusSkillWindow* window = this->status_skills;

        for (s32 index = 0; index < 4; index++)
        {
            LibDrawWidget* item = static_cast<LibDrawWidget*>(func_0035CAE0(reinterpret_cast<SkillList*>(&window->texts), index)->value);

            if (index == window->selection->selected)
            {
                item->tint = 0x288080;
                item->needs_redraw = 1;
                LibTextExtent* metrics = lib_text_measure_bounds(reinterpret_cast<LibTextWidget*>(item));
                window->cursor->move_grid_underline((s16)index, metrics->width);
            }
            else
            {
                item->tint = 0x808080;
                item->needs_redraw = 1;
            }
        }

        skill_set_status_skill_visibility(this->status_skills, 1, 1);
        skill_set_battle_setup_visibility(this->status_rows, 0, 0);
        SkillTacticalWindow* query = this->mode_query;
        query->active = 0;
        query->set_lists_visible(0, 2);
        skill_set_tactical_prompt_state(query->attachment, 0);
        refresh_query_cursor(query);
        set_grid_visible(query->selection, 0);
        this->owner->set_focus_window(this->status_skills);
        break;
    }
    case 0:
    {
        skill_refresh_battle_skill_rows(this->status_rows);
        skill_refresh_battle_selection(this->status_rows);
        skill_refresh_battle_message(this->status_rows);
        FieldMenuController* controller = g_menu_runtime->callbacks->controller;
        SkillBattleSetupWindow* window = this->status_rows;
        SkillController* owner = static_cast<SkillController*>(controller);
        SkillCharacterWindow* status = owner->status;

        if (owner != 0 && status != 0)
        {
            s32 index = window->selection->selected;

            if (window->skill_name_keys[index] == SKILL_MSG_NONE)
            {
                skill_refresh_mastery_display(status, -1, -1, -1);
            }
            else
            {
                skill_refresh_mastery_display(status, window->skill_levels[index], window->mastery_values[index], window->next_level_remaining[index]);
            }
        }

        skill_set_battle_setup_visibility(this->status_rows, 1, 1);
        skill_set_status_skill_visibility(this->status_skills, 0, 0);
        SkillTacticalWindow* query = this->mode_query;
        query->active = 0;
        query->set_lists_visible(0, 2);
        skill_set_tactical_prompt_state(query->attachment, 0);
        refresh_query_cursor(query);
        set_grid_visible(query->selection, 0);
        this->owner->set_focus_window(this->status_rows);
        break;
    }
    case 2:
    {
        this->owner->set_focus_window(this->mode_query);
        skill_refresh_tactical_rows(this->mode_query);

        if (this->owner->tactical_details != 0)
        {
            skill_refresh_tactical_detail_choices(this->owner->tactical_details);
        }

        func_00351BE0(this->mode_query);
        SkillTacticalWindow* query = this->mode_query;

        if (query->attachment != 0)
        {
            if (query->row_count != 0)
            {
                LibContainer* display = query->attachment->window_container;

                if (display != 0)
                {
                    display->visible = 1;
                }
            }
            else
            {
                LibContainer* display = query->attachment->window_container;

                if (display != 0)
                {
                    display->visible = 0;
                }
            }
        }

        query = this->mode_query;
        query->active = 1;
        func_00351BE0(query);
        refresh_query_cursor(query);
        set_grid_visible(query->selection, 1);
        skill_set_battle_setup_visibility(this->status_rows, 0, 0);
        skill_set_status_skill_visibility(this->status_skills, 0, 0);
        FieldMenuController* controller = g_menu_runtime->callbacks->controller;
        query = this->mode_query;
        SkillController* owner = static_cast<SkillController*>(controller);
        FieldMenuWindow* window = owner->window;

        if (query->row_count > 0)
        {
            window->show_help(query->row_modes[query->selection->selected] + SKILL_MSG_TACTICAL_HELP_BASE);
        }
        else
        {
            window->show_help(SKILL_MSG_BLANK);
        }

        break;
    }
    }

    FieldGridSelector* selection = this->selection;
    selection->alpha = 64.0f;
    selection->geometry_dirty = 1;
    return 1;
}

void SkillSecondarySelection::on_down_repeat()
{
    if (this->is_input_locked())
    {
        return;
    }

    if (this->selection->process_direction(1) == 1)
    {
        return;
    }

    this->previous = this->code;
    this->code = this->selection->selected;

    if (this->previous == this->code)
    {
        return;
    }

    this->direction = 1;
    this->state = 1;
    SkillController* owner = static_cast<SkillController*>(g_menu_runtime->callbacks->controller);
    func_0035AF00(owner, this->code, 1);
}

void SkillSecondarySelection::on_up_repeat()
{
    if (this->is_input_locked())
    {
        return;
    }

    if (this->selection->process_direction(0) == 1)
    {
        return;
    }

    this->previous = this->code;
    this->code = this->selection->selected;

    if (this->previous == this->code)
    {
        return;
    }

    this->direction = 0;
    this->state = 1;
    SkillController* owner = static_cast<SkillController*>(g_menu_runtime->callbacks->controller);
    func_0035AF00(owner, this->code, 1);
}

s32 SkillSecondarySelection::create_widgets(u32 associated)
{
    this->FieldMenuWindow::create_container(associated, 16.0f, 72.0f, 8);
    this->owner = static_cast<SkillController*>(g_menu_runtime->callbacks->controller);
    LibPanel* panel = new (0) LibPanel;
    LibTextWidget* first = new (0) LibTextWidget;
    LibTextWidget* second = new (0) LibTextWidget;
    LibTextWidget* third = new (0) LibTextWidget;
    this->selection = new (0) FieldGridSelector;

    if (this->owner == 0 || panel == 0 || first == 0 || second == 0 || third == 0 || this->selection == 0)
    {
        return 0;
    }

    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 200.0f, 104.0f, 88.0f);
    func_0035CBB0(reinterpret_cast<SkillList*>(&this->panels), panel);
    lib_container_attach_widget(this->window_container, panel);
    second->init_resource_rectangle(70.0f, 13.0f, 0.0f, 0.0f, (s32)associated, SKILL_MSG_BATTLE, 0);
    first->init_resource_rectangle(70.0f, 40.0f, 0.0f, 0.0f, (s32)associated, SKILL_MSG_STATUS, 0);
    third->init_resource_rectangle(70.0f, 67.0f, 0.0f, 0.0f, (s32)associated, SKILL_MSG_TACTICAL, 0);
    lib_container_attach_widget(this->window_container, second);
    func_0035C9D0(reinterpret_cast<SkillList*>(&this->texts), second);
    lib_container_attach_widget(this->window_container, first);
    func_0035C9D0(reinterpret_cast<SkillList*>(&this->texts), first);
    lib_container_attach_widget(this->window_container, third);
    func_0035C9D0(reinterpret_cast<SkillList*>(&this->texts), third);
    second->tint = 0x288080;
    second->needs_redraw = 1;
    ItemCreationOptionResourceDisplay* icon_first = new (0) ItemCreationOptionResourceDisplay;
    ItemCreationOptionResourceDisplay* icon_second = new (0) ItemCreationOptionResourceDisplay;
    ItemCreationOptionResourceDisplay* icon_third = new (0) ItemCreationOptionResourceDisplay;
    void* resource = field_get_aligned_allocation(g_menu_runtime->resources, 0);
    icon_first->image_buffer = resource;
    icon_second->image_buffer = resource;
    icon_third->image_buffer = resource;
    icon_first->image_slot = 0;
    icon_second->image_slot = 0;
    icon_third->image_slot = 0;
    icon_second->init_image_display(32.0f, 11.0f, field_find_resource_record(g_menu_runtime->resources, 0x12));
    icon_first->init_image_display(32.0f, 38.0f, field_find_resource_record(g_menu_runtime->resources, 0x14));
    icon_third->init_image_display(32.0f, 65.0f, field_find_resource_record(g_menu_runtime->resources, 0x15));
    lib_container_attach_widget(this->window_container, icon_first);
    lib_container_attach_widget(this->window_container, icon_second);
    lib_container_attach_widget(this->window_container, icon_third);
    LibTextExtent* metrics = lib_text_measure_bounds(first);
    this->cursor = new (0) FieldGridUnderline;
    this->cursor->init_grid_underline(this->selection, 0x288080, 70.0f, 13.0f, metrics->width, 1.0f);
    lib_container_attach_widget(this->window_container, this->cursor);
    func_0035C440(reinterpret_cast<SkillList*>(&this->markers), this->cursor);
    this->selection->set_grid_dimensions(1, 3);
    this->selection->set_grid_spacing(0.0f, 27.0f);
    this->selection->layout = 0;
    this->selection->wrap = 1;
    this->selection->position_grid(0, 56.0f, 85.0f);
    func_0035C4D0(reinterpret_cast<SkillList*>(&this->grids), this->selection);
    return 1;
}

SkillSecondarySelection::~SkillSecondarySelection()
{
}

void SkillHelpWindow::update()
{
    LibTextWidget* help_text = this->help_text;
    float x = help_text->rect.x;
    float y = help_text->rect.y;
    float z = help_text->rect.width;
    float w = help_text->rect.height;

    if (this->scrolling == 0)
    {
        help_text->rect.x = this->text_start_x;
        help_text->rect.y = y;
        help_text->rect.width = z;
        help_text->rect.height = w;
        help_text->needs_redraw = 1;
        this->scroll_delay_frames++;

        if (!((float)this->scroll_delay_frames <= 120.0f))
        {
            this->scroll_delay_frames = 0;
            this->scrolling = 1;
        }

        return;
    }

    {
        float clip_left = this->clip_left;
        x -= 108.0f * g_frame_seconds;

        if (x < clip_left - (float)this->text_width)
        {
            x = 2.0f + (clip_left + this->clip_width);
        }

        help_text->rect.x = x;
        help_text->rect.y = y;
        help_text->rect.width = z;
        help_text->rect.height = w;
        help_text->needs_redraw = 1;
    }
}

void SkillHelpWindow::show_help(s32 key)
{
    if (key >= SKILL_MSG_BATTLE_SETUP_HELP && key <= SKILL_MSG_SYMBOLOGY_ENABLE_HELP)
    {
        this->scrolling = 0;
        this->scroll_delay_frames = 0;
        u32 source = this->get_resource_slot();
        lib_text_set_resource(this->help_text, source, key, 0);
        LibTextExtent* bounds = lib_text_measure_bounds(this->help_text);
        this->text_width = (s32)bounds->width + 6;
    }
}

s32 SkillHelpWindow::create_widgets(u32 associated)
{
    this->FieldMenuWindow::create_container(associated, 16.0f, 16.0f, 19);
    LibTextWidget* first = new (0) LibTextWidget;
    LibTextWidget* second = new (0) LibTextWidget;
    s32 menu_kind = this->menu_kind;

    if (menu_kind == 1)
    {
        first->init_resource_rectangle(16.0f, 5.0f, 0.0f, 0.0f, (s32)associated, SKILL_MSG_SYMBOLOGY_TITLE, 0);
        second->init_resource_rectangle(36.0f, 40.0f, 0.0f, 0.0f, (s32)associated, SKILL_MSG_SYMBOLOGY_LABEL, 0);
    }
    else if (menu_kind == 2)
    {
        first->init_resource_rectangle(16.0f, 5.0f, 0.0f, 0.0f, (s32)associated, SKILL_MSG_TITLE, 0);
        second->init_resource_rectangle(36.0f, 40.0f, 0.0f, 0.0f, (s32)associated, SKILL_MSG_SKILL, 0);
        first->set_scale(1.1f, 1.1f);
    }
    else
    {
        first->init_resource_rectangle(16.0f, 5.0f, 0.0f, 0.0f, (s32)associated, SKILL_MSG_TITLE, 0);
        second->init_resource_rectangle(36.0f, 40.0f, 0.0f, 0.0f, (s32)associated, SKILL_MSG_SKILL, 0);
    }

    lib_container_attach_widget(this->window_container, first);
    func_0035C9D0(reinterpret_cast<SkillList*>(&this->texts), first);
    second->set_scale(0.65f, 0.65f);
    lib_container_attach_widget(this->window_container, second);
    func_0035C9D0(reinterpret_cast<SkillList*>(&this->texts), second);
    this->help_text = new (0) LibTextWidget;
    LibScissorWidget* first_frame = new (0) LibScissorWidget;
    LibScissorWidget* second_frame = new (0) LibScissorWidget;

    if (this->help_text == 0 || first_frame == 0 || second_frame == 0)
    {
        return 0;
    }

    this->title_width = lib_text_measure_bounds(first)->width;
    this->clip_left = 18.0f + this->title_width;
    this->clip_width = 640.0f - (16.0f + shifted_position(this->clip_left, 32.0f));
    this->text_start_x = 24.0f + this->title_width;
    lib_scissor_init_rectangle(first_frame, this->clip_left, 0.0f, this->clip_width, 56.0f);
    lib_container_attach_widget(this->window_container, first_frame);
    func_0035CB20(reinterpret_cast<SkillList*>(&this->scissors), first_frame);
    this->help_text->init_resource_rectangle(this->text_start_x, 6.0f, 0.0f, 0.0f, (s32)associated, SKILL_MSG_BATTLE_SETUP_HELP, 0);
    lib_container_attach_widget(this->window_container, this->help_text);
    func_0035C9D0(reinterpret_cast<SkillList*>(&this->texts), this->help_text);
    lib_scissor_init_reset(second_frame, 1);
    lib_container_attach_widget(this->window_container, second_frame);
    func_0035CB20(reinterpret_cast<SkillList*>(&this->scissors), second_frame);
    this->show_help(SKILL_MSG_BATTLE_SETUP_HELP);
    return 1;
}

SkillHelpWindow::~SkillHelpWindow()
{
}

SkillHelpWindow::SkillHelpWindow()
{
    help_text = 0;
    text_width = 0;
    unkb0 = 0xFF;
    scrolling = 0;
    scroll_delay_frames = 0;
    unkb8 = -96.0f;
    unkbc = 0;
    unkc0 = 0;
    title_width = 0;
    text_start_x = 0;
    clip_left = 0;
    clip_width = 0;
    menu_kind = 1;
}

void SkillResourceWindow::update()
{
}

s32 SkillResourceWindow::create_widgets(u32 associated)
{
    this->FieldMenuWindow::create_container(associated, 16.0f, 16.0f, 20);
    ItemCreationOptionResourceDisplay* first = new (0) ItemCreationOptionResourceDisplay;
    ItemCreationOptionResourceDisplay* second = new (0) ItemCreationOptionResourceDisplay;
    ItemCreationOptionResourceDisplay* third = new (0) ItemCreationOptionResourceDisplay;
    void* resource = field_get_aligned_allocation(g_menu_runtime->resources, 11);
    first->image_buffer = resource;
    second->image_buffer = resource;
    third->image_buffer = resource;
    first->image_slot = 11;
    second->image_slot = 11;
    third->image_slot = 11;
    first->init_image_display(0.0f, 0.0f, field_find_resource_record(g_menu_runtime->resources, 5));
    second->init_image_display(256.0f, 0.0f, field_find_resource_record(g_menu_runtime->resources, 6));
    third->init_image_display(512.0f, 0.0f, field_find_resource_record(g_menu_runtime->resources, 7));
    lib_container_attach_widget(this->window_container, first);
    lib_container_attach_widget(this->window_container, second);
    lib_container_attach_widget(this->window_container, third);
    return 1;
}

SkillResourceWindow::~SkillResourceWindow()
{
}

void func_0035AF00(SkillController* owner, s32 code, u8 enabled)
{
    switch (code)
    {
    case 1:
    {
        SkillCharacterWindow* status = owner->status;
        status_primary_group(status, 1);
        FieldRecordSelection* selection = status->selection;
        SkillCharacterEquipment* detail = &static_cast<SkillCharacterEquipment*>(selection->equipment)[selection->current];
        u32 key = detail->checksum_salt;
        s32 value = (detail->sp_cp_checksum != (((detail->encoded_cp + key) ^ detail->encoded_sp) ^ key)) ? 0 : (detail->encoded_sp ^ 0x7E93);
        LibNumberWidget* item = status->sp_value;
        item->numeric_value = value;
        item->needs_redraw = 1;
        status_detail_group(owner->status, 0);
        SkillTacticalWindow* query = owner->mode_query;
        query->active = 0;
        query->set_lists_visible(0, 2);
        skill_set_tactical_prompt_state(query->attachment, 0);
        refresh_query_cursor(query);
        set_grid_visible(query->selection, 0);
        skill_set_battle_setup_visibility(owner->status_rows, 0, 0);
        skill_set_status_skill_visibility(owner->status_skills, 1, 0);
        func_003559F0(owner->status_skills);
        break;
    }
    case 0:
    {
        s32 value = skill_refresh_battle_cp_displays(owner->status_rows, 1);
        SkillCharacterWindow* status = owner->status;
        LibNumberWidget* item = status->assigned_cp_value;

        if (item != 0)
        {
            if (value < 0)
            {
                value = 0;
            }

            item->numeric_value = value;
            item->needs_redraw = 1;
        }

        FieldRecordSelection* selection = status->selection;

        if (selection != 0)
        {
            SkillCharacterEquipment* detail = &static_cast<SkillCharacterEquipment*>(selection->equipment)[selection->current];

            if (detail != 0)
            {
                u32 key = detail->checksum_salt;
                s32 value;

                if (detail->sp_cp_checksum != (((detail->encoded_cp + key) ^ detail->encoded_sp) ^ key))
                {
                    value = 0;
                }
                else
                {
                    value = detail->encoded_cp ^ 0x7E93;
                }

                LibNumberWidget* item = status->available_cp_value;
                item->numeric_value = value;
                item->needs_redraw = 1;
            }
        }

        status_primary_group(owner->status, 0);
        status_detail_group(owner->status, 1);
        SkillTacticalWindow* query = owner->mode_query;
        query->active = 0;
        query->set_lists_visible(0, 2);
        skill_set_tactical_prompt_state(query->attachment, 0);
        refresh_query_cursor(query);
        set_grid_visible(query->selection, 0);
        skill_set_status_skill_visibility(owner->status_skills, 0, 0);
        skill_set_battle_setup_visibility(owner->status_rows, 1, 0);
        break;
    }
    case 2:
    {
        status_detail_group(owner->status, 0);
        status_primary_group(owner->status, 0);
        skill_set_battle_setup_visibility(owner->status_rows, 0, 0);
        skill_set_status_skill_visibility(owner->status_skills, 0, 0);
        SkillTacticalWindow* query = owner->mode_query;
        query->active = 1;
        func_00351BE0(query);
        refresh_query_cursor(query);
        set_grid_visible(query->selection, 0);
        skill_refresh_tactical_rows(owner->mode_query);
        break;
    }
    }

    if (enabled == 1)
    {
        FieldMenuWindow* window = owner->window;

        if (window != 0)
        {
            window->show_help(SKILL_MSG_BLANK);
        }
    }

    skill_refresh_mastery_display(owner->status, -1, -1, -1);
}

/** @brief Release the status attachment and menu resource, then queue the controller for removal. */
void SkillController::destroy_menu()
{
    SkillStatusAttachment* attachment = this->status_attachment;

    if (attachment != 0)
    {
        attachment->destroy();
    }

    s32 resource = this->resource_slot;

    if (resource != 0)
    {
        lib_release_resource_slot(g_field_runtime, resource);
    }

    lib_object_detach_owner(&static_cast<FieldMenuController&>(*this));
    this->release();
}

/** @brief Submit the Field receiver to the resident object queue. */
void SkillController::release()
{
    FieldMenuController* entry = this;
    resident_enqueue_object(g_resident_release_queues, entry);
}

/**
 * @brief Create the skill or symbology windows and attach their navigation links.
 * @return One.
 */
s32 SkillController::init_windows()
{
    SkillResourceWindow* resource = new (0) SkillResourceWindow;
    SkillHelpWindow* message = new (0) SkillHelpWindow;
    resource->create_widgets(resource_slot);
    FieldMenuController::add_child(resource);
    resource->set_parent_window(0);
    message->menu_kind = menu_kind;
    message->create_widgets(resource_slot);
    FieldMenuController::add_child(message);
    help = message;
    message->set_parent_window(resource);

    if (menu_kind == 1)
    {
        SkillSymbologyCharacterWindow* list = new (0) SkillSymbologyCharacterWindow;
        symbology_character = list;
        SkillSymbologyHelpWindow* primary = new (0) SkillSymbologyHelpWindow;
        symbology_help = primary;
        SkillSymbologyWindow* rows = new (0) SkillSymbologyWindow;
        symbology_spells = rows;
        options = new (0) SkillOptionsWindow;
        symbology_character->create_widgets(resource_slot);
        FieldMenuController::add_child(symbology_character);
        symbology_character->set_parent_window(symbology_help);
        symbology_help->create_widgets(resource_slot);
        FieldMenuController::add_child(symbology_help);
        symbology_help->set_parent_window(symbology_spells);
        symbology_spells->set_parent_window(symbology_character);
        symbology_spells->set_next_window(options);
        symbology_spells->create_widgets(resource_slot);
        FieldMenuController::add_child(symbology_spells);
        options->create_widgets(resource_slot);
        FieldMenuController::add_child(options);
        options->set_parent_window(symbology_spells);
        message->show_help(SKILL_MSG_SYMBOLOGY_ENABLE_HELP);
        focus = symbology_spells;
    }
    else if (menu_kind == 2)
    {
        secondary = new (0) SkillSecondarySelection;
        status = new (0) SkillCharacterWindow(this);
        status_message = new (0) SkillStatusMessageWindow;
        SkillStatusSkillWindow* four = new (0) SkillStatusSkillWindow;
        status_skills = four;
        status_rows = new (0) SkillBattleSetupWindow(this);
        mode_query = new (0) SkillTacticalWindow;
        mode_message = new (0) SkillModeMessageWindow;
        mode_window = new (0) SkillModeSelection(this);
        tactical_details = new (0) SkillTacticalDetailWindow;
        tactical_prompt = new (0) SkillTacticalPromptWindow;
        window = new (0) SkillCostWindow(this);
        mode_query->parent = this;
        tactical_details->owner = this;
        secondary->create_widgets(resource_slot);
        FieldMenuController::add_child(secondary);
        secondary->set_parent_window(message);
        secondary->status = status;
        secondary->status_skills = status_skills;
        secondary->status_rows = status_rows;
        secondary->mode_query = mode_query;
        status->create_widgets(resource_slot);
        FieldMenuController::add_child(status);
        status->set_parent_window(secondary);
        status->status_skills = status_skills;
        status->status_rows = status_rows;
        status->mode_query = mode_query;
        status->mode_window = mode_window;
        status->tactical_details = tactical_details;
        status_skills->create_widgets(resource_slot);
        FieldMenuController::add_child(status_skills);
        status_skills->set_parent_window(secondary);
        status_skills->message = window;
        status_skills->status = status;
        status_rows->record_selection = record_selection;
        status_rows->create_widgets(resource_slot);
        FieldMenuController::add_child(status_rows);
        status_rows->set_parent_window(secondary);
        status_rows->set_next_window(mode_window);
        reinterpret_cast<SkillCostWindow*>(window)->create_widgets(resource_slot);
        FieldMenuController::add_child(window);
        window->set_parent_window(status_message);
        tactical_prompt->create_widgets(resource_slot);
        FieldMenuController::add_child(tactical_prompt);
        tactical_prompt->set_parent_window(mode_query);
        LibContainer* attachment = tactical_prompt->window_container;

        if (attachment != 0)
        {
            attachment->LibCallbackTransform::visible = 0;
        }

        mode_query->set_parent_window(secondary);
        mode_query->set_next_window(tactical_details);
        mode_query->attachment = tactical_prompt;
        mode_query->create_widgets(resource_slot);
        FieldMenuController::add_child(mode_query);
        status_message->create_widgets(resource_slot);
        FieldMenuController::add_child(status_message);
        status_message->set_parent_window(status);
        mode_message->create_widgets(resource_slot);
        FieldMenuController::add_child(mode_message);
        mode_message->set_parent_window(mode_window);
        mode_window->record_selection = record_selection;
        mode_window->create_widgets(resource_slot);
        FieldMenuController::add_child(mode_window);
        mode_window->set_parent_window(status_rows);
        mode_window->set_next_window(status);
        tactical_details->create_widgets(resource_slot);
        FieldMenuController::add_child(tactical_details);
        tactical_details->set_parent_window(mode_query);
        skill_set_battle_setup_visibility(status_rows, 1, 0);
        skill_refresh_battle_skill_rows(status_rows);
        SkillTacticalWindow* query_window = mode_query;
        query_window->active = 0;
        query_window->set_lists_visible(0, 2);
        skill_set_tactical_prompt_state(query_window->attachment, 0);
        refresh_query_cursor(query_window);
        set_grid_visible(query_window->selection, 0);
        skill_set_status_skill_visibility(status_skills, 0, 0);
        skill_set_selection_visibility(mode_window, 0, 0);
        skill_select_tactical_detail_mode(tactical_details, SKILL_TACTICAL_DETAILS_HIDDEN);
        focus = secondary;
    }

    state = 6;
    windows_initialized = 1;
    return 1;
}

/**
 * @brief Load a completed menu resource and create its windows.
 * @param buffer Completed resource buffer.
 * @return Setup result, or zero without a buffer.
 */
s32 SkillController::on_resource_loaded(void* buffer)
{
    if (buffer == 0)
    {
        return 0;
    }

    SkillAlignedResource* aligned = aligned_skill_resource(buffer);
    s32 size = aligned->size + 128;
    void* saved_heap = resident_get_allocation_heap();
    void* heap = g_field_context_ref->context->resident_heap;
    void* memory = resident_heap_allocate(heap, size);

    if (memory != 0)
    {
        resident_heap_release(memory);
        resident_exchange_allocation_heap(heap);
    }

    resource_slot = lib_load_resource_slot(g_field_runtime, aligned);
    resident_exchange_allocation_heap(saved_heap);
    return init_windows();
}

/**
 * @brief Allocate and initialize the character record selection.
 * @return One on success, or zero on failure.
 */
u8 SkillController::setup()
{
    FieldRecordSelection* selection = new (0) FieldRecordSelection;
    this->record_selection = selection;

    if (this->record_selection == 0)
    {
        return 0;
    }

    return (u8)select_nonzero_entries(this->record_selection) != 0;
}

/** @brief Delete the owned record selection and destroy the Field receiver base. */
SkillController::~SkillController()
{
    if (record_selection != 0)
    {
        skill_delete_owned(record_selection);
    }
}

/** @brief Initialize the controller and clear its window links. */
SkillController::SkillController()
{
    menu_kind = g_menu_runtime->callbacks->menu_kind;
    resource_slot = 0;
    windows_initialized = 0;
    record_selection = 0;
    selected = 0;
    window = 0;
    status = 0;
    status_message = 0;
    status_skills = 0;
    status_rows = 0;
    mode_query = 0;
    mode_message = 0;
    mode_window = 0;
    tactical_details = 0;
    tactical_prompt = 0;
    symbology_character = 0;
    symbology_help = 0;
    symbology_spells = 0;
    options = 0;
    status_attachment = 0;
    entry = 0;
    detail = 0;
    code = 0;
    unk88 = 0;
    message = 0;
}

/**
 * @brief Leave the default DMA notification hook unchanged.
 * @param value Unused notification value.
 */
void LibDmaCallbacks::on_packet_notify(u32 value)
{
}

void LibDmaCallbacks::on_packet_complete(u32 value)
{
}

s32 SkillCoordinateSelector::get_default_list_kind()
{
    return 3;
}

void SkillCoordinateSelector::update()
{
}

void SkillCoordinateSelector::render()
{
}

/**
 * @brief Copy the translation vector and mark the transform dirty.
 * @param value Translation vector.
 */
void LibOrientedTransform::copy_translation(const LibVector4* value)
{
    transform_dirty = 1;
    copy_vector(&translation, value);
}

/**
 * @brief Copy the translation vector and mark the transform dirty.
 * @param value Translation vector.
 */
void LibOrientedTransform::set_translation_vector(const LibVector4* value)
{
    transform_dirty = 1;
    copy_vector(&translation, value);
}

/**
 * @brief Set the translation coordinates and mark the transform dirty.
 * @param x Horizontal translation.
 * @param y Vertical translation.
 * @param z Third translation component.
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
 * @brief Set all quaternion components and mark the transform dirty.
 * @param x First component.
 * @param y Second component.
 * @param z Third component.
 * @param w Fourth component.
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
 * @brief Copy the quaternion and mark the transform dirty.
 * @param value Quaternion components.
 */
void LibOrientedTransform::copy_orientation(const LibVector4* value)
{
    transform_dirty = 1;
    copy_vector(&orientation, value);
}

/**
 * @brief Copy the quaternion and mark the transform dirty.
 * @param value Quaternion components.
 */
void LibOrientedTransform::set_orientation(const LibVector4* value)
{
    transform_dirty = 1;
    copy_vector(&orientation, value);
}

/**
 * @brief Update the rotation state and mark the transform dirty.
 * @param value Rotation components.
 */
void LibOrientedTransform::convert_rotation(const LibVector4* value)
{
    transform_dirty = 1;
    func_4CE4C0(&orientation, value);
}

/**
 * @brief Update the rotation state and mark the transform dirty.
 * @param value Rotation components.
 */
void LibOrientedTransform::set_rotation_vector(const LibVector4* value)
{
    transform_dirty = 1;
    func_4CE4C0(&orientation, value);
}

/**
 * @brief Set the rotation components and mark the transform dirty.
 * @param x First component.
 * @param y Second component.
 * @param z Third component.
 */
void LibOrientedTransform::set_rotation(float x, float y, float z)
{
    transform_dirty = 1;
    LibVector4 value;
    value.x = x;
    value.y = y;
    value.z = z;
    value.w = 1.0f;
    func_4CE4C0(&orientation, &value);
}

/**
 * @brief Copy the scale vector and mark the transform dirty.
 * @param value Scale vector.
 */
void LibOrientedTransform::copy_scale(const LibVector4* value)
{
    transform_dirty = 1;
    copy_vector(&scale, value);
}

/**
 * @brief Copy the scale vector and mark the transform dirty.
 * @param value Scale vector.
 */
void LibOrientedTransform::set_scale_vector(const LibVector4* value)
{
    transform_dirty = 1;
    copy_vector(&scale, value);
}

/**
 * @brief Set the scale coordinates and mark the transform dirty.
 * @param x First scale component.
 * @param y Second scale component.
 * @param z Third scale component.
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
 * @brief Test whether the supplied value is negative.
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
    return &g_default_bounding_sphere;
}

/**
 * @brief Return the default transform receiver.
 * @return Null.
 */
LibTransformOwner* LibTransformOwner::clone()
{
    return 0;
}

/** @brief Leave the default transform release hook unchanged. */
void LibTransformOwner::release_clone()
{
}

/**
 * @brief Register the window that shows help lines.
 * @param value Help window.
 */
void FieldMenuController::set_help_window(void* value)
{
    help = value;
}

/**
 * @brief Store the argument the menu was opened with.
 * @param value Menu argument.
 */
void FieldMenuController::set_menu_argument(s8 value)
{
    menu_argument = value;
}

/**
 * @brief Return the argument the menu was opened with.
 * @return Menu argument, -128 when none was given.
 */
s8 FieldMenuController::get_menu_argument()
{
    return menu_argument;
}

/**
 * @brief Default receiver hook.
 * @return Zero.
 */
s32 FieldMenuController::get_card_task()
{
    return 0;
}

/**
 * @brief Default receiver hook.
 * @return Zero.
 */
s32 FieldMenuController::get_save_data()
{
    return 0;
}

/** @brief Default receiver hook. */
void FieldMenuController::unused_slot_68()
{
}

/** @brief Default receiver hook. */
void FieldMenuController::unused_slot_70()
{
}

/** @brief Default receiver hook. */
void FieldMenuController::unused_slot_74()
{
}

/** @brief Default receiver hook. */
void FieldMenuController::unused_slot_78()
{
}

/**
 * @brief Default receiver hook.
 * @return Zero.
 */
s32 FieldMenuController::unused_slot_7c()
{
    return 0;
}

/**
 * @brief Default receiver hook.
 * @return Zero.
 */
s32 FieldMenuController::unused_slot_80()
{
    return 0;
}

/**
 * @brief Default receiver hook.
 * @return Zero.
 */
s32 FieldMenuController::unused_slot_84()
{
    return 0;
}

/**
 * @brief Report this object's default list kind.
 * @return Always 4.
 */
s32 SkillController::get_default_list_kind()
{
    return 4;
}

/**
 * @brief Report whether window setup finished.
 * @return Setup flag.
 */
u8 SkillController::windows_ready()
{
    return windows_initialized;
}

/**
 * @brief Return the loaded resource slot.
 * @return Resource slot.
 */
u32 SkillController::get_resource_slot()
{
    return resource_slot;
}

void func_0035C440(SkillList* list, void* value)
{
    SkillListNode* node = new (0) SkillListNode;

    if (node != 0)
    {
        node->value = value;
        node->next = 0;
        SkillListNode* tail = list->head;

        while (tail->next != 0)
        {
            tail = tail->next;
        }

        tail->next = node;
        list->count++;
    }
}

void func_0035C4D0(SkillList* list, void* value)
{
    SkillListNode* node = new (0) SkillListNode;

    if (node != 0)
    {
        SkillListNode* current;
        SkillListNode* next;
        node->value = value;
        node->next = 0;
        current = list->head;
        next = current->next;

        while (next != 0)
        {
            current = next;
            next = next->next;
        }

        current->next = node;
        list->count++;
    }
}

void func_0035C560(SkillList* list, void* value)
{
    SkillListNode* node = new (0) SkillListNode;

    if (node != 0)
    {
        SkillListNode* current;
        SkillListNode* next;
        node->value = value;
        node->next = 0;
        current = list->head;
        next = current->next;

        while (next != 0)
        {
            current = next;
            next = next->next;
        }

        current->next = node;
        list->count++;
    }
}

void func_0035C5F0(SkillList* list, void* value)
{
    SkillListNode* node = new (0) SkillListNode;

    if (node != 0)
    {
        SkillListNode* current;
        SkillListNode* next;
        node->value = value;
        node->next = 0;
        current = list->head;
        next = current->next;

        while (next != 0)
        {
            current = next;
            next = next->next;
        }

        current->next = node;
        list->count++;
    }
}

SkillList183C48::SkillList183C48()
{
    head = new (0) SkillListNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

SkillList183C48::~SkillList183C48()
{
    func_0035C810(this);

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

void func_0035C780(SkillList* list, void* value)
{
    SkillListNode* node = new (0) SkillListNode;

    if (node != 0)
    {
        SkillListNode* current;
        SkillListNode* next;
        node->value = value;
        node->next = 0;
        current = list->head;
        next = current->next;

        while (next != 0)
        {
            current = next;
            next = next->next;
        }

        current->next = node;
        list->count++;
    }
}

void func_0035C810(SkillList183C48* record)
{
    SkillListNode* node = record->head->next;

    if (node == 0)
    {
        return;
    }

    while (node != 0)
    {
        SkillListNode* next = node->next;
        delete node;
        node = next;
    }

    record->head->next = 0;
    record->count = 0;
}

SkillListNode* func_0035C890(SkillList* list, s32 index)
{
    SkillListNode* node = list->head->next;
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

SkillList183C38::SkillList183C38()
{
    head = new (0) SkillListNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

SkillList183C38::~SkillList183C38()
{
    func_0035CA60(this);

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

void func_0035C9D0(SkillList* list, void* value)
{
    SkillListNode* node = new (0) SkillListNode;

    if (node != 0)
    {
        SkillListNode* current;
        SkillListNode* next;
        node->value = value;
        node->next = 0;
        current = list->head;
        next = current->next;

        while (next != 0)
        {
            current = next;
            next = next->next;
        }

        current->next = node;
        list->count++;
    }
}

void func_0035CA60(SkillList183C38* record)
{
    SkillListNode* node = record->head->next;

    if (node == 0)
    {
        return;
    }

    while (node != 0)
    {
        SkillListNode* next = node->next;
        delete node;
        node = next;
    }

    record->head->next = 0;
    record->count = 0;
}

SkillListNode* func_0035CAE0(SkillList* list, s32 index)
{
    SkillListNode* node = list->head->next;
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

void func_0035CB20(SkillList* list, void* value)
{
    SkillListNode* node = new (0) SkillListNode;

    if (node != 0)
    {
        SkillListNode* current;
        SkillListNode* next;
        node->value = value;
        node->next = 0;
        current = list->head;
        next = current->next;

        while (next != 0)
        {
            current = next;
            next = next->next;
        }

        current->next = node;
        list->count++;
    }
}

void func_0035CBB0(SkillList* list, void* value)
{
    SkillListNode* node = new (0) SkillListNode;

    if (node != 0)
    {
        SkillListNode* current;
        SkillListNode* next;
        node->value = value;
        node->next = 0;
        current = list->head;
        next = current->next;

        while (next != 0)
        {
            current = next;
            next = next->next;
        }

        current->next = node;
        list->count++;
    }
}

/**
 * @brief Color the choice text entries for the selected index.
 * @param selected Selected grid index.
 */
void SkillGridChoice::create_widgets(s16 selected)
{
    s32 index = 0;
    SkillListNode* node = reinterpret_cast<SkillListNode*>(texts.head->next);

    while (node != 0)
    {
        LibTextWidget* item = static_cast<LibTextWidget*>(node->value);

        if (index == selected)
        {
            item->tint = 0x288080;
            item->needs_redraw = 1;
        }
        else
        {
            item->tint = 0x808080;
            item->needs_redraw = 1;
        }

        node = node->next;
        index++;
    }
}

void SkillGridChoice::update()
{
    if (g_menu_runtime->callbacks->controller->get_focus_window() == this)
    {
        this->create_widgets(this->selection->selected);
    }
}

void SkillGridChoice::on_down_repeat()
{
    if (this->selection->process_direction(1) == 1)
    {
        return;
    }
}

void SkillGridChoice::on_up_repeat()
{
    if (this->selection->process_direction(0) == 1)
    {
        return;
    }
}

u8 SkillGridChoice::on_cancel()
{
    func_002CE530(this, 0, 0x7F);
    FieldMenuController* controller = g_menu_runtime->callbacks->controller;
    controller->set_focus_window(this->get_parent_window());
    field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->callbacks), this);
    return 2;
}

u8 SkillGridChoice::on_confirm()
{
    u8 result = 0;
    this->selected = this->selection->selected;

    if (this->selected == 0)
    {
        this->set_state(0xFF, 0x80);
    }
    else
    {
        result = this->on_cancel();
    }

    u8 status;

    if (result == 0)
    {
        status = 1;
    }
    else
    {
        status = 2;
    }

    return status;
}

s32 SkillGridChoice::create_container(u32 associated, float x, float y, s32 code)
{
    FieldMenuWindow::create_container(associated, x, y, code);
    LibPanel* panel = new (0) LibPanel;

    if (panel == 0)
    {
        return 0;
    }

    lib_panel_init_rectangle(panel, 1, 0.0f, 0.0f, 256.0f, 160.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    func_0035CBB0(reinterpret_cast<SkillList*>(&panels), panel);
    LibTextWidget* first = new (0) LibTextWidget;
    LibTextWidget* second = new (0) LibTextWidget;
    LibTextWidget* title = new (0) LibTextWidget;

    if (first == 0 || second == 0 || title == 0)
    {
        return 0;
    }

    lib_text_init_resource_rectangle(first, static_cast<s32>(associated), 0x7E8, 0, 92.0f, 84.0f, 0.0f, 0.0f);
    lib_text_init_resource_rectangle(second, static_cast<s32>(associated), 0x7E9, 0, 92.0f, 120.0f, 0.0f, 0.0f);
    lib_text_init_resource_rectangle(title, static_cast<s32>(associated), SKILL_MSG_CONFIRM_END_SETUP, 0, 16.0f, 16.0f, 0.0f, 0.0f);
    lib_container_attach_widget(window_container, first);
    lib_container_attach_widget(window_container, second);
    lib_container_attach_widget(window_container, title);
    func_0035C9D0(reinterpret_cast<SkillList*>(&texts), first);
    func_0035C9D0(reinterpret_cast<SkillList*>(&texts), second);
    func_0035C9D0(reinterpret_cast<SkillList*>(&texts), title);
    selection = new (0) FieldGridSelector;

    if (selection == 0)
    {
        return 0;
    }

    selection->set_grid_dimensions(1, 2);
    selection->set_grid_spacing(0.0f, 36.0f);
    selection->layout = 0;
    selection->position_grid(1, x + 92.0f, 16.0f + (y + 84.0f));
    func_0035C4D0(reinterpret_cast<SkillList*>(&grids), selection);
    return 1;
}

SkillGridChoice::~SkillGridChoice()
{
}

inline SkillGridChoice::SkillGridChoice()
{
    selection = 0;
    selected = -1;
}

void SkillHpMpGauge::update_and_draw(bool first, bool second, bool third)
{
    if (queued_for_release != 0)
    {
        return;
    }

    packet_built = 0;

    if (!first)
    {
        return;
    }

    if (second)
    {
        geometry_dirty = 1;
    }

    if (!third)
    {
        return;
    }

    if (geometry_dirty != 0)
    {
        SkillHpMpGaugeDrawer::draw_depth = 0xFFFFFE - (SkillHpMpGaugeDrawer::parent_container->unka0 << 4);
        draw_packet(0, SkillHpMpGaugeDrawer::draw_depth, 128.0f);
    }

    packet_built = 1;
}

s32 SkillHpMpGauge::initialize(s32 code, s32 first, void* source, float x, float y, float z)
{
    type_id = 0x6006;
    LibPositionTransform::translation.x = 0.0f;
    LibPositionTransform::translation.y = 0.0f;
    LibPositionTransform::translation.z = 0.0f;
    LibPositionTransform::translation.w = 1.0f;
    func_44B110(this, code, first, source, z, 0);
    unkb4 = 0;
    unkb8 = 0;
    return 1;
}

void SkillHpMpGauge::on_packet_complete(u32 value)
{
    func_4D00B0(this);
}

void SkillHpMpGauge::render()
{
    dma_pending = 1;

    if (gs_packet != 0)
    {
        resident_packet_submit(gs_packet, static_cast<LibDmaCallbacks*>(this));
    }
}

inline SkillHpMpGaugeDrawer::~SkillHpMpGaugeDrawer()
{
}

SkillHpMpGauge::~SkillHpMpGauge()
{
}

/**
 * @brief Build an XYZ2 register value.
 * @param x Horizontal GS coordinate.
 * @param y Vertical GS coordinate.
 * @param z Depth.
 * @return Packed XYZ2 value.
 */
static inline u64 skill_gs_xyz(s32 x, u64 y, s32 z)
{
    return (u64)x | (y << 16) | ((u64)z << 32);
}

// TODO: This only matches at optimization level 4; the rest of the file is at 3.
#pragma push
#pragma optimization_level 4

/** @brief Build the paired HP and MP gauge drawing packet. */
void SkillHpMpGaugeDrawer::build_packet()
{
    ResidentPacket* packet = gs_packet;

    if (packet != 0)
    {
        for (s32 row = 0; row < 2; ++row)
        {
            float y = origin.y + row_spacing * row;
            s32 left = (s32)(origin.x + parent_container->translation.x);
            s32 top = (s32)(parent_container->translation.y + y);
            s32 depth = draw_depth + 4;
            s32 width = (s32)bar_width;
            s32 height = (s32)bar_height;
            FieldRuntime* runtime = g_field_runtime;
            float scale_x = runtime->screen_scale_x;
            float scale_y = runtime->screen_scale_y;
            float offset_x = runtime->screen_offset_x;
            float offset_y = runtime->screen_offset_y;
            s32 x0 = (s32)(offset_x + left * scale_x);
            s32 x1 = (s32)(offset_x + (left + width) * scale_x);
            s32 x2 = (s32)(offset_x + (left - 6) * scale_x);
            s32 bottom = top + height;

            top = (s32)(offset_y + top * scale_y);
            bottom = (s32)(offset_y + scale_y * bottom);

            SkillGaugePacket* data = reinterpret_cast<SkillGaugePacket*>(resident_packet_reserve(packet, SKILL_GAUGE_RESERVED_QUADWORDS));
            ResidentRectanglePacket* strip = &data->strips[0];

            strip->tag.tag = GIF_TAG_NREG(6) | GIF_TAG_REGLIST | 1;
            strip->tag.registers = 0;
            strip->tag.fields.register0 = GIF_REGISTER_PRIM;
            strip->tag.fields.register1 = GIF_REGISTER_RGBAQ;
            strip->tag.fields.register2 = GIF_REGISTER_XYZ2;
            strip->tag.fields.register3 = GIF_REGISTER_XYZ2;
            strip->tag.fields.register4 = GIF_REGISTER_XYZ2;
            strip->tag.fields.register5 = GIF_REGISTER_XYZ2;
            strip->prim = SKILL_GAUGE_PRIM;
            strip->rgba = SKILL_GAUGE_SHADOW_COLOR;

            // TODO: Giving each corner its own 64-bit y is a guess; it's the only way I found to match.
            u64 top_left_y = top;
            u64 top_right_y = top;

            strip->vertices[0] = skill_gs_xyz(x0, top_left_y, depth);
            strip->vertices[1] = skill_gs_xyz(x1, top_right_y, depth);

            u64 bottom_left_y = bottom;
            u64 bottom_right_y = bottom;

            strip->vertices[2] = skill_gs_xyz(x2, bottom_left_y, depth);
            strip->vertices[3] = skill_gs_xyz((s32)(offset_x + (left - 6 + width) * scale_x), bottom_right_y, depth);

            strip = &data->strips[1];
            strip->tag.tag = GIF_TAG_NREG(6) | GIF_TAG_REGLIST | 1;
            strip->tag.registers = 0;
            strip->tag.fields.register0 = GIF_REGISTER_PRIM;
            strip->tag.fields.register1 = GIF_REGISTER_RGBAQ;
            strip->tag.fields.register2 = GIF_REGISTER_XYZ2;
            strip->tag.fields.register3 = GIF_REGISTER_XYZ2;
            strip->tag.fields.register4 = GIF_REGISTER_XYZ2;
            strip->tag.fields.register5 = GIF_REGISTER_XYZ2;
            strip->prim = SKILL_GAUGE_PRIM;
            strip->rgba = D_364D80[row];
            strip->vertices[0] = skill_gs_xyz(x0, top_left_y, depth);
            strip->vertices[1] = skill_gs_xyz(x1, top_right_y, depth);
            strip->vertices[2] = skill_gs_xyz((s32)(offset_x + (left - 7) * scale_x), bottom_left_y, depth);
            strip->vertices[3] = skill_gs_xyz((s32)(offset_x + (left - 7 + width) * scale_x), bottom_right_y, depth);

            strip = &data->strips[2];
            strip->tag.tag = GIF_TAG_NREG(6) | GIF_TAG_REGLIST | 1;
            strip->tag.registers = 0;
            strip->tag.fields.register0 = GIF_REGISTER_PRIM;
            strip->tag.fields.register1 = GIF_REGISTER_RGBAQ;
            strip->tag.fields.register2 = GIF_REGISTER_XYZ2;
            strip->tag.fields.register3 = GIF_REGISTER_XYZ2;
            strip->tag.fields.register4 = GIF_REGISTER_XYZ2;
            strip->tag.fields.register5 = GIF_REGISTER_XYZ2;
            strip->prim = SKILL_GAUGE_PRIM;
            strip->rgba = SKILL_GAUGE_EMPTY_COLOR;
            strip->vertices[0] = skill_gs_xyz(x0, top_left_y, depth);
            strip->vertices[1] = skill_gs_xyz(x1, top_right_y, depth);
            strip->vertices[2] = skill_gs_xyz(x2, bottom_left_y, depth);
            strip->vertices[3] = skill_gs_xyz((s32)(offset_x + (left - 6 + width) * scale_x), bottom_right_y, depth);

            data->bar.tag.tag = GIF_TAG_NREG(10) | GIF_TAG_REGLIST | 1;
            data->bar.tag.registers = 0;
            data->bar.tag.fields.register0 = GIF_REGISTER_PRIM;
            data->bar.tag.fields.register1 = GIF_REGISTER_RGBAQ;
            data->bar.tag.fields.register2 = GIF_REGISTER_XYZ2;
            data->bar.tag.fields.register3 = GIF_REGISTER_RGBAQ;
            data->bar.tag.fields.register4 = GIF_REGISTER_XYZ2;
            data->bar.tag.fields.register5 = GIF_REGISTER_RGBAQ;
            data->bar.tag.fields.register6 = GIF_REGISTER_XYZ2;
            data->bar.tag.fields.register7 = GIF_REGISTER_RGBAQ;
            data->bar.tag.fields.register8 = GIF_REGISTER_XYZ2;
            data->bar.tag.fields.register9 = GIF_REGISTER_NOP;

            SkillCharacterStats* record;
            SkillCharacterStats* entry = characters;
            s32 maximum = 0;
            s32 current = 0;

            for (s32 i = 0; i < 8; ++i, ++entry)
            {
                record = entry;

                if (entry->character_id == (u16)character_id)
                {
                    break;
                }
            }

            if (row == 0)
            {
                current = character_hp(record);
                maximum = character_max_hp(record);
            }
            else if (row == 1)
            {
                current = character_mp(record);
                maximum = character_max_mp(record);
            }

            s32 span = x1 - x0;
            s32 filled = (s32)((float)span * (float)current / (float)maximum);

            data->bar.prim = SKILL_GAUGE_PRIM;
            data->bar.vertices[0].rgba = D_364D90[row][0];
            data->bar.vertices[0].position = skill_gs_xyz(x0, top_left_y, depth);
            data->bar.vertices[1].rgba = D_364D90[row][1];
            data->bar.vertices[1].position = skill_gs_xyz(x0 + filled, top_left_y, depth);
            data->bar.vertices[2].rgba = D_364D90[row][2];
            data->bar.vertices[2].position = skill_gs_xyz(x2, bottom_left_y, depth);
            data->bar.vertices[3].rgba = D_364D90[row][3];
            data->bar.vertices[3].position = skill_gs_xyz(x2 + filled, bottom_left_y, depth);
            data->bar.padding = 0;
            resident_packet_align_cursor(packet, reinterpret_cast<u8*>(data + 1));
        }
    }
}

#pragma pop

void SkillHpMpGaugeDrawer::draw_packet(u32 first, u32 depth, float value)
{
    ResidentPacket* packet = gs_packet;

    if (packet != 0)
    {
        packet->unk08 = packet->unk00 + 64;
        packet->unk0c = packet->unk08;
        packet->unk15 = 0;
        resident_packet_set_alpha_2(packet, D_4ED330[0]);
        build_packet();
    }
}

void SkillOptionsWindow::update()
{
    for (s32 row = 0; row < 8; ++row)
    {
        s16 index = row;

        if (records->slots[index] > 0)
        {
            SkillCharacterStats* entry = &reinterpret_cast<SkillCharacterStats*>(records->records)[index];
            u32 hp = character_hp(entry);
            LibNumberWidget* hp_display = hp_values[row];
            hp_display->numeric_value = hp;
            hp_display->needs_redraw = 1;
            u32 mp = character_mp(entry);
            LibNumberWidget* mp_display = mp_values[row];
            mp_display->numeric_value = mp;
            mp_display->needs_redraw = 1;

            if (row < 3)
            {
                u32 max_hp = character_max_hp(entry);
                LibNumberWidget* max_hp_display = max_hp_values[row];
                max_hp_display->numeric_value = max_hp;
                max_hp_display->needs_redraw = 1;
                u32 max_mp = character_max_mp(entry);
                LibNumberWidget* max_mp_display = max_mp_values[row];
                max_mp_display->numeric_value = max_mp;
                max_mp_display->needs_redraw = 1;
            }

            badges[row][0]->visible = character_flags(entry) & 2;
            badges[row][1]->visible = character_flags(entry) & 8;
            badges[row][2]->visible = character_flags(entry) & 4;

            if (character_flags(entry) & 5)
            {
                indicators[row]->visible = 0;
                badges[row][3]->visible = 1;

                if (row < 3)
                {
                    LibStringLabel* label = labels[row];
                    label->tint = 0x505080;
                    label->needs_redraw = 1;
                }
            }
            else
            {
                indicators[row]->visible = 1;
                badges[row][3]->visible = 0;

                if (row < 3)
                {
                    LibStringLabel* label = labels[row];
                    label->tint = 0x808080;
                    label->needs_redraw = 1;
                }
            }
        }
    }
}

void SkillOptionsWindow::on_left_repeat()
{
    SkillCoordinateSelector* child = this->child;
    bool inactive = !child->LibMovementState::arrived;

    if (!inactive)
    {
        s32 index = child->selected - 1;

        if (index < 0)
        {
            index = 7;
        }

        select_coordinate_node(reinterpret_cast<FieldCoordinateSelection*>(child), index, 0);
    }
}

void SkillOptionsWindow::on_right_repeat()
{
    SkillCoordinateSelector* child = this->child;
    bool inactive = !child->LibMovementState::arrived;

    if (!inactive)
    {
        s32 index = child->selected + 1;

        if (index >= 8)
        {
            index = 0;
        }

        select_coordinate_node(reinterpret_cast<FieldCoordinateSelection*>(child), index, 0);
    }
}

void SkillOptionsWindow::on_down_repeat()
{
    SkillCoordinateSelector* child = this->child;
    bool inactive = !child->LibMovementState::arrived;

    if (!inactive)
    {
        s32 index = child->selected;

        switch (index)
        {
        case 0:
            index = 3;
            break;
        case 1:
            index = 5;
            break;
        case 2:
            index = 6;
            break;
        default:
            return;
        }

        select_coordinate_node(reinterpret_cast<FieldCoordinateSelection*>(child), index, 0);
    }
}

void SkillOptionsWindow::on_up_repeat()
{
    SkillCoordinateSelector* child = this->child;
    bool inactive = !child->LibMovementState::arrived;

    if (!inactive)
    {
        s32 index = child->selected;

        switch (index)
        {
        case 3:
            index = 0;
            break;
        case 4:
            index = 1;
            break;
        case 5:
            index = 1;
            break;
        case 6:
            index = 2;
            break;
        case 7:
            index = 2;
            break;
        default:
            return;
        }

        select_coordinate_node(reinterpret_cast<FieldCoordinateSelection*>(child), index, 0);
    }
}

/**
 * @brief Cancel the options window and restore its associated window.
 * @return Two after restoring the prior window.
 */
u8 SkillOptionsWindow::on_cancel()
{
    this->child->visible = 0;
    this->window_container->LibCallbackTransform::visible = 0;
    SkillListNode* node = this->nested.head->next;

    while (node != 0)
    {
        static_cast<LibCallbackTransform*>(node->value)->visible = 0;
        node = node->next;
    }

    node = this->nested.head->next;

    while (node != 0)
    {
        static_cast<LibCallbackTransform*>(node->value)->update_and_draw(1, 1, 1);
        node = node->next;
    }

    FieldMenuWindow* window = static_cast<FieldMenuWindow*>(this->get_parent_window());
    window->on_focus_returned();
    g_menu_runtime->callbacks->controller->set_focus_window(window);
    SkillSymbologyCharacterWindow* symbology_character = static_cast<SkillController*>(g_menu_runtime->callbacks->controller)->symbology_character;

    if (symbology_character->left_character_icon != 0)
    {
        symbology_character->left_character_icon->visible = 1;
    }

    if (symbology_character->right_character_icon != 0)
    {
        symbology_character->right_character_icon->visible = 1;
    }

    static_cast<FieldMenuWindow*>(g_menu_runtime->callbacks->controller->get_help_window())->show_help(SKILL_MSG_SYMBOLOGY_ENABLE_HELP);
    return 2;
}

/**
 * @brief Store a clamped current HP and update the defeated flag, or flag a corrupted record.
 * @param record Character stats.
 * @param value Requested HP.
 */
static inline void set_character_current_hp(SkillCharacterStats* record, s32 value)
{
    if (record->hp_checksum != ((record->encoded_base_hp + record->encoded_max_hp) ^ record->encoded_hp ^ record->checksum_salt))
    {
        skill_add_character_flags(record, 1);
        return;
    }

    value = skill_clamp_character_hp(record, value);
    s32 max_hp = record->encoded_max_hp ^ SKILL_FLAG_ENCODING_MASK;

    if (value > max_hp)
    {
        value = max_hp;
    }

    if (value == 0)
    {
        skill_add_character_flags(record, 1);
    }

    if (value != 0 && (record->encoded_mp ^ SKILL_FLAG_ENCODING_MASK) != 0)
    {
        skill_mask_character_flags(record, ~1);
    }

    record->encoded_hp = value ^ SKILL_FLAG_ENCODING_MASK;
    record->hp_checksum = (record->encoded_base_hp + record->encoded_max_hp) ^ record->encoded_hp ^ record->checksum_salt;
}

/**
 * @brief Store a clamped current MP and update the defeated flag, or flag a corrupted record.
 * @param record Character stats.
 * @param value Requested MP.
 */
static inline void set_character_current_mp(SkillCharacterStats* record, s32 value)
{
    if (record->mp_checksum != ((record->encoded_base_mp + record->encoded_max_mp) ^ record->encoded_mp ^ record->checksum_salt))
    {
        skill_add_character_flags(record, 1);
        return;
    }

    value = skill_clamp_character_mp(record, value);
    s32 max_mp = record->encoded_max_mp ^ SKILL_FLAG_ENCODING_MASK;

    if (value > max_mp)
    {
        value = max_mp;
    }

    if (value == 0)
    {
        skill_add_character_flags(record, 1);
    }

    if (value != 0 && (record->encoded_hp ^ SKILL_FLAG_ENCODING_MASK) != 0)
    {
        skill_mask_character_flags(record, ~1);
    }

    record->encoded_mp = value ^ SKILL_FLAG_ENCODING_MASK;
    record->mp_checksum = (record->encoded_base_mp + record->encoded_max_mp) ^ record->encoded_mp ^ record->checksum_salt;
}

/**
 * @brief Replace the protected flags when their checksum is valid.
 * @param record Character stats.
 * @param flags New decoded flags.
 */
static inline void set_character_flags(SkillCharacterStats* record, u32 flags)
{
    if (record->flags_experience_checksum == (((record->encoded_flags + record->checksum_salt) ^ record->encoded_experience) ^ record->checksum_salt))
    {
        record->encoded_flags = flags ^ SKILL_FLAG_ENCODING_MASK;
        record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ record->encoded_experience) ^ record->checksum_salt;
    }
}

/**
 * @brief Locate a party member's protected stats.
 * @param selection Character record selection.
 * @param index Party slot.
 * @return Stats record of that slot.
 */
static inline SkillCharacterStats* member_stats(FieldRecordSelection* selection, s32 index)
{
    return &reinterpret_cast<SkillCharacterStats*>(selection->records)[index];
}

// TODO: This only matches at optimization level 4; the rest of the file is at 3.
#pragma push
#pragma optimization_level 4

/**
 * @brief Cast the selected restorative spell on the chosen party member, or on the whole party for spell 3.
 * @return Three when the caster lacks the MP, otherwise zero.
 */
u8 SkillOptionsWindow::on_confirm()
{
    s32 selected = this->child->selected;
    SkillCharacterStats* caster = selected_stats(this->records);
    SkillCharacterEquipment* equipment = selected_equipment(this->records);
    s32 mp_cost = 0;
    func_4095C0(this->selected_kind, reinterpret_cast<FieldRecord*>(caster), equipment, &mp_cost, 0, 0, 0, 0, 0, 0, 0);

    if ((s32)character_mp(caster) <= mp_cost)
    {
        return 3;
    }

    s16 index = selected;
    bool changed = false;

    if (this->records->slots[index] > 0)
    {
        SkillCharacterStats* target = member_stats(this->records, index);

        switch (this->selected_kind)
        {
        case 18:
        case 3:
        {
            s32 power;

            if (func_408200(this->selected_kind, 0, this->selected_index, caster, &power, 0, 0, 0, 0, 0, 0) == 0)
            {
                break;
            }

            if (this->selected_kind == 18)
            {
                if (character_hp(target) != character_max_hp(target) && !(target->get_flags() & 5))
                {
                    set_character_current_hp(target, character_hp(target) + power * (s32)character_max_hp(target) / 100);
                    changed = true;
                }

                break;
            }

            for (s32 row = 0; row < 8; row++)
            {
                s16 member_index = row;

                if (this->records->slots[member_index] > 0)
                {
                    SkillCharacterStats* member = member_stats(this->records, member_index);

                    if (character_hp(member) != character_max_hp(member) && !(member->get_flags() & 5))
                    {
                        changed = true;
                        break;
                    }
                }
            }

            if (changed)
            {
                for (s32 row = 0; row < 8; row++)
                {
                    s16 member_index = row;

                    if (this->records->slots[member_index] > 0)
                    {
                        SkillCharacterStats* member = member_stats(this->records, member_index);

                        if (!(member->get_flags() & 5))
                        {
                            set_character_current_hp(member, character_hp(member) + power * (s32)character_max_hp(member) / 100);
                        }
                    }
                }
            }

            break;
        }
        case 19:
            if (target->get_flags() & 8)
            {
                set_character_flags(target, target->get_flags() ^ 8);
                changed = true;
            }

            break;
        case 20:
            if (target->get_flags() & 0xE)
            {
                if (target->get_flags() & 8)
                {
                    set_character_flags(target, target->get_flags() ^ 8);
                }

                if (target->get_flags() & 2)
                {
                    set_character_flags(target, target->get_flags() ^ 2);
                }

                if (target->get_flags() & 4)
                {
                    set_character_flags(target, target->get_flags() ^ 4);
                }

                changed = true;
            }

            break;
        case 27:
            if (target->get_flags() & 1)
            {
                set_character_flags(target, target->get_flags() ^ 1);
                float ratio = (float)(this->selected_index - 1);
                ratio = 0.1f + 0.045f * ratio;

                if (ratio > 0.5f)
                {
                    ratio = 0.5f;
                }

                s32 hp = (s32)((float)(s32)character_hp(target) + ratio * (float)(s32)character_max_hp(target));
                s32 mp = (s32)((float)(s32)character_mp(target) + ratio * (float)(s32)character_max_mp(target));

                if (hp <= 0)
                {
                    hp = 1;
                }

                if (mp <= 0)
                {
                    mp = 1;
                }

                set_character_current_hp(target, hp);
                set_character_current_mp(target, mp);
                changed = true;
            }

            break;
        }
    }

    if (changed)
    {
        set_character_current_mp(caster, character_mp(caster) - mp_cost);
        resident_sound_play(g_sound, 0x1B4, 0, 0, 127, 64, 0);
    }
    else
    {
        resident_sound_play(g_sound, 3, 0, 0, 127, 64, 0);
    }

    skill_refresh_symbology_character_markers(static_cast<SkillController*>(g_menu_runtime->callbacks->controller)->symbology_character);
    SkillListNode* node = this->nested.head->next;

    while (node != 0)
    {
        static_cast<LibCallbackTransform*>(node->value)->update_and_draw(1, 1, 1);
        node = node->next;
    }

    return 0;
}

#pragma pop

u32 skill_mask_character_flags(SkillCharacterStats* record, u32 flags)
{
    return mask_character_flags(record, flags);
}

static inline void set_widget_rectangle(LibWidget* object, float x, float y, float width, float height)
{
    object->rect.x = x;
    object->rect.y = y;
    object->rect.width = width;
    object->rect.height = height;
    object->needs_redraw = 1;
}

/**
 * @brief Append a selectable position to a coordinate selector.
 * @param selector Coordinate selector.
 * @param x Horizontal coordinate.
 * @param y Vertical coordinate.
 */
static inline void append_selector_position(SkillCoordinateSelector* selector, float x, float y)
{
    func_00364BF0(&selector->nodes, SkillPairValue(x, y));
}

s32 SkillOptionsWindow::create_widgets(u32 associated)
{
    s32 source = associated;
    this->records = static_cast<SkillController*>(g_menu_runtime->callbacks->controller)->selected_records();
    this->x = 16.0f;
    this->y = 216.0f;
    FieldMenuWindow::create_container(source, this->x, this->y, 15);
    this->child = new (0) SkillCoordinateSelector;

    if (this->child == 0)
    {
        return 0;
    }

    lib_moving_widget_init_position(this->child, 0.0f, 0.0f);
    lib_container_attach_widget(this->window_container, this->child);
    this->row_height = 128.0f;

    for (s32 row = 0; row < 8; row++)
    {
        float panel_y;
        float badge_x;
        float badge_y;
        float value_x;
        float hp_row_y;
        float mp_row_y;
        float panel_x;
        float indicator_x;
        float hp_y;
        float value_height;
        float column_width;
        s32 column;

        if (row < 3)
        {
            column_width = 196.0f;
            panel_y = 0.0f;
            column = row;
        }
        else
        {
            panel_y = this->row_height;
            column = row - 3;
            column_width = 118.0f;
        }

        LibPanel* panel = new (0) LibPanel;
        panel_x = 8.0f + column_width * (float)column;
        lib_panel_init_rectangle(panel, 1, panel_x, panel_y, 3.0f + column_width, 2.0f + this->row_height, 88.0f);
        lib_container_attach_widget(this->window_container, panel);
        hp_row_y = 50.0f + panel_y;
        mp_row_y = 78.0f + panel_y;

        if (row < 3)
        {
            value_x = 68.0f + panel_x;
            badge_x = 98.0f + panel_x;
            badge_y = 36.0f + panel_y;
        }
        else
        {
            value_x = 8.0f + panel_x;
            badge_x = 65.0f + panel_x;
            badge_y = 12.0f + panel_y;
        }

        s16 index = row;
        s8 slot = this->records->slots[index];

        if (slot > 0)
        {
            if (row < 3)
            {
                this->labels[row] = new (0) LibStringLabel;
                this->labels[row]->init_text_rectangle(16.0f + panel_x, 10.0f + panel_y, 0.0f, 0.0f,
                                                       slot > 0 ? static_cast<SkillCharacterEquipment*>(this->records->equipment)[index].character_name : D_364EF8,
                                                       0);
                lib_container_attach_widget(this->window_container, this->labels[row]);
                this->labels[row]->set_scale(0.8f, 0.8f);

                if (reinterpret_cast<SkillCharacterStats*>(this->records->records)[index].get_flags() & 5)
                {
                    this->labels[row]->set_tint(0x505080);
                }
                else
                {
                    this->labels[row]->set_tint(0x808080);
                }
            }

            this->hp_values[row] = new (0) LibNumberWidget;

            if (row < 3)
            {
                hp_y = 16.0f + hp_row_y;
                value_height = 19.2f;
                column_width = 56.0f;
                this->hp_values[row]->init_numeric_resource_rectangle(3.0f + value_x, hp_y, column_width, value_height, 0, 1, 0);
            }
            else
            {
                hp_y = 16.0f + hp_row_y;
                value_height = 19.2f;
                column_width = 56.0f;
                this->hp_values[row]->init_numeric_resource_rectangle(40.0f + value_x, hp_y, column_width, value_height, 0, 1, 0);
            }

            this->hp_values[row]->set_scale(0.8f, 0.8f);
            set_cost_value(this->hp_values[row], character_hp(&reinterpret_cast<SkillCharacterStats*>(this->records->records)[index]));
            lib_container_attach_widget(this->window_container, this->hp_values[row]);

            if (row < 3)
            {
                LibTextWidget* separator = new (0) LibTextWidget;
                separator->init_resource_rectangle(60.0f + value_x, hp_y, 0.0f, 0.0f, source, 0x17A2, 0);
                separator->set_scale(0.8f, 0.8f);
                lib_container_attach_widget(this->window_container, separator);
                this->max_hp_values[row] = new (0) LibNumberWidget;
                this->max_hp_values[row]->init_numeric_resource_rectangle(61.0f + value_x, hp_y, column_width, value_height, 0, 1, 0);
                this->max_hp_values[row]->set_scale(0.8f, 0.8f);
                set_cost_value(this->max_hp_values[row], character_max_hp(&reinterpret_cast<SkillCharacterStats*>(this->records->records)[index]));
                lib_container_attach_widget(this->window_container, this->max_hp_values[row]);
            }

            this->mp_values[row] = new (0) LibNumberWidget;

            if (row < 3)
            {
                value_height = 16.0f + mp_row_y;
                this->mp_values[row]->init_numeric_resource_rectangle(3.0f + value_x, value_height, column_width, 0.0f, 1, 0, 0);
            }
            else
            {
                value_height = 16.0f + mp_row_y;
                this->mp_values[row]->init_numeric_resource_rectangle(40.0f + value_x, value_height, column_width, 0.0f, 1, 0, 0);
            }

            this->mp_values[row]->set_scale(0.8f, 0.8f);
            set_cost_value(this->mp_values[row], character_mp(&reinterpret_cast<SkillCharacterStats*>(this->records->records)[index]));
            lib_container_attach_widget(this->window_container, this->mp_values[row]);

            if (row < 3)
            {
                LibTextWidget* separator = new (0) LibTextWidget;
                separator->init_resource_rectangle(60.0f + value_x, value_height, 0.0f, 0.0f, source, 0x17A2, 0);
                separator->set_scale(0.8f, 0.8f);
                lib_container_attach_widget(this->window_container, separator);
                this->max_mp_values[row] = new (0) LibNumberWidget;
                this->max_mp_values[row]->init_numeric_resource_rectangle(61.0f + value_x, value_height, column_width, 0.0f, 1, 0, 0);
                this->max_mp_values[row]->set_scale(0.8f, 0.8f);
                set_cost_value(this->max_mp_values[row], character_max_mp(&reinterpret_cast<SkillCharacterStats*>(this->records->records)[index]));
                lib_container_attach_widget(this->window_container, this->max_mp_values[row]);
            }

            this->indicators[row] = new (0) ItemCreationOptionResourceDisplay;
            u8 character = slot;
            void* resource = field_get_aligned_allocation(g_menu_runtime->resources, character);
            FieldResourceRecord* record = field_find_resource_record(g_menu_runtime->resources, 4);
            this->indicators[row]->image_buffer = resource;
            this->indicators[row]->image_slot = character;

            if (row < 3)
            {
                indicator_x = 14.0f + panel_x;
                this->indicators[row]->init_image_display(indicator_x, 48.0f + panel_y, record);
                ItemCreationOptionResourceDisplay* indicator = this->indicators[row];
                indicator->animation.scale_y = 0.8f;
                indicator->animation.scale_x = 0.8f;
                indicator->needs_redraw = 1;
            }
            else
            {
                indicator_x = 14.0f + panel_x;
                this->indicators[row]->init_image_display(indicator_x, 12.0f + panel_y, record);
                ItemCreationOptionResourceDisplay* indicator = this->indicators[row];
                indicator->animation.scale_y = 0.65f;
                indicator->animation.scale_x = 0.65f;
                indicator->needs_redraw = 1;
            }

            this->indicators[row]->visible = 0;
            lib_container_attach_widget(this->window_container, this->indicators[row]);
            resource = field_get_aligned_allocation(g_menu_runtime->resources, 0);
            record = field_find_resource_record(g_menu_runtime->resources, 40);
            this->badges[row][0] = new (0) ItemCreationOptionResourceDisplay;
            this->badges[row][0]->image_buffer = resource;
            this->badges[row][0]->image_slot = 0;
            ItemCreationOptionResourceDisplay* badge = this->badges[row][0];
            badge->animation.scale_y = 0.8f;
            badge->animation.scale_x = 0.8f;
            badge->needs_redraw = 1;
            this->badges[row][0]->init_image_display(badge_x, badge_y, record);
            this->badges[row][0]->visible = 0;
            lib_container_attach_widget(this->window_container, this->badges[row][0]);
            record = field_find_resource_record(g_menu_runtime->resources, 39);
            this->badges[row][1] = new (0) ItemCreationOptionResourceDisplay;
            this->badges[row][1]->image_buffer = resource;
            this->badges[row][1]->image_slot = 0;
            badge = this->badges[row][1];
            badge->animation.scale_y = 0.8f;
            badge->animation.scale_x = 0.8f;
            badge->needs_redraw = 1;

            if (row < 3)
            {
                this->badges[row][1]->init_image_display(35.0f + badge_x, badge_y, record);
            }
            else
            {
                this->badges[row][1]->init_image_display(25.0f + badge_x, badge_y, record);
            }

            this->badges[row][1]->visible = 0;
            lib_container_attach_widget(this->window_container, this->badges[row][1]);
            record = field_find_resource_record(g_menu_runtime->resources, 38);
            this->badges[row][2] = new (0) ItemCreationOptionResourceDisplay;
            this->badges[row][2]->image_buffer = resource;
            this->badges[row][2]->image_slot = 0;
            badge = this->badges[row][2];
            badge->animation.scale_y = 0.8f;
            badge->animation.scale_x = 0.8f;
            badge->needs_redraw = 1;

            if (row < 3)
            {
                this->badges[row][2]->init_image_display(70.0f + badge_x, badge_y, record);
            }
            else
            {
                this->badges[row][2]->init_image_display(25.0f + badge_x, 30.0f + badge_y, record);
            }

            this->badges[row][2]->visible = 0;
            lib_container_attach_widget(this->window_container, this->badges[row][2]);
            resource = field_get_aligned_allocation(g_menu_runtime->resources, (u8)(slot + 0x30));
            record = field_find_resource_record(g_menu_runtime->resources, 4);
            this->badges[row][3] = new (0) ItemCreationOptionResourceDisplay;
            this->badges[row][3]->image_buffer = resource;
            this->badges[row][3]->image_slot = 0;

            if (row < 3)
            {
                this->badges[row][3]->init_image_display(indicator_x, 48.0f + panel_y, record);
                badge = this->badges[row][3];
                badge->animation.scale_y = 0.8f;
                badge->animation.scale_x = 0.8f;
                badge->needs_redraw = 1;
            }
            else
            {
                this->badges[row][3]->init_image_display(indicator_x, 12.0f + panel_y, record);
                badge = this->badges[row][3];
                badge->animation.scale_y = 0.65f;
                badge->animation.scale_x = 0.65f;
                badge->needs_redraw = 1;
            }

            this->badges[row][3]->visible = reinterpret_cast<SkillCharacterStats*>(this->records->records)[index].get_flags() & 5;
            lib_container_attach_widget(this->window_container, this->badges[row][3]);
            SkillHpMpGauge* gauge = new (0) SkillHpMpGauge;
            gauge->character_id = slot;
            gauge->characters = g_menu_runtime->characters;
            LibCameraContext* context = g_display;
            gauge->FieldPacketBuilder::screen_left = 0x800 - context->display_area.width / 2;
            gauge->FieldPacketBuilder::screen_top = 0x800 - context->display_area.height / 2;
            gauge->FieldPacketBuilder::screen_right = 0x800 + context->display_area.width / 2;
            gauge->FieldPacketBuilder::screen_bottom = 0x800 + context->display_area.height / 2;
            gauge->initialize(1, 0, 0, 0.0f, 0.0f, 0.0f);

            if (row < 3)
            {
                gauge->origin.x = 22.0f + value_x;
                gauge->origin.y = 32.0f + hp_row_y;
                gauge->row_spacing = 30.0f;
            }
            else
            {
                gauge->origin.x = 20.0f + value_x;
                gauge->origin.y = 32.0f + hp_row_y;
                gauge->row_spacing = 25.0f;
                gauge->FieldPacketBuilder::bar_width = 80.0f;
                gauge->FieldPacketBuilder::bar_height = 5.0f;
            }

            gauge->allocate_packet(0x80);
            gauge->FieldPacketBuilder::parent_container = this->window_container;
            lib_queue_display_object(g_field_runtime, gauge);
            func_003649E0(reinterpret_cast<SkillList*>(&this->nested), gauge);
            gauge->LibCallbackTransform::visible = 0;
        }
        else
        {
            LibTextWidget* empty = new (0) LibTextWidget;
            empty->init_resource_rectangle(16.0f + panel_x, 10.0f + panel_y, 0.0f, 0.0f, source, 0x179E, 0);
            set_widget_rectangle(empty, panel_x, (panel_y + this->row_height / 2.0f) - 9.6f, column_width, 24.0f);
            empty->set_horizontal_align(1);

            if (row < 3)
            {
                empty->set_scale(0.8f, 0.8f);
            }
            else
            {
                empty->set_scale(0.8f * 0.8f, 0.8f * 0.8f);
            }

            empty->visible = 1;
            lib_container_attach_widget(this->window_container, empty);
        }

        if (row < 3)
        {
            append_selector_position(this->child, 14.0f + panel_x, 88.0f + panel_y);
        }
        else
        {
            append_selector_position(this->child, 14.0f + panel_x, 47.0f + panel_y);
        }
    }

    select_coordinate_node(reinterpret_cast<FieldCoordinateSelection*>(this->child), 0, 1);
    this->child->visible = 0;
    this->window_container->LibCallbackTransform::visible = 0;
    SkillListNode* node = this->nested.head->next;

    while (node != 0)
    {
        static_cast<LibCallbackTransform*>(node->value)->visible = 0;
        node = node->next;
    }

    node = this->nested.head->next;

    while (node != 0)
    {
        static_cast<LibCallbackTransform*>(node->value)->update_and_draw(1, 1, 1);
        node = node->next;
    }

    return 1;
}

/** @brief Destroy the movement storage and intrusive widget base. */
inline LibMovingWidget::~LibMovingWidget()
{
}

void SkillOptionsWindow::destroy_window()
{
    SkillListNode* node = this->nested.head->next;

    while (node != 0)
    {
        LibListObject* display = (LibListObject*)node->value;
        display->destroy();
        node = node->next;
    }

    this->FieldMenuWindow::destroy_window();
}

void SkillHpMpGauge::destroy()
{
    queued_for_release = 1;
    func_44B210(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

SkillOptionsWindow::SkillOptionsWindow()
{
    records = 0;
    child = 0;
    x = 0.0f;
    y = 0.0f;
    row_height = 0;
    selected_kind = 0;
}

void SkillSymbologyWindow::update()
{
    if (shift > 0)
    {
        for (s32 entry = 0; entry < 30; entry++)
        {
            LibWidget* item = spell_labels[entry];
            float y = (float)(s32)(11.0f + item->rect.y);
            item->rect.y = y;
            item->needs_redraw = 1;
            item = spell_icons[entry];
            item->rect.y = y;
            item->needs_redraw = 1;
        }

        shift -= 11;

        if (shift < 0)
        {
            shift = 0;
        }
    }
    else if (shift < 0)
    {
        for (s32 entry = 0; entry < 30; entry++)
        {
            LibWidget* item = spell_labels[entry];
            float y = (float)(s32)(item->rect.y - 11.0f);
            item->rect.y = y;
            item->needs_redraw = 1;
            item = spell_icons[entry];
            item->rect.y = y;
            item->needs_redraw = 1;
        }

        shift += 11;

        if (shift > 0)
        {
            shift = 0;
        }
    }

    LibListIndicator* indicator = scroll_indicator;
    indicator->extent = 100.0f * (14.0f / 30.0f);
    indicator->needs_redraw = 1;
    indicator = scroll_indicator;
    indicator->position = 100.0f * ((float)position / 30.0f);
    indicator->needs_redraw = 1;
    FieldRecordSelection* current = records;
    SkillCharacterStats* stats = &reinterpret_cast<SkillCharacterStats*>(current->records)[current->current];
    SkillCharacterEquipment* equipment = &static_cast<SkillCharacterEquipment*>(current->equipment)[current->current];

    for (s32 entry = 0; entry < 30; entry++)
    {
        spell_icons[entry]->visible = 0;
        spell_labels[entry]->visible = 0;
    }

    s32 skill_id, mastery, result_index, remainder;

    for (s32 row = 0; row < 14; row++)
    {
        s32 entry = position + row;
        s32 result = func_408EA0(equipment, records->slots[records->current], entry,
            &skill_id, &mastery, &result_index, &remainder, 1);

        if (result == 0 || entry == 29)
        {
            if (row == selected)
            {
                cursor->enabled = 0;
            }
        }
        else
        {
            LibTextWidget*& label = spell_labels[entry];
            label->visible = 1;
            lib_text_set_resource(label, static_cast<s32>(static_cast<SkillController*>(g_menu_runtime->callbacks->controller)->get_resource_slot()),
                skill_id + SKILL_MSG_NAME_BASE, 0);

            if (skill_id == 3 || skill_id == 18 || skill_id == 19 || skill_id == 20 || skill_id == 27)
            {
                s32 mp_cost = 0;
                func_4095C0(skill_id, reinterpret_cast<FieldRecord*>(stats), equipment, &mp_cost, 0, 0, 0, 0, 0, 0, 0);

                if ((s32)character_mp(stats) <= mp_cost)
                {
                    label->set_tint(0x505050);
                }
                else
                {
                    label->set_tint(0x808080);
                }
            }
            else
            {
                label->set_tint(0x505050);
            }

            if (skill_id == 17)
            {
                spell_icons[entry]->visible = 0;
            }
            else
            {
                spell_icons[entry]->visible = result == 1;
            }

            if (row == selected)
            {
                cursor->enabled = 1;

                if (shift == 0)
                {
                    cursor->set_underline_target(spell_labels[entry]);
                    // TODO: This is my guess at the shape. The original seems to read the label in two separate
                    // blocks here, and this always-true check is the only way I found to get that.
                    s32 colour = 0;

                    if (colour == 0)
                    {
                        colour = spell_labels[entry]->tint;
                    }

                    lib_marker_set_bright_color(cursor, colour);
                    update_text_underline(cursor);
                }
            }
        }
    }

    if (shift != 0)
    {
        cursor->enabled = 0;
    }

    FieldMenuController* controller = g_menu_runtime->callbacks->controller;
    SkillController* owner = static_cast<SkillController*>(controller);
    s32 entry = position + selected;
    SkillSymbologyCharacterWindow* character = owner->symbology_character;
    FieldRecordSelection* current_records = static_cast<SkillController*>(controller)->selected_records();
    SkillCharacterEquipment* detail = &static_cast<SkillCharacterEquipment*>(current_records->equipment)[current_records->current];
    s32 selected_skill, selected_mastery, symbology_level, selected_remainder;

    if (func_408EA0(detail, character->selection->slots[character->selection->current], entry,
        &selected_skill, &selected_mastery, &symbology_level, &selected_remainder, 1) == 0 || entry == 29)
    {
        character->symbology_level_value->visible = 0;
    }
    else
    {
        LibNumberWidget* display = character->symbology_level_value;
        display->numeric_value = symbology_level;
        display->needs_redraw = 1;
        character->symbology_level_value->visible = 1;
    }

    skill_refresh_symbology_help(owner->symbology_help, position + selected);
}

/**
 * @brief Advance the paired display lists toward scroll position 16.
 * @return Zero.
 */
s32 SkillSymbologyWindow::on_r1()
{
    u8 inactive = !this->selection->arrived;

    if (inactive == 1)
    {
        return 0;
    }

    if (this->shift == 0)
    {
        s32 old_position = this->position;

        if (old_position < 16)
        {
            s32 offset;
            s32 i;
            this->position += 14;

            if (this->position > 16)
            {
                this->position = 16;
            }

            offset = ((this->position - old_position) / 2) * 33;

            for (i = 0; i < 30; i++)
            {
                LibWidget* item = this->spell_labels[i];
                float y = (float)(s32)(item->rect.y - (float)offset);
                item->rect.y = y;
                item->needs_redraw = 1;
                item = this->spell_icons[i];
                item->rect.y = y;
                item->needs_redraw = 1;
            }
        }
    }

    resident_sound_play(g_sound, 0, 0, 0, 127, 64, 0);
    return 0;
}

/**
 * @brief Move the paired display lists toward scroll position zero.
 * @return Zero.
 */
s32 SkillSymbologyWindow::on_l1()
{
    u8 inactive = !this->selection->arrived;

    if (inactive == 1)
    {
        return 0;
    }

    if (this->shift == 0)
    {
        s32 old_position = this->position;

        if (old_position > 0)
        {
            s32 offset;
            s32 i;
            this->position -= 14;

            if (this->position < 0)
            {
                this->position = 0;
            }

            offset = ((this->position - old_position) / 2) * 33;

            for (i = 0; i < 30; i++)
            {
                LibWidget* item = this->spell_labels[i];
                float y = (float)(s32)(item->rect.y - (float)offset);
                item->rect.y = y;
                item->needs_redraw = 1;
                item = this->spell_icons[i];
                item->rect.y = y;
                item->needs_redraw = 1;
            }
        }
    }

    resident_sound_play(g_sound, 0, 0, 0, 127, 64, 0);
    return 0;
}

void SkillSymbologyWindow::on_right_repeat()
{
    u8 inactive = !this->selection->arrived;

    if (inactive == 1)
    {
        return;
    }

    if (this->selected == 13)
    {
        if (this->position == 16)
        {
            return;
        }

        if (this->shift != 0)
        {
            return;
        }

        this->shift = -33;
        this->position += 2;
        this->selected = 12;
        move_active_grid(this->selection, 3);
    }
    else
    {
        this->selected++;
        move_active_grid(this->selection, 2);
    }
}

void SkillSymbologyWindow::on_left_repeat()
{
    u8 inactive = !this->selection->arrived;

    if (inactive == 1)
    {
        return;
    }

    if (this->selected == 0)
    {
        if (this->position == 0)
        {
            return;
        }

        if (this->shift != 0)
        {
            return;
        }

        this->shift = 33;
        this->position -= 2;
        this->selected = 1;
        move_active_grid(this->selection, 2);
    }
    else
    {
        this->selected--;
        move_active_grid(this->selection, 3);
    }
}

void SkillSymbologyWindow::on_down_repeat()
{
    FieldGridSelector* selection = this->selection;
    u8 inactive = !selection->arrived;

    if (inactive == 1)
    {
        return;
    }

    if (this->selected == 12 || this->selected == 13)
    {
        if (this->shift != 0)
        {
            return;
        }

        if (this->position == 16)
        {
            return;
        }

        this->shift = -33;
        this->position += 2;
        resident_sound_play(g_sound, 0, 0, 0, 127, 64, 0);
    }
    else
    {
        move_active_grid(selection, 1);
        this->selected += 2;
    }
}

void SkillSymbologyWindow::on_up_repeat()
{
    FieldGridSelector* selection = this->selection;
    u8 inactive = !selection->arrived;

    if (inactive == 1)
    {
        return;
    }

    if (this->selected == 0 || this->selected == 1)
    {
        if (this->shift != 0)
        {
            return;
        }

        if (this->position == 0)
        {
            return;
        }

        this->shift = 33;
        this->position -= 2;
        resident_sound_play(g_sound, 0, 0, 0, 127, 64, 0);
    }
    else
    {
        move_active_grid(selection, 0);
        this->selected -= 2;
    }
}

s32 SkillSymbologyWindow::on_r2_repeat()
{
    u8 inactive = !this->selection->arrived;
    SkillSymbologyCharacterWindow* character_window;

    if (inactive == 1)
    {
        return 0;
    }

    character_window = this->character_window;

    if (character_window == 0)
    {
        return 0;
    }

    if (this->records->count < 2)
    {
        return 0;
    }

    return skill_cycle_symbology_character(character_window, 1);
}

s32 SkillSymbologyWindow::on_l2_repeat()
{
    u8 inactive = !this->selection->arrived;
    SkillSymbologyCharacterWindow* character_window;

    if (inactive == 1)
    {
        return 0;
    }

    character_window = this->character_window;

    if (character_window == 0)
    {
        return 0;
    }

    if (this->records->count < 2)
    {
        return 0;
    }

    return skill_cycle_symbology_character(character_window, 0);
}

/**
 * @brief Set the row grid state to one.
 */
void SkillSymbologyWindow::on_focus_returned()
{
    set_grid_visible(this->selection, 1);
}

/**
 * @brief Checksum the protected symbology state words.
 * @param states Encoded states.
 * @param size Size of the state array in bytes.
 * @return Checksum value.
 */
static inline u32 symbology_states_checksum(const s16* states, s32 size)
{
    u32 checksum = SKILL_TACTICAL_CHECKSUM_SEED;
    size /= 2;

    for (s32 entry = 0; entry < size; entry++)
    {
        checksum ^= *states++;
        checksum = checksum * 2 + 0x73;
    }

    return checksum;
}

/**
 * @brief Store a spell's symbology state, limited to -9999..9999, when the protected state array is valid.
 * @param record Character equipment and skill setup.
 * @param index Spell index, zero through 31.
 * @param state Signed state: positive enables the spell, negative disables it.
 */
static inline void set_symbology_state(SkillCharacterEquipment* record, s32 index, s32 state)
{
    if (record->symbology_states_checksum == symbology_states_checksum(record->encoded_symbology_states, sizeof(record->encoded_symbology_states)) && index >= 0 && static_cast<u32>(index) < 32)
    {
        state += 32113;
        // Open-coded rather than clamp(): the extra inline level gives the bounds other registers.
        state = ee_movn(state, 22114, state < 22114);
        state = ee_movz(state, 42112, state <= 42112);
        state -= 32113;
        record->encoded_symbology_states[index] = state ^ 0x7E93;
        record->symbology_states_checksum = symbology_states_checksum(record->encoded_symbology_states, sizeof(record->encoded_symbology_states));
    }
}

u8 SkillSymbologyWindow::on_square()
{
    s32 skill_id, mastery, result_index, remaining;
    FieldRecordSelection* records = this->records;
    s32 current = records->current;
    SkillCharacterEquipment* equipment = &static_cast<SkillCharacterEquipment*>(records->equipment)[current];
    s32 selected = this->position + this->selected;
    s32 enabled = func_408EA0(equipment, records->slots[records->current], selected, &skill_id, &mastery, &result_index, &remaining, 1);

    if (enabled == 0 || selected == 29)
    {
        return 3;
    }

    if (skill_id == 17)
    {
        return 3;
    }

    if (enabled == 1)
    {
        set_symbology_state(equipment, selected, -(mastery + 1));
    }
    else
    {
        set_symbology_state(equipment, selected, mastery + 1);
    }

    return 1;
}

u8 SkillSymbologyWindow::on_cancel()
{
    FieldMenuOwner* owner = g_menu_runtime->owner;

    if (owner == 0)
    {
        return 0;
    }

    u8 from_main_menu = owner->opened_main_menu();

    if (from_main_menu == 1)
    {
        this->set_state(1, 0x80);
    }
    else
    {
        SkillGridChoice* choice = new (0) SkillGridChoice;

        if (choice == 0)
        {
            return 0;
        }

        choice->create_container(this->get_resource_slot(), 192.0f, 160.0f, 5);
        choice->set_parent_window(this);
        g_menu_runtime->callbacks->controller->add_child(choice);
        g_menu_runtime->callbacks->controller->set_focus_window(choice);
    }

    return 2;
}

/**
 * @brief Open target selection for an available restorative spell.
 * @return Zero when inactive, three when unavailable, or one after opening target selection.
 */
u8 SkillSymbologyWindow::on_confirm()
{
    u8 inactive = !this->selection->LibMovementState::arrived;

    if (inactive == 1)
    {
        return 0;
    }

    s32 skill_id, mastery, result_index, remaining;
    FieldRecordSelection* records = this->records;
    s32 current = records->current;
    s32 selected = this->position + this->selected;
    SkillCharacterStats* stats = &reinterpret_cast<SkillCharacterStats*>(records->records)[current];
    SkillCharacterEquipment* equipment = &static_cast<SkillCharacterEquipment*>(records->equipment)[current];

    if (func_408EA0(equipment, records->slots[records->current], selected, &skill_id, &mastery, &result_index, &remaining, 1) == 0 || selected == 29)
    {
        return 3;
    }

    if (skill_id != SKILL_SYMBOLOGY_FAIRIE_LIGHT && skill_id != SKILL_SYMBOLOGY_HEALING && skill_id != SKILL_SYMBOLOGY_ANTIDOTE &&
        skill_id != SKILL_SYMBOLOGY_CURE_CONDITION && skill_id != SKILL_SYMBOLOGY_RESTORATION)
    {
        return 3;
    }

    if (character_flags(stats) & 7)
    {
        return 3;
    }

    s32 mp_cost = 0;
    func_4095C0(skill_id, reinterpret_cast<FieldRecord*>(stats), equipment, &mp_cost, 0, 0, 0, 0, 0, 0, 0);
    s32 available_mp = (s32)character_mp(stats);

    if (available_mp <= mp_cost)
    {
        return 3;
    }

    set_grid_visible(this->selection, 0);
    SkillSymbologyCharacterWindow* symbology_character = static_cast<SkillController*>(g_menu_runtime->callbacks->controller)->symbology_character;

    if (symbology_character->left_character_icon != 0)
    {
        symbology_character->left_character_icon->visible = 0;
    }

    if (symbology_character->right_character_icon != 0)
    {
        symbology_character->right_character_icon->visible = 0;
    }

    SkillOptionsWindow* options = static_cast<SkillOptionsWindow*>(this->get_next_window());
    options->child->visible = 1;
    options->window_container->LibCallbackTransform::visible = 1;
    SkillListNode* node = options->nested.head->next;

    while (node != 0)
    {
        static_cast<LibCallbackTransform*>(node->value)->visible = 1;
        node = node->next;
    }

    node = options->nested.head->next;

    while (node != 0)
    {
        static_cast<LibCallbackTransform*>(node->value)->update_and_draw(1, 1, 1);
        node = node->next;
    }

    s32 option_index = result_index;
    options->selected_kind = skill_id;
    options->selected_index = option_index;
    g_menu_runtime->callbacks->controller->set_focus_window(options);
    static_cast<FieldMenuWindow*>(g_menu_runtime->callbacks->controller->get_help_window())->show_help(SKILL_MSG_SYMBOLOGY_TARGET_HELP);
    return 1;
}

/**
 * @brief Initialize the two-column spell grid, labels, icons and selection marker.
 * @param associated Full resource source word.
 * @return One on success, or zero without window links or a selection grid.
 */
s32 SkillSymbologyWindow::create_widgets(u32 associated)
{
    SkillController* owner = static_cast<SkillController*>(g_menu_runtime->callbacks->controller);
    records = owner->selected_records();
    character_window = static_cast<SkillSymbologyCharacterWindow*>(get_parent_window());

    if (records == 0 || character_window == 0)
    {
        return 0;
    }

    FieldMenuWindow::create_container(associated, 16.0f, 216.0f, 16);
    LibPanel* panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 608.0f, 264.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    LibScissorWidget* clip_begin = new (0) LibScissorWidget;
    LibScissorWidget* clip_end = new (0) LibScissorWidget;
    lib_scissor_init_rectangle(clip_begin, 16.0f, 16.0f, 580.0f, 230.0f);
    lib_container_attach_widget(window_container, clip_begin);
    FieldBufferSlots* resources = g_menu_runtime->resources;
    void* icon_resource = field_get_aligned_allocation(resources, 0);

    for (s32 entry = 0; entry < 30; entry++)
    {
        spell_labels[entry] = new (0) LibTextWidget;
        float y = 22.0f + 33.0f * (float)(entry / 2);
        float x = 62.0f + 256.0f * (float)(entry % 2);
        spell_labels[entry]->init_resource_rectangle(x, y, 0.0f, 0.0f, static_cast<s32>(associated), SKILL_MSG_NAME_BASE + entry + 1, 0);
        LibTextWidget* label = spell_labels[entry];
        label->unk88 = -1.0f;
        label->needs_redraw = 1;
        spell_labels[entry]->visible = 0;
        lib_container_attach_widget(window_container, spell_labels[entry]);
        spell_icons[entry] = new (0) ItemCreationOptionResourceDisplay;
        spell_icons[entry]->image_buffer = icon_resource;
        spell_icons[entry]->image_slot = 0;
        spell_icons[entry]->init_image_display(x - 32.0f, y, field_find_resource_record(resources, 22));
        ItemCreationOptionResourceDisplay* icon = spell_icons[entry];
        icon->animation.scale_y = 0.85f;
        icon->animation.scale_x = 0.85f;
        icon->needs_redraw = 1;
        spell_icons[entry]->visible = 0;
        lib_container_attach_widget(window_container, spell_icons[entry]);
    }

    lib_scissor_init_reset(clip_end, 1);
    lib_container_attach_widget(window_container, clip_end);
    selection = new (0) FieldGridSelector;

    if (selection == 0)
    {
        return 0;
    }

    selection->set_grid_dimensions(2, 7);
    selection->set_grid_spacing(256.0f, 33.0f);
    selection->layout = 2;
    selection->position_grid(0, 62.0f, 238.0f);
    func_0035C4D0(reinterpret_cast<SkillList*>(&grids), selection);
    scroll_indicator = new (0) LibListIndicator;
    lib_list_indicator_init(scroll_indicator, 580.0f, 14.0f, 230.0f, 10.0f, 0.0f);
    lib_container_attach_widget(window_container, scroll_indicator);
    cursor = new (0) FieldTextUnderline;
    cursor->init_text_underline(spell_labels[0], 0x288080);
    cursor->enabled = 0;
    lib_container_attach_widget(window_container, cursor);
    position = 0;
    selected = 0;
    shift = 0;
    return 1;
}

SkillSymbologyWindow::SkillSymbologyWindow()
{
    records = 0;
    selection = 0;
    character_window = 0;
    cursor = 0;
}

/**
 * @brief Refresh the selected symbol's description, mastery and MP expenditure.
 * @param object Help window.
 * @param selected_index Selected entry index.
 */
void skill_refresh_symbology_help(SkillSymbologyHelpWindow* object, s32 selected_index)
{
    SkillController* owner = static_cast<SkillController*>(g_menu_runtime->callbacks->controller);
    FieldRecordSelection* records = owner->selected_records();
    FieldRecord* record = &records->records[records->current];
    records = owner->selected_records();
    SkillCharacterEquipment* equipment = &static_cast<SkillCharacterEquipment*>(records->equipment)[records->current];
    s32 skill_id, mastery, result_index, remainder;

    if (func_408EA0(equipment, object->selection->slots[object->selection->current], selected_index,
                   &skill_id, &mastery, &result_index, &remainder, 1) == 0 || selected_index == 29)
    {
        object->description->visible = 0;
        object->mastery_value->visible = 0;
        object->mp_cost_value->visible = 0;
        return;
    }

    object->description->visible = 1;
    lib_multiline_text_set_resource(object->description, object->get_resource_slot(), SKILL_MSG_SKILL_DESCRIPTION_BASE + skill_id, 8, 1);
    s32 mastery_value = abs(mastery);
    LibNumberWidget* mastery_display = object->mastery_value;
    mastery_display->numeric_value = mastery_value - 1;
    mastery_display->needs_redraw = 1;
    s32 mp_cost = 0;
    func_4095C0(skill_id, record, equipment, &mp_cost, 0, 0, 0, 0, 0, 0, 0);
    LibNumberWidget* cost_display = object->mp_cost_value;
    cost_display->numeric_value = mp_cost;
    cost_display->needs_redraw = 1;
    object->mastery_value->visible = 1;
    object->mp_cost_value->visible = 1;
}

/**
 * @brief Initialize the selected spell description, mastery and MP cost displays.
 * @param associated Full resource source word.
 * @return One after initializing the displays.
 */
s32 SkillSymbologyHelpWindow::create_widgets(u32 associated)
{
    SkillController* owner = static_cast<SkillController*>(g_menu_runtime->callbacks->controller);
    selection = owner->selected_records();
    FieldMenuWindow::create_container(associated, 232.0f, 88.0f, 17);
    description = new (0) LibMultilineText;
    mastery_label = new (0) LibTextWidget;
    mastery_value = new (0) LibNumberWidget;
    mp_cost_label = new (0) LibTextWidget;
    mp_cost_value = new (0) LibNumberWidget;
    LibPanel* panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 392.0f, 128.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    lib_multiline_text_init_resource_rectangle(description, 50.0f, 16.0f, 330.0f, 80.0f, static_cast<s32>(associated), SKILL_MSG_BLANK, 0, 0);
    LibMultilineText* text = description;
    text->unk52c = 0.0f;
    text->unk524 = 0.0f;
    mastery_label->init_resource_rectangle(64.0f, 96.0f, 0.0f, 0.0f, static_cast<s32>(associated), SKILL_MSG_MASTERY, 0);
    lib_numeric_widget_init_rectangle(mastery_value, 9999, 0, 0, 144.0f, 96.0f, 70.0f, 24.0f);
    mp_cost_label->init_resource_rectangle(220.0f, 100.0f, 0.0f, 0.0f, static_cast<s32>(associated), SKILL_MSG_MP_EXPENDITURE, 0);
    lib_numeric_widget_init_rectangle(mp_cost_value, 9999, 0, 0, 308.0f, 96.0f, 70.0f, 24.0f);
    mastery_value->visible = 0;
    mp_cost_value->visible = 0;
    LibTextWidget* label = mastery_label;
    label->set_tint(0x806080);
    label = mp_cost_label;
    label->set_tint(0x806080);
    lib_container_attach_widget(window_container, description);
    lib_container_attach_widget(window_container, mastery_label);
    lib_container_attach_widget(window_container, mastery_value);
    lib_container_attach_widget(window_container, mp_cost_label);
    lib_container_attach_widget(window_container, mp_cost_value);
    return 1;
}

SkillSymbologyHelpWindow::~SkillSymbologyHelpWindow()
{
}

SkillSymbologyHelpWindow::SkillSymbologyHelpWindow()
{
    selection = 0;
    description = 0;
    mastery_label = 0;
    mastery_value = 0;
    mp_cost_label = 0;
    mp_cost_value = 0;
}

void SkillSymbologyCharacterWindow::update()
{
    SkillCharacterStats* record = &((SkillCharacterStats*)this->selection->records)[this->selection->current];
    u32 value = character_mp(record);
    LibNumberWidget* display = this->mp_value;
    display->numeric_value = value;
    display->needs_redraw = 1;
    this->mp_value->visible = 1;
}

s32 skill_cycle_symbology_character(SkillSymbologyCharacterWindow* object, s32 forward)
{
    if (object->selection == 0)
    {
        return 0;
    }

    object->selection->active = 0;
    advance_selection(object->selection, forward);
    LibStringLabel* text = object->character_name;
    text->text = static_cast<SkillCharacterEquipment*>(object->selection->equipment)[object->selection->current].character_name;
    text->needs_redraw = 1;
    SkillCharacterStats* record = &reinterpret_cast<SkillCharacterStats*>(object->selection->records)[object->selection->current];
    u32 value = character_mp(record);
    LibNumberWidget* display = object->mp_value;
    display->numeric_value = value;
    display->needs_redraw = 1;
    skill_refresh_symbology_character_markers(object);
    return 4;
}

/**
 * @brief Refresh party and condition markers for the selected symbology character.
 * @param object Character window.
 */
void skill_refresh_symbology_character_markers(SkillSymbologyCharacterWindow* object)
{
    if (object->show_party != 0)
    {
        SkillController* owner = static_cast<SkillController*>(g_menu_runtime->callbacks->controller);
        object->selection = owner->selected_records();
        s32 marker = 0;
        u16 current_character = object->selection->slots[object->selection->current];

        for (s32 slot = 0; slot < 8; slot++)
        {
            if ((u16)object->selection->slots[(s16)slot] != 0)
            {
                object->character_markers[slot].available->visible = 0;
                object->character_markers[slot].unavailable->visible = 0;
            }
        }

        for (s32 slot = 0; slot < 8; slot++)
        {
            if (current_character == object->character_slots[slot])
            {
                break;
            }

            marker++;
        }

        SkillCharacterStats* record = &reinterpret_cast<SkillCharacterStats*>(object->selection->records)[object->selection->current];

        if (character_flags(record) & 5)
        {
            object->character_markers[marker].available->visible = 0;
            object->character_markers[marker].unavailable->visible = 1;
        }
        else
        {
            object->character_markers[marker].available->visible = 1;
            object->character_markers[marker].unavailable->visible = 0;
        }

        object->condition_markers[0]->visible = character_flags(record) & 2;
        object->condition_markers[1]->visible = character_flags(record) & 8;
        object->condition_markers[2]->visible = character_flags(record) & 4;
    }
}

/**
 * @brief Initialize the selected character displays and party markers.
 * @param associated Full resource source word.
 * @return One when initialized, or zero without a resource source.
 */
s32 SkillSymbologyCharacterWindow::create_widgets(u32 associated)
{
    SkillController* owner = static_cast<SkillController*>(g_menu_runtime->callbacks->controller);
    selection = owner->selected_records();

    if (static_cast<signed long long>(static_cast<s32>(associated)) == 0)
    {
        return 0;
    }

    FieldMenuWindow::create_container(associated, 16.0f, 72.0f, 16);
    LibPanel* panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 256.0f, 136.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    func_0035CBB0(reinterpret_cast<SkillList*>(&panels), panel);

    character_name = new (0) LibStringLabel;
    character_name->init_text_rectangle(36.0f, 20.0f, 0.0f, 0.0f, static_cast<SkillCharacterEquipment*>(selection->equipment)[selection->current].character_name,
                                        0);
    character_name->set_scale(0.9f, 0.9f);
    lib_container_attach_widget(window_container, character_name);

    symbology_level_label = new (0) LibTextWidget;
    symbology_level_label->init_resource_rectangle(125.0f, 70.0f, 0.0f, 0.0f, static_cast<s32>(associated), SKILL_MSG_SYMBOLOGY_LEVEL, 0);
    symbology_level_label->set_scale(1.0f, 1.0f);
    symbology_level_label->set_tint(0x806080);
    lib_container_attach_widget(window_container, symbology_level_label);

    symbology_level_value = new (0) LibNumberWidget;
    lib_numeric_widget_init_rectangle(symbology_level_value, 0, 0, 0, 156.0f, 70.0f, 70.0f, 24.0f);
    symbology_level_value->set_scale(1.0f, 1.0f);
    symbology_level_value->visible = 0;
    lib_container_attach_widget(window_container, symbology_level_value);

    mp_label = new (0) LibTextWidget;
    mp_label->init_resource_rectangle(125.0f, 100.0f, 0.0f, 0.0f, static_cast<s32>(associated), SKILL_MSG_MP, 0);
    mp_label->set_scale(1.0f, 1.0f);
    mp_label->set_tint(0x806080);
    lib_container_attach_widget(window_container, mp_label);

    mp_value = new (0) LibNumberWidget;
    SkillCharacterStats* record = &reinterpret_cast<SkillCharacterStats*>(selection->records)[selection->current];
    lib_numeric_widget_init_rectangle(mp_value, character_mp(record), 0, 0, 156.0f, 100.0f, 70.0f, 24.0f);
    mp_value->set_scale(1.0f, 1.0f);
    mp_value->visible = 0;
    lib_container_attach_widget(window_container, mp_value);

    void* marker_resource;
    FieldResourceRecord* marker_record;
    bool first_character = true;

    for (s32 slot = 0; slot < 8; slot++)
    {
        u16 character = selection->slots[(s16)slot];

        if (character != 0)
        {
            character_slots[slot] = character;
            character_markers[slot].available = new (0) ItemCreationOptionResourceDisplay;
            marker_resource = field_get_aligned_allocation(g_menu_runtime->resources, static_cast<u8>(character));
            marker_record = field_find_resource_record(g_menu_runtime->resources, 4);
            character_markers[slot].available->image_buffer = marker_resource;
            character_markers[slot].available->image_slot = character;
            character_markers[slot].available->init_image_display(36.0f, 46.0f, marker_record);
            character_markers[slot].available->visible = 0;
            lib_container_attach_widget(window_container, character_markers[slot].available);

            marker_resource = field_get_aligned_allocation(g_menu_runtime->resources, static_cast<u8>(character + 48));
            marker_record = field_find_resource_record(g_menu_runtime->resources, 4);
            character_markers[slot].unavailable = new (0) ItemCreationOptionResourceDisplay;
            character_markers[slot].unavailable->image_buffer = marker_resource;
            character_markers[slot].unavailable->image_slot = 0;
            character_markers[slot].unavailable->init_image_display(36.0f, 46.0f, marker_record);
            character_markers[slot].unavailable->visible = 0;
            lib_container_attach_widget(window_container, character_markers[slot].unavailable);

            if (first_character)
            {
                first_character = false;
                character_markers[slot].available->visible = 0;
                character_markers[slot].unavailable->visible = 0;
            }
            else
            {
                character_markers[slot].available->visible = 1;
                character_markers[slot].unavailable->visible = 1;
            }
        }
    }

    void* resource = field_get_aligned_allocation(g_menu_runtime->resources, 0);
    FieldResourceRecord* condition_record = field_find_resource_record(g_menu_runtime->resources, 40);
    condition_markers[0] = new (0) ItemCreationOptionResourceDisplay;
    condition_markers[0]->image_buffer = resource;
    condition_markers[0]->image_slot = 0;
    ItemCreationOptionResourceDisplay* marker0 = condition_markers[0];
    marker0->animation.scale_y = 0.8f;
    marker0->animation.scale_x = 0.8f;
    marker0->needs_redraw = 1;
    condition_markers[0]->init_image_display(125.0f, 42.0f, condition_record);
    condition_markers[0]->visible = 0;
    lib_container_attach_widget(window_container, condition_markers[0]);

    condition_record = field_find_resource_record(g_menu_runtime->resources, 39);
    condition_markers[1] = new (0) ItemCreationOptionResourceDisplay;
    condition_markers[1]->image_buffer = resource;
    condition_markers[1]->image_slot = 0;
    ItemCreationOptionResourceDisplay* marker1 = condition_markers[1];
    marker1->animation.scale_y = 0.8f;
    marker1->animation.scale_x = 0.8f;
    marker1->needs_redraw = 1;
    condition_markers[1]->init_image_display(157.0f, 42.0f, condition_record);
    condition_markers[1]->visible = 0;
    lib_container_attach_widget(window_container, condition_markers[1]);

    condition_record = field_find_resource_record(g_menu_runtime->resources, 38);
    condition_markers[2] = new (0) ItemCreationOptionResourceDisplay;
    condition_markers[2]->image_buffer = resource;
    condition_markers[2]->image_slot = 0;
    ItemCreationOptionResourceDisplay* marker2 = condition_markers[2];
    marker2->animation.scale_y = 0.8f;
    marker2->animation.scale_x = 0.8f;
    marker2->needs_redraw = 1;
    condition_markers[2]->init_image_display(189.0f, 42.0f, condition_record);
    condition_markers[2]->visible = 0;
    lib_container_attach_widget(window_container, condition_markers[2]);

    if (selection->count > 1)
    {
        left_character_icon = new (0) ItemCreationClass174C40;
        right_character_icon = new (0) ItemCreationClass174C40;
        lib_indexed_resource_init(left_character_icon, 8.0f, 8.0f, 10);
        lib_indexed_resource_init(right_character_icon, 216.0f, 8.0f, 11);
        left_character_icon->set_scale(0.9f, 0.9f);
        right_character_icon->set_scale(0.9f, 0.9f);
        lib_container_attach_widget(window_container, left_character_icon);
        lib_container_attach_widget(window_container, right_character_icon);
    }

    show_party = 1;
    skill_refresh_symbology_character_markers(this);
    return 1;
}

SkillSymbologyCharacterWindow::~SkillSymbologyCharacterWindow()
{
}

SkillSymbologyCharacterWindow::SkillSymbologyCharacterWindow()
{
    selection = 0;
    character_name = 0;
    mp_label = 0;
    mp_value = 0;
    right_character_icon = 0;
    left_character_icon = 0;

    for (s32 i = 0; i < 8; i++)
    {
        character_markers[i].available = 0;
        character_markers[i].unavailable = 0;
        character_slots[i] = 0;
    }

    show_party = 0;
}

SkillCoordinateSelector::~SkillCoordinateSelector()
{
}

/** @brief Called once the position reaches the target; the base version does nothing. */
void LibMovementState::on_arrived()
{
}

s32 SkillHpMpGauge::get_default_list_kind()
{
    return 14;
}

void SkillHpMpGauge::set_default_draw_bucket()
{
    draw_bucket = default_draw_bucket;
}

SkillOptionsWindow::~SkillOptionsWindow()
{
}

SkillSymbologyWindow::~SkillSymbologyWindow()
{
}

SkillList184268::SkillList184268()
{
    head = new (0) SkillListNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

SkillList184268::~SkillList184268()
{
    func_00364A70(this);

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

void func_003649E0(SkillList* list, void* value)
{
    SkillListNode* node = new (0) SkillListNode;

    if (node != 0)
    {
        SkillListNode* current;
        SkillListNode* next;
        node->value = value;
        node->next = 0;
        current = list->head;
        next = current->next;

        while (next != 0)
        {
            current = next;
            next = next->next;
        }

        current->next = node;
        list->count++;
    }
}

void func_00364A70(SkillList184268* record)
{
    SkillListNode* node = record->head->next;

    if (node == 0)
    {
        return;
    }

    while (node != 0)
    {
        SkillListNode* next = node->next;
        delete node;
        node = next;
    }

    record->head->next = 0;
    record->count = 0;
}

SkillPairList184258::~SkillPairList184258()
{
    func_00364B70(this);

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

void func_00364B70(SkillPairList184258* record)
{
    SkillPairListNode* node = record->head->next;

    if (node == 0)
    {
        return;
    }

    while (node != 0)
    {
        SkillPairListNode* next = node->next;
        delete node;
        node = next;
    }

    record->head->next = 0;
    record->count = 0;
}

void func_00364BF0(SkillPairList184258* list, SkillPairValue value)
{
    SkillPairListNode* node = new (0) SkillPairListNode;

    if (node != 0)
    {
        node->first = value.first;
        node->second = value.second;
        node->next = 0;
        SkillPairListNode* tail = list->head;
        SkillPairListNode* next = tail->next;

        while (next != 0)
        {
            tail = next;
            next = tail->next;
        }

        tail->next = node;
        list->count++;
    }
}

SkillPairList184258::SkillPairList184258()
{
    head = new (0) SkillPairListNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}
