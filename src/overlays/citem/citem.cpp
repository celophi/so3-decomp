#include "overlays/lib/character.h"
#include "overlays/lib/dma_callbacks_inlines.h"
#include "overlays/citem/citem.h"
#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/lib/ui_object.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/code_widgets.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/text_widget.h"
#include "overlays/lib/moving_widget.h"
#include "overlays/lib/item_allocation.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/lib/list_indicator_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "overlays/lib/marker_widget_inlines.h"
#include "overlays/1067-00/window_model.h"
#include "overlays/1067-00/resource_widgets.h"
#include "overlays/1067-00/item_use.h"
#include "overlays/1067-00/field_runtime.h"

#define MODEL_TURN_STEP 0.008726646f
#define MODEL_TURN_LIMIT 0.5235988f
#define ITEM_VALUABLE_FIRST_FLAG 1900

#define ITEM_STAT_WORD_XOR_KEY 0x7DE3F7E3
#define ITEM_STAT_HALFWORD_XOR_KEY 0x7E93

/** GIF tag FLG value for REGLIST mode: each loop holds one 64-bit value per listed register. */
#define GIF_TAG_REGLIST ((u64)1 << 58)

#define GIF_REGISTER_NOP 0xF
#define ITEM_GAUGE_RESERVED_QUADWORDS 26
#define ITEM_GAUGE_PRIM 0x24C
#define ITEM_GAUGE_SHADOW_COLOR 0x70101010
#define ITEM_GAUGE_EMPTY_COLOR 0x800838C0

enum ItemMessageKey
{
    ITEM_MSG_SEPARATOR = 0x7E4,
    ITEM_MSG_TITLE = 0x1B58,
    ITEM_MSG_CATEGORY_NAME_BASE = 0x1B62,
    ITEM_MSG_CATEGORY_HELP_BASE = 0x1B6C,
    ITEM_MSG_EQUIP_WEAPON_HELP = 0x1B76,
    ITEM_MSG_EQUIP_ARMOR_HELP = 0x1B77,
    ITEM_MSG_EQUIP_ACCESSORY_1_HELP = 0x1B78,
    ITEM_MSG_EQUIP_ACCESSORY_2_HELP = 0x1B79,
    ITEM_MSG_USE_HELP = 0x1B7A,

    /** One past the last key the help window accepts. */
    ITEM_MSG_HELP_END = 0x1B7B,

    ITEM_MSG_BACK_PROMPT = 0x1B7D,
    ITEM_MSG_SELECT_PROMPT = 0x1B7E,
    ITEM_MSG_SORT_PROMPT = 0x1B80,
    ITEM_MSG_FACTOR_HEADING = 0x1B8C,
    ITEM_MSG_CAPTION = 0x1B8E,
    ITEM_MSG_EMPTY = 0x1B8F,
    ITEM_MSG_HP_MP_SEPARATOR = 0x1B93,
    ITEM_MSG_ATK = 0x1B94,
    ITEM_MSG_DEF = 0x1B96,
    ITEM_MSG_INT = 0x1B98,
    ITEM_MSG_STAT_UP = 0x1B99,
    ITEM_MSG_STAT_DOWN = 0x1B9A,
    ITEM_MSG_STAT_SAME = 0x1B9B,
    ITEM_MSG_STAT_NONE = 0x1B9C,
    ITEM_MSG_DROP_DETAILS_PROMPT = 0x1B9D,
    ITEM_MSG_BACK_USE_PROMPT = 0x1B9E,
    ITEM_MSG_SWITCH_BACK_PROMPT = 0x1B9F,
    ITEM_MSG_DETAILS_BACK_PROMPT = 0x1BA0,
    ITEM_MSG_DROP_TITLE = 0x1BA1,
    ITEM_MSG_DROP_QUESTION = 0x1BA2,
    ITEM_MSG_YES = 0x1BA3,
    ITEM_MSG_NO = 0x1BA4,

    /** Key 50000 is "(None)", so a one-based item type ID can be added directly. */
    ITEM_MSG_ITEM_NAME_BASE = 50000,

    ITEM_MSG_ITEM_DESCRIPTION_BASE = 55000,
    ITEM_MSG_FIRST_FACTOR_NAME = 70001,
    ITEM_MSG_VALUABLE_NAME_BASE = 75001,
    ITEM_MSG_VALUABLE_DESCRIPTION_BASE = 76001
};

/** Category window rows. Rows 0 to 6 are also the item definitions' category values. */
enum ItemCategory
{
    ITEM_CATEGORY_WEAPONS = 0,
    ITEM_CATEGORY_ARMOR = 1,
    ITEM_CATEGORY_ACCESSORIES = 2,
    ITEM_CATEGORY_USABLE = 3,
    ITEM_CATEGORY_FOOD = 4,
    ITEM_CATEGORY_OTHER = 5,
    ITEM_CATEGORY_MATERIALS = 6,
    ITEM_CATEGORY_VALUABLES = 7,
    ITEM_CATEGORY_COMBAT = 8,
    ITEM_CATEGORY_NEW = 9
};

// Sized like the u8 column parameter it feeds.
#pragma enumsalwaysint off
/** Column count of a selection widget. */
enum SelectorColumns
{
    SELECTOR_SINGLE_COLUMN = 1
};
#pragma enumsalwaysint reset

/** Bits of ItemCreationCategoryDefinition::usage_flags. */
enum
{
    ITEM_USE_IN_MENU = 1,
    ITEM_USE_IN_BATTLE = 2
};

enum
{
    ITEM_COLOR_NORMAL = 0x808080,
    ITEM_COLOR_SELECTED = 0x288080,
    ITEM_COLOR_DISABLED = 0x505080,
    ITEM_COLOR_NEW_ITEM = 0x508050,
    ITEM_COLOR_HEADING = 0x805050
};

/** Partial loaded-resource header containing the block's byte count. */
struct ItemAlignedResource
{
    u8 unk00[0x40];
    s32 byte_count;
};

/** Packed allocation view with the four-bit equipped owner spanning bytes C and D. */
struct ItemAllocationOwnerView
{
    u8 unk00[12];
    u16 modification_number : 7;
    u16 equipped_owner : 4;
    u16 unk0d_high : 5;
    u16 checksum;
};

/** Partial 0xC4-byte character record with checksum-protected flags, HP and MP. */
typedef struct ItemCharacterStats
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
    float unk28;
    float scaled_max_fury;
    float scaled_fury;
    s32 encoded_base_attack;
    s32 encoded_effective_attack;
    s32 encoded_attack;
    s32 encoded_base_defense;
    s32 encoded_effective_defense;
    s32 encoded_defense;
    s32 encoded_base_agility;
    s32 encoded_effective_agility;
    s32 encoded_agility;
    s32 encoded_base_hit;
    s32 encoded_effective_hit;
    s32 encoded_hit;
    s32 encoded_base_intelligence;
    s32 encoded_effective_intelligence;
    s32 encoded_intelligence;
    u8 unk70[0x14];
    s32 level_checksum;
    u32 flags_experience_checksum;
    u32 hp_checksum;
    u32 mp_checksum;
    s32 attack_checksum;
    s32 defense_checksum;
    s32 agility_checksum;
    s32 hit_checksum;
    s32 knockback_power_checksum;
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

        return encoded_flags ^ ITEM_STAT_WORD_XOR_KEY;
    }
} ItemCharacterStats;

/** Checksum-protected 0x114-byte character equipment record. */
class ItemCharacterEquipment
{
    public:
        u8 unk00[0xE];
        s16 encoded_slot_limit;
        s16 encoded_equipment_ids[4];
        s16 encoded_sp;
        s16 encoded_cp;
        s32 unk1c;
        char character_name[24];
        u8 unk38[0xB8];
        u32 equipment_checksum;
        u8 unkf4[0x18];
        u32 checksum_salt;
        u32 unk110;

        /**
         * @brief Test the stored equipment checksum.
         * @return True when it agrees with the encoded IDs and the salt.
         */
        bool equipment_valid() const
        {
            return equipment_checksum ==
                   (checksum_salt ^ ((encoded_equipment_ids[1] + encoded_equipment_ids[2]) ^ (encoded_equipment_ids[3] + encoded_equipment_ids[0])));
        }

        /**
         * @brief Decode the item equipped in a slot.
         * @param index Equipment slot.
         * @return Item ID, or zero for an invalid checksum or slot.
         */
        s16 get_equipment_id(s32 index) const
        {
            if (!equipment_valid())
            {
                return 0;
            }

            if (index < 0)
            {
                return 0;
            }

            if (index > (encoded_slot_limit ^ ITEM_STAT_HALFWORD_XOR_KEY))
            {
                return 0;
            }

            return encoded_equipment_ids[index] ^ ITEM_STAT_HALFWORD_XOR_KEY;
        }

        /**
         * @brief Equip an item in a slot and update the equipment checksum, when the record and slot are valid.
         * @param index Equipment slot.
         * @param value Item ID.
         */
        void set_equipment_id(s32 index, s16 value)
        {
            if (equipment_valid() && index >= 0 && index <= (encoded_slot_limit ^ ITEM_STAT_HALFWORD_XOR_KEY))
            {
                encoded_equipment_ids[index] = value ^ ITEM_STAT_HALFWORD_XOR_KEY;
                equipment_checksum = checksum_salt ^ ((encoded_equipment_ids[1] + encoded_equipment_ids[2]) ^ (encoded_equipment_ids[3] + encoded_equipment_ids[0]));
            }
        }
};

/**
 * @brief Read a character record's checksum salt.
 * @param record Character stats.
 * @return Salt.
 */
static inline u32 character_checksum_salt(ItemCharacterStats* record)
{
    return record->checksum_salt;
}

/**
 * @brief Decode current HP, marking valid flags when its checksum fails.
 * @param record Character stats.
 * @return HP, or zero after corruption.
 */
static inline u32 character_hp(ItemCharacterStats* record)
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
            record->encoded_flags = ((flags ^ ITEM_STAT_WORD_XOR_KEY) | 1) ^ ITEM_STAT_WORD_XOR_KEY;
            s32 current_salt = record->encoded_experience;
            record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ current_salt) ^ record->checksum_salt;
        }

        return 0;
    }

    return encoded ^ ITEM_STAT_WORD_XOR_KEY;
}

/**
 * @brief Decode maximum HP, marking valid flags when its checksum fails.
 * @param record Character stats.
 * @return Maximum HP, or zero after corruption.
 */
static inline u32 character_max_hp(ItemCharacterStats* record)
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
            record->encoded_flags = ((flags ^ ITEM_STAT_WORD_XOR_KEY) | 1) ^ ITEM_STAT_WORD_XOR_KEY;
            s32 current_salt = record->encoded_experience;
            record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ current_salt) ^ record->checksum_salt;
        }

        return 0;
    }

    return salt ^ ITEM_STAT_WORD_XOR_KEY;
}

/**
 * @brief Decode current MP, marking valid flags when its checksum fails.
 * @param record Character stats.
 * @return MP, or zero after corruption.
 */
static inline u32 character_mp(ItemCharacterStats* record)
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
            record->encoded_flags = ((flags ^ ITEM_STAT_WORD_XOR_KEY) | 1) ^ ITEM_STAT_WORD_XOR_KEY;
            s32 current_salt = record->encoded_experience;
            record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ current_salt) ^ record->checksum_salt;
        }

        return 0;
    }

    return encoded ^ ITEM_STAT_WORD_XOR_KEY;
}

/**
 * @brief Decode maximum MP, marking valid flags when its checksum fails.
 * @param record Character stats.
 * @return Maximum MP, or zero after corruption.
 */
static inline u32 character_max_mp(ItemCharacterStats* record)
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
            record->encoded_flags = ((flags ^ ITEM_STAT_WORD_XOR_KEY) | 1) ^ ITEM_STAT_WORD_XOR_KEY;
            s32 current_salt = record->encoded_experience;
            record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ current_salt) ^ record->checksum_salt;
        }

        return 0;
    }

    return salt ^ ITEM_STAT_WORD_XOR_KEY;
}

/**
 * @brief Decode the protected flag word.
 * @param record Character stats.
 * @return Flags, or five when the check word is invalid.
 */
static inline u32 character_flags(ItemCharacterStats* record)
{
    u32 key = record->checksum_salt;
    u32 value = record->encoded_flags;
    s32 salt = record->encoded_experience;

    if (record->flags_experience_checksum != ((value + key) ^ salt ^ key))
    {
        return 5;
    }

    return value ^ ITEM_STAT_WORD_XOR_KEY;
}

/**
 * @brief Read one runtime flag as a full-word truth value.
 * @param values Runtime values.
 * @param bit Nonnegative flag index.
 * @return One when set, or zero when clear or beyond the flags.
 */
static inline s32 runtime_flag_set(const FieldRuntimeValues* values, s32 bit)
{
    if (bit >= 3072)
    {
        return false;
    }

    return (values->flags[bit / 8] & (1 << (bit % 8))) != 0;
}

/** Partial display settings used to frame the details model. */
struct ItemDisplaySettings
{
    u8 unk00[0x18C];
    u8 widescreen;
};

/** Partial Field menu manager (vtable D_15B020) holding the active menu State. */
struct ItemMenuCallbacks
{
    u8 unk00[0x14];
    FieldMenuController* state;
};

/** Partial runtime state; unk9a is set when the type list takes focus. */
struct ItemMenuRuntime
{
    u8 unk00[0x9A];
    u8 unk9a;
};

/** Partial resident menu reference. */
struct ItemMenuRef
{
    u8 unk00[4];
    ItemCharacterStats* characters;
    u8 unk08[4];
    ItemMenuRuntime* runtime;
    ItemMenuCallbacks* callbacks;
    u8 unk14[8];
    void* field_camera;
    FieldBufferSlots* resources;
};

/** GIF tag whose register list names ten registers, four bits each. */
struct ItemGaugeBarTag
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
struct ItemGaugeBarVertex
{
    u32 rgba;
    u32 q;
    u64 position;
};

/** Packed GIF tag, PRIM and four coloured vertices drawing a gauge's filled part, padded to whole quadwords. */
struct ItemGaugeBarPacket
{
    ItemGaugeBarTag tag;
    u64 prim;
    ItemGaugeBarVertex vertices[4];
    u64 padding;
};

/** One gauge's drawing data: the shadow, edge and empty strips, then the filled part. */
struct ItemGaugePacket
{
    ResidentRectanglePacket strips[3];
    ItemGaugeBarPacket bar;
};

extern ResidentObject1B64F8* g_game_state;
extern ItemMenuRef* g_menu_runtime;
extern u16 g_item_valuable_models[];
extern LibVector4 g_default_bounding_sphere;
extern u64 D_004ED330[];
extern LibWidgetColors4C5590 g_item_drop_title_colors;
extern const char g_item_empty_name[];
extern LibCameraContext* g_display;
extern u32 D_354C00[];
extern u32 D_354C10[][4];

void func_4D00B0(void* object);

/**
 * @brief Show a help line when the help window exists.
 * @param window Help window, or null.
 * @param key Help line message key.
 */
static inline void set_item_window_message(ItemHelpWindow* window, s16 key)
{
    if (window != 0)
    {
        window->show_help(key);
    }
}

/**
 * @brief Allocate and construct the native panel widget.
 * @return The panel storage, or null.
 */
static inline LibPanel* allocate_panel(void)
{
    return new (0) LibPanel;
}

/**
 * @brief Allocate the native text widget with an empty rectangle.
 * @return The text-widget storage, or null.
 */
static inline LibTextWidget* allocate_text_widget(void)
{
    return new (0) LibTextWidget;
}

/**
 * @brief Set the text mode and mark the widget for update.
 * @param widget Text widget.
 * @param mode Text mode.
 */
static inline void set_text_mode(LibTextWidget* widget, u32 mode)
{
    widget->set_horizontal_align(mode);
}

/**
 * @brief Set the packed text color and mark the widget for update.
 * @param widget Text widget.
 * @param color Packed color.
 */
static inline void set_text_color(LibTextWidget* widget, u32 color)
{
    widget->set_tint(color);
}

/**
 * @brief Apply the window's text scale to one prompt.
 * @param window Control help window.
 * @param index Prompt index.
 */
static inline void scale_prompt(ItemControlHelpWindow* window, u32 index)
{
    LibTextWidget* prompt = window->prompts[index];
    float scale = window->scale;
    prompt->draw_scale_y = scale;
    prompt->draw_scale = scale;
    prompt->needs_redraw = 1;
}

/**
 * @brief Return the 128-byte-aligned resource header.
 * @param buffer Completed resource buffer.
 * @return Aligned resource header.
 */
static inline ItemAlignedResource* aligned_resource(void* buffer)
{
    return reinterpret_cast<ItemAlignedResource*>((reinterpret_cast<u32>(buffer) + 0x7F) & ~0x7F);
}

/**
 * @brief Delete an owned party selection and clear its pointer.
 * @param selection Owned selection.
 */
static inline void release_record_selection(FieldRecordSelection*& selection)
{
    if (selection != 0)
    {
        delete selection;
        selection = 0;
    }
}

/**
 * @brief Allocate and populate a missing party selection.
 * @param controller Controller that owns the selection.
 * @return One after successful population, or zero if already present or initialization fails.
 */
static inline u8 create_record_selection(ItemController* controller)
{
    FieldRecordSelection* selection;

    if (controller->party != 0)
    {
        return 0;
    }

    selection = new (0) FieldRecordSelection;
    controller->party = selection;

    if (controller->party == 0)
    {
        return 0;
    }

    if ((u8)select_nonzero_entries(controller->party) == 0)
    {
        return 0;
    }

    return 1;
}

/**
 * @brief Allocate a coordinate node with its scalar values initially clear.
 * @return Allocated node, or null.
 */
static inline ItemCoordinateNode* allocate_coordinate_node(void)
{
    ItemCoordinateNode* node = new (0) ItemCoordinateNode;
    return node;
}

/**
 * @brief Store display bounds and mark them changed.
 * @param display Display to update.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param width Display width.
 * @param height Display height.
 */
static inline void set_text_bounds(LibTextWidget* display, float x, float y, float width, float height)
{
    display->rect.x = x;
    display->rect.y = y;
    display->rect.width = width;
    display->rect.height = height;
    display->needs_redraw = 1;
}

/**
 * @brief Find an item type's category record.
 * @param value One-based item type, narrowed to a halfword.
 * @return Category record, or null outside one through ITEM_TYPE_COUNT.
 */
static inline ItemCreationCategoryRecord* item_category_record(s32 value)
{
    ResidentObject1B64F8* base = g_game_state;
    u16 index = value;
    bool valid = false;

    if (index > 0 && index <= ITEM_TYPE_COUNT)
    {
        valid = true;
    }

    if (valid)
    {
        return &base->item_types[index - 1];
    }

    return 0;
}

/**
 * @brief Collect an item type's unequipped allocations.
 * @param category Category record, or null.
 * @param records Receives the allocation records.
 * @param identifier Receives the one-based catalog identifier, or zero.
 * @return Number of records collected.
 */
static inline s32 item_category_allocations(ItemCreationCategoryRecord* category, ItemCreationAllocationRecord** records, u16& identifier)
{
    identifier = 0;
    s32 count = 0;

    if (category != 0)
    {
        u16 id = category->catalog_index + 1;
        identifier = id;
        count = lib_collect_unequipped_allocations(g_game_state, records, id);
    }

    return count;
}

/**
 * @brief Test an allocation record's checksum against its six packed halfwords.
 * @param record Allocation record to validate.
 * @return True when the stored checksum differs.
 */
static inline bool item_allocation_invalid(ItemCreationAllocationRecord* record)
{
    return record->checksum != (u16)((0x83CF << record->checksum_shift) ^
        ((((const u16*)record)[4] + (((const u16*)record)[0] + ((const u16*)record)[2])) ^
         (((const u16*)record)[1] + (((const u16*)record)[3] + ((const u16*)record)[5]))));
}

/**
 * @brief Read the catalog definition index from a valid allocation.
 * @param record Allocation record to read.
 * @return Definition index, or zero when the checksum differs.
 */
static inline u16 item_allocation_value(ItemCreationAllocationRecord* record)
{
    if (item_allocation_invalid(record))
    {
        return 0;
    }

    return record->definition_factors.bits.definition_index;
}

/**
 * @brief Set a resource display's brightness on all three colour channels.
 * @param object Resource display.
 * @param value Brightness.
 */
static inline void set_display_brightness(ItemCreationOptionResourceDisplay* object, float value)
{
    object->animation.red = value;
    object->animation.green = value;
    object->animation.blue = value;
    object->needs_redraw = 1;
}

/**
 * @brief Decode a character's checksum-protected attack.
 * @param character Character stats.
 * @return Attack, or zero for an invalid checksum.
 */
static inline s32 character_attack(const ItemCharacterStats& character)
{
    if (character.attack_checksum != (character.checksum_salt ^ (character.encoded_attack ^ (character.encoded_base_attack + character.encoded_effective_attack))))
    {
        return 0;
    }

    return character.encoded_attack ^ ITEM_STAT_WORD_XOR_KEY;
}

/**
 * @brief Decode a character's checksum-protected defense.
 * @param character Character stats.
 * @return Defense, or zero for an invalid checksum.
 */
static inline s32 character_defense(const ItemCharacterStats& character)
{
    if (character.defense_checksum != (character.checksum_salt ^ (character.encoded_defense ^ (character.encoded_base_defense + character.encoded_effective_defense))))
    {
        return 0;
    }

    return character.encoded_defense ^ ITEM_STAT_WORD_XOR_KEY;
}

/**
 * @brief Decode a character's intelligence, which shares the HIT checksum.
 * @param character Character stats.
 * @return Intelligence, or zero for an invalid checksum.
 */
static inline s32 character_intelligence(const ItemCharacterStats& character)
{
    if (character.hit_checksum != (character.checksum_salt ^ (character.encoded_hit ^ (character.encoded_base_hit + character.encoded_effective_hit))))
    {
        return 0;
    }

    return character.encoded_intelligence ^ ITEM_STAT_WORD_XOR_KEY;
}

/**
 * @brief Set a widget's rectangle and mark it for update.
 * @param object Widget to place.
 * @param x Left edge.
 * @param y Top edge.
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
 * @brief Append a selectable position to a coordinate selector.
 * @param selector Coordinate selector.
 * @param x Horizontal coordinate.
 * @param y Vertical coordinate.
 */
static inline void append_selector_position(ItemCoordinateSelector* selector, float x, float y)
{
    selector->positions.append(ItemCoordinate(x, y));
}

/**
 * @brief Set a numeric widget's value and mark it for update.
 * @param widget Numeric widget.
 * @param value Value to show.
 */
static inline void set_numeric_value(LibNumberWidget* widget, s32 value)
{
    widget->numeric_value = value;
    widget->needs_redraw = 1;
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
 * @brief Set a selector's brightness and mark it for update.
 * @param selector Selector, or null.
 * @param brightness 128 for full brightness, 64 when dimmed.
 */
static inline void set_selector_brightness(FieldSelectionWidget* selector, float brightness)
{
    if (selector != 0)
    {
        selector->LibMovementState::alpha = brightness;
        selector->needs_redraw = 1;
    }
}

/**
 * @brief Test whether a selector is idle, so it ignores movement.
 * @param selector Coordinate selector to inspect.
 * @return One when its control byte is zero, otherwise zero.
 */
static inline s32 selector_is_idle(ItemCoordinateSelector* selector)
{
    return ((u32)selector->LibMovementState::arrived > 0) ^ 1;
}

/**
 * @brief Read the catalog entry's unsellable flag.
 * @param definition Catalog entry.
 * @return Flag as a byte.
 */
static inline u8 item_definition_unsellable(const ItemCreationCategoryDefinition* definition)
{
    return definition->unsellable;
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
 * @brief Return the window with the input focus.
 * @return Focus window.
 */
void* FieldMenuController::get_focus_window()
{
    return focus;
}

/** @brief Send grid direction two and recolor Yes and No for the new cursor. */
void ItemDropConfirmWindow::on_right_repeat()
{
    if (!is_input_locked())
    {
        if (grid->process_direction(2) != 1)
        {
            if (grid->selected != 0)
            {
                yes_text->set_tint(ITEM_COLOR_NORMAL);
                no_text->set_tint(ITEM_COLOR_SELECTED);
            }
            else
            {
                yes_text->set_tint(ITEM_COLOR_SELECTED);
                no_text->set_tint(ITEM_COLOR_NORMAL);
            }
        }
    }
}

/** @brief Send grid direction three and recolor Yes and No for the new cursor. */
void ItemDropConfirmWindow::on_left_repeat()
{
    if (!is_input_locked())
    {
        if (grid->process_direction(3) != 1)
        {
            if (grid->selected != 0)
            {
                yes_text->set_tint(ITEM_COLOR_NORMAL);
                no_text->set_tint(ITEM_COLOR_SELECTED);
            }
            else
            {
                yes_text->set_tint(ITEM_COLOR_SELECTED);
                no_text->set_tint(ITEM_COLOR_NORMAL);
            }
        }
    }
}

/**
 * @brief Give a window the input focus.
 * @param value Window that receives the button hooks.
 */
void FieldMenuController::set_focus_window(void* value)
{
    focus = value;
}

/**
 * @brief Update gauge visibility and rebuild changed packets.
 * @param first Update enabled.
 * @param second Mark the packet changed.
 * @param third Allow drawing.
 */
void ItemHpMpGauge::update_and_draw(bool first, bool second, bool third)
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
        ItemHpMpGaugeDrawer::draw_depth = 0xFFFFFE - (ItemHpMpGaugeDrawer::parent_container->unka0 << 4);
        draw_packet(0, ItemHpMpGaugeDrawer::draw_depth, 128.0f);
    }

    packet_built = 1;
}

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
s32 ItemHpMpGauge::initialize(s32 code, s32 first, void* source, float x, float y, float z)
{
    type_id = 0x6006;
    LibPositionTransform::translation.x = 0.0f;
    LibPositionTransform::translation.y = 0.0f;
    LibPositionTransform::translation.z = 0.0f;
    LibPositionTransform::translation.w = 1.0f;
    set_codes_and_z(code, first, z, reinterpret_cast<u32>(source), 0);
    unkb4 = 0;
    unkb8 = 0;
    return 1;
}

/**
 * @brief Complete DMA notification processing.
 * @param value Unused notification value.
 */
void ItemHpMpGauge::on_packet_complete(u32 value)
{
    func_4D00B0(this);
}

/** @brief Submit the drawing packet for DMA notification. */
void ItemHpMpGauge::render()
{
    dma_pending = 1;

    if (gs_packet != 0)
    {
        resident_packet_submit(gs_packet, static_cast<LibDmaCallbacks*>(this));
    }
}

/** @brief Release the drawing packet and base. */
inline ItemHpMpGaugeDrawer::~ItemHpMpGaugeDrawer()
{
}

/** @brief Release the drawing and transform bases. */
ItemHpMpGauge::~ItemHpMpGauge()
{
}

/**
 * @brief Build an XYZ2 register value.
 * @param x Horizontal GS coordinate.
 * @param y Vertical GS coordinate.
 * @param z Depth.
 * @return Packed XYZ2 value.
 */
static inline u64 item_gs_xyz(s32 x, u64 y, s32 z)
{
    return (u64)x | (y << 16) | ((u64)z << 32);
}

/** @brief Build the paired HP and MP gauge drawing packet. */
void ItemHpMpGaugeDrawer::build_packet()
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

            ItemGaugePacket* data = reinterpret_cast<ItemGaugePacket*>(resident_packet_reserve(packet, ITEM_GAUGE_RESERVED_QUADWORDS));
            ResidentRectanglePacket* strip = &data->strips[0];

            strip->tag.tag = GIF_TAG_NREG(6) | GIF_TAG_REGLIST | 1;
            strip->tag.registers = 0;
            strip->tag.fields.register0 = GIF_REGISTER_PRIM;
            strip->tag.fields.register1 = GIF_REGISTER_RGBAQ;
            strip->tag.fields.register2 = GIF_REGISTER_XYZ2;
            strip->tag.fields.register3 = GIF_REGISTER_XYZ2;
            strip->tag.fields.register4 = GIF_REGISTER_XYZ2;
            strip->tag.fields.register5 = GIF_REGISTER_XYZ2;
            strip->prim = ITEM_GAUGE_PRIM;
            strip->rgba = ITEM_GAUGE_SHADOW_COLOR;

            // TODO: Giving each corner its own 64-bit y is a guess; it's the only way I found to match.
            u64 top_left_y = top;
            u64 top_right_y = top;

            strip->vertices[0] = item_gs_xyz(x0, top_left_y, depth);
            strip->vertices[1] = item_gs_xyz(x1, top_right_y, depth);

            u64 bottom_left_y = bottom;
            u64 bottom_right_y = bottom;

            strip->vertices[2] = item_gs_xyz(x2, bottom_left_y, depth);
            strip->vertices[3] = item_gs_xyz((s32)(offset_x + (left - 6 + width) * scale_x), bottom_right_y, depth);

            strip = &data->strips[1];
            strip->tag.tag = GIF_TAG_NREG(6) | GIF_TAG_REGLIST | 1;
            strip->tag.registers = 0;
            strip->tag.fields.register0 = GIF_REGISTER_PRIM;
            strip->tag.fields.register1 = GIF_REGISTER_RGBAQ;
            strip->tag.fields.register2 = GIF_REGISTER_XYZ2;
            strip->tag.fields.register3 = GIF_REGISTER_XYZ2;
            strip->tag.fields.register4 = GIF_REGISTER_XYZ2;
            strip->tag.fields.register5 = GIF_REGISTER_XYZ2;
            strip->prim = ITEM_GAUGE_PRIM;
            strip->rgba = D_354C00[row];
            strip->vertices[0] = item_gs_xyz(x0, top_left_y, depth);
            strip->vertices[1] = item_gs_xyz(x1, top_right_y, depth);
            strip->vertices[2] = item_gs_xyz((s32)(offset_x + (left - 7) * scale_x), bottom_left_y, depth);
            strip->vertices[3] = item_gs_xyz((s32)(offset_x + (left - 7 + width) * scale_x), bottom_right_y, depth);

            strip = &data->strips[2];
            strip->tag.tag = GIF_TAG_NREG(6) | GIF_TAG_REGLIST | 1;
            strip->tag.registers = 0;
            strip->tag.fields.register0 = GIF_REGISTER_PRIM;
            strip->tag.fields.register1 = GIF_REGISTER_RGBAQ;
            strip->tag.fields.register2 = GIF_REGISTER_XYZ2;
            strip->tag.fields.register3 = GIF_REGISTER_XYZ2;
            strip->tag.fields.register4 = GIF_REGISTER_XYZ2;
            strip->tag.fields.register5 = GIF_REGISTER_XYZ2;
            strip->prim = ITEM_GAUGE_PRIM;
            strip->rgba = ITEM_GAUGE_EMPTY_COLOR;
            strip->vertices[0] = item_gs_xyz(x0, top_left_y, depth);
            strip->vertices[1] = item_gs_xyz(x1, top_right_y, depth);
            strip->vertices[2] = item_gs_xyz(x2, bottom_left_y, depth);
            strip->vertices[3] = item_gs_xyz((s32)(offset_x + (left - 6 + width) * scale_x), bottom_right_y, depth);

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

            ItemCharacterStats* record;
            ItemCharacterStats* entry = characters;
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

            data->bar.prim = ITEM_GAUGE_PRIM;
            data->bar.vertices[0].rgba = D_354C10[row][0];
            data->bar.vertices[0].position = item_gs_xyz(x0, top_left_y, depth);
            data->bar.vertices[1].rgba = D_354C10[row][1];
            data->bar.vertices[1].position = item_gs_xyz(x0 + filled, top_left_y, depth);
            data->bar.vertices[2].rgba = D_354C10[row][2];
            data->bar.vertices[2].position = item_gs_xyz(x2, bottom_left_y, depth);
            data->bar.vertices[3].rgba = D_354C10[row][3];
            data->bar.vertices[3].position = item_gs_xyz(x2 + filled, bottom_left_y, depth);
            data->bar.padding = 0;
            resident_packet_align_cursor(packet, reinterpret_cast<u8*>(data + 1));
        }
    }
}

/**
 * @brief Rebuild the drawing packet.
 * @param first Unused draw flag.
 * @param depth Unused drawing depth.
 * @param value Unused drawing value.
 */
void ItemHpMpGaugeDrawer::draw_packet(u32 first, u32 depth, float value)
{
    ResidentPacket* packet = gs_packet;

    if (packet != 0)
    {
        packet->unk08 = packet->unk00 + 64;
        packet->unk0c = packet->unk08;
        packet->unk15 = 0;
        resident_packet_set_alpha_2(packet, D_004ED330[0]);
        build_packet();
    }
}

/**
 * @brief Return the loaded resource slot.
 * @return Resource slot.
 */
u32 ItemController::get_resource_slot()
{
    return resource_slot;
}

/**
 * @brief Create the panel and the three prompts.
 * @param associated Resource source word.
 * @return One.
 */
s32 ItemControlHelpWindow::create_widgets(u32 associated)
{
    LibPanel* panel;
    this->width = 192.0f;
    this->height = 104.0f;
    FieldMenuWindow::create_placed_container(associated, 0, 9, 0x578, 16.0f, 360.0f, 0.0f);
    panel = allocate_panel();
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, this->width, this->height, 88.0f);
    lib_container_attach_widget(this->window_container, panel);
    this->prompts[0] = allocate_text_widget();
    this->prompts[1] = allocate_text_widget();
    this->prompts[2] = allocate_text_widget();
    this->scale = 0.85f;
    this->unkc0 = 14.0f;
    this->row_spacing = 28.0f;
    this->text_x = 16.0f;
    this->text_y = this->height / 3.0f - this->row_spacing / 2.0f;
    this->unkd0 = 3.0f;
    this->prompts[0]->init_resource_rectangle(this->text_x, this->text_y, 0.0f, 0.0f, associated, ITEM_MSG_SORT_PROMPT, 0);
    this->prompts[1]->init_resource_rectangle(this->text_x, this->text_y + this->row_spacing, 0.0f, 0.0f, associated, ITEM_MSG_BACK_PROMPT, 0);
    this->prompts[2]->init_resource_rectangle(80.0f + this->text_x, this->text_y + this->row_spacing, 0.0f, 0.0f, associated, ITEM_MSG_SELECT_PROMPT, 0);
    scale_prompt(this, 0);
    scale_prompt(this, 1);
    scale_prompt(this, 2);
    lib_container_attach_widget(this->window_container, this->prompts[0]);
    lib_container_attach_widget(this->window_container, this->prompts[1]);
    lib_container_attach_widget(this->window_container, this->prompts[2]);
    this->prompts[0]->visible = 0;
    return 1;
}

/** @brief Pulse the comparison colors and compare each member's ATK, DEF and INT with the item equipped. */
void ItemEquipWindow::update()
{
    ItemController* owner = static_cast<ItemController*>(g_menu_runtime->callbacks->state);

    pulse_level += pulse_step;

    if (pulse_level > 18)
    {
        pulse_step = -1;
    }

    if (pulse_level < 0)
    {
        pulse_step = 1;
    }

    for (s32 row = 0; row < 8; row++)
    {
        s16 index = row;
        s8 slot = party->slots[index];

        if (slot <= 0)
        {
            continue;
        }

        portraits[row]->visible = 1;
        stat_results[row][0]->visible = 1;
        stat_results[row][1]->visible = 1;
        stat_results[row][2]->visible = 1;
        ItemCreationAllocationRecord* allocation = owner->selected_allocation;

        if (allocation == 0)
        {
            set_display_brightness(portraits[row], 50.0f);
            lib_text_set_resource(stat_results[row][0], owner->get_resource_slot(), ITEM_MSG_STAT_NONE, 0);
            lib_text_set_resource(stat_results[row][1], owner->get_resource_slot(), ITEM_MSG_STAT_NONE, 0);
            lib_text_set_resource(stat_results[row][2], owner->get_resource_slot(), ITEM_MSG_STAT_NONE, 0);
            continue;
        }

        u16 equipment_mask = D_001B64F0[item_allocation_value(allocation)].equipment_mask;

        if (equipment_mask & (1 << (slot - 1)))
        {
            set_display_brightness(portraits[row], 128.0f);
        }
        else
        {
            set_display_brightness(portraits[row], 50.0f);
            lib_text_set_resource(stat_results[row][0], owner->get_resource_slot(), ITEM_MSG_STAT_NONE, 0);
            lib_text_set_resource(stat_results[row][1], owner->get_resource_slot(), ITEM_MSG_STAT_NONE, 0);
            lib_text_set_resource(stat_results[row][2], owner->get_resource_slot(), ITEM_MSG_STAT_NONE, 0);
            continue;
        }

        ItemCharacterStats* character = &reinterpret_cast<ItemCharacterStats*>(party->records)[index];
        ItemCharacterEquipment* equipment = &static_cast<ItemCharacterEquipment*>(party->equipment)[index];
        ItemCharacterStats character_copy = *character;
        ItemCharacterEquipment equipment_copy = *equipment;

        switch (static_cast<u8>(D_001B64F0[item_allocation_value(allocation)].category))
        {
        case ITEM_CATEGORY_WEAPONS:
            equipment_copy.set_equipment_id(0, lib_allocation_get_identifier(allocation));
            break;
        case ITEM_CATEGORY_ARMOR:
            equipment_copy.set_equipment_id(1, lib_allocation_get_identifier(allocation));
            break;
        case ITEM_CATEGORY_ACCESSORIES:
            equipment_copy.set_equipment_id(accessory_slot, lib_allocation_get_identifier(allocation));
            break;
        }

        lib_character_recalculate_stats(reinterpret_cast<LibCharacterRecord*>(&character_copy),
                                        reinterpret_cast<LibCharacterEquipment*>(&equipment_copy), 0, -1);

        if (character_attack(character_copy) > character_attack(*character))
        {
            lib_text_set_resource(stat_results[row][0], owner->get_resource_slot(), ITEM_MSG_STAT_UP, 0);
            stat_results[row][0]->set_tint(static_cast<u64>(static_cast<u8>(static_cast<s32>(40.0f + 2.2222223f * pulse_level))) |
                                          (static_cast<u64>(static_cast<u8>(static_cast<s32>(80.0f + 2.6666667f * pulse_level))) << 8) |
                                          (static_cast<u64>(static_cast<u8>(static_cast<s32>(40.0f + 2.2222223f * pulse_level))) << 16));
        }
        else if (character_attack(character_copy) == character_attack(*character))
        {
            lib_text_set_resource(stat_results[row][0], owner->get_resource_slot(), ITEM_MSG_STAT_SAME, 0);
        }
        else
        {
            lib_text_set_resource(stat_results[row][0], owner->get_resource_slot(), ITEM_MSG_STAT_DOWN, 0);
            stat_results[row][0]->set_tint(static_cast<u64>(static_cast<u8>(static_cast<s32>(80.0f + 2.6666667f * pulse_level))) |
                                          (static_cast<u64>(static_cast<u8>(static_cast<s32>(40.0f + 2.2222223f * pulse_level))) << 8) |
                                          (static_cast<u64>(static_cast<u8>(static_cast<s32>(40.0f + 2.2222223f * pulse_level))) << 16));
        }

        if (character_defense(character_copy) > character_defense(*character))
        {
            lib_text_set_resource(stat_results[row][1], owner->get_resource_slot(), ITEM_MSG_STAT_UP, 0);
            stat_results[row][1]->set_tint(static_cast<u64>(static_cast<u8>(static_cast<s32>(40.0f + 2.2222223f * pulse_level))) |
                                          (static_cast<u64>(static_cast<u8>(static_cast<s32>(80.0f + 2.6666667f * pulse_level))) << 8) |
                                          (static_cast<u64>(static_cast<u8>(static_cast<s32>(40.0f + 2.2222223f * pulse_level))) << 16));
        }
        else if (character_defense(character_copy) == character_defense(*character))
        {
            lib_text_set_resource(stat_results[row][1], owner->get_resource_slot(), ITEM_MSG_STAT_SAME, 0);
        }
        else
        {
            lib_text_set_resource(stat_results[row][1], owner->get_resource_slot(), ITEM_MSG_STAT_DOWN, 0);
            stat_results[row][1]->set_tint(static_cast<u64>(static_cast<u8>(static_cast<s32>(80.0f + 2.6666667f * pulse_level))) |
                                          (static_cast<u64>(static_cast<u8>(static_cast<s32>(40.0f + 2.2222223f * pulse_level))) << 8) |
                                          (static_cast<u64>(static_cast<u8>(static_cast<s32>(40.0f + 2.2222223f * pulse_level))) << 16));
        }

        if (character_intelligence(character_copy) > character_intelligence(*character))
        {
            lib_text_set_resource(stat_results[row][2], owner->get_resource_slot(), ITEM_MSG_STAT_UP, 0);
            stat_results[row][2]->set_tint(static_cast<u64>(static_cast<u8>(static_cast<s32>(40.0f + 2.2222223f * pulse_level))) |
                                          (static_cast<u64>(static_cast<u8>(static_cast<s32>(80.0f + 2.6666667f * pulse_level))) << 8) |
                                          (static_cast<u64>(static_cast<u8>(static_cast<s32>(40.0f + 2.2222223f * pulse_level))) << 16));
        }
        else if (character_intelligence(character_copy) == character_intelligence(*character))
        {
            lib_text_set_resource(stat_results[row][2], owner->get_resource_slot(), ITEM_MSG_STAT_SAME, 0);
        }
        else
        {
            lib_text_set_resource(stat_results[row][2], owner->get_resource_slot(), ITEM_MSG_STAT_DOWN, 0);
            stat_results[row][2]->set_tint(static_cast<u64>(static_cast<u8>(static_cast<s32>(80.0f + 2.6666667f * pulse_level))) |
                                          (static_cast<u64>(static_cast<u8>(static_cast<s32>(40.0f + 2.2222223f * pulse_level))) << 8) |
                                          (static_cast<u64>(static_cast<u8>(static_cast<s32>(40.0f + 2.2222223f * pulse_level))) << 16));
        }
    }
}

/**
 * @brief Switch between the two accessory slots for an accessory.
 * @return One when the selected item is an accessory, otherwise zero.
 */
s32 ItemEquipWindow::on_l1()
{
    ItemController* controller = static_cast<ItemController*>(g_menu_runtime->callbacks->state);
    ItemCreationAllocationRecord* allocation = controller->selected_allocation;

    if (allocation != 0)
    {
        u16 identifier = allocation->definition_index();

        if ((u8)D_001B64F0[identifier].category == ITEM_CATEGORY_ACCESSORIES)
        {
            accessory_slot = accessory_slot == 2 ? 3 : 2;

            if (accessory_slot == 2)
            {
                set_item_window_message(controller->help_window, ITEM_MSG_EQUIP_ACCESSORY_1_HELP);
            }

            if (accessory_slot == 3)
            {
                set_item_window_message(controller->help_window, ITEM_MSG_EQUIP_ACCESSORY_2_HELP);
            }

            return 1;
        }
    }

    return 0;
}

/**
 * @brief Same as func_slotc0.
 * @return Its result.
 */
s32 ItemEquipWindow::on_r1()
{
    return on_l1();
}

/** @brief Move the selector back one member, wrapping to the eighth. */
void ItemEquipWindow::on_left_repeat()
{
    ItemCoordinateSelector* selector = this->selector;
    s32 index;

    if (selector_is_idle(selector) != 0)
    {
        return;
    }

    index = selector->selected - 1;

    if (index < 0)
    {
        index = 7;
    }

    select_coordinate_node(reinterpret_cast<FieldCoordinateSelection*>(selector), index, 0);
}

/** @brief Move the selector forward one member, wrapping after the eighth. */
void ItemEquipWindow::on_right_repeat()
{
    ItemCoordinateSelector* selector = this->selector;
    s32 index;

    if (selector_is_idle(selector) != 0)
    {
        return;
    }

    index = selector->selected + 1;

    if (index >= 8)
    {
        index = 0;
    }

    select_coordinate_node(reinterpret_cast<FieldCoordinateSelection*>(selector), index, 0);
}

/** @brief Move the selector from the front row to the back row. */
void ItemEquipWindow::on_down_repeat()
{
    ItemCoordinateSelector* selector = this->selector;
    s32 index;

    if (selector_is_idle(selector) != 0)
    {
        return;
    }

    switch (selector->selected)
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

    select_coordinate_node(reinterpret_cast<FieldCoordinateSelection*>(selector), index, 0);
}

/** @brief Move the selector from the back row to the front row. */
void ItemEquipWindow::on_up_repeat()
{
    ItemCoordinateSelector* selector = this->selector;
    s32 index;

    if (selector_is_idle(selector) != 0)
    {
        return;
    }

    switch (selector->selected)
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

    select_coordinate_node(reinterpret_cast<FieldCoordinateSelection*>(selector), index, 0);
}

/**
 * @brief Close the window and return to the instance list, or to the type list when none remain.
 * @return Two.
 */
u8 ItemEquipWindow::on_cancel()
{
    ItemCreationAllocationRecord* records[100];
    ItemController* controller = static_cast<ItemController*>(g_menu_runtime->callbacks->state);

    if (lib_collect_unequipped_allocations(g_game_state, records, controller->selected_item_type) == 0)
    {
        controller->remove_child(this);
        controller->remove_child(this->get_parent_window());
        FieldMenuWindow* associated = (FieldMenuWindow*)this->get_parent_window();
        ItemTypeListWindow* list = static_cast<ItemTypeListWindow*>(associated->get_parent_window());
        list->rebuild_list(0, -1);
        list->set_list_visible(1, 1);
        g_menu_runtime->callbacks->state->set_focus_window(list);
    }
    else
    {
        controller->remove_child(this);
        ItemInstanceListWindow* associated = static_cast<ItemInstanceListWindow*>(this->get_parent_window());
        associated->detail_container->visible = 1;
        controller->set_focus_window(associated);
    }

    return 2;
}

/**
 * @brief Equip the selected item on the selected member and recalculate their statistics.
 * @return Three when nobody is selected or the item can't be equipped, otherwise zero.
 */
u8 ItemEquipWindow::on_confirm()
{
    ItemController* owner = static_cast<ItemController*>(g_menu_runtime->callbacks->state);
    s8 slot;
    ItemCharacterStats* character;
    ItemCharacterEquipment* equipment;
    ItemCreationAllocationRecord* allocation = owner->selected_allocation;
    FieldRecordSelection* party = this->party;
    s16 index = selector->selected;
    slot = party->slots[index];

    if (allocation != 0 && slot > 0)
    {
        character = &reinterpret_cast<ItemCharacterStats*>(party->records)[index];
        equipment = &static_cast<ItemCharacterEquipment*>(party->equipment)[index];

        if (allocation == 0)
        {
            return 3;
        }

        u8 equipped_owner = reinterpret_cast<ItemAllocationOwnerView*>(allocation)->equipped_owner;

        if (equipped_owner > 0)
        {
            return 3;
        }

        u16 equipment_mask = D_001B64F0[allocation->definition_index()].equipment_mask;

        if ((equipment_mask & (1 << (slot - 1))) == 0)
        {
            return 3;
        }

        switch (static_cast<u8>(D_001B64F0[allocation->definition_index()].category))
        {
        case ITEM_CATEGORY_WEAPONS:
            lib_allocation_set_equipped_owner(g_game_state, equipment->get_equipment_id(0), 0);
            lib_allocation_set_equipped_owner(g_game_state, lib_allocation_get_identifier(allocation), slot);
            equipment->set_equipment_id(0, lib_allocation_get_identifier(allocation));
            break;
        case ITEM_CATEGORY_ARMOR:
            lib_allocation_set_equipped_owner(g_game_state, equipment->get_equipment_id(1), 0);
            lib_allocation_set_equipped_owner(g_game_state, lib_allocation_get_identifier(allocation), slot);
            equipment->set_equipment_id(1, lib_allocation_get_identifier(allocation));
            break;
        case ITEM_CATEGORY_ACCESSORIES:
            lib_allocation_set_equipped_owner(g_game_state, equipment->get_equipment_id(accessory_slot), 0);
            lib_allocation_set_equipped_owner(g_game_state, lib_allocation_get_identifier(allocation), slot);
            equipment->set_equipment_id(accessory_slot, lib_allocation_get_identifier(allocation));
            break;
        }

        lib_character_recalculate_stats(reinterpret_cast<LibCharacterRecord*>(character), reinterpret_cast<LibCharacterEquipment*>(equipment), 0, -1);
        resident_sound_play(g_sound, 1, 0, 0, 0x7F, 0x40, 0);
    }
    else
    {
        return 3;
    }

    static_cast<ItemInstanceListWindow*>(get_parent_window())->refresh_instances(0);
    return 0;
}

/** @brief Restore the category help line and destroy the window. */
ItemEquipWindow::~ItemEquipWindow()
{
    if (message_changed != 0)
    {
        ItemController* controller = static_cast<ItemController*>(g_menu_runtime->callbacks->state);
        set_item_window_message(controller->help_window, controller->selected_category + ITEM_MSG_CATEGORY_HELP_BASE);
    }
}

/**
 * @brief Create the party panels with names, portraits and comparison labels, then show the equip help line.
 * @param associated Resource source word.
 * @return Zero when the selector couldn't be allocated, otherwise one.
 */
s32 ItemEquipWindow::create_widgets(u32 associated)
{
    s32 source = associated;
    ItemController* owner = static_cast<ItemController*>(g_menu_runtime->callbacks->state);
    this->party = owner->selected_records();
    this->x = 12.0f;
    this->y = 216.0f;
    FieldMenuWindow::create_container(source, this->x, this->y, 15);
    this->selector = new (0) ItemCoordinateSelector;

    if (this->selector == 0)
    {
        return 0;
    }

    lib_moving_widget_init_position(this->selector, 0.0f, 0.0f);
    lib_container_attach_widget(this->window_container, this->selector);
    this->row_height = 128.0f;

    for (s32 row = 0; row < 8; row++)
    {
        float panel_y;
        float text_x;
        float text_y;
        float panel_x;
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
            column_width = 117.0f;
        }

        LibPanel* panel = new (0) LibPanel;
        panel_x = 8.0f + column_width * (float)column;
        lib_panel_init_rectangle(panel, 1, panel_x, panel_y, 3.0f + column_width, 2.0f + this->row_height, 88.0f);
        lib_container_attach_widget(this->window_container, panel);

        if (row < 3)
        {
            text_x = 85.0f + panel_x;
            text_y = 40.0f + panel_y;
        }
        else
        {
            text_x = 14.0f + panel_x;
            text_y = 66.0f + panel_y;
        }

        s16 index = row;
        s8 slot = this->party->slots[index];

        if (slot > 0)
        {
            if (row < 3)
            {
                LibStringLabel* name = new (0) LibStringLabel;
                name->init_text_rectangle(16.0f + panel_x, 10.0f + panel_y, 0.0f, 0.0f,
                                          static_cast<ItemCharacterEquipment*>(this->party->equipment)[index].character_name, 0);
                lib_container_attach_widget(this->window_container, name);
                name->set_scale(0.8f, 0.8f);
            }

            this->portraits[row] = new (0) ItemCreationOptionResourceDisplay;
            u8 character = slot;
            void* resource = field_get_aligned_allocation(g_menu_runtime->resources, character);
            FieldResourceRecord* record = field_find_resource_record(g_menu_runtime->resources, 4);
            this->portraits[row]->image_buffer = resource;
            this->portraits[row]->image_slot = character;

            if (row < 3)
            {
                this->portraits[row]->init_image_display(14.0f + panel_x, 48.0f + panel_y, record);
                ItemCreationOptionResourceDisplay* portrait = this->portraits[row];
                portrait->animation.scale_y = 0.8f;
                portrait->animation.scale_x = 0.8f;
                portrait->needs_redraw = 1;
            }
            else
            {
                this->portraits[row]->init_image_display(14.0f + panel_x, 12.0f + panel_y, record);
                ItemCreationOptionResourceDisplay* portrait = this->portraits[row];
                portrait->animation.scale_y = 0.65f;
                portrait->animation.scale_x = 0.65f;
                portrait->needs_redraw = 1;
            }

            this->portraits[row]->depth_offset = 3;
            this->portraits[row]->visible = 0;
            lib_container_attach_widget(this->window_container, this->portraits[row]);
            LibTextWidget* atk_label = new (0) LibTextWidget;
            LibTextWidget* def_label = new (0) LibTextWidget;
            LibTextWidget* int_label = new (0) LibTextWidget;
            this->stat_results[row][0] = new (0) LibTextWidget;
            this->stat_results[row][1] = new (0) LibTextWidget;
            this->stat_results[row][2] = new (0) LibTextWidget;

            if (row < 3)
            {
                atk_label->init_resource_rectangle(text_x, text_y, 0.0f, 0.0f, source, ITEM_MSG_ATK, 0);
                def_label->init_resource_rectangle(text_x, 26.0f + text_y, 0.0f, 0.0f, source, ITEM_MSG_DEF, 0);
                int_label->init_resource_rectangle(text_x, 52.0f + text_y, 0.0f, 0.0f, source, ITEM_MSG_INT, 0);
                atk_label->set_scale(0.8f, 0.8f);
                def_label->set_scale(0.8f, 0.8f);
                int_label->set_scale(0.8f, 0.8f);
                this->stat_results[row][0]->init_resource_rectangle(45.0f + text_x, 1.0f + (text_y - 3.0f), 0.0f, 0.0f, source, ITEM_MSG_STAT_UP, 0);
                this->stat_results[row][1]->init_resource_rectangle(45.0f + text_x, 2.0f + ((26.0f + text_y) - 3.0f), 0.0f, 0.0f, source, ITEM_MSG_STAT_DOWN, 0);
                this->stat_results[row][2]->init_resource_rectangle(45.0f + text_x, 4.0f + ((50.0f + text_y) - 3.0f), 0.0f, 0.0f, source, ITEM_MSG_STAT_SAME, 0);
            }
            else
            {
                atk_label->init_resource_rectangle(text_x, text_y, 0.0f, 0.0f, source, ITEM_MSG_ATK, 0);
                def_label->init_resource_rectangle(text_x, 19.0f + text_y, 0.0f, 0.0f, source, ITEM_MSG_DEF, 0);
                int_label->init_resource_rectangle(text_x, 38.0f + text_y, 0.0f, 0.0f, source, ITEM_MSG_INT, 0);
                atk_label->set_scale(0.68f, 0.68f);
                def_label->set_scale(0.68f, 0.68f);
                int_label->set_scale(0.68f, 0.68f);
                this->stat_results[row][0]->init_resource_rectangle(41.0f + text_x, text_y - 3.0f, 0.0f, 0.0f, source, ITEM_MSG_STAT_UP, 0);
                this->stat_results[row][1]->init_resource_rectangle(41.0f + text_x, (19.0f + text_y) - 3.0f, 0.0f, 0.0f, source, ITEM_MSG_STAT_DOWN, 0);
                this->stat_results[row][2]->init_resource_rectangle(41.0f + text_x, (38.0f + text_y) - 3.0f, 0.0f, 0.0f, source, ITEM_MSG_STAT_SAME, 0);
                this->stat_results[row][0]->set_scale(0.9f, 0.9f);
                this->stat_results[row][1]->set_scale(0.9f, 0.9f);
                this->stat_results[row][2]->set_scale(0.9f, 0.9f);
            }

            this->stat_results[row][0]->visible = 0;
            this->stat_results[row][1]->visible = 0;
            this->stat_results[row][2]->visible = 0;
            lib_container_attach_widget(this->window_container, atk_label);
            lib_container_attach_widget(this->window_container, def_label);
            lib_container_attach_widget(this->window_container, int_label);
            lib_container_attach_widget(this->window_container, this->stat_results[row][0]);
            lib_container_attach_widget(this->window_container, this->stat_results[row][1]);
            lib_container_attach_widget(this->window_container, this->stat_results[row][2]);
        }
        else
        {
            LibTextWidget* empty = new (0) LibTextWidget;
            empty->init_resource_rectangle(16.0f + panel_x, 10.0f + panel_y, 0.0f, 0.0f, source, ITEM_MSG_EMPTY, 0);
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

            lib_container_attach_widget(this->window_container, empty);
        }

        if (row < 3)
        {
            append_selector_position(this->selector, 14.0f + panel_x, 88.0f + panel_y);
        }
        else
        {
            append_selector_position(this->selector, 14.0f + panel_x, 47.0f + panel_y);
        }
    }

    select_coordinate_node(reinterpret_cast<FieldCoordinateSelection*>(this->selector), 0, 1);
    this->selector->visible = 0;
    this->window_container->LibCallbackTransform::visible = 0;
    ItemCreationAllocationRecord* allocation = owner->selected_allocation;

    if (allocation != 0)
    {
        if (static_cast<u8>(D_001B64F0[item_allocation_value(allocation)].category) == ITEM_CATEGORY_WEAPONS)
        {
            set_item_window_message(owner->help_window, ITEM_MSG_EQUIP_WEAPON_HELP);
            this->message_changed = 1;
        }

        if (static_cast<u8>(D_001B64F0[item_allocation_value(allocation)].category) == ITEM_CATEGORY_ARMOR)
        {
            set_item_window_message(owner->help_window, ITEM_MSG_EQUIP_ARMOR_HELP);
            this->message_changed = 1;
        }

        if (static_cast<u8>(D_001B64F0[item_allocation_value(allocation)].category) == ITEM_CATEGORY_ACCESSORIES)
        {
            set_item_window_message(owner->help_window, ITEM_MSG_EQUIP_ACCESSORY_1_HELP);
            this->message_changed = 1;
        }
    }

    return 1;
}

/** @brief Destroy the resource display base. */
LibImageWidget::~LibImageWidget()
{
}

/** @brief Destroy the movement storage and intrusive widget base. */
inline LibMovingWidget::~LibMovingWidget()
{
}

/**
 * @brief Return the party selection.
 * @return Party selection.
 */
FieldRecordSelection* ItemController::selected_records()
{
    return party;
}

/** @brief Update the gauges and refresh each member's HP, MP, status badges and name color. */
void ItemUseWindow::update()
{
    for (ItemListNode* node = gauges.head->next; node != 0; node = node->next)
    {
        static_cast<ItemHpMpGauge*>(node->value)->update_and_draw(1, 1, 1);
    }

    for (s32 row = 0; row < 8; ++row)
    {
        s16 index = row;

        if (party->slots[index] > 0)
        {
            ItemCharacterStats* character = &reinterpret_cast<ItemCharacterStats*>(party->records)[index];
            lib_character_recalculate_stats(reinterpret_cast<LibCharacterRecord*>(character),
                                            reinterpret_cast<LibCharacterEquipment*>(&static_cast<ItemCharacterEquipment*>(party->equipment)[index]), 0, -1);
            u32 hp = character_hp(character);
            LibNumberWidget* hp_display = hp_values[row];
            hp_display->numeric_value = hp;
            hp_display->needs_redraw = 1;
            u32 mp = character_mp(character);
            LibNumberWidget* mp_display = mp_values[row];
            mp_display->numeric_value = mp;
            mp_display->needs_redraw = 1;

            if (row < 3)
            {
                u32 max_hp = character_max_hp(character);
                LibNumberWidget* max_hp_display = max_hp_values[row];
                max_hp_display->numeric_value = max_hp;
                max_hp_display->needs_redraw = 1;
                u32 max_mp = character_max_mp(character);
                LibNumberWidget* max_mp_display = max_mp_values[row];
                max_mp_display->numeric_value = max_mp;
                max_mp_display->needs_redraw = 1;
            }

            status_badges[row][0]->visible = character_flags(character) & 2;
            status_badges[row][1]->visible = character_flags(character) & 8;
            status_badges[row][2]->visible = character_flags(character) & 4;

            if (character_flags(character) & 5)
            {
                portraits[row]->visible = 0;
                status_badges[row][3]->visible = 1;

                if (row < 3)
                {
                    LibStringLabel* name = names[row];
                    name->tint = ITEM_COLOR_DISABLED;
                    name->needs_redraw = 1;
                }
            }
            else
            {
                portraits[row]->visible = 1;
                status_badges[row][3]->visible = 0;

                if (row < 3)
                {
                    LibStringLabel* name = names[row];
                    name->tint = ITEM_COLOR_NORMAL;
                    name->needs_redraw = 1;
                }
            }
        }
    }
}

/** @brief Move the selector back one member, wrapping to the eighth. */
void ItemUseWindow::on_left_repeat()
{
    ItemCoordinateSelector* selector = this->selector;
    s32 index;

    if (selector_is_idle(selector) != 0)
    {
        return;
    }

    index = selector->selected - 1;

    if (index < 0)
    {
        index = 7;
    }

    select_coordinate_node(reinterpret_cast<FieldCoordinateSelection*>(selector), index, 0);
}

/** @brief Move the selector forward one member, wrapping after the eighth. */
void ItemUseWindow::on_right_repeat()
{
    ItemCoordinateSelector* selector = this->selector;
    s32 index;

    if (selector_is_idle(selector) != 0)
    {
        return;
    }

    index = selector->selected + 1;

    if (index >= 8)
    {
        index = 0;
    }

    select_coordinate_node(reinterpret_cast<FieldCoordinateSelection*>(selector), index, 0);
}

/** @brief Move the selector from the front row to the back row. */
void ItemUseWindow::on_down_repeat()
{
    ItemCoordinateSelector* selector = this->selector;
    s32 index;

    if (selector_is_idle(selector) != 0)
    {
        return;
    }

    switch (selector->selected)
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

    select_coordinate_node(reinterpret_cast<FieldCoordinateSelection*>(selector), index, 0);
}

/** @brief Move the selector from the back row to the front row. */
void ItemUseWindow::on_up_repeat()
{
    ItemCoordinateSelector* selector = this->selector;
    s32 index;

    if (selector_is_idle(selector) != 0)
    {
        return;
    }

    switch (selector->selected)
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

    select_coordinate_node(reinterpret_cast<FieldCoordinateSelection*>(selector), index, 0);
}

/**
 * @brief Close the window and return to the instance list, or to the type list when none remain.
 * @return Two.
 */
u8 ItemUseWindow::on_cancel()
{
    ItemCreationAllocationRecord* records[100];
    ItemController* controller = static_cast<ItemController*>(g_menu_runtime->callbacks->state);

    if (lib_collect_unequipped_allocations(g_game_state, records, controller->selected_item_type) == 0)
    {
        controller->remove_child(this);
        controller->remove_child(get_parent_window());
        FieldMenuWindow* associated = static_cast<FieldMenuWindow*>(get_parent_window());
        ItemTypeListWindow* list = static_cast<ItemTypeListWindow*>(associated->get_parent_window());
        list->rebuild_list(0, -1);
        list->set_list_visible(1, 1);
        g_menu_runtime->callbacks->state->set_focus_window(list);
    }
    else
    {
        controller->remove_child(this);
        ItemInstanceListWindow* associated = static_cast<ItemInstanceListWindow*>(get_parent_window());
        associated->detail_container->visible = 1;
        controller->set_focus_window(associated);
    }

    return 2;
}

/**
 * @brief Use the selected item on the selected member.
 * @return Three when it can't be used, otherwise zero.
 */
u8 ItemUseWindow::on_confirm()
{
    ItemController* owner = static_cast<ItemController*>(g_menu_runtime->callbacks->state);
    s32 selected = selector->selected;
    s8 slot = party->slots[static_cast<s16>(selected)];

    if (owner->selected_allocation != 0 && slot > 0)
    {
        switch (use_item_on_member(owner->selected_allocation, selected))
        {
        case -1:
        case 0:
            return 3;
        case 1:
            func_0040C9F0(g_game_state, lib_allocation_get_identifier(owner->selected_allocation));
            resident_sound_play(g_sound, 0x1B4, 0, 0, 0x7F, 0x40, 0);
            break;
        case 2:
            resident_sound_play(g_sound, 0x1B4, 0, 0, 0x7F, 0x40, 0);
            break;
        }
    }
    else
    {
        return 3;
    }

    static_cast<ItemInstanceListWindow*>(get_parent_window())->refresh_instances(0);
    return 0;
}

/**
 * @brief Create the party panels with names, HP and MP, portraits, status badges, gauges and selector positions.
 * @param associated Resource source word.
 * @return Zero when the selector couldn't be allocated, otherwise one.
 */
s32 ItemUseWindow::create_widgets(u32 associated)
{
    s32 source = associated;
    ItemController* owner = static_cast<ItemController*>(g_menu_runtime->callbacks->state);
    this->party = owner->selected_records();
    this->x = 12.0f;
    this->y = 216.0f;
    FieldMenuWindow::create_container(source, this->x, this->y, 15);
    this->selector = new (0) ItemCoordinateSelector;

    if (this->selector == 0)
    {
        return 0;
    }

    lib_moving_widget_init_position(this->selector, 0.0f, 0.0f);
    lib_container_attach_widget(this->window_container, this->selector);
    this->row_height = 128.0f;

    for (s32 row = 0; row < 8; row++)
    {
        float portrait_x;
        float panel_y;
        float badge_x;
        float badge_y;
        float value_x;
        float hp_row_y;
        float mp_row_y;
        float panel_x;
        float hp_y;
        float value_height;
        float column_width;
        float value_width;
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
            column_width = 117.0f;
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
        s8 slot = this->party->slots[index];

        if (slot > 0)
        {
            if (row < 3)
            {
                this->names[row] = new (0) LibStringLabel;
                this->names[row]->init_text_rectangle(
                    16.0f + panel_x, 10.0f + panel_y, 0.0f, 0.0f,
                    slot > 0 ? static_cast<ItemCharacterEquipment*>(this->party->equipment)[index].character_name : g_item_empty_name, 0);
                lib_container_attach_widget(this->window_container, this->names[row]);
                this->names[row]->set_scale(0.8f, 0.8f);

                if (reinterpret_cast<ItemCharacterStats*>(this->party->records)[index].get_flags() & 5)
                {
                    this->names[row]->set_tint(ITEM_COLOR_DISABLED);
                }
                else
                {
                    this->names[row]->set_tint(ITEM_COLOR_NORMAL);
                }
            }

            this->hp_values[row] = new (0) LibNumberWidget;

            if (row < 3)
            {
                // TODO: I couldn't get a separate offset variable to match, so the column width doubles as the HP and MP row offset.
                column_width = 16.0f;
                hp_y = column_width + hp_row_y;
                value_height = 19.2f;
                value_width = 56.0f;
                lib_numeric_widget_init_rectangle(this->hp_values[row], 0, 1, 0, 3.0f + value_x, hp_y, value_width, value_height);
            }
            else
            {
                column_width = 16.0f;
                hp_y = column_width + hp_row_y;
                value_height = 19.2f;
                value_width = 56.0f;
                lib_numeric_widget_init_rectangle(this->hp_values[row], 0, 1, 0, 40.0f + value_x, hp_y, value_width, value_height);
            }

            this->hp_values[row]->set_scale(0.8f, 0.8f);
            set_numeric_value(this->hp_values[row], character_hp(&reinterpret_cast<ItemCharacterStats*>(this->party->records)[index]));
            lib_container_attach_widget(this->window_container, this->hp_values[row]);

            if (row < 3)
            {
                LibTextWidget* separator = new (0) LibTextWidget;
                separator->init_resource_rectangle(60.0f + value_x, hp_y, 0.0f, 0.0f, source, ITEM_MSG_HP_MP_SEPARATOR, 0);
                separator->set_scale(0.8f, 0.8f);
                lib_container_attach_widget(this->window_container, separator);
                this->max_hp_values[row] = new (0) LibNumberWidget;
                lib_numeric_widget_init_rectangle(this->max_hp_values[row], 0, 1, 0, 61.0f + value_x, hp_y, value_width, value_height);
                this->max_hp_values[row]->set_scale(0.8f, 0.8f);
                set_numeric_value(this->max_hp_values[row], character_max_hp(&reinterpret_cast<ItemCharacterStats*>(this->party->records)[index]));
                lib_container_attach_widget(this->window_container, this->max_hp_values[row]);
            }

            this->mp_values[row] = new (0) LibNumberWidget;

            if (row < 3)
            {
                column_width += mp_row_y;
                lib_numeric_widget_init_rectangle(this->mp_values[row], 1, 0, 0, 3.0f + value_x, column_width, value_width, 0.0f);
            }
            else
            {
                column_width += mp_row_y;
                lib_numeric_widget_init_rectangle(this->mp_values[row], 1, 0, 0, 40.0f + value_x, column_width, value_width, 0.0f);
            }

            this->mp_values[row]->set_scale(0.8f, 0.8f);
            set_numeric_value(this->mp_values[row], character_mp(&reinterpret_cast<ItemCharacterStats*>(this->party->records)[index]));
            lib_container_attach_widget(this->window_container, this->mp_values[row]);

            if (row < 3)
            {
                LibTextWidget* separator = new (0) LibTextWidget;
                separator->init_resource_rectangle(60.0f + value_x, column_width, 0.0f, 0.0f, source, ITEM_MSG_HP_MP_SEPARATOR, 0);
                separator->set_scale(0.8f, 0.8f);
                lib_container_attach_widget(this->window_container, separator);
                this->max_mp_values[row] = new (0) LibNumberWidget;
                lib_numeric_widget_init_rectangle(this->max_mp_values[row], 1, 0, 0, 61.0f + value_x, column_width, value_width, 0.0f);
                this->max_mp_values[row]->set_scale(0.8f, 0.8f);
                set_numeric_value(this->max_mp_values[row], character_max_mp(&reinterpret_cast<ItemCharacterStats*>(this->party->records)[index]));
                lib_container_attach_widget(this->window_container, this->max_mp_values[row]);
            }

            this->portraits[row] = new (0) ItemCreationOptionResourceDisplay;
            u8 character = slot;
            void* resource = field_get_aligned_allocation(g_menu_runtime->resources, character);
            FieldResourceRecord* record = field_find_resource_record(g_menu_runtime->resources, 4);
            this->portraits[row]->image_buffer = resource;
            this->portraits[row]->image_slot = character;

            if (row < 3)
            {
                portrait_x = 14.0f + panel_x;
                this->portraits[row]->init_image_display(portrait_x, 48.0f + panel_y, record);
                ItemCreationOptionResourceDisplay* portrait = this->portraits[row];
                portrait->animation.scale_y = 0.8f;
                portrait->animation.scale_x = 0.8f;
                portrait->needs_redraw = 1;
            }
            else
            {
                portrait_x = 14.0f + panel_x;
                this->portraits[row]->init_image_display(portrait_x, 12.0f + panel_y, record);
                ItemCreationOptionResourceDisplay* portrait = this->portraits[row];
                portrait->animation.scale_y = 0.65f;
                portrait->animation.scale_x = 0.65f;
                portrait->needs_redraw = 1;
            }

            lib_container_attach_widget(this->window_container, this->portraits[row]);
            resource = field_get_aligned_allocation(g_menu_runtime->resources, 0);
            record = field_find_resource_record(g_menu_runtime->resources, 40);
            this->status_badges[row][0] = new (0) ItemCreationOptionResourceDisplay;
            this->status_badges[row][0]->image_buffer = resource;
            this->status_badges[row][0]->image_slot = 0;
            ItemCreationOptionResourceDisplay* badge = this->status_badges[row][0];
            badge->animation.scale_y = 0.8f;
            badge->animation.scale_x = 0.8f;
            badge->needs_redraw = 1;
            this->status_badges[row][0]->init_image_display(badge_x, badge_y, record);
            this->status_badges[row][0]->visible = 0;
            lib_container_attach_widget(this->window_container, this->status_badges[row][0]);
            record = field_find_resource_record(g_menu_runtime->resources, 39);
            this->status_badges[row][1] = new (0) ItemCreationOptionResourceDisplay;
            this->status_badges[row][1]->image_buffer = resource;
            this->status_badges[row][1]->image_slot = 0;
            badge = this->status_badges[row][1];
            badge->animation.scale_y = 0.8f;
            badge->animation.scale_x = 0.8f;
            badge->needs_redraw = 1;

            if (row < 3)
            {
                this->status_badges[row][1]->init_image_display(35.0f + badge_x, badge_y, record);
            }
            else
            {
                this->status_badges[row][1]->init_image_display(25.0f + badge_x, badge_y, record);
            }

            this->status_badges[row][1]->visible = 0;
            lib_container_attach_widget(this->window_container, this->status_badges[row][1]);
            record = field_find_resource_record(g_menu_runtime->resources, 38);
            this->status_badges[row][2] = new (0) ItemCreationOptionResourceDisplay;
            this->status_badges[row][2]->image_buffer = resource;
            this->status_badges[row][2]->image_slot = 0;
            badge = this->status_badges[row][2];
            badge->animation.scale_y = 0.8f;
            badge->animation.scale_x = 0.8f;
            badge->needs_redraw = 1;

            if (row < 3)
            {
                this->status_badges[row][2]->init_image_display(70.0f + badge_x, badge_y, record);
            }
            else
            {
                this->status_badges[row][2]->init_image_display(25.0f + badge_x, 30.0f + badge_y, record);
            }

            this->status_badges[row][2]->visible = 0;
            lib_container_attach_widget(this->window_container, this->status_badges[row][2]);
            resource = field_get_aligned_allocation(g_menu_runtime->resources, (u8)(slot + 0x30));
            record = field_find_resource_record(g_menu_runtime->resources, 4);
            this->status_badges[row][3] = new (0) ItemCreationOptionResourceDisplay;
            this->status_badges[row][3]->image_buffer = resource;
            this->status_badges[row][3]->image_slot = 0;

            if (row < 3)
            {
                this->status_badges[row][3]->init_image_display(portrait_x, 48.0f + panel_y, record);
                badge = this->status_badges[row][3];
                badge->animation.scale_y = 0.8f;
                badge->animation.scale_x = 0.8f;
                badge->needs_redraw = 1;
            }
            else
            {
                this->status_badges[row][3]->init_image_display(portrait_x, 12.0f + panel_y, record);
                badge = this->status_badges[row][3];
                badge->animation.scale_y = 0.65f;
                badge->animation.scale_x = 0.65f;
                badge->needs_redraw = 1;
            }

            this->status_badges[row][3]->visible = reinterpret_cast<ItemCharacterStats*>(this->party->records)[index].get_flags() & 5;
            lib_container_attach_widget(this->window_container, this->status_badges[row][3]);
            ItemHpMpGauge* gauge = new (0) ItemHpMpGauge;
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
            this->gauges.append(gauge);
            gauge->LibCallbackTransform::visible = 0;
        }
        else
        {
            LibTextWidget* empty = new (0) LibTextWidget;
            empty->init_resource_rectangle(16.0f + panel_x, 10.0f + panel_y, 0.0f, 0.0f, source, ITEM_MSG_EMPTY, 0);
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
            append_selector_position(this->selector, 14.0f + panel_x, 88.0f + panel_y);
        }
        else
        {
            append_selector_position(this->selector, 14.0f + panel_x, 47.0f + panel_y);
        }
    }

    select_coordinate_node(reinterpret_cast<FieldCoordinateSelection*>(this->selector), 0, 1);
    this->selector->visible = 0;
    this->window_container->LibCallbackTransform::visible = 0;

    for (ItemListNode* node = this->gauges.head->next; node != 0; node = node->next)
    {
        static_cast<LibCallbackTransform*>(node->value)->visible = 0;
    }

    if (owner->selected_allocation != 0)
    {
        set_item_window_message(owner->help_window, ITEM_MSG_USE_HELP);
        this->message_changed = 1;
    }

    return 1;
}

/** @brief Release the gauges and the window's widgets. */
void ItemUseWindow::destroy_window()
{
    for (ItemListNode* node = this->gauges.head->next; node != 0; node = node->next)
    {
        static_cast<LibListObject*>(node->value)->destroy();
    }

    FieldMenuWindow::destroy_window();
}

/** @brief Detach and queue the gauge for release. */
void ItemHpMpGauge::destroy()
{
    queued_for_release = 1;
    lib_callback_transform_detach(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Restore the category help line and destroy the gauges and the window. */
ItemUseWindow::~ItemUseWindow()
{
    if (message_changed != 0)
    {
        ItemController* controller = static_cast<ItemController*>(g_menu_runtime->callbacks->state);
        set_item_window_message(controller->help_window, controller->selected_category + ITEM_MSG_CATEGORY_HELP_BASE);
    }
}

/**
 * @brief Open the equip or use window for the highlighted item.
 * @return Zero while the details are shown, three when the item can't be used, otherwise one.
 */
u8 ItemInstanceListWindow::on_confirm()
{
    if (details_shown != 0)
    {
        return 0;
    }

    ItemCreationAllocationRecord* records[99];
    ItemController* owner = static_cast<ItemController*>(g_menu_runtime->callbacks->state);
    s32 count = lib_collect_unequipped_allocations(g_game_state, records, (u16)owner->selected_item_type);
    s32 selected = selected_index;

    if (count != 0 && selected >= 0)
    {
        u16 identifier = records[0]->definition_index();

        switch ((u8)D_001B64F0[identifier].category)
        {
        case ITEM_CATEGORY_WEAPONS:
        case ITEM_CATEGORY_ARMOR:
        case ITEM_CATEGORY_ACCESSORIES:
        {
            ItemEquipWindow* window = new (0) ItemEquipWindow;
            window->create_widgets(owner->get_resource_slot());
            window->set_parent_window(this);
            window->selector->visible = 1;
            window->window_container->visible = 1;
            owner->add_child(window);
            owner->set_focus_window(window);
            detail_container->visible = 0;
            break;
        }
        case ITEM_CATEGORY_USABLE:
        case ITEM_CATEGORY_FOOD:
        case ITEM_CATEGORY_OTHER:
        case ITEM_CATEGORY_MATERIALS:
        {
            u16 identifier = records[selected]->definition_index();

            if (((u8)D_001B64F0[identifier].usage_flags & ITEM_USE_IN_MENU) == 0)
            {
                return 3;
            }

            ItemUseWindow* window = new (0) ItemUseWindow;
            window->create_widgets(owner->get_resource_slot());
            window->set_parent_window(this);
            window->selector->visible = 1;
            window->window_container->visible = 1;

            for (ItemListNode* node = window->gauges.head->next; node != 0; node = node->next)
            {
                static_cast<LibCallbackTransform*>(node->value)->visible = 1;
            }

            owner->add_child(window);
            owner->set_focus_window(window);
            detail_container->visible = 0;
            break;
        }
        }
    }

    return 1;
}

/** @brief Process list input, show the highlighted item's factors, and close the details once their model is released. */
void ItemInstanceListWindow::update()
{
    if (g_menu_runtime->callbacks->state->get_focus_window() == this && details_shown == 0)
    {
        FieldMenuListWindow::update();
    }
    else if (details_shown == 0)
    {
        poll_list_choice(&static_cast<FieldMenuListState&>(*this));
    }

    if (g_menu_runtime->callbacks->state->get_focus_window() == this)
    {
        LibMovingWidget* display = static_cast<LibMovingWidget*>(FieldMenuListState::list_cursor);
        display->alpha = 128.0f;
        display->needs_redraw = 1;
    }
    else
    {
        LibMovingWidget* display = static_cast<LibMovingWidget*>(FieldMenuListState::list_cursor);
        display->alpha = 64.0f;
        display->needs_redraw = 1;
    }

    ItemController* owner = static_cast<ItemController*>(g_menu_runtime->callbacks->state);
    ItemCreationAllocationRecord* records[99];

    u32 item_type = owner->selected_item_type;

    if (owner->selected_category != ITEM_CATEGORY_VALUABLES)
    {
        s32 count = lib_collect_unequipped_allocations(g_game_state, records, static_cast<u16>(item_type));
        s32 selected = selected_index;

        if (count != 0 && selected >= 0)
        {
            s32 shown = 0;

            for (s32 index = 0; index < 8; index++)
            {
                u16 factor = lib_allocation_factor(records[selected], index);

                // Factor 700 marks an empty slot, like zero.
                if (factor != 0 && factor != 700)
                {
                    LibDetailCodeWidget* factor_widget = factors[shown];
                    factor_widget->unkfc = factor;
                    factor_widget->needs_redraw = 1;
                    factors[shown]->visible = 1;
                    shown++;
                }
            }

            for (; shown < 8; shown++)
            {
                factors[shown]->visible = 0;
            }

            LibItemCodeWidget* row = item_rows[cursor_cell];
            set_selection_marker(row, row->tint);
            u8 modification;
            ItemCreationAllocationRecord* record = records[selected];
            modification = record->modification_number;
            u16 identifier = record->definition_index();
            LibItemCodeWidget* name = selected_item;
            name->unkfc = identifier + 1;
            name->unkfe = modification;
            name->needs_redraw = 1;
            owner->selected_allocation = records[selected];
        }
        else
        {
            for (s32 index = 0; index < 8; index++)
            {
                factors[index]->visible = 0;
            }

            set_selection_marker(0, ITEM_COLOR_NORMAL);
            owner->selected_allocation = 0;
        }
    }
    else
    {
        owner->selected_allocation = 0;
    }

    for (s32 index = 0; index < 6; index++)
    {
        item_rows[index]->visible = 0;
        factor_marks[index]->visible = 0;
    }

    if (details_shown != 0)
    {
        category_label->visible = 1;
        selected_item->visible = 1;
        description->visible = 1;
        factor_heading->visible = 1;

        if (owner->selected_category == ITEM_CATEGORY_VALUABLES)
        {
            selected_item->visible = 0;
        }

        FieldMenuListState::list_cursor->visible = 0;
        FieldMenuListState::scroll_indicator->visible = 0;
        LibMarker* marker = divider;
        marker->rect.y = 66.0f;
        marker->needs_redraw = 1;
        set_selection_marker(0, ITEM_COLOR_NORMAL);

        if (closing_details != 0 && model->is_idle() != 0)
        {
            details_shown = 0;
            closing_details = 0;
            details_prompt->visible = 1;
            lib_text_set_resource(details_prompt, owner->get_resource_slot(), ITEM_MSG_DROP_DETAILS_PROMPT, 0);
            LibTextWidget* text = action_prompt;
            text->rect.x = 448.0f;
            text->rect.y = 330.0f;
            text->needs_redraw = 1;
            lib_text_set_resource(action_prompt, owner->get_resource_slot(), ITEM_MSG_BACK_USE_PROMPT, 0);

            if (model != 0)
            {
                model->release();
                model = 0;
            }

            if (owner->selected_category == ITEM_CATEGORY_VALUABLES)
            {
                field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->callbacks), this);
                ItemTypeListWindow* list = static_cast<ItemTypeListWindow*>(get_parent_window());
                list->rebuild_list(0, -1);
                list->set_list_visible(1, 1);
                g_menu_runtime->callbacks->state->set_focus_window(list);
                details_shown = 1;
            }
        }
    }
    else
    {
        category_label->visible = 0;
        selected_item->visible = 0;
        description->visible = 0;
        factor_heading->visible = 0;

        for (s32 index = 0; index < 6; index++)
        {
            item_rows[index]->visible = 1;
            factor_marks[index]->visible = 1;
        }

        FieldMenuListState::list_cursor->visible = 1;
        FieldMenuListState::scroll_indicator->visible = 1;
        LibMarker* marker = divider;
        marker->rect.y = 160.0f;
        marker->needs_redraw = 1;
    }
}

/** @brief Destroy the list receiver and its head node. */
LibListReceiver::~LibListReceiver()
{
}

/**
 * @brief Rebuild the item type list for a category and reset the visible rows and cursor.
 * @param reset Nonzero to move the cursor back to the first row.
 * @param category Category to list, or -1 for the controller's selected category.
 */
void ItemTypeListWindow::rebuild_list(s32 reset, s32 category)
{
    item_types.clear();

    for (s32 index = 0; index < 24; index++)
    {
        new_item_types[index] = 0;
    }

    list_entry_count = 0;

    category = category == -1 ? controller->selected_category : category;

    FieldMenuListNavigator::list_category = category;

    switch (category)
    {
    case ITEM_CATEGORY_VALUABLES:
        list_entry_count = controller->valuable_count;
        break;
    case ITEM_CATEGORY_COMBAT:
        ItemCreationCategoryRecord* entry = g_game_state->item_types;

        for (s32 index = 0; index < ITEM_TYPE_COUNT; index++, entry++)
        {
            if ((static_cast<u8>(D_001B64F0[entry->catalog_index].usage_flags) & ITEM_USE_IN_BATTLE) && entry->inventory_count > 0)
            {
                item_types.append(entry);
                list_entry_count++;
            }
        }

        break;
    case ITEM_CATEGORY_WEAPONS:
    case ITEM_CATEGORY_ARMOR:
    case ITEM_CATEGORY_ACCESSORIES:
    case ITEM_CATEGORY_USABLE:
    case ITEM_CATEGORY_FOOD:
    case ITEM_CATEGORY_OTHER:
    case ITEM_CATEGORY_MATERIALS:
        for (s32 index = 1; index <= ITEM_TYPE_COUNT; index++)
        {
            ItemCreationCategoryRecord* entry = item_category_record(index);

            if (entry != 0 && category == static_cast<u8>(D_001B64F0[entry->catalog_index].category) && entry->inventory_count != 0)
            {
                ItemCreationAllocationRecord* records[100];
                u16 identifier;
                s32 count = item_category_allocations(entry, records, identifier);

                for (s32 record_index = 0; record_index < count; record_index++)
                {
                    if (records[record_index]->new_item)
                    {
                        new_item_types[identifier / 32] |= 1 << (identifier % 32);
                        break;
                    }
                }

                item_types.append(entry);
                list_entry_count++;
            }
        }

        break;
    case ITEM_CATEGORY_NEW:
        for (s32 index = 1; index <= ITEM_TYPE_COUNT; index++)
        {
            ItemCreationCategoryRecord* entry = item_category_record(index);

            if (entry != 0)
            {
                ItemCreationAllocationRecord* records[100];
                u16 identifier;
                s32 count = item_category_allocations(entry, records, identifier);
                bool found = false;

                for (s32 record_index = 0; record_index < count; record_index++)
                {
                    found = records[record_index]->new_item;

                    if (found)
                    {
                        break;
                    }
                }

                if (found)
                {
                    new_item_types[identifier / 32] |= 1 << (identifier % 32);
                    item_types.append(entry);
                    list_entry_count++;
                }
            }
        }

        break;
    default:
        return;
    }

    if (sort_enabled != 0)
    {
        item_types.sort(item_compare_sort_order, 0, 1);
    }

    s32 visible = list_entry_count >= 13 ? 13 : list_entry_count;

    s32 start = top_row;

    if (list_entry_count < start + 13)
    {
        start = list_entry_count - 13;
    }

    if (start < 0)
    {
        start = 0;
    }

    s32 selected = cursor_cell;

    if (selected >= visible)
    {
        selected = visible - 1;
    }

    if (selected < 0)
    {
        selected = 0;
    }

    if (reset != 0)
    {
        selected = 0;
        start = 0;
    }

    configure_list_layout(&static_cast<FieldMenuListState&>(*this), 1, visible, 378, 28);
    configure_selection(list_entry_count, start, selected);
}

/**
 * @brief Clear the row widgets and link the controller.
 * @param owner Parent item controller.
 */
ItemTypeListWindow::ItemTypeListWindow(ItemController* owner)
{
    for (s32 index = 0; index < 14; index++)
    {
        row_texts[index] = 0;
        separators[index] = 0;
        counts[index] = 0;
    }

    // TODO: The only way I found to get the original's two stores is to clear the link before setting it.
    controller = 0;
    controller = owner;
    sort_enabled = 0;
    FieldMenuListWindow();
}

/**
 * @brief Compare two item types by their catalog list order.
 * @param left First node, holding an item type record.
 * @param right Second node, holding an item type record.
 * @param comparison_arg Unused.
 * @return Negative, zero or positive as left sorts before, with or after right.
 */
s32 item_compare_sort_order(const ItemListNode* left, const ItemListNode* right, u32 comparison_arg)
{
    const ItemCreationCategoryRecord* first = static_cast<const ItemCreationCategoryRecord*>(left->value);
    const ItemCreationCategoryRecord* second = static_cast<const ItemCreationCategoryRecord*>(right->value);
    const ItemCreationCategoryDefinition* first_definition = &D_001B64F0[first->catalog_index];
    const ItemCreationCategoryDefinition* second_definition = &D_001B64F0[second->catalog_index];
    return first_definition->sort_order - second_definition->sort_order;
}

/**
 * @brief Create the item rows, factor widgets, description, prompts, cursor and scroll indicator.
 * @param associated Loaded resource slot.
 * @return One.
 */
s32 ItemInstanceListWindow::create_list_widgets(u32 associated)
{
    FieldMenuWindow::create_placed_container(associated, 0, 9, 2400, 20.0f, 83.0f, 0.0f);
    FieldMenuListNavigator::marker_tracks = 1;
    detail_container = new (0) LibContainer;
    lib_container_init(detail_container, 14, 20.0f, 83.0f, 0, 0.0f, 0);
    lib_queue_display_object(g_field_runtime, detail_container);
    LibScissorWidget* clip = new (0) LibScissorWidget;
    LibScissorWidget* reset = new (0) LibScissorWidget;
    panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 1, 0.0f, 0.0f, 590.0f, 370.0f, 88.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, panel);
    lib_panel_init_transform(panel, 1500.0f);
    lib_scissor_init_rectangle(clip, 16.0f, 16.0f, 600.0f, 140.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, clip);
    void* allocation = field_get_aligned_allocation(g_menu_runtime->resources, 14);

    for (s32 index = 0; index < 6; index++)
    {
        FieldResourceRecord* record = field_find_resource_record(g_menu_runtime->resources, 60);
        factor_marks[index] = new (0) ItemCreationOptionResourceDisplay;
        factor_marks[index]->image_buffer = allocation;
        factor_marks[index]->image_slot = 14;
        float y = 16.0f + 28.0f * static_cast<float>(index);
        factor_marks[index]->init_image_display(30.0f, y, record);
        ItemCreationOptionResourceDisplay* mark = factor_marks[index];
        mark->animation.scale_y = 0.95f;
        mark->animation.scale_x = 0.95f;
        mark->needs_redraw = 1;
        factor_marks[index]->enabled = 0;
        lib_container_attach_widget(FieldMenuWindow::window_container, factor_marks[index]);
        item_rows[index] = new (0) LibItemCodeWidget;
        lib_item_code_init_rectangle(item_rows[index], 60.0f, y, 323.99997f, 21.599998f, 100, 0, 0);
        item_rows[index]->set_scale(0.9f, 0.9f);
        LibItemCodeWidget* text = item_rows[index];
        text->unkfa = 1;
        text->needs_redraw = 1;
        text = item_rows[index];
        text->unk88 = -1.0f;
        text->needs_redraw = 1;
        item_rows[index]->enabled = 0;
        lib_container_attach_widget(FieldMenuWindow::window_container, item_rows[index]);
    }

    lib_scissor_init_reset(reset, 1);
    lib_container_attach_widget(FieldMenuWindow::window_container, reset);
    divider = new (0) LibMarker;
    lib_marker_init_rectangle(divider, 24.0f, 160.0f, 550.0f, 4.0f);
    LibMarker* marker = divider;
    marker->fill_color = 0xDC6464;
    marker->needs_redraw = 1;
    lib_container_attach_widget(FieldMenuWindow::window_container, divider);
    FieldRuntime* runtime = g_field_runtime;
    runtime->text_banks[1].resource_slot = associated;
    runtime->text_banks[1].base_key = ITEM_MSG_FIRST_FACTOR_NAME;
    s32 index;

    for (index = 0; index < 8; index++)
    {
        factors[index] = new (0) LibDetailCodeWidget;
        lib_detail_code_init_rectangle(factors[index], 0, 1, 0, 24.0f, static_cast<float>(175 + 22 * index), 0.0f, 0.0f);
        LibDetailCodeWidget* text = factors[index];
        text->draw_scale = 0.8f;
        text->draw_scale_y = 0.8f;
        text->needs_redraw = 1;
        factors[index]->visible = 0;
        lib_container_attach_widget(detail_container, factors[index]);
    }

    ItemController* owner = static_cast<ItemController*>(g_menu_runtime->callbacks->state);
    category_label = new (0) LibTextWidget;
    category_label->init_resource_rectangle(16.0f, 12.0f, 0.0f, 0.0f, associated, owner->selected_category + ITEM_MSG_CATEGORY_NAME_BASE, 0);
    LibTextWidget* text = category_label;
    text->unk88 = -1.0f;
    text->needs_redraw = 1;
    category_label->set_scale(0.8f, 0.8f);
    category_label->set_tint(ITEM_COLOR_HEADING);
    category_label->visible = 0;
    lib_container_attach_widget(FieldMenuWindow::window_container, category_label);
    selected_item = new (0) LibItemCodeWidget;
    lib_item_code_init_rectangle(selected_item, 24.0f, 34.0f, 561.6f, 31.199999f, 0, 0, 0);
    LibItemCodeWidget* code = selected_item;
    code->unkfc = owner->selected_item_type;
    code->unkfe = 0;
    code->needs_redraw = 1;
    selected_item->set_scale(1.3f, 1.3f);
    selected_item->visible = 0;
    lib_container_attach_widget(FieldMenuWindow::window_container, selected_item);

    if (owner->selected_category == ITEM_CATEGORY_VALUABLES)
    {
        LibTextWidget* name = new (0) LibTextWidget;
        name->init_resource_rectangle(24.0f, 34.0f, 0.0f, 0.0f, associated, owner->selected_item_type + ITEM_MSG_VALUABLE_NAME_BASE, 0);
        name->set_scale(1.3f, 1.3f);
        lib_container_attach_widget(FieldMenuWindow::window_container, name);
        description = new (0) LibTextWidget;
        description->init_resource_rectangle(24.0f, 78.0f, 534.0f, 66.0f, associated, owner->selected_item_type + ITEM_MSG_VALUABLE_DESCRIPTION_BASE, 0);
    }
    else
    {
        description = new (0) LibTextWidget;
        description->init_resource_rectangle(24.0f, 78.0f, 534.0f, 66.0f, associated, owner->selected_item_type + ITEM_MSG_ITEM_DESCRIPTION_BASE, 0);
    }

    description->set_horizontal_align(0);
    description->set_vertical_align(1);
    text = description;
    text->unk88 = -1.0f;
    text->needs_redraw = 1;
    description->set_scale(0.9f, 0.9f);
    description->visible = 0;
    lib_container_attach_widget(detail_container, description);
    factor_heading = new (0) LibTextWidget;
    factor_heading->init_resource_rectangle(16.0f, 150.0f, 0.0f, 0.0f, associated, ITEM_MSG_FACTOR_HEADING, 0);
    factor_heading->set_scale(0.8f, 0.8f);
    factor_heading->set_tint(ITEM_COLOR_HEADING);
    text = factor_heading;
    text->unk88 = -1.0f;
    text->needs_redraw = 1;
    factor_heading->visible = 0;
    lib_container_attach_widget(FieldMenuWindow::window_container, factor_heading);
    details_prompt = new (0) LibTextWidget;
    details_prompt->init_resource_rectangle(400.0f, 295.0f, 0.0f, 0.0f, associated, ITEM_MSG_DROP_DETAILS_PROMPT, 1);
    lib_container_attach_widget(detail_container, details_prompt);
    action_prompt = new (0) LibTextWidget;
    action_prompt->init_resource_rectangle(448.0f, 330.0f, 0.0f, 0.0f, associated, ITEM_MSG_BACK_USE_PROMPT, 1);
    lib_container_attach_widget(detail_container, action_prompt);
    FieldMenuListNavigator::cursor_origin_x = 28.0f;
    FieldMenuListNavigator::cursor_origin_y = 28.0f;
    FieldMenuListState::list_cursor = new (0) LibMovingWidget;
    lib_moving_widget_init_position(static_cast<LibMovingWidget*>(FieldMenuListState::list_cursor), 28.0f, 28.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, FieldMenuListState::list_cursor);
    FieldMenuListState::list_cursor->visible = 0;
    FieldMenuListState::scroll_indicator = new (0) LibListIndicator;
    lib_list_indicator_init(static_cast<LibListIndicator*>(FieldMenuListState::scroll_indicator), 558.0f, 14.0f, 140.0f, 10.0f, 0.0f);
    FieldMenuListState::scroll_indicator->visible = 0;
    lib_container_attach_widget(FieldMenuWindow::window_container, FieldMenuListState::scroll_indicator);
    configure_list_layout(&static_cast<FieldMenuListState&>(*this), 1, 6, 378, 28);
    FieldMenuListNavigator::enabled_directions = 3;
    input_active = 0;
    refresh_pending = 0;
    set_input_active(1);
    set_list_visible(1, 1);
    refresh_instances(1);
    return 1;
}

/**
 * @brief Recount the items and clamp the cursor, or open the details for a valuable.
 * @param reset Nonzero to move the cursor back to the first row.
 */
void ItemInstanceListWindow::refresh_instances(s32 reset)
{
    list_entry_count = 0;
    ItemController* owner = static_cast<ItemController*>(g_menu_runtime->callbacks->state);

    u32 item_type = owner->selected_item_type;

    if (owner->selected_category == ITEM_CATEGORY_VALUABLES)
    {
        s32 key = g_item_valuable_models[static_cast<u16>(item_type)] + 0x88;

        if (model == 0)
        {
            model = new (0) FieldStatusModelWindow;
            model->request_resource(key);
            model->animating = 1;
            model->replace_camera(g_menu_runtime->field_camera);
            model->attach_display();

            if (reinterpret_cast<ItemDisplaySettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1))->widescreen != 0)
            {
                model->start_orbit(0.5235988f, 600.0f, 0.34906584f, 120.0f, 35.0f);
            }
            else
            {
                model->start_orbit(0.5235988f, 500.0f, 0.34906584f, 90.0f, 50.0f);
            }

            g_update_list->append_node(model, -1);
        }

        details_shown = 1;
        details_prompt->visible = 0;
        lib_text_set_resource(details_prompt, owner->get_resource_slot(), ITEM_MSG_DROP_DETAILS_PROMPT, 0);
        LibTextWidget* prompt = action_prompt;
        prompt->rect.x = 518.0f;
        prompt->needs_redraw = 1;
        lib_text_set_resource(action_prompt, owner->get_resource_slot(), ITEM_MSG_DETAILS_BACK_PROMPT, 0);
        selected_item->visible = 0;
        FieldMenuListState::list_cursor->enabled = 0;
        FieldMenuListState::scroll_indicator->enabled = 0;
        LibWidget* marker = divider;
        marker->rect.y = 66.0f;
        marker->needs_redraw = 1;
    }
    else
    {
        ItemCreationAllocationRecord* records[99];
        list_entry_count = lib_collect_unequipped_allocations(g_game_state, records, static_cast<u16>(item_type));
        s32 visible = list_entry_count;

        if (visible >= 5)
        {
            visible = 5;
        }

        s32 start = top_row;

        if (list_entry_count < start + 5)
        {
            start = list_entry_count - 5;
        }

        if (start < 0)
        {
            start = 0;
        }

        s32 selected = cursor_cell;

        if (selected >= visible)
        {
            selected = visible - 1;
        }

        if (selected < 0)
        {
            selected = 0;
        }

        if (reset != 0)
        {
            selected = 0;
            start = 0;
        }

        configure_list_layout(&static_cast<FieldMenuListState&>(*this), 1, visible, 378, 28);
        configure_selection(list_entry_count, start, selected);
    }
}

/**
 * @brief Close the window and return to the instance list.
 * @return Zero while input is blocked, otherwise two.
 */
u8 ItemDropConfirmWindow::on_cancel()
{
    if (is_input_locked())
    {
        return 0;
    }

    ItemController* owner = static_cast<ItemController*>(g_menu_runtime->callbacks->state);
    owner->remove_child(this);
    ItemInstanceListWindow* window = static_cast<ItemInstanceListWindow*>(get_parent_window());
    window->detail_container->visible = 1;
    owner->set_focus_window(window);
    return 2;
}

/**
 * @brief Drop the selected item on Yes, then return to the instance list or the type list.
 * @return Zero while input is blocked, the back result when No is selected, otherwise one.
 */
u8 ItemDropConfirmWindow::on_confirm()
{
    if (is_input_locked())
    {
        return 0;
    }

    if (grid != 0 && grid->selected != 0)
    {
        return on_cancel();
    }

    ItemController* owner = static_cast<ItemController*>(g_menu_runtime->callbacks->state);
    func_0040C9F0(g_game_state, lib_allocation_get_identifier(owner->selected_allocation));
    ItemCreationAllocationRecord* records[99];
    u16 identifier = owner->selected_allocation->definition_index();

    if (lib_collect_unequipped_allocations(g_game_state, records, identifier + 1) == 0)
    {
        owner->remove_child(this);
        owner->remove_child(get_parent_window());
        ItemTypeListWindow* list = static_cast<ItemTypeListWindow*>(static_cast<ItemInstanceListWindow*>(get_parent_window())->get_parent_window());
        list->rebuild_list(0, -1);
        list->set_list_visible(1, 1);
        g_menu_runtime->callbacks->state->set_focus_window(list);
    }
    else
    {
        owner->remove_child(this);
        ItemInstanceListWindow* window = static_cast<ItemInstanceListWindow*>(get_parent_window());
        window->detail_container->visible = 1;
        window->refresh_instances(0);
        owner->set_focus_window(window);
    }

    return 1;
}

/** @brief Destroy the window. */
ItemDropConfirmWindow::~ItemDropConfirmWindow()
{
}

/** @brief Enable the Yes/No grid while this is the focused window. */
void ItemDropConfirmWindow::update()
{
    void* active = g_menu_runtime->callbacks->state->get_focus_window();
    set_grid_visible(this->grid, active == this);
    g_menu_runtime->callbacks->state->get_focus_window();
}

/**
 * @brief Create the panels, the title and question, and the Yes/No grid.
 * @param associated Resource source word.
 * @return One.
 */
s32 ItemDropConfirmWindow::create_widgets(u32 associated)
{
    LibPanel* panel;
    LibTextWidget* text;
    FieldGridSelector* grid;
    LibWidgetColors4C5590 colors;
    FieldMenuWindow::create_container(associated, 145.0f, 170.0f, 13);
    panel = allocate_panel();
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 350.0f, 176.0f, 88.0f);
    lib_container_attach_widget(this->window_container, panel);
    panels.append(panel);
    panel = allocate_panel();
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 350.0f, 48.0f, 88.0f);
    lib_container_attach_widget(this->window_container, panel);
    colors = g_item_drop_title_colors;
    lib_panel_set_colors(panel, &colors);
    panels.append(panel);
    text = allocate_text_widget();
    text->init_resource_rectangle(0.0f, 12.0f, 350.0f, 48.0f, associated, ITEM_MSG_DROP_TITLE, 0);
    set_text_mode(text, 1);
    lib_container_attach_widget(this->window_container, text);
    text = allocate_text_widget();
    text->init_resource_rectangle(0.0f, 64.0f, 350.0f, 64.0f, associated, ITEM_MSG_DROP_QUESTION, 0);
    set_text_mode(text, 1);
    lib_container_attach_widget(this->window_container, text);
    this->yes_text = allocate_text_widget();
    this->no_text = allocate_text_widget();
    this->yes_text->init_resource_rectangle(122.0f, 132.0f, 0.0f, 0.0f, associated, ITEM_MSG_YES, 0);
    lib_container_attach_widget(this->window_container, this->yes_text);
    this->no_text->init_resource_rectangle(212.0f, 132.0f, 0.0f, 0.0f, associated, ITEM_MSG_NO, 0);
    lib_container_attach_widget(this->window_container, this->no_text);
    grid = new (0) FieldGridSelector;
    this->grid = grid;
    this->grid->set_grid_dimensions(2, 1);
    this->grid->set_grid_spacing(80.0f, 0.0f);
    this->grid->layout = 0;
    this->grid->position_grid(1, 265.0f, 302.0f);
    this->grid->draws_enabled = 0;
    grids.append(this->grid);

    if (this->grid->selected != 0)
    {
        set_text_color(this->yes_text, ITEM_COLOR_NORMAL);
        set_text_color(this->no_text, ITEM_COLOR_SELECTED);
    }
    else
    {
        set_text_color(this->yes_text, ITEM_COLOR_SELECTED);
        set_text_color(this->no_text, ITEM_COLOR_NORMAL);
    }

    return 1;
}

/**
 * @brief Ask whether to drop the highlighted item.
 * @return Zero while the details are shown, three for an item that can't be dropped, otherwise one.
 */
u8 ItemInstanceListWindow::on_square()
{
    if (details_shown != 0)
    {
        return 0;
    }

    ItemCreationAllocationRecord* records[99];
    ItemController* owner = static_cast<ItemController*>(g_menu_runtime->callbacks->state);
    s32 count = lib_collect_unequipped_allocations(g_game_state, records, (u16)owner->selected_item_type);
    s32 selected = selected_index;

    if (count != 0 && selected >= 0)
    {
        ItemCreationAllocationRecord* allocation = records[selected];
        u16 identifier = allocation->definition_index();

        if (item_definition_unsellable(&D_001B64F0[identifier]) == 0)
        {
            ItemDropConfirmWindow* window = new (0) ItemDropConfirmWindow;
            window->create_widgets(owner->get_resource_slot());
            window->set_parent_window(this);
            owner->add_child(window);
            owner->set_focus_window(window);
        }
        else
        {
            return 3;
        }
    }

    return 1;
}

/** @brief Detach the panel and destroy the window. */
ItemInstanceListWindow::~ItemInstanceListWindow()
{
    if (panel != 0)
    {
        lib_panel_detach(panel);
    }
}

/** @brief Release the detail container and the window's widgets. */
void ItemInstanceListWindow::destroy_window()
{
    detail_container->destroy();
    FieldMenuWindow::destroy_window();
}

/** @brief Turn the details model back, down to zero. */
void ItemInstanceListWindow::on_down_repeat()
{
    if (this->details_shown != 0)
    {
        FieldStatusModelWindow* angle = this->model;

        if (angle != 0)
        {
            float value = angle->orbit[2];
            value -= MODEL_TURN_STEP;

            if (value < 0.0f)
            {
                value = 0.0f;
            }

            angle->orbit[2] = value;
        }
    }
}

/** @brief Turn the details model, up to thirty degrees. */
void ItemInstanceListWindow::on_up_repeat()
{
    if (this->details_shown != 0)
    {
        FieldStatusModelWindow* angle = this->model;

        if (angle != 0)
        {
            float value = angle->orbit[2];
            value += MODEL_TURN_STEP;

            if (value > MODEL_TURN_LIMIT)
            {
                value = MODEL_TURN_LIMIT;
            }

            angle->orbit[2] = value;
        }
    }
}

/**
 * @brief Show or hide the rows and the cursor.
 * @param rows Visibility of each item row and its factor marks.
 * @param cursor Nonzero shows the cursor and indicator at full brightness; zero hides them and dims the cursor.
 */
void ItemInstanceListWindow::set_list_visible(u32 value, u32 alternate)
{
    item_rows[0]->visible = value;
    factor_marks[0]->visible = value;
    item_rows[1]->visible = value;
    factor_marks[1]->visible = value;
    item_rows[2]->visible = value;
    factor_marks[2]->visible = value;
    item_rows[3]->visible = value;
    factor_marks[3]->visible = value;
    item_rows[4]->visible = value;
    factor_marks[4]->visible = value;
    item_rows[5]->visible = value;
    factor_marks[5]->visible = value;

    if (panel != 0)
    {
        panel->visible = 1;
    }

    if (FieldMenuListNavigator::list_cursor != 0)
    {
        FieldMenuListNavigator::list_cursor->visible = alternate;

        if (alternate != 0)
        {
            LibMovingWidget* control = static_cast<LibMovingWidget*>(FieldMenuListNavigator::list_cursor);
            control->LibMovementState::alpha = 128.0f;
            control->needs_redraw = 1;
        }
        else
        {
            LibMovingWidget* control = static_cast<LibMovingWidget*>(FieldMenuListNavigator::list_cursor);
            control->LibMovementState::alpha = 64.0f;
            control->needs_redraw = 1;
        }
    }

    if (FieldMenuListNavigator::scroll_indicator != 0)
    {
        FieldMenuListNavigator::scroll_indicator->visible = alternate;
    }
}

/**
 * @brief Position the rows.
 * @param start Vertical offset.
 */
void ItemInstanceListWindow::set_scroll_position(float offset)
{
    ItemController* controller = static_cast<ItemController*>(g_menu_runtime->callbacks->state);

    if (controller->selected_category != ITEM_CATEGORY_VALUABLES)
    {
        float y = 16.0f + offset;

        s32 row = 0;

        do
        {
            LibWidget* screen = item_rows[row];
            screen->rect.y = y;
            screen->needs_redraw = 1;
            screen = factor_marks[row];
            screen->rect.y = y;
            screen->needs_redraw = 1;
            y += 28.0f;
            row++;
        } while (row < 6);
    }
}

/**
 * @brief Fill the visible rows.
 * @param start First list index.
 */
void ItemInstanceListWindow::refresh_rows(s32 start)
{
    ItemCreationAllocationRecord* records[99];
    ItemController* owner = static_cast<ItemController*>(g_menu_runtime->callbacks->state);

    if (owner->selected_category != ITEM_CATEGORY_VALUABLES)
    {
        u32 item_type = owner->selected_item_type;
        s32 index;
        memset_guess(records, 0, sizeof(records));
        list_entry_count = lib_collect_unequipped_allocations(g_game_state, records, (u16)item_type);

        for (index = 0; index < 6; index++)
        {
            if (records[start + index] != 0)
            {
                LibItemCodeWidget* row = item_rows[index];
                u8 modification = records[start + index]->modification_number;
                s32 factor_count = 0;
                s32 slot;
                void* allocation;
                FieldResourceRecord* record;
                row->unkfc = item_type;
                row->unkfe = modification;
                row->needs_redraw = 1;

                for (slot = 0; slot < 8; slot++)
                {
                    u16 factor = lib_allocation_factor(records[start + index], slot);

                    // Factor 700 marks an empty slot, like zero.
                    if (factor != 0 && factor != 700)
                    {
                        factor_count++;
                    }
                }

                allocation = field_get_aligned_allocation(g_menu_runtime->resources, 14);
                record = field_find_resource_record(g_menu_runtime->resources, factor_count + 60);
                replace_image(factor_marks[index], allocation, record, 14);
                item_rows[index]->enabled = 1;
                factor_marks[index]->enabled = 1;
            }
            else
            {
                item_rows[index]->enabled = 0;
                factor_marks[index]->enabled = 0;
            }
        }
    }
}

/**
 * @brief Show or hide the details for the highlighted item.
 * @return Zero.
 */
u8 ItemInstanceListWindow::on_triangle()
{
    ItemController* owner = static_cast<ItemController*>(g_menu_runtime->callbacks->state);

    if (owner->selected_category == ITEM_CATEGORY_VALUABLES)
    {
        return 0;
    }

    if (details_shown != 0)
    {
        model->cancel_request();
        closing_details = 1;
        resident_sound_play(g_sound, 2, 0, 0, 0x7F, 0x40, 0);
    }
    else
    {
        ItemCreationAllocationRecord* records[99];
        s32 count = lib_collect_unequipped_allocations(g_game_state, records, (u16)owner->selected_item_type);
        s32 selected = selected_index;

        if (count != 0 && selected >= 0)
        {
            u16 identifier = records[selected]->definition_index();
            s32 key = (u16)D_001B64F0[identifier].model_index + 0x88;

            if (model == 0)
            {
                model = new (0) FieldStatusModelWindow;
                model->request_resource(key);
                model->animating = 1;
                model->replace_camera(g_menu_runtime->field_camera);
                model->attach_display();

                if (reinterpret_cast<ItemDisplaySettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1))->widescreen != 0)
                {
                    model->start_orbit(0.5235988f, 600.0f, 0.34906584f, 120.0f, 35.0f);
                }
                else
                {
                    model->start_orbit(0.5235988f, 500.0f, 0.34906584f, 90.0f, 50.0f);
                }

                g_update_list->append_node(model, -1);
            }

            details_shown = 1;
            details_prompt->visible = 0;
            lib_text_set_resource(details_prompt, owner->get_resource_slot(), ITEM_MSG_DROP_DETAILS_PROMPT, 0);
            LibTextWidget* text = action_prompt;
            text->rect.x = 425.0f;
            text->rect.y = 337.0f;
            text->needs_redraw = 1;
            lib_text_set_resource(action_prompt, owner->get_resource_slot(), ITEM_MSG_SWITCH_BACK_PROMPT, 0);
            resident_sound_play(g_sound, 1, 0, 0, 0x7F, 0x40, 0);
        }
    }

    return 0;
}

/**
 * @brief Close the details, or return to the type list.
 * @return Two.
 */
u8 ItemInstanceListWindow::on_cancel()
{
    if (details_shown != 0)
    {
        if (model != 0)
        {
            model->cancel_request();
            closing_details = 1;
        }

        return 2;
    }

    ItemController* owner = static_cast<ItemController*>(g_menu_runtime->callbacks->state);
    owner->remove_child(this);
    ItemTypeListWindow* list = static_cast<ItemTypeListWindow*>(get_parent_window());
    list->rebuild_list(0, -1);
    list->set_list_visible(1, 1);
    g_menu_runtime->callbacks->state->set_focus_window(list);
    return 2;
}

/**
 * @brief Open the instance list for the highlighted item type.
 * @return Three for an empty list, zero without a controller or for Valuables, otherwise one.
 */
u8 ItemTypeListWindow::on_confirm()
{
    if (list_entry_count == 0)
    {
        return 3;
    }

    if (controller == 0)
    {
        return 0;
    }

    ItemInstanceListWindow* window = new (0) ItemInstanceListWindow;
    window->create_list_widgets(controller->get_resource_slot());
    window->set_parent_window(this);
    controller->add_child(window);
    controller->set_focus_window(window);

    if (FieldMenuListNavigator::list_cursor != 0)
    {
        LibMovingWidget* selector = static_cast<LibMovingWidget*>(FieldMenuListNavigator::list_cursor);
        selector->LibMovementState::alpha = 64.0f;
        selector->needs_redraw = 1;
    }

    if (controller->selected_category == ITEM_CATEGORY_VALUABLES)
    {
        resident_sound_play(g_sound, 1, 0, 0, 0x7F, 0x40, 0);
        return 0;
    }

    return 1;
}

/**
 * @brief Create the row widgets, the clip region, the cursor and the scroll indicator.
 * @param associated Resource source word.
 * @return One.
 */
s32 ItemTypeListWindow::create_list_widgets(u32 associated)
{
    FieldMenuListNavigator::pad30[0] = 1;
    FieldMenuListNavigator::marker_tracks = 1;
    FieldMenuWindow::create_placed_container(associated, 0, 9, 0x708, 216.0f, 72.0f, 0.0f);
    LibScissorWidget* clip = new (0) LibScissorWidget;
    LibScissorWidget* reset = new (0) LibScissorWidget;
    lib_scissor_init_rectangle(clip, 18.0f, 14.0f, 378.0f, 366.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, clip);

    for (s32 index = 0; index < 14; index++)
    {
        row_texts[index] = new (0) LibTextWidget;
        separators[index] = new (0) LibTextWidget;
        counts[index] = new (0) LibNumberWidget;
        float y = 16.0f + 28.0f * (float)index;
        reinterpret_cast<LibTextWidget*>(row_texts[index])->init_resource_rectangle(22.0f, y, 0.0f, 0.0f, associated, ITEM_MSG_ITEM_NAME_BASE, 0);
        separators[index]->init_resource_rectangle(326.0f, y - 4.0f, 0.0f, 0.0f, associated, ITEM_MSG_SEPARATOR, 1);
        lib_numeric_widget_init_rectangle(counts[index], index, associated, 1, 334.0f, y, 28.0f, 24.0f);

        LibDrawWidget* name = static_cast<LibDrawWidget*>(row_texts[index]);
        name->unk88 = -1.0f;
        name->needs_redraw = 1;
        static_cast<LibDrawWidget*>(row_texts[index])->set_scale(0.9f, 0.9f);
        lib_container_attach_widget(FieldMenuWindow::window_container, row_texts[index]);
        lib_container_attach_widget(FieldMenuWindow::window_container, separators[index]);
        lib_container_attach_widget(FieldMenuWindow::window_container, counts[index]);
    }

    lib_scissor_init_reset(reset, 1);
    lib_container_attach_widget(FieldMenuWindow::window_container, reset);
    FieldMenuListNavigator::cursor_origin_x = 20.0f;
    FieldMenuListNavigator::cursor_origin_y = 28.0f;
    FieldMenuListNavigator::list_cursor = new (0) LibMovingWidget;
    lib_moving_widget_init_position(static_cast<LibMovingWidget*>(FieldMenuListNavigator::list_cursor), 20.0f, 28.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, FieldMenuListNavigator::list_cursor);
    FieldMenuListNavigator::list_cursor->visible = 0;
    FieldMenuListNavigator::scroll_indicator = new (0) LibListIndicator;
    lib_list_indicator_init(static_cast<LibListIndicator*>(FieldMenuListNavigator::scroll_indicator), 376.0f, 16.0f, 362.0f, 10.0f, 0.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, FieldMenuListNavigator::scroll_indicator);
    configure_list_layout(&static_cast<FieldMenuListState&>(*this), 1, 13, 378, 28);
    FieldMenuListNavigator::enabled_directions = 3;
    input_active = 0;
    refresh_pending = 0;
    set_list_visible(1, 0);
    rebuild_list(1, 0);
    return 1;
}

/** @brief Called once the position reaches the target; the base version does nothing. */
void LibMovementState::on_arrived()
{
}

/** @brief Process list input, publish the highlighted item type and move the row marker. */
void ItemTypeListWindow::update()
{
    if (g_menu_runtime->callbacks->state->get_focus_window() == this)
    {
        FieldMenuListWindow::update();

        if (FieldMenuListNavigator::list_category == ITEM_CATEGORY_VALUABLES)
        {
            s16 selected = selected_index;

            if (selected >= 0)
            {
                ItemController* owner = controller;
                s32 entry;

                if (selected >= owner->valuable_count)
                {
                    entry = -1;
                }
                else
                {
                    entry = owner->valuables[selected];
                }

                owner->selected_item_type = entry;
            }
        }
        else
        {
            ItemListNode* node = item_types.at(selected_index);

            if (node != 0)
            {
                ItemCreationCategoryRecord* record = static_cast<ItemCreationCategoryRecord*>(node->value);
                controller->selected_item_type = (u16)(record->catalog_index + 1);
            }
        }

        if (selected_index >= 0 && list_entry_count != 0)
        {
            LibDrawWidget* display = static_cast<LibDrawWidget*>(row_texts[cursor_cell]);
            set_selection_marker(display, display->tint);
        }
        else
        {
            set_selection_marker(0, ITEM_COLOR_NORMAL);
        }
    }
    else
    {
        set_selection_marker(0, ITEM_COLOR_NORMAL);
    }
}

/**
 * @brief Fill the visible rows with names and counts.
 * @param start First list index.
 */
void ItemTypeListWindow::refresh_rows(s32 start)
{
    if (controller != 0)
    {
        if (FieldMenuListNavigator::list_category == ITEM_CATEGORY_VALUABLES)
        {
            for (s32 index = 0; index < 14; index++)
            {
                s32 entry;

                if (index + start >= controller->valuable_count)
                {
                    entry = -1;
                }
                else
                {
                    entry = controller->valuables[start + index];
                }

                if (entry >= 0)
                {
                    lib_text_set_resource(reinterpret_cast<LibTextWidget*>(row_texts[index]), get_resource_slot(), entry + ITEM_MSG_VALUABLE_NAME_BASE, 0);
                    static_cast<LibDrawWidget*>(row_texts[index])->set_tint(ITEM_COLOR_NORMAL);
                    LibNumberWidget* numeric = counts[index];
                    numeric->numeric_value = 1;
                    numeric->needs_redraw = 1;
                    row_texts[index]->enabled = 1;
                    counts[index]->enabled = 1;
                    separators[index]->enabled = 1;
                }
                else
                {
                    row_texts[index]->enabled = 0;
                    counts[index]->enabled = 0;
                    separators[index]->enabled = 0;
                }
            }
        }
        else
        {
            ItemListNode* node = item_types.at(start);

            for (s32 index = 0; index < 14; index++)
            {
                if (node != 0)
                {
                    s32 text_key;
                    ItemCreationCategoryRecord* record = static_cast<ItemCreationCategoryRecord*>(node->value);

                    if (record != 0)
                    {
                        s32 identifier = (u16)(record->catalog_index + 1);
                        text_key = identifier + ITEM_MSG_ITEM_NAME_BASE;

                        if ((new_item_types[identifier / 32] & (1 << (identifier % 32))) != 0)
                        {
                            static_cast<LibDrawWidget*>(row_texts[index])->set_tint(ITEM_COLOR_NEW_ITEM);
                        }
                        else
                        {
                            static_cast<LibDrawWidget*>(row_texts[index])->set_tint(ITEM_COLOR_NORMAL);
                        }

                        lib_text_set_resource(reinterpret_cast<LibTextWidget*>(row_texts[index]), get_resource_slot(), text_key, 0);
                        LibNumberWidget* numeric = counts[index];
                        numeric->numeric_value = record->inventory_count;
                        numeric->needs_redraw = 1;
                        row_texts[index]->enabled = 1;
                        counts[index]->enabled = 1;
                        separators[index]->enabled = 1;
                    }

                    node = node->next;
                }
                else
                {
                    row_texts[index]->enabled = 0;
                    counts[index]->enabled = 0;
                    separators[index]->enabled = 0;
                }
            }
        }
    }
}

/** @brief Destroy the item type list and the Field window. */
ItemTypeListWindow::~ItemTypeListWindow()
{
}

/**
 * @brief Turn the list's input handling on or off.
 * @param value Nonzero to take input.
 */
void FieldMenuListWindow::set_input_active(u8 value)
{
    input_active = value;
}

/**
 * @brief Toggle sorting and refresh the visible rows.
 * @return Zero for Valuables, otherwise one.
 */
u8 ItemTypeListWindow::on_square()
{
    if (this->FieldMenuListNavigator::list_category == ITEM_CATEGORY_VALUABLES)
    {
        return 0;
    }

    this->sort_enabled = !this->sort_enabled;

    if (this->sort_enabled != 0)
    {
        this->item_types.sort(item_compare_sort_order, 0, 1);
    }
    else
    {
        this->rebuild_list(0, -1);
    }

    this->refresh_rows(this->top_row);
    return 1;
}

/**
 * @brief Hide the cursor and return to the category window.
 * @return Two.
 */
u8 ItemTypeListWindow::on_cancel()
{
    this->set_list_visible(0, 0);
    FieldMenuWindow* associated = static_cast<FieldMenuWindow*>(this->get_parent_window());
    associated->on_focus_returned();
    g_menu_runtime->callbacks->state->set_focus_window(associated);
    return 2;
}

/**
 * @brief Show or hide the cursor.
 * @param unused Unused.
 * @param cursor Nonzero shows the cursor at full brightness; zero hides it and dims it.
 */
void ItemTypeListWindow::set_list_visible(u32 unused, u32 cursor)
{
    if (FieldMenuListNavigator::list_cursor != 0)
    {
        FieldMenuListNavigator::list_cursor->visible = cursor;

        if (cursor != 0)
        {
            LibMovingWidget* control = static_cast<LibMovingWidget*>(FieldMenuListNavigator::list_cursor);
            control->LibMovementState::alpha = 128.0f;
            control->needs_redraw = 1;
        }
        else
        {
            LibMovingWidget* control = static_cast<LibMovingWidget*>(FieldMenuListNavigator::list_cursor);
            control->LibMovementState::alpha = 64.0f;
            control->needs_redraw = 1;
        }
    }
}

/**
 * @brief Position the row widgets.
 * @param start Base vertical coordinate.
 */
void ItemTypeListWindow::set_scroll_position(float start)
{
    s32 index;
    float value = start + 16.0f;

    for (index = 0; index < 14; index++)
    {
        LibWidget* slot = row_texts[index];
        slot->rect.x = 24.0f;
        slot->rect.y = value;
        slot->needs_redraw = 1;
        slot = separators[index];
        slot->rect.x = 326.0f;
        slot->rect.y = value;
        slot->needs_redraw = 1;
        slot = counts[index];
        slot->rect.x = 334.0f;
        slot->rect.y = value;
        slot->needs_redraw = 1;
        value += 28.0f;
    }
}

/**
 * @brief Create and attach the panel.
 * @param associated Resource source word.
 * @return One.
 */
s32 ItemListPanel::create_widgets(u32 associated)
{
    LibPanel* panel;
    FieldMenuWindow::create_placed_container(associated, 0, 9, 0x578, 204.0f, 72.0f, 0.0f);
    panel = allocate_panel();
    lib_panel_init_rectangle(panel, 1, 0.0f, 0.0f, 412.0f, 396.0f, 88.0f);
    lib_container_attach_widget(this->window_container, panel);
    return 1;
}

/** @brief Destroy the panel window. */
ItemListPanel::~ItemListPanel()
{
}

/** @brief Restore the selector brightness. */
void ItemCategoryWindow::on_focus_returned()
{
    set_selector_brightness(selector, 128.0f);
}

/**
 * @brief Handle Back by setting window state one with flag 0x80.
 * @return Two.
 */
u8 ItemCategoryWindow::on_cancel()
{
    this->set_state(1, 0x80);
    return 2;
}

/**
 * @brief Enter the type list for the highlighted category.
 * @return Zero while the selector is missing or idle, otherwise one.
 */
u8 ItemCategoryWindow::on_confirm()
{
    if (selector == 0)
    {
        return 0;
    }

    bool idle = !selector->LibMovementState::arrived;

    if (idle)
    {
        return 0;
    }

    set_selector_brightness(selector, 64.0f);

    u16 selected = selector->get_selection();
    type_list->set_list_visible(1, 1);
    type_list->set_input_active(1);

    if (selected == ITEM_CATEGORY_VALUABLES)
    {
        if (controller->control_help_window != 0)
        {
            controller->control_help_window->prompts[0]->visible = 0;
        }
    }
    else
    {
        ItemController* owner;
        ItemControlHelpWindow* control_help = controller->control_help_window;

        if (control_help != 0)
        {
            owner = static_cast<ItemController*>(g_menu_runtime->callbacks->state);
            lib_text_set_resource(control_help->prompts[0], owner->get_resource_slot(), ITEM_MSG_SORT_PROMPT, 0);
            lib_text_set_resource(control_help->prompts[1], owner->get_resource_slot(), ITEM_MSG_BACK_PROMPT, 0);
            lib_text_set_resource(control_help->prompts[2], owner->get_resource_slot(), ITEM_MSG_SELECT_PROMPT, 0);
            control_help->prompts[0]->visible = 1;
        }
    }

    if (g_menu_runtime->runtime != 0)
    {
        g_menu_runtime->runtime->unk9a = 1;
    }

    g_menu_runtime->callbacks->state->set_focus_window(type_list);
    return 1;
}

/** @brief Move down a category, then update the highlight, the help line and the type list. */
void ItemCategoryWindow::on_down_repeat()
{
    if (selector != 0 && selector->move_selection(1) != 1)
    {
        u16 selected = selector->get_selection();
        s16 row = selected;

        if (selector != 0)
        {
            for (s32 index = 0; index < label_count; index++)
            {
                LibTextWidget* label = static_cast<LibTextWidget*>(texts.at(index)->value);

                if (index == row)
                {
                    set_text_color(label, ITEM_COLOR_SELECTED);
                    highlight->set_underline_target(label);
                }
                else
                {
                    set_text_color(label, ITEM_COLOR_NORMAL);
                }
            }
        }

        s16 key = selected + ITEM_MSG_CATEGORY_HELP_BASE;
        set_item_window_message(controller->help_window, key);
        type_list->rebuild_list(1, selector->get_selection());
        type_list->set_list_visible(1, 0);
    }
}

/** @brief Move up a category, then update the highlight, the help line and the type list. */
void ItemCategoryWindow::on_up_repeat()
{
    if (selector != 0 && selector->move_selection(0) != 1)
    {
        u16 selected = selector->get_selection();
        s16 row = selected;

        if (selector != 0)
        {
            for (s32 index = 0; index < label_count; index++)
            {
                LibTextWidget* label = static_cast<LibTextWidget*>(texts.at(index)->value);

                if (index == row)
                {
                    set_text_color(label, ITEM_COLOR_SELECTED);
                    highlight->set_underline_target(label);
                }
                else
                {
                    set_text_color(label, ITEM_COLOR_NORMAL);
                }
            }
        }

        s16 key = selected + ITEM_MSG_CATEGORY_HELP_BASE;
        set_item_window_message(controller->help_window, key);
        type_list->rebuild_list(1, selector->get_selection());
        type_list->set_list_visible(1, 0);
    }
}

/** @brief Publish the highlighted category and hide the Sort prompt while this window is focused. */
void ItemCategoryWindow::update()
{
    if (g_menu_runtime->callbacks->state->get_focus_window() == this)
    {
        ItemController* owner = static_cast<ItemController*>(g_menu_runtime->callbacks->state);
        owner->selected_category = selector->get_selection();

        if (owner->control_help_window != 0)
        {
            owner->control_help_window->prompts[0]->visible = 0;
        }
    }
}

/**
 * @brief Create the panel, the category labels and icons, the selector and its highlight.
 * @param associated Resource source word.
 * @return Zero when the type list window is missing, otherwise one.
 */
s32 ItemCategoryWindow::create_widgets(u32 associated)
{
    type_list = static_cast<ItemTypeListWindow*>(get_next_window());

    if (type_list == 0)
    {
        return 0;
    }

    FieldMenuWindow::create_placed_container(associated, 0, 9, 0x708, 16.0f, 72.0f, 0.0f);
    LibPanel* panel = allocate_panel();
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 192.0f, 288.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    label_count = 10;

    for (s32 index = 0; index < label_count; index++)
    {
        LibTextWidget* label = allocate_text_widget();
        float y = 16.0f + 26.0f * static_cast<float>(index);
        label->init_resource_rectangle(42.0f, y, 0.0f, 0.0f, associated, index + ITEM_MSG_CATEGORY_NAME_BASE, 0);
        label->unk88 = -1.0f;
        label->needs_redraw = 1;
        label->set_scale(0.9f, 0.9f);
        lib_container_attach_widget(window_container, label);
        texts.append(label);

        ItemCreationOptionResourceDisplay* icon = new (0) ItemCreationOptionResourceDisplay;
        void* allocation = field_get_aligned_allocation(g_menu_runtime->resources, 14);
        FieldResourceRecord* record = field_find_resource_record(g_menu_runtime->resources, index + 50);
        icon->image_buffer = allocation;
        icon->image_slot = 14;
        icon->init_image_display(16.0f, y, record);
        lib_container_attach_widget(window_container, icon);
    }

    selector = new (0) FieldSelectionWidget;
    // TODO: Binding the row top through a reference is the only way I found to get the original's constant order.
    const float& top = 28.0f;
    SelectorColumns columns = SELECTOR_SINGLE_COLUMN;
    selector->setup_selection_grid(columns, label_count, 1, 0, 1, 20.0f, top, 0.0f, 26.0f);
    lib_container_attach_widget(window_container, selector);

    LibTextWidget* first_label = static_cast<LibTextWidget*>(texts.at(0)->value);
    highlight = new (0) FieldTextUnderline;
    highlight->init_text_underline(first_label, ITEM_COLOR_SELECTED);
    lib_container_attach_widget(window_container, highlight);

    if (selector != 0)
    {
        for (s32 index = 0; index < label_count; index++)
        {
            LibTextWidget* label = static_cast<LibTextWidget*>(texts.at(index)->value);

            if (index == 0)
            {
                set_text_color(label, ITEM_COLOR_SELECTED);
                highlight->set_underline_target(label);
            }
            else
            {
                set_text_color(label, ITEM_COLOR_NORMAL);
            }
        }
    }

    return 1;
}

/** @brief Destroy the window. */
ItemCategoryWindow::~ItemCategoryWindow()
{
}

/** @brief Hold the help line at its start for 120 frames, then scroll it left and wrap. */
void ItemHelpWindow::update()
{
    LibTextWidget* display = this->text_display;
    float x = display->rect.x;
    float y = display->rect.y;
    float width = display->rect.width;
    float height = display->rect.height;

    if (this->scrolling == 0)
    {
        set_text_bounds(display, this->start_x, y, width, height);
        this->delay_frames++;

        if (!((float)this->delay_frames <= 120.0f))
        {
            this->delay_frames = 0;
            this->scrolling = 1;
        }

        return;
    }

    float left = this->clip_x;
    x -= 108.0f * g_frame_seconds;

    if (x < left - (float)this->scroll_extent)
    {
        x = 2.0f + (left + this->clip_width);
    }

    set_text_bounds(display, x, y, width, height);
}

/**
 * @brief Show a help line and restart its hold, for keys in this overlay's help range.
 * @param text_key Message key; only keys 7020 through 7034 are accepted.
 */
void ItemHelpWindow::show_help(s32 text_key)
{
    if (text_key >= ITEM_MSG_CATEGORY_HELP_BASE && text_key < ITEM_MSG_HELP_END)
    {
        scrolling = 0;
        delay_frames = 0;
        lib_text_set_resource(text_display, get_resource_slot(), text_key, 1);
        scroll_extent = (s32)lib_text_measure_bounds(text_display)->width + 6;
    }
}

/**
 * @brief Create the title, the caption and the clipped help line, then show the first line.
 * @param associated Resource source word.
 * @return Zero when a widget couldn't be allocated, otherwise one.
 */
s32 ItemHelpWindow::create_widgets(u32 associated)
{
    FieldMenuWindow::create_placed_container(associated, 0, 9, 0x578, 16.0f, 16.0f, 0.0f);

    LibTextWidget* label = new (0) LibTextWidget;
    label->init_resource_rectangle(16.0f, 6.0f, 0.0f, 0.0f, associated, ITEM_MSG_TITLE, 0);
    lib_container_attach_widget(window_container, label);
    texts.append(label);

    LibTextWidget* caption = new (0) LibTextWidget;
    caption->init_resource_rectangle(36.0f, 40.0f, 0.0f, 0.0f, associated, ITEM_MSG_CAPTION, 0);
    caption->set_scale(0.65f, 0.65f);
    lib_container_attach_widget(window_container, caption);
    texts.append(caption);

    text_display = new (0) LibTextWidget;
    LibScissorWidget* clip = new (0) LibScissorWidget;
    LibScissorWidget* reset = new (0) LibScissorWidget;

    if (text_display == 0 || clip == 0 || reset == 0)
    {
        return 0;
    }

    label_width = lib_text_measure_bounds(label)->width;
    clip_x = 18.0f + label_width;
    // TODO: Adding through a const reference is the only way I found to get the original's load order.
    clip_width = 640.0f - (16.0f + shifted_position(clip_x, 32.0f));
    start_x = 24.0f + label_width;
    lib_scissor_init_rectangle(clip, clip_x, 0.0f, clip_width, 56.0f);
    lib_container_attach_widget(window_container, clip);
    scissors.append(clip);

    text_display->init_resource_rectangle(start_x, 6.0f, 0.0f, 0.0f, associated, ITEM_MSG_CATEGORY_HELP_BASE, 0);
    lib_container_attach_widget(window_container, text_display);
    texts.append(text_display);

    lib_scissor_init_reset(reset, 1);
    lib_container_attach_widget(window_container, reset);
    scissors.append(reset);

    show_help(ITEM_MSG_CATEGORY_HELP_BASE);
    return 1;
}

/** @brief Destroy the window. */
ItemHelpWindow::~ItemHelpWindow()
{
}

/**
 * @brief Create and attach the three tiles.
 * @param associated Resource source word.
 * @return One.
 */
s32 ItemResourceWindow::create_widgets(u32 associated)
{
    FieldMenuWindow::create_placed_container(associated, 0, 9, 0x4B0, 16.0f, 16.0f, 0.0f);
    left_tile = new (0) ItemCreationOptionResourceDisplay;
    middle_tile = new (0) ItemCreationOptionResourceDisplay;
    right_tile = new (0) ItemCreationOptionResourceDisplay;

    void* allocation = field_get_aligned_allocation(g_menu_runtime->resources, 11);
    left_tile->image_buffer = allocation;
    middle_tile->image_buffer = allocation;
    right_tile->image_buffer = allocation;
    left_tile->image_slot = 11;
    middle_tile->image_slot = 11;
    right_tile->image_slot = 11;

    left_tile->init_image_display(0.0f, 0.0f, field_find_resource_record(g_menu_runtime->resources, 5));
    middle_tile->init_image_display(256.0f, 0.0f, field_find_resource_record(g_menu_runtime->resources, 6));
    right_tile->init_image_display(512.0f, 0.0f, field_find_resource_record(g_menu_runtime->resources, 7));

    lib_container_attach_widget(window_container, left_tile);
    lib_container_attach_widget(window_container, middle_tile);
    lib_container_attach_widget(window_container, right_tile);
    return 1;
}

/** @brief Destroy the window. */
ItemResourceWindow::~ItemResourceWindow()
{
}

/** @brief Release the loaded resources, detach the controller, and queue its receiver. */
void ItemController::destroy_menu()
{
    if (resource_slot != 0)
    {
        lib_release_resource_slot(g_field_runtime, resource_slot);
    }

    lib_object_detach_owner(&static_cast<FieldMenuController&>(*this));
    release();
    field_queue_allocation_release(g_menu_runtime->resources, 14);
}

/**
 * @brief Collect the owned valuables and create the menu windows.
 * @return One.
 */
s32 ItemController::init_windows()
{
    FieldRuntimeValues* values = reinterpret_cast<FieldRuntimeValues*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 4));

    if (values != 0)
    {
        valuable_count = 0;

        for (s32 index = 0; index < ITEM_VALUABLE_COUNT; index++)
        {
            bool owned = runtime_flag_set(values, index + ITEM_VALUABLE_FIRST_FLAG);

            if (owned == true)
            {
                valuables[valuable_count++] = index;
            }
        }
    }

    if (unk5c != 1)
    {
        resource_window = new (0) ItemResourceWindow;
        help_window = new (0) ItemHelpWindow;
        category_window = new (0) ItemCategoryWindow(this);
        type_list_window = new (0) ItemTypeListWindow(this);
        control_help_window = new (0) ItemControlHelpWindow;
        list_panel = new (0) ItemListPanel;
        resource_window->create_widgets(resource_slot);
        FieldMenuController::add_child(resource_window);
        resource_window->set_parent_window(0);
        help_window->create_widgets(resource_slot);
        FieldMenuController::add_child(help_window);
        help = help_window;
        help_window->set_parent_window(resource_window);
        category_window->set_next_window(type_list_window);
        category_window->create_widgets(resource_slot);
        FieldMenuController::add_child(category_window);
        list_panel->create_widgets(resource_slot);
        FieldMenuController::add_child(list_panel);
        type_list_window->set_parent_window(category_window);
        type_list_window->create_list_widgets(resource_slot);
        FieldMenuController::add_child(type_list_window);
        control_help_window->create_widgets(resource_slot);
        FieldMenuController::add_child(control_help_window);
        focus = category_window;
    }

    windows_initialized = 1;
    return 1;
}

/**
 * @brief Load the completed menu resource and create the windows.
 * @param buffer Completed resource buffer.
 * @return Window creation result, or zero for a null buffer.
 */
s32 ItemController::on_resource_loaded(void* buffer)
{
    if (buffer == 0)
    {
        return 0;
    }

    ItemAlignedResource* resource = aligned_resource(buffer);
    s32 allocation_size = resource->byte_count + 128;
    void* previous_heap = resident_get_allocation_heap();
    void* resource_heap = g_field_context_ref->context->resident_heap;
    void* heap_probe = resident_heap_allocate(resource_heap, allocation_size);

    if (heap_probe != 0)
    {
        resident_heap_release(heap_probe);
        resident_exchange_allocation_heap(resource_heap);
    }

    resource_slot = lib_load_resource_slot(g_field_runtime, resource);
    resident_exchange_allocation_heap(previous_heap);
    FieldRuntime* runtime = g_field_runtime;
    runtime->text_banks[0].resource_slot = resource_slot;
    runtime->text_banks[0].base_key = ITEM_MSG_ITEM_NAME_BASE + 1;
    return init_windows();
}

/**
 * @brief Allocate and populate a missing party selection.
 * @return One after creating and populating the selection; otherwise zero.
 */
u8 ItemController::setup()
{
    u8 created = create_record_selection(this);

    if (created == 0)
    {
        return 0;
    }

    resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
    return 1;
}

/** @brief Release the party selection and queue the controller's Field receiver. */
void ItemController::release()
{
    if (party != 0)
    {
        release_record_selection(party);
    }

    FieldMenuController* receiver = this;
    resident_enqueue_object(g_resident_release_queues, receiver);
}

/** @brief Remove the items listed in record_identifiers when requested, then destroy the bases. */
ItemController::~ItemController()
{
    if (remove_flagged_records != 0)
    {
        for (s32 index = 0; index < 5; index++)
        {
            s16 identifier = record_identifiers[index];

            if (identifier != 0)
            {
                func_0040C9F0(g_game_state, identifier);
            }
        }
    }
}

/** @brief Initialize the controller's bases and clear its window and selection state. */
ItemController::ItemController()
{
    resource_slot = 0;
    windows_initialized = 0;
    party = 0;
    resource_window = 0;
    help_window = 0;
    category_window = 0;
    type_list_window = 0;
    control_help_window = 0;
    list_panel = 0;
    selected_allocation = 0;
    unk5c = 0;
    // TODO: The original clears this byte twice. My guess is the second one was meant for unk5d.
    unk5c = 0;
    unk5e = 0;
    unka8 = 0;
    remove_flagged_records = 0;

    for (s32 index = 0; index < 5; index++)
    {
        record_identifiers[index] = 0;
    }

    for (s32 index = 0; index < ITEM_VALUABLE_COUNT; index++)
    {
        valuables[index] = 0;
    }
}

/**
 * @brief Leave the default DMA notification hook unchanged.
 * @param value Unused notification value.
 */
void LibDmaCallbacks::on_packet_notify(u32 value)
{
}

/**
 * @brief Leave the default DMA completion hook unchanged.
 * @param value Unused notification value.
 */
void LibDmaCallbacks::on_packet_complete(u32 value)
{
}

/**
 * @brief Report the intrusive object kind.
 * @return Three.
 */
s32 ItemCoordinateSelector::get_default_list_kind()
{
    return 3;
}

/** @brief Leave the default update hook unchanged. */
void ItemCoordinateSelector::update()
{
}

/** @brief Leave the default notification hook unchanged. */
void ItemCoordinateSelector::render()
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
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(&orientation), &value->x);
}

/**
 * @brief Update the rotation state and mark the transform dirty.
 * @param value Rotation components.
 */
void LibOrientedTransform::set_rotation_vector(const LibVector4* value)
{
    transform_dirty = 1;
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(&orientation), &value->x);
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
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(&orientation), &value.x);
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

/** @brief Destroy the positions and the movement base. */
ItemCoordinateSelector::~ItemCoordinateSelector()
{
}

/**
 * @brief Report the transform kind.
 * @return Fourteen.
 */
s32 ItemHpMpGauge::get_default_list_kind()
{
    return 14;
}

/** @brief Draw in the default bucket. */
void ItemHpMpGauge::set_default_draw_bucket()
{
    draw_bucket = default_draw_bucket;
}

/** @brief Destroy the window. */
ItemControlHelpWindow::~ItemControlHelpWindow()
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

/**
 * @brief Register the window that shows help lines.
 * @param value Help window.
 */
void FieldMenuController::set_help_window(void* value)
{
    help = value;
}

/**
 * @brief Return the window that shows help lines.
 * @return Help window.
 */
void* FieldMenuController::get_help_window()
{
    return help;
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
 * @return Four.
 */
s32 ItemController::get_default_list_kind()
{
    return 4;
}

/**
 * @brief Report whether window setup finished.
 * @return Setup flag.
 */
u8 ItemController::windows_ready()
{
    return windows_initialized;
}

/** @brief Allocate the sentinel and initialize the empty list. */
ItemGaugeList::ItemGaugeList()
{
    head = new (0) ItemListNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

/** @brief Release the links and sentinel without destroying the gauges. */
ItemGaugeList::~ItemGaugeList()
{
    clear();

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Add a gauge to the end of the list.
 * @param gauge Gauge stored in the node. The caller owns it.
 */
void ItemGaugeList::append(void* gauge)
{
    ItemListNode* node = new (0) ItemListNode;

    if (node != 0)
    {
        ItemListNode* tail;
        node->value = gauge;
        node->next = 0;
        tail = head;

        while (tail->next != 0)
        {
            tail = tail->next;
        }

        tail->next = node;
        count++;
    }
}

/** @brief Delete the list nodes after the sentinel and reset the list count. */
void ItemGaugeList::clear()
{
    ItemListNode* node = head->next;

    if (node == 0)
    {
        return;
    }

    while (node != 0)
    {
        ItemListNode* next = node->next;
        delete node;
        node = next;
    }

    head->next = 0;
    count = 0;
}

/** @brief Allocate the sentinel and initialize the empty list. */
ItemTypeList::ItemTypeList()
{
    head = new (0) ItemListNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

/** @brief Release the links and sentinel without destroying the records. */
ItemTypeList::~ItemTypeList()
{
    clear();

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Add an item type record to the end of the list.
 * @param record Item type record.
 */
void ItemTypeList::append(ItemCreationCategoryRecord* record)
{
    ItemListNode* node = new (0) ItemListNode;

    if (node != 0)
    {
        ItemListNode* tail;
        node->value = record;
        node->next = 0;
        tail = head;

        while (tail->next != 0)
        {
            tail = tail->next;
        }

        tail->next = node;
        count++;
    }
}

/** @brief Delete the list nodes after the sentinel and reset the list count. */
void ItemTypeList::clear()
{
    ItemListNode* node = head->next;

    if (node == 0)
    {
        return;
    }

    while (node != 0)
    {
        ItemListNode* next = node->next;
        delete node;
        node = next;
    }

    head->next = 0;
    count = 0;
}

/**
 * @brief Return the node at `index`. Index zero is the first node after the sentinel.
 * @param index Zero-based index among the value nodes.
 * @return The node at that index, or null if the list ends first.
 */
ItemListNode* ItemTypeList::at(s32 index)
{
    ItemListNode* node = head->next;
    s32 step;

    for (step = 0; step < index; step++)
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
 * @brief Add a node holding `value` to the end of the list.
 * @param value Pointer stored in the node. The caller owns it.
 */
void FieldWindowGridList::append(void* value)
{
    FieldListNode* node = new (0) FieldListNode;

    if (node != 0)
    {
        FieldListNode* tail;
        node->value = value;
        node->next = 0;
        tail = head;

        while (tail->next != 0)
        {
            tail = tail->next;
        }

        tail->next = node;
        count++;
    }
}

/**
 * @brief Add a node holding `value` to the end of the list.
 * @param value Pointer stored in the node. The caller owns it.
 */
void FieldWindowTextList::append(void* value)
{
    FieldListNode* node = new (0) FieldListNode;

    if (node != 0)
    {
        FieldListNode* tail;
        node->value = value;
        node->next = 0;
        tail = head;

        while (tail->next != 0)
        {
            tail = tail->next;
        }

        tail->next = node;
        count++;
    }
}

/**
 * @brief Return the node at `index`. Index zero is the first node after the sentinel.
 * @param index Zero-based index among the value nodes.
 * @return The node at that index, or null if the list ends first.
 */
FieldListNode* FieldWindowTextList::at(s32 index)
{
    FieldListNode* node = head->next;
    s32 step;

    for (step = 0; step < index; step++)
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
 * @brief Add a node holding `value` to the end of the list.
 * @param value Pointer stored in the node. The caller owns it.
 */
void FieldWindowScissorList::append(void* value)
{
    FieldListNode* node = new (0) FieldListNode;

    if (node != 0)
    {
        FieldListNode* tail;
        node->value = value;
        node->next = 0;
        tail = head;

        while (tail->next != 0)
        {
            tail = tail->next;
        }

        tail->next = node;
        count++;
    }
}

/**
 * @brief Add a node holding `value` to the end of the list.
 * @param value Pointer stored in the node. The caller owns it.
 */
void FieldWindowPanelList::append(void* value)
{
    FieldListNode* node = new (0) FieldListNode;

    if (node != 0)
    {
        FieldListNode* tail;
        node->value = value;
        node->next = 0;
        tail = head;

        while (tail->next != 0)
        {
            tail = tail->next;
        }

        tail->next = node;
        count++;
    }
}

/** @brief Release the positions and the sentinel. */
ItemCoordinateList::~ItemCoordinateList()
{
    clear();

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/** @brief Delete the position nodes after the sentinel and reset the list count. */
void ItemCoordinateList::clear()
{
    ItemCoordinateNode* node = head->next;

    if (node == 0)
    {
        return;
    }

    while (node != 0)
    {
        ItemCoordinateNode* next = node->next;
        delete node;
        node = next;
    }

    head->next = 0;
    count = 0;
}

/**
 * @brief Add a position to the end of the list.
 * @param position Position to add.
 */
void ItemCoordinateList::append(ItemCoordinate position)
{
    ItemCoordinateNode* node = allocate_coordinate_node();

    if (node != 0)
    {
        ItemCoordinateNode* tail;

        node->x = position.x;
        node->y = position.y;
        node->next = 0;
        tail = head;

        while (tail->next != 0)
        {
            tail = tail->next;
        }

        tail->next = node;
        count++;
    }
}

/** @brief Allocate the sentinel and initialize the empty list. */
ItemCoordinateList::ItemCoordinateList()
{
    head = new (0) ItemCoordinateNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

/**
 * @brief Sort the list by moving links; the payloads and sentinel stay put.
 * @param compare Signed node comparator, returning zero for equal nodes.
 * @param comparison_arg Argument forwarded to each comparator call.
 * @param ascending Nonzero for ascending order, zero for descending order.
 */
void ItemTypeList::sort(ItemListComparator compare, u32 comparison_arg, s32 ascending)
{
    ItemListNode* position = head;
    ItemListNode* previous;

    // Selection sort: find the extreme node after position, then move it to position->next.
    while (position != 0)
    {
        ItemListNode* scan = position->next;
        ItemListNode* selected_previous = position;

        if (scan != 0)
        {
            while (scan != 0)
            {
                s32 result = compare(selected_previous->next, scan, comparison_arg);

                if (ascending != 0)
                {
                    if (result > 0)
                    {
                        selected_previous = previous;
                    }
                }
                else if (result < 0)
                {
                    selected_previous = previous;
                }

                previous = scan;
                scan = scan->next;
            }

            if (selected_previous != position)
            {
                if (selected_previous == position->next)
                {
                    ItemListNode* selected = selected_previous->next;
                    ItemListNode* next = selected->next;
                    position->next = selected;
                    position->next->next = selected_previous;
                    selected_previous->next = next;
                }
                else
                {
                    ItemListNode* first = position->next;
                    ItemListNode* selected = selected_previous->next;
                    ItemListNode* next = selected->next;
                    position->next = selected;
                    position->next->next = first->next;
                    selected_previous->next = first;
                    first->next = next;
                }
            }

            position = position->next;
        }
        else
        {
            break;
        }
    }
}
