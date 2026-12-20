#include "overlays/cstatus/text.h"
#include "main/resident_data.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "overlays/1067-00/window_model.h"
#include "overlays/1067-00/record_selection.h"
#include "overlays/1067-00/resource_widgets.h"
#include "overlays/1067-00/screen_transitions.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/lib/character.h"
#include "overlays/lib/code_widgets.h"
#include "overlays/lib/color_fade.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/text_widget.h"
#include "overlays/lib/moving_widget.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/lib/marker_widget_inlines.h"
#include "overlays/lib/list_indicator_inlines.h"
#include "overlays/lib/selection_box_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/1067-00/field_runtime.h"

#define STATUS_STAT_WORD_XOR_KEY 0x7DE3F7E3
#define STATUS_STAT_HALFWORD_XOR_KEY 0x7E93
#define STATUS_BATTLE_SKILL_XOR_KEY 0x77

/** Message keys from the status resource and shared menu bank. */
enum StatusTextKey
{
    STATUS_TEXT_SLASH = 0x7E7,
    STATUS_TEXT_MINOR_ATTACK_BUTTON = 0x80A,
    STATUS_TEXT_MAJOR_ATTACK_BUTTON = 0x80B,
    STATUS_TEXT_NONE = 0x822,
    STATUS_TEXT_HEADING = 0x1388,
    STATUS_TEXT_CHARACTER_HELP = 0x138A,
    STATUS_TEXT_NAME_HELP = 0x138B,
    STATUS_TEXT_HP = 0x138D,
    STATUS_TEXT_MP = 0x138E,
    STATUS_TEXT_LEVEL = 0x138F,
    STATUS_TEXT_EXPERIENCE = 0x1390,
    STATUS_TEXT_NEXT_LEVEL = 0x1391,
    STATUS_TEXT_ATTACK = 0x1393,
    STATUS_TEXT_DEFENSE = 0x1394,
    STATUS_TEXT_AGILITY = 0x1395,
    STATUS_TEXT_HIT = 0x1396,
    STATUS_TEXT_INTELLIGENCE = 0x1397,
    STATUS_TEXT_MAX_LEVEL = 0x1398,
    STATUS_TEXT_WEAPON = 0x1399,
    STATUS_TEXT_ARMOR = 0x139A,
    STATUS_TEXT_ACCESSORY_1 = 0x139B,
    STATUS_TEXT_ACCESSORY_2 = 0x139C,
    STATUS_TEXT_SKILLS = 0x139D,
    STATUS_TEXT_SP = 0x139E,
    STATUS_TEXT_CP = 0x139F,
    STATUS_TEXT_SHORT_RANGE = 0x13A0,
    STATUS_TEXT_LONG_RANGE = 0x13A1,
    STATUS_TEXT_SUPPORT_1 = 0x13A2,
    STATUS_TEXT_SUPPORT_2 = 0x13A3,
    STATUS_TEXT_HIRAGANA = 0x13A8,
    STATUS_TEXT_KATAKANA = 0x13A9,
    STATUS_TEXT_ALPHANUMERIC = 0x13AA,
    STATUS_TEXT_BACKSPACE = 0x13AB,
    STATUS_TEXT_DEFAULT_NAME = 0x13AC,
    STATUS_TEXT_CANCEL = 0x13AD,
    STATUS_TEXT_CONFIRM = 0x13AE,
    STATUS_TEXT_HIRAGANA_GRID = 0x13AF,
    STATUS_TEXT_HIRAGANA_GRID_TAIL = 0x13B0,
    STATUS_TEXT_HIRAGANA_DIACRITICS = 0x13B1,
    STATUS_TEXT_KATAKANA_GRID = 0x13B2,
    STATUS_TEXT_KATAKANA_GRID_TAIL = 0x13B3,
    STATUS_TEXT_KATAKANA_GRID_SPACE = 0x13B4,
    STATUS_TEXT_DIGIT_GRID_LEFT = 0x13B5,
    STATUS_TEXT_DIGIT_GRID_RIGHT = 0x13B6,
    STATUS_TEXT_LETTER_GRID_LEFT = 0x13B7,
    STATUS_TEXT_LETTER_GRID_RIGHT = 0x13B8,
    STATUS_TEXT_SYMBOL_GRID_LEFT = 0x13B9,
    STATUS_TEXT_SYMBOL_GRID_RIGHT = 0x13BA,
    STATUS_TEXT_CHARACTER_SURNAME_BASE = 0x13BB,
    STATUS_TEXT_NAME_UNDERLINE = 0x13C6,
    STATUS_TEXT_NAME_SHADOW = 0x13C7,
    STATUS_TEXT_BLANK = 0x13C8,
    STATUS_TEXT_STATUS = 0x13C9,
    STATUS_TEXT_MEMBER_HINT = 0x13CA,
    STATUS_TEXT_NAME_HINT = 0x13CB,
    STATUS_TEXT_COLOR_SETUP_HINT = 0x13CC,
    STATUS_TEXT_COLOR_CHANGE_HINT = 0x13CD,
    STATUS_TEXT_HIRAGANA_GLYPH_BASE = 0x157C,
    STATUS_TEXT_KATAKANA_GLYPH_BASE = 0x15E0,
    STATUS_TEXT_ALPHABET_SYMBOL_GRID = 0x16DB,
    STATUS_TEXT_ALPHANUMERIC_GLYPH_BASE = 0x170C,
    STATUS_TEXT_BATTLE_SKILL_BASE = 0x18FF,
};

/** Character modes used by the name-entry grid. */
enum StatusNameGridMode
{
    STATUS_NAME_HIRAGANA = 0,
    STATUS_NAME_KATAKANA = 1,
    STATUS_NAME_ALPHANUMERIC = 2
};

/** Command cells in the name grid's first column, eleven cells per row. */
enum StatusNameCommand
{
    STATUS_NAME_COMMAND_HIRAGANA = 0,
    STATUS_NAME_COMMAND_KATAKANA = 11,
    STATUS_NAME_COMMAND_ALPHANUMERIC = 22,
    STATUS_NAME_COMMAND_BACKSPACE = 33,
    STATUS_NAME_COMMAND_DEFAULT = 44,
    STATUS_NAME_COMMAND_CANCEL = 55,
    STATUS_NAME_COMMAND_UNUSED_ROW_6 = 66,
    STATUS_NAME_COMMAND_UNUSED_ROW_7 = 77,
    STATUS_NAME_COMMAND_CONFIRM = 88
};

/** Ordered grid labels stored at the start of the name window text list. */
enum StatusNameGridLabel
{
    STATUS_NAME_GRID_HIRAGANA_MAIN = 0,
    STATUS_NAME_GRID_HIRAGANA_TAIL = 1,
    STATUS_NAME_GRID_HIRAGANA_DIACRITICS = 2,
    STATUS_NAME_GRID_KATAKANA_MAIN = 3,
    STATUS_NAME_GRID_KATAKANA_TAIL = 4,
    STATUS_NAME_GRID_KATAKANA_SPACE = 5,
    STATUS_NAME_GRID_DIGITS_LEFT = 6,
    STATUS_NAME_GRID_DIGITS_RIGHT = 7,
    STATUS_NAME_GRID_LETTERS_LEFT = 8,
    STATUS_NAME_GRID_LETTERS_RIGHT = 9,
    STATUS_NAME_GRID_SYMBOLS_LEFT = 10,
    STATUS_NAME_GRID_SYMBOLS_RIGHT = 11,
    STATUS_NAME_GRID_LABEL_COUNT = 12
};

/** Windows selected by the status receiver. */
enum StatusWindowKind
{
    STATUS_WINDOW_CHARACTER = 0,
    STATUS_WINDOW_NAME = 1
};

/** Outgoing and incoming effects bracket the active-window change. */
enum StatusWindowTransitionPhase
{
    STATUS_TRANSITION_IDLE = 0,
    STATUS_TRANSITION_START = 1,
    STATUS_TRANSITION_SWITCH_WINDOW = 2,
    STATUS_TRANSITION_FINISH = 3
};

/** Bytes used by saved names; kana diacritics modify the preceding character. */
enum StatusNameByte
{
    STATUS_NAME_SPACE = 0x20,
    STATUS_NAME_HIRAGANA_DELIMITER = 0x7E,
    STATUS_NAME_DAKUTEN = 0xDE,
    STATUS_NAME_HANDAKUTEN = 0xDF
};

/** Checksum-protected 0xC4-byte character statistics. */
struct StatusCharacterRecord
{
    s16 character_id;
    s16 stat_limit_type;
    s16 encoded_level;
    s16 encoded_base_level;
    s32 encoded_flags;
    s32 encoded_experience;
    s32 encoded_base_hp;
    s32 encoded_max_hp;
    s32 encoded_hp;
    s32 encoded_base_mp;
    s32 encoded_max_mp;
    s32 encoded_mp;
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
    s16 encoded_base_knockback_power;
    s16 encoded_effective_knockback_power;
    s16 encoded_knockback_power;
    s16 encoded_base_knockback_resistance;
    s16 encoded_effective_knockback_resistance;
    s16 encoded_knockback_resistance;
    s16 encoded_base_critical_rate;
    s16 encoded_effective_critical_rate;
    s16 encoded_critical_rate;
    s32 level_checksum;
    s32 flags_experience_checksum;
    s32 hp_checksum;
    s32 mp_checksum;
    s32 attack_checksum;
    s32 defense_checksum;
    s32 agility_checksum;
    s32 hit_checksum;
    s32 knockback_power_checksum;
    s32 checksum_salt;
    s32 critical_rate_checksum;
    s32 knockback_resistance_checksum;
    s32 unkb4[3];
    s32 unkc0;

    /**
     * @brief Decode current HP, marking valid flags when the HP checksum fails.
     * @return Current HP, or zero for corruption.
     */
    u32 get_hp()
    {
        u32 value = encoded_hp;

        if (hp_checksum != ((encoded_base_hp + encoded_max_hp) ^ encoded_hp ^ checksum_salt))
        {
            u32 flags = encoded_flags;
            s32 flag_salt = encoded_experience;

            if (flags_experience_checksum == ((flags + checksum_salt) ^ flag_salt ^ checksum_salt))
            {
                encoded_flags = ((flags ^ STATUS_STAT_WORD_XOR_KEY) | 1) ^ STATUS_STAT_WORD_XOR_KEY;
                s32 current_key = checksum_salt;
                flags = encoded_flags;
                s32 current_experience = encoded_experience;
                flags_experience_checksum = current_key ^ (current_experience ^ (flags + current_key));
            }

            return 0;
        }

        return value ^ STATUS_STAT_WORD_XOR_KEY;
    }

    /**
     * @brief Decode maximum HP, marking valid flags when the HP checksum fails.
     * @return Maximum HP, or zero for corruption.
     */
    u32 get_max_hp()
    {
        u32 value = encoded_max_hp;

        if (hp_checksum != ((encoded_base_hp + encoded_max_hp) ^ encoded_hp ^ checksum_salt))
        {
            u32 flags = encoded_flags;
            s32 flag_salt = encoded_experience;

            if (flags_experience_checksum == ((flags + checksum_salt) ^ flag_salt ^ checksum_salt))
            {
                encoded_flags = ((flags ^ STATUS_STAT_WORD_XOR_KEY) | 1) ^ STATUS_STAT_WORD_XOR_KEY;
                s32 current_key = checksum_salt;
                flags = encoded_flags;
                s32 current_experience = encoded_experience;
                flags_experience_checksum = current_key ^ (current_experience ^ (flags + current_key));
            }

            return 0;
        }

        return value ^ STATUS_STAT_WORD_XOR_KEY;
    }

    /**
     * @brief Decode current MP, marking valid flags when the MP checksum fails.
     * @return Current MP, or zero for corruption.
     */
    u32 get_mp()
    {
        u32 value = encoded_mp;

        if (mp_checksum != ((encoded_base_mp + encoded_max_mp) ^ encoded_mp ^ checksum_salt))
        {
            u32 flags = encoded_flags;
            s32 flag_salt = encoded_experience;

            if (flags_experience_checksum == ((flags + checksum_salt) ^ flag_salt ^ checksum_salt))
            {
                encoded_flags = ((flags ^ STATUS_STAT_WORD_XOR_KEY) | 1) ^ STATUS_STAT_WORD_XOR_KEY;
                s32 current_key = checksum_salt;
                flags = encoded_flags;
                s32 current_experience = encoded_experience;
                flags_experience_checksum = current_key ^ (current_experience ^ (flags + current_key));
            }

            return 0;
        }

        return value ^ STATUS_STAT_WORD_XOR_KEY;
    }

    /**
     * @brief Decode maximum MP, marking valid flags when the MP checksum fails.
     * @return Maximum MP, or zero for corruption.
     */
    u32 get_max_mp()
    {
        u32 value = encoded_max_mp;

        if (mp_checksum != ((encoded_base_mp + encoded_max_mp) ^ encoded_mp ^ checksum_salt))
        {
            u32 flags = encoded_flags;
            s32 flag_salt = encoded_experience;

            if (flags_experience_checksum == ((flags + checksum_salt) ^ flag_salt ^ checksum_salt))
            {
                encoded_flags = ((flags ^ STATUS_STAT_WORD_XOR_KEY) | 1) ^ STATUS_STAT_WORD_XOR_KEY;
                s32 current_key = checksum_salt;
                flags = encoded_flags;
                s32 current_experience = encoded_experience;
                flags_experience_checksum = current_key ^ (current_experience ^ (flags + current_key));
            }

            return 0;
        }

        return value ^ STATUS_STAT_WORD_XOR_KEY;
    }

    /**
     * @brief Decode the protected level.
     * @return Level, or one for an invalid checksum.
     */
    s32 get_level() const
    {
        if (level_checksum != (checksum_salt ^ (encoded_level ^ (encoded_base_level + checksum_salt))))
        {
            return 1;
        }

        return encoded_level ^ STATUS_STAT_HALFWORD_XOR_KEY;
    }

    /**
     * @brief Decode the protected experience.
     * @return Experience, or zero for an invalid checksum.
     */
    s32 get_experience() const
    {
        if (flags_experience_checksum != (checksum_salt ^ (encoded_experience ^ (encoded_flags + checksum_salt))))
        {
            return 0;
        }

        return encoded_experience ^ STATUS_STAT_WORD_XOR_KEY;
    }

    /**
     * @brief Decode the protected attack value.
     * @return Attack, or zero for an invalid checksum.
     */
    s32 get_attack() const
    {
        if (attack_checksum != (checksum_salt ^ (encoded_attack ^ (encoded_base_attack + encoded_effective_attack))))
        {
            return 0;
        }

        return encoded_attack ^ STATUS_STAT_WORD_XOR_KEY;
    }

    /**
     * @brief Decode the protected defense value.
     * @return Defense, or zero for an invalid checksum.
     */
    s32 get_defense() const
    {
        if (defense_checksum != (checksum_salt ^ (encoded_defense ^ (encoded_base_defense + encoded_effective_defense))))
        {
            return 0;
        }

        return encoded_defense ^ STATUS_STAT_WORD_XOR_KEY;
    }

    /**
     * @brief Decode the protected agility value.
     * @return Agility, or zero for an invalid checksum.
     */
    s32 get_agility() const
    {
        if (agility_checksum != (checksum_salt ^ (encoded_agility ^ (encoded_base_agility + encoded_effective_agility))))
        {
            return 0;
        }

        return encoded_agility ^ STATUS_STAT_WORD_XOR_KEY;
    }

    /**
     * @brief Decode the protected HIT value.
     * @return HIT, or zero for an invalid checksum.
     */
    s32 get_hit() const
    {
        if (hit_checksum != (checksum_salt ^ (encoded_hit ^ (encoded_base_hit + encoded_effective_hit))))
        {
            return 0;
        }

        return encoded_hit ^ STATUS_STAT_WORD_XOR_KEY;
    }

    /**
     * @brief Decode INT after validating the HIT checksum.
     * @return INT, or zero when the HIT checksum is invalid.
     */
    s32 get_intelligence() const
    {
        if (hit_checksum != (checksum_salt ^ (encoded_hit ^ (encoded_base_hit + encoded_effective_hit))))
        {
            return 0;
        }

        return encoded_intelligence ^ STATUS_STAT_WORD_XOR_KEY;
    }
};

/** Opaque 0x508-byte table initialized by the Lib experience-table constructor. */
struct StatusExperienceTable
{
    u8 unknown[0x508];

    /** @brief Initialize the experience table and its encoded table offset. */
    StatusExperienceTable();
};
/** Checksum-protected 0x114-byte character equipment and skill data. */
struct StatusCharacterEquipment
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
    s16 encoded_symbology_mastery[32];
    s16 encoded_battle_skill_mastery[42];
    u8 elemental_damage_responses[4];
    u8 attack_element_mask;
    u8 character_resource_variant;
    u32 luck_checksum;
    u32 stamina_checksum;
    u32 equipment_checksum;
    u32 sp_cp_checksum;
    u32 symbology_mastery_checksum;
    u32 battle_skill_mastery_checksum;
    u32 tactical_skill_states_checksum;
    u32 battle_skill_indices_checksum;
    u32 status_skill_levels_checksum;
    u32 checksum_salt;
    u32 unk110;

    /**
     * @brief Decode a protected equipment allocation ID.
     * @param index Signed equipment slot index.
     * @return Allocation ID, or zero for an invalid checksum or index.
     */
    s16 get_allocation_id(s32 index) const
    {
        if (equipment_checksum != (checksum_salt ^ ((encoded_equipment_ids[1] + encoded_equipment_ids[2]) ^ (encoded_equipment_ids[3] + encoded_equipment_ids[0]))))
        {
            return 0;
        }

        if (index < 0)
        {
            return 0;
        }

        if ((encoded_slot_limit ^ STATUS_STAT_HALFWORD_XOR_KEY) < index)
        {
            return 0;
        }

        return encoded_equipment_ids[index] ^ STATUS_STAT_HALFWORD_XOR_KEY;
    }

    /**
     * @brief Decode protected SP.
     * @return SP, or zero for an invalid checksum.
     */
    s32 get_sp() const
    {
        s32 salt = checksum_salt;
        s16 value = encoded_sp;

        if (sp_cp_checksum != (salt ^ (value ^ (encoded_cp + salt))))
        {
            return 0;
        }

        return value ^ STATUS_STAT_HALFWORD_XOR_KEY;
    }

    /**
     * @brief Decode protected CP.
     * @return CP, or zero for an invalid checksum.
     */
    s32 get_cp() const
    {
        s32 salt = checksum_salt;
        s16 value = encoded_cp;

        if (sp_cp_checksum != (salt ^ (encoded_sp ^ (value + salt))))
        {
            return 0;
        }

        return value ^ STATUS_STAT_HALFWORD_XOR_KEY;
    }
};

/** Saved section containing the ten fixed-width character names. */
/** Typed display payload and forward link in a status list. */
struct StatusDisplayNode
{
    LibWidget* value;
    StatusDisplayNode* next;
};

/** Saved section flag selecting the nested status display geometry. */
struct StatusWindowSection
{
    u8 unk00[0x18C];
    u8 enabled;
};

/** Partial saved section containing variant limits and their checksum. */
struct StatusVariantSection
{
    u8 unk00[0x1A0];
    u8 values[4];
    u16 checksum;
    u16 seed;
};

/** Resource descriptor with its signed size at offset 0x40. */
struct StatusAlignedResource
{
    u8 unk00[0x40];
    s32 size;
};
/** Partial Field runtime containing the active resource and request code. */
struct StatusRuntimeResource
{
    u8 unk00[0x514];
    s32 resource;
    u32 code;
};

struct StatusRuntimeCallbacks;

/** Partial resident runtime view used by this overlay. */
struct StatusRuntime
{
    u8 unk00[0xC];
    void* menu_controller;
    StatusRuntimeCallbacks* callbacks;
    u8 unk14[8];
    void* model_camera;
    FieldBufferSlots* slots;
};

/** Partial resident callback state used by status transitions. */
struct StatusRuntimeCallbacks
{
    u8 unk00[0x14];
    StatusResourceState* status_receiver;
    u8 unk18[0x48];
    u8 input_enabled;
};

typedef struct StatusWidgetNode
{
    void* value;
    struct StatusWidgetNode* next;

    /** @brief Release the link without destroying its payload. */
    ~StatusWidgetNode()
    {
    }
} StatusWidgetNode;

struct StatusWidgetList
{
    StatusWidgetNode* head;
    s32 count;
    void* methods;
};

extern StatusRuntime* g_menu_runtime;

/** @brief Compute the experience remaining for the requested level and optionally return its threshold. */
s32 lib_experience_needed(StatusExperienceTable*, s32, StatusCharacterRecord*, s32*);

extern ItemCreationAllocationRecord* g_game_state;

/**
 * @brief Read an assigned battle-skill index when its checksum is valid.
 * @param record Character equipment containing the battle-skill assignments.
 * @param index Signed entry index, from zero through five.
 * @return Decoded entry, or zero for an invalid checksum or index.
 */
static inline s32 status_battle_skill_index(StatusCharacterEquipment* record, s32 index)
{
    u32 checksum = 0x8D3C43F9;

    for (s32 entry = 0; entry < 6; entry++)
    {
        checksum ^= record->encoded_battle_skill_indices[entry];
        checksum = checksum * 2 + 0x31;
    }

    if (record->battle_skill_indices_checksum != checksum)
    {
        return 0;
    }

    if (index < 0)
    {
        return 0;
    }

    if (static_cast<u32>(index) >= 6)
    {
        return 0;
    }

    return record->encoded_battle_skill_indices[index] ^ STATUS_BATTLE_SKILL_XOR_KEY;
}

/**
 * @brief Set a caption rectangle and mark it for refresh.
 * @param target Caption widget.
 * @param x Horizontal origin.
 * @param y Vertical origin.
 * @param width Caption width.
 * @param height Caption height.
 */
static inline void set_status_record_rectangle(LibTextWidget* target, float x, float y, float width, float height)
{
    target->rect.x = x;
    target->rect.y = y;
    target->rect.width = width;
    target->rect.height = height;
    target->needs_redraw = 1;
}

/**
 * @brief Initialize a resource display.
 * @param display Resource display to initialize.
 * @param record Resource record to display.
 * @param x Horizontal position.
 * @param y Vertical position.
 */
static inline void initialize_status_resource(ItemCreationOptionResourceDisplay* display, FieldResourceRecord* record, float x, float y)
{
    init_image_display(display, x, y, record);
}

/**
 * @brief Set widget coordinates and request refresh.
 * @param widget Display widget.
 * @param x Horizontal coordinate.
 * @param y Vertical coordinate.
 */
static inline void set_status_widget_position(LibWidget* widget, float x, float y)
{
    widget->rect.x = x;
    widget->rect.y = y;
    widget->needs_redraw = 1;
}

/**
 * @brief Move each non-null display by the current scroll delta.
 * @param list Display list to move.
 * @param object Window supplying the delta.
 */
template <class List>
static inline void move_status_display_list(List* list, StatusCharacterWindow* object)
{
    StatusWidgetNode* node = list->head->next;

    while (node != 0)
    {
        LibWidget* widget = static_cast<LibWidget*>(node->value);

        if (widget != 0)
        {
            set_status_widget_position(widget, widget->rect.x,
                                       widget->rect.y + object->scroll_delta);
        }

        node = node->next;
    }
}

/**
 * @brief Set resource display scales and request refresh.
 * @param display Resource display.
 * @param x Horizontal scale.
 * @param y Vertical scale.
 */
static inline void set_status_resource_scale(LibImageWidget* display, float x, float y)
{
    display->animation.scale_y = y;
    display->animation.scale_x = x;
    display->needs_redraw = 1;
}

/**
 * @brief Align a resource descriptor to 128 bytes.
 * @param buffer Raw resource buffer.
 * @return Aligned resource descriptor.
 */
static inline StatusAlignedResource* aligned_status_resource(void* buffer)
{
    return reinterpret_cast<StatusAlignedResource*>((reinterpret_cast<u32>(buffer) + 0x7F) & ~0x7F);
}

/**
 * @brief Restore the character window after a selection command.
 * @param object Selection window to detach.
 */
static inline void close_status_selection(StatusNameWindow* object)
{
    StatusResourceState* target = g_menu_runtime->callbacks->status_receiver;
    target->remove_child(object);
    target->requested_window = STATUS_WINDOW_CHARACTER;
    target->character_window->set_visible(0);
    target->set_focus_window(target->character_window);
    target->transition_phase = STATUS_TRANSITION_START;
    g_menu_runtime->callbacks->input_enabled = 0;
}

/**
 * @brief Set vertical glyph spacing and request refresh.
 * @param label Text widget.
 * @param value Vertical spacing.
 */
static inline void set_label_spacing_y(LibTextWidget* label, float value)
{
    label->unk8c = value;
    label->needs_redraw = 1;
}

/**
 * @brief Get the current character record.
 * @param selection Current record selection.
 * @return Selected character record.
 */
static inline StatusCharacterRecord* status_character(FieldRecordSelection* selection)
{
    return &reinterpret_cast<StatusCharacterRecord*>(selection->records)[selection->current];
}

/**
 * @brief Get the signed current record index.
 * @param selection Current record selection.
 * @return Signed record index.
 */
static inline s8 status_selected_index(FieldRecordSelection* selection)
{
    return selection->current;
}

/**
 * @brief Get the character-record table.
 * @param selection Current record selection.
 * @return Record table.
 */
static inline FieldRecord* status_record_table(FieldRecordSelection* selection)
{
    return selection->records;
}

/**
 * @brief Get the current character equipment.
 * @param selection Current record selection.
 * @return Selected equipment record.
 */
static inline StatusCharacterEquipment* status_equipment(FieldRecordSelection* selection)
{
    return &static_cast<StatusCharacterEquipment*>(selection->equipment)[selection->current];
}

/**
 * @brief Update a numeric display and mark it dirty.
 * @param widget Numeric display.
 * @param value Display value.
 */
static inline void status_set_numeric(LibNumberWidget* widget, u32 value)
{
    widget->numeric_value = value;
    widget->needs_redraw = 1;
}

/**
 * @brief Find a one-based item allocation.
 * @param index Signed allocation ID.
 * @return Allocation record, or null outside one through three thousand.
 */
static inline ItemCreationAllocationRecord* status_allocation(s16 index)
{
    ItemCreationAllocationRecord* base = g_game_state;
    u8 valid = index >= 1 && index <= 3000;

    if (valid)
    {
        return &base[index - 1];
    }

    return 0;
}

/**
 * @brief Update an equipment display and mark it dirty.
 * @param widget Equipment display.
 * @param item Display item code.
 * @param modification Item modification number.
 */
static inline void status_set_item(LibItemCodeWidget* widget, u16 item, u8 modification)
{
    widget->unkfc = item;
    widget->unkfe = modification;
    widget->needs_redraw = 1;
}

/**
 * @brief Set text spacing and mark the widget dirty.
 * @param widget Text widget.
 * @param spacing Character spacing.
 */
static inline void status_set_spacing(LibDrawWidget* widget, float spacing)
{
    widget->unk88 = spacing;
    widget->needs_redraw = 1;
}

/**
 * @brief Set a divider color and mark the widget dirty.
 * @param widget Divider widget.
 * @param color Packed color.
 */
static inline void status_set_marker_color(LibMarker* widget, u32 color)
{
    widget->fill_color = color;
    widget->needs_redraw = 1;
}

/**
 * @brief Set the item display flag and mark the widget dirty.
 * @param widget Item widget.
 * @param flag Display flag.
 */
static inline void status_set_item_flag(LibItemCodeWidget* widget, u8 flag)
{
    widget->unkfa = flag;
    widget->needs_redraw = 1;
}

/**
 * @brief Find a stat row position.
 * @param origin First row position.
 * @param row Row index.
 * @return Row position.
 */
static inline float status_row_y(float origin, s32 row)
{
    return origin + 24.0f * static_cast<float>(row);
}

/**
 * @brief Destroy an owned object and clear its pointer.
 * @param pointer Owned pointer to release and clear.
 */
template <class T>
static inline void status_delete_owned(T*& pointer)
{
    if (pointer != 0)
    {
        delete pointer;
        pointer = 0;
    }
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
 * @brief Get the active window.
 * @return Stored window pointer.
 */
void* StatusResourceState::get_focus_window()
{
    return focus;
}

/**
 * @brief Set the active window.
 * @param value Window pointer to store.
 */
void StatusResourceState::set_focus_window(void* value)
{
    focus = value;
}

void status_initialize_name_maps(StatusNameWindow* object)
{
    memset_guess(object->hiragana_bytes, 0, 90);
    memset_guess(object->katakana_bytes, 0, 90);
    memset_guess(object->alphanumeric_bytes, 0, 80);
    StatusGlyphMap90 first = g_status_hiragana_bytes;

    for (s32 i = 0; i < 90; ++i)
    {
        object->hiragana_bytes[i] = first.values[i];
    }

    StatusGlyphMap90 second = g_status_katakana_bytes;

    for (s32 i = 0; i < 90; ++i)
    {
        object->katakana_bytes[i] = second.values[i];
    }

    StatusGlyphMap80 third = g_status_alphanumeric_bytes;

    for (s32 i = 0; i < 80; ++i)
    {
        object->alphanumeric_bytes[i] = third.values[i];
    }
}

void status_append_name_diacritic(StatusNameWindow* object, s16 code)
{
    if (object->grid_mode == STATUS_NAME_HIRAGANA)
    {
        if ((code >= 15 && code <= 24) || (code >= 40 && code <= 44) || (code >= 60 && code <= 64))
        {
            object->name_bytes[object->last_name_byte++] = STATUS_NAME_DAKUTEN;
        }

        if (code >= 25 && code <= 29)
        {
            object->name_bytes[object->last_name_byte++] = STATUS_NAME_HANDAKUTEN;
        }
    }
    else if (object->grid_mode == STATUS_NAME_KATAKANA)
    {
        if ((code >= 15 && code <= 24) || (code >= 40 && code <= 44) || (code >= 60 && code <= 64))
        {
            ++object->last_name_byte;
            object->name_bytes[object->last_name_byte] = STATUS_NAME_DAKUTEN;
        }

        if (code >= 25 && code <= 29)
        {
            ++object->last_name_byte;
            object->name_bytes[object->last_name_byte] = STATUS_NAME_HANDAKUTEN;
        }

        if (code == 75)
        {
            ++object->last_name_byte;
            object->name_bytes[object->last_name_byte] = STATUS_NAME_DAKUTEN;
        }
    }
}

s32 status_remove_last_name_entry(StatusNameWindow* object)
{
    if (object->last_name_byte < 0)
    {
        return 3;
    }

    u8 removed_hiragana_delimiter = 0;

    for (;;)
    {
        u8* entry = &object->name_bytes[object->last_name_byte];

        if (*entry == STATUS_NAME_HIRAGANA_DELIMITER)
        {
            *entry = 0;
            removed_hiragana_delimiter = 1;
            object->last_name_byte--;
            continue;
        }

        if (*entry == STATUS_NAME_DAKUTEN)
        {
            *entry = 0;
            object->last_name_byte--;
            continue;
        }

        if (*entry == STATUS_NAME_HANDAKUTEN)
        {
            *entry = 0;
            object->last_name_byte--;
            continue;
        }

        break;
    }

    object->name_bytes[object->last_name_byte] = 0;
    object->last_name_byte--;

    if (removed_hiragana_delimiter == 1)
    {
        if (object->name_bytes[object->last_name_byte] == STATUS_NAME_HIRAGANA_DELIMITER)
        {
            object->name_bytes[object->last_name_byte] = 0;
            object->last_name_byte--;
        }
        else
        {
            object->last_name_byte++;
            object->name_bytes[object->last_name_byte] = STATUS_NAME_HIRAGANA_DELIMITER;
        }
    }

    status_refresh_name_markers(object);
    status_refresh_name_glyphs(object);
    return 2;
}

void status_refresh_name_markers(StatusNameWindow* object)
{
    object->selected_name_glyph = func_004679B0(object->name_text);

    for (s32 i = object->first_name_marker; i < object->first_name_marker + 7; ++i)
    {
        StatusDisplayNode* node = static_cast<StatusDisplayNode*>(status_list_node_at(&object->texts, i));
        LibWidget* marker = node->value;
        marker->visible = 0;

        if (i == object->first_name_marker + object->selected_name_glyph)
        {
            marker->visible = 1;
        }
    }

    if (object->selected_name_glyph >= 6)
    {
        StatusDisplayNode* node = static_cast<StatusDisplayNode*>(status_list_node_at(&object->texts, object->first_name_marker + 6));
        node->value->visible = 1;
    }

    if (object->selected_name_glyph <= 0)
    {
        StatusDisplayNode* node = static_cast<StatusDisplayNode*>(status_list_node_at(&object->texts, object->first_name_marker));
        node->value->visible = 1;
    }
}

void status_refresh_name_glyphs(StatusNameWindow* object)
{
    s32 empty = object->name_bytes[0] == 0;

    if (empty == 0)
    {
        LibStringLabel* text = object->name_text;
        text->text = reinterpret_cast<const char*>(object->name_bytes);
        text->needs_redraw = 1;
        object->name_text->visible = 0;
    }

    status_decode_name_glyphs(object);

    for (s32 i = 0; i < 7; ++i)
    {
        object->name_glyph_widgets[i]->visible = 0;
    }

    for (s32 i = 0; i < 7; ++i)
    {
        u16 key = object->name_glyph_keys[i];

        if (key != 0)
        {
            u32 source = object->get_resource_slot();
            lib_text_set_resource(object->name_glyph_widgets[i], source, key, 0);
            object->name_glyph_widgets[i]->visible = 1;
        }
        else
        {
            u32 source = object->get_resource_slot();
            lib_text_set_resource(object->name_glyph_widgets[i], source, STATUS_TEXT_BLANK, 0);
            object->name_glyph_widgets[i]->visible = 1;
        }
    }
}

void status_decode_name_glyphs(StatusNameWindow* object)
{
    for (s32 i = 0; i < 7; ++i)
    {
        object->name_glyph_keys[i] = 0;
    }

    u16 position = 0;
    u16 output = 0;
    u8 alternate = 0;

    for (;;)
    {
        if (position >= 24 || output >= 8)
        {
            break;
        }

        u8 value = object->name_bytes[position];

        if (value == 0)
        {
            break;
        }

        if (value == STATUS_NAME_HIRAGANA_DELIMITER)
        {
            alternate = alternate != 1;
            ++position;
            continue;
        }

        if (value == STATUS_NAME_DAKUTEN)
        {
            u16* destination = object->name_glyph_keys + output;
            u16& previous = destination[-1];

            if (previous == 0x15E2)
            {
                previous += 0x49;
            }
            else
            {
                previous += 10;
            }
        }
        else if (value == STATUS_NAME_HANDAKUTEN)
        {
            object->name_glyph_keys[output - 1] += 20;
        }
        else if (value == STATUS_NAME_SPACE)
        {
            object->name_glyph_keys[output++] = STATUS_TEXT_BLANK;
        }
        else if (alternate == 1)
        {
            for (s32 i = 0; i < 90; ++i)
            {
                if (value == object->hiragana_bytes[i])
                {
                    object->name_glyph_keys[output++] = i + STATUS_TEXT_HIRAGANA_GLYPH_BASE;
                    break;
                }
            }
        }
        else
        {
            for (s32 i = 0; i < 90; ++i)
            {
                if (value == object->katakana_bytes[i])
                {
                    object->name_glyph_keys[output++] = i + STATUS_TEXT_KATAKANA_GLYPH_BASE;
                    break;
                }
            }

            for (s32 i = 0; i < 80; ++i)
            {
                if (value == object->alphanumeric_bytes[i])
                {
                    object->name_glyph_keys[output++] = i + STATUS_TEXT_ALPHANUMERIC_GLYPH_BASE;
                    break;
                }
            }
        }

        ++position;
    }
}

void status_append_selected_name_glyph(StatusNameWindow* object, u8 mode)
{
    if (object->last_name_byte < 24)
    {
        u8 full = func_004679B0(object->name_text) >= 7;

        if (full == 1)
        {
            return;
        }

        ++object->last_name_byte;
        s16 code = object->selected_grid_cell % 11 + 10 * (object->selected_grid_cell / 11) - 1;

        if (object->grid_mode == STATUS_NAME_HIRAGANA)
        {
            if (object->last_name_byte > 0 && object->name_bytes[object->last_name_byte - 1] == STATUS_NAME_HIRAGANA_DELIMITER)
            {
                --object->last_name_byte;
                object->name_bytes[object->last_name_byte++] = object->hiragana_bytes[code];
                status_append_name_diacritic(object, code);
                object->name_bytes[object->last_name_byte] = STATUS_NAME_HIRAGANA_DELIMITER;
            }
            else
            {
                object->name_bytes[object->last_name_byte++] = STATUS_NAME_HIRAGANA_DELIMITER;
                object->name_bytes[object->last_name_byte++] = object->hiragana_bytes[code];
                status_append_name_diacritic(object, code);
                object->name_bytes[object->last_name_byte] = STATUS_NAME_HIRAGANA_DELIMITER;
            }
        }
        else if (object->grid_mode == STATUS_NAME_KATAKANA)
        {
            object->name_bytes[object->last_name_byte] = object->katakana_bytes[code];
            status_append_name_diacritic(object, code);
        }
        else
        {
            if (code >= 80)
            {
                object->name_bytes[object->last_name_byte] = STATUS_NAME_SPACE;
            }
            else
            {
                object->name_bytes[object->last_name_byte] = object->alphanumeric_bytes[code];
            }
        }

        status_refresh_name_markers(object);
        status_refresh_name_glyphs(object);
    }
}

void status_select_alphanumeric_grid(StatusNameWindow* object, u8 mode)
{
    object->grid_mode = STATUS_NAME_ALPHANUMERIC;

    for (s32 i = 0; i < STATUS_NAME_GRID_LABEL_COUNT; ++i)
    {
        StatusDisplayNode* node = static_cast<StatusDisplayNode*>(status_list_node_at(&object->texts, i));
        LibWidget* display = node->value;
        display->visible = 0;

        switch (object->grid_mode)
        {
        case STATUS_NAME_HIRAGANA:
            switch (i)
            {
            case STATUS_NAME_GRID_HIRAGANA_MAIN:
            case STATUS_NAME_GRID_HIRAGANA_TAIL:
            case STATUS_NAME_GRID_HIRAGANA_DIACRITICS:
                display->visible = 1;
                break;
            }

            break;
        case STATUS_NAME_KATAKANA:
            switch (i)
            {
            case STATUS_NAME_GRID_KATAKANA_MAIN:
                display->visible = 1;
                break;
            case STATUS_NAME_GRID_KATAKANA_TAIL:
            case STATUS_NAME_GRID_KATAKANA_SPACE:
                display->visible = 0;
                break;
            }

            break;
        case STATUS_NAME_ALPHANUMERIC:
            switch (i)
            {
            case STATUS_NAME_GRID_DIGITS_LEFT:
            case STATUS_NAME_GRID_DIGITS_RIGHT:
            case STATUS_NAME_GRID_LETTERS_LEFT:
            case STATUS_NAME_GRID_LETTERS_RIGHT:
            case STATUS_NAME_GRID_SYMBOLS_LEFT:
            case STATUS_NAME_GRID_SYMBOLS_RIGHT:
                display->visible = 1;

                if (object->alphabet_symbol_grid != 0)
                {
                    object->alphabet_symbol_grid->visible = 1;
                }

                break;
            }

            break;
        }
    }
}

void StatusNameWindow::update()
{
    FieldMenuController* receiver = g_menu_runtime->callbacks->status_receiver;

    if (receiver->get_focus_window() == this)
    {
        if (this->selected_name_glyph < 0)
        {
            this->selected_name_glyph = 0;
        }

        if (this->selected_name_glyph >= 6)
        {
            this->selected_name_glyph = 6;
        }

        LibWidget* name_cursor = this->name_cursor;
        float cursor_x = this->name_x + 36.0f * this->selected_name_glyph;
        float cursor_y = this->name_y;
        name_cursor->rect.x = cursor_x;
        name_cursor->rect.y = cursor_y;
        name_cursor->needs_redraw = 1;
    }
}

void status_move_name_grid_cursor(StatusNameWindow* object, s32 value)
{
    LibMovingWidget* marker = object->grid_marker;
    LibMovementState& movement = *marker;

    if (movement.arrived != 0)
    {
        if (value < 0)
        {
            value = 98;
        }

        if (value > 98)
        {
            value = 0;
        }

        s32 row = value / 11;
        s32 column = value % 11;
        float x;

        if (column == 0)
        {
            x = object->command_x - 6.0f;
        }
        else if (column < 6)
        {
            x = (155.0f + 34.0f * column) - 4.0f;
        }
        else
        {
            x = 48.0f + (155.0f + 34.0f * column);
        }

        movement.set_move_target(x, 16.0f + (110.0f + 28.0f * row), 1.0f / 15.0f);
        object->selected_grid_cell = value;
        field_play_menu_sound(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->callbacks), 0);
    }
}

void StatusNameWindow::on_right_repeat()
{
    s32 value = this->selected_grid_cell;
    s32 quotient = value / 11;
    s32 remainder = value % 11;

    if (remainder == 10)
    {
        status_move_name_grid_cursor(this, quotient * 11);
    }
    else
    {
        status_move_name_grid_cursor(this, value + 1);
    }
}

void StatusNameWindow::on_left_repeat()
{
    s32 value = this->selected_grid_cell;
    s32 quotient = value / 11;
    s32 remainder = value % 11;

    if (remainder == 0)
    {
        status_move_name_grid_cursor(this, quotient * 11 + 10);
    }
    else
    {
        status_move_name_grid_cursor(this, value - 1);
    }
}

void StatusNameWindow::on_down_repeat()
{
    s32 value = this->selected_grid_cell;

    if (value / 11 == 8)
    {
        status_move_name_grid_cursor(this, value % 11);
    }
    else
    {
        status_move_name_grid_cursor(this, value + 11);
    }
}

void StatusNameWindow::on_up_repeat()
{
    s32 value = this->selected_grid_cell;

    if (value / 11 == 0)
    {
        status_move_name_grid_cursor(this, value % 11 + 88);
    }
    else
    {
        status_move_name_grid_cursor(this, value - 11);
    }
}

void StatusNameWindow::on_select()
{
    s8* row = this->default_names[this->selection->slots[this->selection->current] - 1];

    for (s32 i = 0; i < 24; ++i)
    {
        this->name_bytes[i] = 0;
    }

    for (s32 i = 0; i < 24; ++i)
    {
        s8 value = row[i];

        if (value == 0)
        {
            break;
        }

        this->name_bytes[i] = value;
    }

    this->last_name_byte = 0;
    s8 last;

    for (;;)
    {
        last = this->last_name_byte;

        if (this->name_bytes[last] == 0)
        {
            break;
        }

        this->last_name_byte = last + 1;
    }

    if (last > 0)
    {
        this->last_name_byte = last - 1;
    }

    status_refresh_name_markers(this);
    status_refresh_name_glyphs(this);
    field_play_menu_sound(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->callbacks), 1);
}

void StatusNameWindow::on_start()
{
    status_move_name_grid_cursor(this, STATUS_NAME_COMMAND_CONFIRM);
}

s32 StatusNameWindow::on_r1()
{
    return 0;
}

s32 StatusNameWindow::on_l1()
{
    return 0;
}

u8 StatusNameWindow::on_cancel()
{
    status_remove_last_name_entry(this);
    return 2;
}

u8 StatusNameWindow::on_confirm()
{
    u8 result = 0;

    switch (selected_grid_cell)
    {
    case STATUS_NAME_COMMAND_HIRAGANA:
    case STATUS_NAME_COMMAND_KATAKANA:
    case STATUS_NAME_COMMAND_ALPHANUMERIC:
        return 0;
    case STATUS_NAME_COMMAND_BACKSPACE:
        result = status_remove_last_name_entry(this);
        break;
    case STATUS_NAME_COMMAND_DEFAULT:
    {
        s8* row = default_names[selection->slots[selection->current] - 1];

        for (s32 i = 0; i < 24; ++i)
        {
            name_bytes[i] = 0;
        }

        for (s32 i = 0; i < 24; ++i)
        {
            s8 value = row[i];

            if (value == 0)
            {
                break;
            }

            name_bytes[i] = value;
        }

        last_name_byte = 0;
        s8 last;

        for (;;)
        {
            last = last_name_byte;

            if (name_bytes[last] == 0)
            {
                break;
            }

            last_name_byte = last + 1;
        }

        if (last > 0)
        {
            last_name_byte = last - 1;
        }

        status_refresh_name_markers(this);
        status_refresh_name_glyphs(this);
        break;
    }
    case STATUS_NAME_COMMAND_CANCEL:
        close_status_selection(this);
        return 2;
    case STATUS_NAME_COMMAND_UNUSED_ROW_6:
    case STATUS_NAME_COMMAND_UNUSED_ROW_7:
        return 0;
    case STATUS_NAME_COMMAND_CONFIRM:
    {
        u8 empty = name_bytes[0] == 0;

        if (empty == 1)
        {
            return 3;
        }

        u8 blank = 1;

        for (s32 i = 0; i < 24; ++i)
        {
            u8 value = name_bytes[i];

            if (value != STATUS_NAME_SPACE && value != 0 && value != STATUS_NAME_HIRAGANA_DELIMITER)
            {
                blank = 0;
            }
        }

        if (blank == 0)
        {
            s8* destination = reinterpret_cast<s8*>(static_cast<StatusCharacterEquipment*>(selection->equipment)[selection->current].character_name);
            const s8* source = reinterpret_cast<const s8*>(name_bytes);

            do
            {
            } while ((*destination++ = *source++) != 0);

            FieldRuntimeValues* section = reinterpret_cast<FieldRuntimeValues*>(
                resident_find_entry(resident_get_entry_table(resident_get_system()), 4));
            memcpy_guess(section->names[selection->slots[selection->current] - 1], name_bytes, 24);
            close_status_selection(this);
        }
        else
        {
            return 3;
        }

        break;
    }
    default:
        u8 full = func_004679B0(name_text) >= 7;

        if (full)
        {
            return 3;
        }

        status_append_selected_name_glyph(this, grid_mode);
        break;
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

s32 StatusNameWindow::create_widgets(void* associated)
{
    selection = g_menu_runtime->callbacks->status_receiver->selected_records();
    selected_character_id = selection->slots[selection->current];
    FieldMenuWindow::create_container(reinterpret_cast<u32>(associated), 16.0f, 72.0f, 16);
    LibPanel* panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 110.0f, 608.0f, 268.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);

    for (s32 index = 0; index < STATUS_NAME_GRID_LABEL_COUNT; index++)
    {
        LibTextWidget* label = new (0) LibTextWidget;

        if (label == 0)
        {
            return 0;
        }

        switch (index)
        {
        case STATUS_NAME_GRID_HIRAGANA_MAIN:
            lib_text_init_resource_rectangle(label, reinterpret_cast<s32>(associated), STATUS_TEXT_HIRAGANA_GRID, 0, 184.0f, 118.0f, 0.0f, 0.0f);
            status_set_spacing(label, 10.0f);
            set_label_spacing_y(label, 4.0f);
            break;
        case STATUS_NAME_GRID_HIRAGANA_TAIL:
            lib_text_init_resource_rectangle(label, reinterpret_cast<s32>(associated), STATUS_TEXT_HIRAGANA_GRID_TAIL, 0, 406.0f, 230.0f, 0.0f, 0.0f);
            status_set_spacing(label, 44.0f);
            set_label_spacing_y(label, 32.0f);
            break;
        case STATUS_NAME_GRID_HIRAGANA_DIACRITICS:
            lib_text_init_resource_rectangle(label, reinterpret_cast<s32>(associated), STATUS_TEXT_HIRAGANA_DIACRITICS, 0, 542.0f, 314.0f, 0.0f, 0.0f);
            break;
        case STATUS_NAME_GRID_KATAKANA_MAIN:
            lib_text_init_resource_rectangle(label, reinterpret_cast<s32>(associated), STATUS_TEXT_KATAKANA_GRID, 0, 184.0f, 118.0f, 0.0f, 0.0f);
            status_set_spacing(label, 10.0f);
            set_label_spacing_y(label, 4.0f);
            label->visible = 0;
            break;
        case STATUS_NAME_GRID_KATAKANA_TAIL:
            lib_text_init_resource_rectangle(label, reinterpret_cast<s32>(associated), STATUS_TEXT_KATAKANA_GRID_TAIL, 0, 406.0f, 230.0f, 0.0f, 0.0f);
            status_set_spacing(label, 44.0f);
            set_label_spacing_y(label, 32.0f);
            label->visible = 0;
            break;
        case STATUS_NAME_GRID_KATAKANA_SPACE:
            lib_text_init_resource_rectangle(label, reinterpret_cast<s32>(associated), STATUS_TEXT_KATAKANA_GRID_SPACE, 0, 406.0f, 314.0f, 0.0f, 0.0f);
            status_set_spacing(label, 112.0f);
            label->visible = 0;
            break;
        case STATUS_NAME_GRID_DIGITS_LEFT:
            lib_text_init_resource_rectangle(label, reinterpret_cast<s32>(associated), STATUS_TEXT_DIGIT_GRID_LEFT, 0, 184.0f, 118.0f, 0.0f, 0.0f);
            status_set_spacing(label, 22.0f);
            set_label_spacing_y(label, 4.0f);
            label->visible = 0;
            break;
        case STATUS_NAME_GRID_DIGITS_RIGHT:
            lib_text_init_resource_rectangle(label, reinterpret_cast<s32>(associated), STATUS_TEXT_DIGIT_GRID_RIGHT, 0, 406.0f, 118.0f, 0.0f, 0.0f);
            status_set_spacing(label, 22.0f);
            set_label_spacing_y(label, 4.0f);
            label->visible = 0;
            break;
        case STATUS_NAME_GRID_LETTERS_LEFT:
            lib_text_init_resource_rectangle(label, reinterpret_cast<s32>(associated), STATUS_TEXT_LETTER_GRID_LEFT, 0, 184.0f, 146.0f, 0.0f, 0.0f);
            status_set_spacing(label, 18.0f);
            set_label_spacing_y(label, 4.0f);
            label->visible = 0;
            break;
        case STATUS_NAME_GRID_LETTERS_RIGHT:
            lib_text_init_resource_rectangle(label, reinterpret_cast<s32>(associated), STATUS_TEXT_LETTER_GRID_RIGHT, 0, 406.0f, 146.0f, 0.0f, 0.0f);
            status_set_spacing(label, 18.0f);
            set_label_spacing_y(label, 4.0f);
            label->visible = 0;
            break;
        case STATUS_NAME_GRID_SYMBOLS_LEFT:
            lib_text_init_resource_rectangle(label, reinterpret_cast<s32>(associated), STATUS_TEXT_SYMBOL_GRID_LEFT, 0, 184.0f, 230.0f, 0.0f, 0.0f);
            status_set_spacing(label, 26.0f);
            set_label_spacing_y(label, 4.0f);
            label->visible = 0;
            break;
        case STATUS_NAME_GRID_SYMBOLS_RIGHT:
            lib_text_init_resource_rectangle(label, reinterpret_cast<s32>(associated), STATUS_TEXT_SYMBOL_GRID_RIGHT, 0, 406.0f, 230.0f, 0.0f, 0.0f);
            status_set_spacing(label, 26.0f);
            set_label_spacing_y(label, 4.0f);
            label->visible = 0;
            break;
        }

        lib_container_attach_widget(window_container, label);
        status_append_text_widget(reinterpret_cast<StatusWidgetList*>(&texts), label);

        if (0 <= index && index < 6)
        {
            label->enabled = 0;
        }

        if (8 <= index && index < STATUS_NAME_GRID_LABEL_COUNT)
        {
            label->enabled = 0;
        }
    }

    alphabet_symbol_grid = new (0) LibTextWidget;
    lib_text_init_resource_rectangle(alphabet_symbol_grid, reinterpret_cast<s32>(associated), STATUS_TEXT_ALPHABET_SYMBOL_GRID, 0, 184.0f, 146.0f, 0.0f, 0.0f);
    set_label_spacing_y(alphabet_symbol_grid, 4.0f);
    alphabet_symbol_grid->visible = 0;
    lib_container_attach_widget(window_container, alphabet_symbol_grid);
    command_x = 32.0f;
    row_height = 28.0f;
    glyph_scale = 0.86f;
    glyph_width = 24.0f * glyph_scale;

    for (s32 index = 0; index < 6; index++)
    {
        command_labels[index] = new (0) LibTextWidget;
        lib_text_init_resource_rectangle(command_labels[index], reinterpret_cast<s32>(associated), index + STATUS_TEXT_HIRAGANA, 1,
                                         command_x, 9.0f + (110.0f + row_height * index), 0.0f, 0.0f);
        LibTextWidget* label = command_labels[index];
        label->set_scale(glyph_scale, glyph_scale);
        lib_container_attach_widget(window_container, command_labels[index]);
        status_append_text_widget(reinterpret_cast<StatusWidgetList*>(&texts), command_labels[index]);

        if (0 <= index && index < 3)
        {
            command_labels[index]->enabled = 0;
        }
    }

    command_labels[6] = new (0) LibTextWidget;
    lib_text_init_resource_rectangle(command_labels[6], reinterpret_cast<s32>(associated), STATUS_TEXT_CONFIRM, 1, command_x, 334.0f, 0.0f, 0.0f);
    command_labels[6]->set_scale(0.9f, 0.9f);
    lib_container_attach_widget(window_container, command_labels[6]);
    status_append_text_widget(reinterpret_cast<StatusWidgetList*>(&texts), command_labels[6]);
    panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 608.0f, 110.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    surname_caption = new (0) LibTextWidget;
    lib_text_init_resource_rectangle(surname_caption, reinterpret_cast<s32>(associated), selection->slots[selection->current] + STATUS_TEXT_CHARACTER_SURNAME_BASE, 0,
                                     404.0f, 43.0f, 0.0f, 0.0f);
    lib_container_attach_widget(window_container, surname_caption);
    status_append_text_widget(reinterpret_cast<StatusWidgetList*>(&texts), surname_caption);

    for (s32 index = 0; index < 7; index++)
    {
        LibTextWidget* marker = new (0) LibTextWidget;
        lib_text_init_resource_rectangle(marker, reinterpret_cast<s32>(associated), STATUS_TEXT_NAME_UNDERLINE, 0,
                                         (152.0f + 36.0f * index) - 2.0f, 57.0f, 0.0f, 0.0f);

        if (first_name_marker == 0)
        {
            first_name_marker = texts.count;
        }

        lib_container_attach_widget(window_container, marker);
        status_append_text_widget(reinterpret_cast<StatusWidgetList*>(&texts), marker);
        marker->set_tint(0x288080);
        marker->set_scale(1.2f, 1.2f);
        marker->draw_scale = 3.6f;
        marker->needs_redraw = 1;
    }

    for (s32 index = 0; index < 7; index++)
    {
        LibTextWidget* marker = new (0) LibTextWidget;
        lib_text_init_resource_rectangle(marker, reinterpret_cast<s32>(associated), STATUS_TEXT_NAME_SHADOW, 0, 152.0f + 36.0f * index, 59.0f, 0.0f, 0.0f);
        marker->draw_scale = 1.8f;
        marker->needs_redraw = 1;
        lib_container_attach_widget(window_container, marker);
        status_append_text_widget(reinterpret_cast<StatusWidgetList*>(&texts), marker);
        marker->set_tint(0x505050);
    }

    name_x = 152.0f;
    name_y = 43.0f;

    for (s32 index = 0; index < 7; index++)
    {
        name_glyph_widgets[index] = new (0) LibTextWidget;
        lib_text_init_resource_rectangle(name_glyph_widgets[index], reinterpret_cast<s32>(associated), STATUS_TEXT_BLANK, 0, name_x + 36.0f * index, name_y, 0.0f, 0.0f);
        lib_container_attach_widget(window_container, name_glyph_widgets[index]);
        status_append_text_widget(reinterpret_cast<StatusWidgetList*>(&texts), name_glyph_widgets[index]);
        name_glyph_widgets[index]->visible = 0;
    }

    name_text = new (0) LibStringLabel;
    const char* name = static_cast<StatusCharacterEquipment*>(selection->equipment)[selection->current].character_name;
    name_text->init_text_rectangle(name_x, name_y, 0.0f, 0.0f, name, 0);
    lib_container_attach_widget(window_container, name_text);
    status_append_name_widget(reinterpret_cast<StatusWidgetList*>(&string_labels), name_text);
    status_set_spacing(name_text, 8.0f);
    name_cursor = new (0) LibSelectionBox;
    lib_selection_box_init(static_cast<LibSelectionBox*>(name_cursor), name_x + 36.0f * selected_name_glyph, name_y, 24.0f, 24.0f);
    lib_container_attach_widget(window_container, name_cursor);
    portrait_resource_slot = selection->slots[selection->current];
    portrait = new (0) ItemCreationOptionResourceDisplay;
    void* allocation = field_get_aligned_allocation(g_menu_runtime->slots, portrait_resource_slot);
    FieldResourceRecord* resource = static_cast<FieldResourceRecord*>(field_get_builtin_resource_data(g_menu_runtime->slots, portrait_resource_slot));
    portrait->image_buffer = allocation;
    portrait->image_slot = portrait_resource_slot;
    portrait->init_image_display(40.0f, 15.0f, resource);
    lib_container_attach_widget(window_container, portrait);
    portrait->depth_offset = 3;
    grid_marker = new (0) LibMovingWidget;
    lib_moving_widget_init_position(grid_marker, 0.0f, 0.0f);
    lib_container_attach_widget(window_container, grid_marker);
    grid_marker->set_move_target(command_x - 6.0f, 214.0f, 0.1f);
    status_select_alphanumeric_grid(this, grid_mode);
    lib_text_set_resource(surname_caption, get_resource_slot(), selection->slots[selection->current] + STATUS_TEXT_CHARACTER_SURNAME_BASE, 0);
    const s8* saved = reinterpret_cast<const s8*>(static_cast<StatusCharacterEquipment*>(selection->equipment)[selection->current].character_name);

    for (s32 index = 0; index < 24; index++)
    {
        name_bytes[index] = 0;
    }

    for (s32 index = 0; index < 24; index++)
    {
        s8 value = saved[index];

        if (value == 0)
        {
            break;
        }

        name_bytes[index] = value;
    }

    last_name_byte = 0;
    s8 last;

    for (;;)
    {
        last = last_name_byte;

        if (name_bytes[last] == 0)
        {
            break;
        }

        last_name_byte = last + 1;
    }

    if (last > 0)
    {
        last_name_byte = last - 1;
    }

    status_refresh_name_glyphs(this);
    status_refresh_name_markers(this);
    return 1;
}

LibImageWidget::~LibImageWidget()
{
}

StatusNameWindow::StatusNameWindow()
{
    selection = 0;
    surname_caption = 0;
    name_text = 0;
    name_glyph_widgets[0] = 0;
    name_glyph_widgets[1] = 0;
    name_glyph_widgets[2] = 0;
    name_glyph_widgets[3] = 0;
    name_glyph_widgets[4] = 0;
    name_glyph_widgets[5] = 0;
    name_glyph_widgets[6] = 0;
    first_name_marker = 0;
    selected_name_glyph = 0;
    last_name_byte = 0;

    for (s32 i = 0; i < 24; ++i)
    {
        name_bytes[i] = 0;
    }

    name_glyph_keys[0] = 0;
    name_glyph_keys[1] = 0;
    name_glyph_keys[2] = 0;
    name_glyph_keys[3] = 0;
    name_glyph_keys[4] = 0;
    name_glyph_keys[5] = 0;
    name_glyph_keys[6] = 0;
    status_initialize_name_maps(this);
    name_cursor = 0;
    name_x = 0;
    name_y = 0;
    selected_character_id = 0;
    command_x = 0;
    row_height = 0;
    glyph_scale = 0;
    glyph_width = 0;
    strcpy_guess(reinterpret_cast<char*>(default_names[0]), g_status_default_fayt_name);
    strcpy_guess(reinterpret_cast<char*>(default_names[1]), g_status_default_sophia_name);
    strcpy_guess(reinterpret_cast<char*>(default_names[2]), g_status_default_maria_name);
    strcpy_guess(reinterpret_cast<char*>(default_names[3]), g_status_default_cliff_name);
    strcpy_guess(reinterpret_cast<char*>(default_names[4]), g_status_default_nel_name);
    strcpy_guess(reinterpret_cast<char*>(default_names[5]), g_status_default_albel_name);
    strcpy_guess(reinterpret_cast<char*>(default_names[6]), g_status_default_roger_name);
    strcpy_guess(reinterpret_cast<char*>(default_names[7]), g_status_default_peppita_name);
    strcpy_guess(reinterpret_cast<char*>(default_names[8]), g_status_default_adray_name);
    strcpy_guess(reinterpret_cast<char*>(default_names[9]), g_status_default_mirage_name);
    portrait = 0;
    portrait_resource_slot = 0;
    selected_grid_cell = STATUS_NAME_COMMAND_BACKSPACE;
    grid_mode = STATUS_NAME_ALPHANUMERIC;
    alphabet_symbol_grid = 0;
}

void status_update_scroll(StatusCharacterWindow* object)
{
    if (object->scroll_active == 0)
    {
        return;
    }

    if (object->scroll_active == 1)
    {
        move_status_display_list(&object->text_widgets, object);
        move_status_display_list(&object->numeric_widgets, object);
        move_status_display_list(&object->item_widgets, object);
        object->scroll_timer += 1.0f;

        if (object->scroll_timer >= 4.0f)
        {
            object->scroll_active = 0;
        }

        if (object->scroll_delta >= 0.0f)
        {
            object->scroll_position -= object->scroll_extent / 4.0f;
        }
        else
        {
            object->scroll_position += object->scroll_extent / 4.0f;
        }

        LibListIndicator* marker = object->scroll_marker;
        marker->position = object->scroll_position;
        marker->needs_redraw = 1;
    }
}

void status_begin_scroll(StatusCharacterWindow* object, u16 scroll_page)
{
    if (object->scroll_active == 0 && (scroll_page != 0 || object->scroll_page != 0) && (scroll_page != 1 || object->scroll_page != 1))
    {
        object->scroll_page++;

        if (object->scroll_page >= 2)
        {
            object->scroll_page = 0;
        }

        if (scroll_page == 0)
        {
            object->scroll_delta = object->scroll_step;
        }
        else if (scroll_page == 1)
        {
            object->scroll_delta = -object->scroll_step;
        }

        if (object->scroll_active == 0)
        {
            object->scroll_active = 1;
            object->scroll_timer = 0.0f;
        }

        field_play_menu_sound(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->callbacks), 0);
    }
}

void StatusCharacterWindow::on_down_repeat()
{
    status_begin_scroll(this, 1);
}

void StatusCharacterWindow::on_up_repeat()
{
    status_begin_scroll(this, 0);
}

/**
 * @brief Refresh the selected character's name, statistics, equipment, and status captions.
 * @param object Status record window.
 */
void status_refresh_character_display(StatusCharacterWindow* object)
{
    FieldRecordSelection* selection = object->selection;
    s8 current = selection->current;
    lib_character_recalculate_stats(
        reinterpret_cast<LibCharacterRecord*>(&reinterpret_cast<StatusCharacterRecord*>(selection->records)[current]),
        reinterpret_cast<LibCharacterEquipment*>(&static_cast<StatusCharacterEquipment*>(selection->equipment)[current]), 0, -1);
    LibStringLabel* record = object->character_name_widget;
    record->text = status_equipment(object->selection)->character_name;
    record->needs_redraw = 1;
    status_set_numeric(object->hp_value, status_character(object->selection)->get_hp());
    status_set_numeric(object->max_hp_value, status_character(object->selection)->get_max_hp());
    status_set_numeric(object->mp_value, status_character(object->selection)->get_mp());
    status_set_numeric(object->max_mp_value, status_character(object->selection)->get_max_mp());
    status_set_numeric(object->level_value, status_character(object->selection)->get_level());
    status_set_numeric(object->experience_value, status_character(object->selection)->get_experience());
    StatusCharacterRecord* character = &reinterpret_cast<StatusCharacterRecord*>(status_record_table(object->selection))[status_selected_index(object->selection)];

    if (character->get_level() < 255)
    {
        s32 total = 0;
        s32 level = character->get_level();
        StatusExperienceTable* experience = new (0) StatusExperienceTable;
        status_set_numeric(object->next_level_experience_value, lib_experience_needed(experience, level + 1, character, &total));

        if (experience != 0)
        {
            delete experience;
        }

        object->next_level_experience_value->visible = 1;
        object->max_level_caption->visible = 0;
    }
    else
    {
        object->next_level_experience_value->visible = 0;
        object->max_level_caption->visible = 1;
    }

    status_set_numeric(object->attack_value, status_character(object->selection)->get_attack());
    status_set_numeric(object->defense_value, status_character(object->selection)->get_defense());
    status_set_numeric(object->agility_value, status_character(object->selection)->get_agility());
    status_set_numeric(object->hit_value, status_character(object->selection)->get_hit());
    status_set_numeric(object->intelligence_value, status_character(object->selection)->get_intelligence());

    for (s32 index = 0; index < 4; index++)
    {
        s16 identifier = status_equipment(object->selection)->get_allocation_id(index);

        if (identifier == 0)
        {
            object->equipment_values[index]->visible = 0;
            object->empty_equipment_captions[index]->visible = 1;
        }
        else
        {
            ItemCreationAllocationRecord* allocation = status_allocation(identifier);

            if (allocation == 0)
            {
                object->equipment_values[index]->visible = 0;
                object->empty_equipment_captions[index]->visible = 1;
            }
            else
            {
                u16 item = allocation->definition_index();
                u8 modification = allocation->modification_number;
                status_set_item(object->equipment_values[index], item + 1, modification);
                object->equipment_values[index]->visible = 1;
                object->empty_equipment_captions[index]->visible = 0;
            }
        }
    }

    object->selected_slot = object->selection->slots[object->selection->current];
    LibTextExtent* name_bounds = func_00467950(object->character_name_widget);
    LibTextExtent* surname_bounds = lib_text_measure_bounds(object->surname_caption);
    set_status_record_rectangle(object->surname_caption, object->name_x + name_bounds->width, object->name_y, surname_bounds->width, 24.0f);
    lib_text_set_resource(object->surname_caption, object->get_resource_slot(), object->selected_slot + STATUS_TEXT_CHARACTER_SURNAME_BASE, 0);
    status_refresh_portrait(object);
    status_refresh_battle_skill_keys(object);
    status_set_numeric(object->sp_value, status_equipment(object->selection)->get_sp());
    status_set_numeric(object->assigned_cp_value, object->assigned_cp);
    status_set_numeric(object->cp_value, status_equipment(object->selection)->get_cp());
    u32 source0 = object->get_resource_slot();
    lib_text_set_resource(object->short_minor_attack_skill_caption, source0, object->battle_skill_caption_keys[0], 0);
    u32 source1 = object->get_resource_slot();
    lib_text_set_resource(object->long_minor_attack_skill_caption, source1, object->battle_skill_caption_keys[1], 0);
    u32 source2 = object->get_resource_slot();
    lib_text_set_resource(object->short_major_attack_skill_caption, source2, object->battle_skill_caption_keys[2], 0);
    u32 source3 = object->get_resource_slot();
    lib_text_set_resource(object->long_major_attack_skill_caption, source3, object->battle_skill_caption_keys[3], 0);
    u32 source4 = object->get_resource_slot();
    lib_text_set_resource(object->support_skill_1_caption, source4, object->battle_skill_caption_keys[4], 0);
    u32 source5 = object->get_resource_slot();
    lib_text_set_resource(object->support_skill_2_caption, source5, object->battle_skill_caption_keys[5], 0);
}

void StatusCharacterWindow::on_focus_returned()
{
    LibStringLabel* character_name_widget = this->character_name_widget;
    character_name_widget->text = static_cast<StatusCharacterEquipment*>(this->selection->equipment)[this->selection->current].character_name;
    character_name_widget->needs_redraw = 1;
    this->selected_slot = this->selection->slots[this->selection->current];
    LibTextExtent* name_bounds = func_00467950(this->character_name_widget);
    u32 source = this->get_resource_slot();
    lib_text_set_resource(this->surname_caption, source, this->selected_slot + STATUS_TEXT_CHARACTER_SURNAME_BASE, 0);
    LibTextExtent* surname_bounds = lib_text_measure_bounds(this->surname_caption);
    set_status_record_rectangle(this->surname_caption, this->name_x + name_bounds->width,
                                this->name_y, surname_bounds->width, 24.0f);
    this->name_entry_hint->visible = 1;
    this->name_divider->visible = 1;
    this->window_container->visible = 1;
}

/**
 * @brief Update nested-display cancellation and status-window transitions.
 */
void StatusCharacterWindow::update()
{
    if (this->model_cancel_pending != 0 && this->character_model->is_idle())
    {
        if (this->character_model != 0)
        {
            this->character_model->release();
            this->character_model = 0;
        }

        if (this->model_reload_pending != 0)
        {
            status_create_character_model(this);
            this->model_reload_pending = 0;
        }
        else
        {
            this->portrait->visible = 1;
            lib_text_set_resource(this->color_setup_hint, this->get_resource_slot(), STATUS_TEXT_COLOR_SETUP_HINT, 0);
        }

        this->model_cancel_pending = 0;
    }

    FieldMenuController* receiver = g_menu_runtime->callbacks->status_receiver;

    if (receiver->get_focus_window() != this)
    {
        if (this->character_model != 0)
        {
            this->character_model->cancel_request();
            this->model_cancel_pending = 1;
        }

        return;
    }

    status_update_scroll(this);

    if (this->character_change_pending == 1 && this->selection->active == 1)
    {
        status_refresh_character_display(this);
        this->character_change_pending = 0;
    }

    if (this->window_transition_pending != 0 && this->character_model == 0)
    {
        this->set_state(1, 0x80);
    }
}

s32 StatusCharacterWindow::on_r2_repeat()
{
    if (character_change_pending == 1)
    {
        return 0;
    }

    if (selection->count < 2)
    {
        return 0;
    }

    character_change_pending = 1;
    selection->active = 0;
    advance_selection(selection, 1);

    if (character_model != 0)
    {
        character_model->cancel_request();
        model_cancel_pending = 1;
    }

    return 4;
}

s32 StatusCharacterWindow::on_l2_repeat()
{
    if (character_change_pending == 1)
    {
        return 0;
    }

    if (selection->count < 2)
    {
        return 0;
    }

    character_change_pending = 1;
    selection->active = 0;
    advance_selection(selection, 0);

    if (character_model != 0)
    {
        character_model->cancel_request();
        model_cancel_pending = 1;
    }

    return 4;
}

/**
 * @brief Create and attach the nested status display when needed.
 * @param object Status state containing the optional nested display.
 */
void status_create_character_model(StatusCharacterWindow* object)
{
    if (object->character_model == 0)
    {
        object->character_model = new (0) FieldStatusModelWindow;
        FieldRecordSelection* selection = object->selection;
        u16 identifier = selection->slots[selection->current];
        u16 variant = static_cast<StatusCharacterEquipment*>(selection->equipment)[selection->current].character_resource_variant;

        if (variant >= 4)
        {
            variant = 3;
        }

        object->character_model->request_resource(0x290 + 4 * (identifier - 1) + (u16)variant);
        object->character_model->animating = 1;
        object->character_model->replace_camera(g_menu_runtime->model_camera);
        object->character_model->attach_display();

        if (reinterpret_cast<StatusWindowSection*>(
                resident_find_entry(resident_get_entry_table(resident_get_system()), 1))->enabled != 0)
        {
            object->character_model->start_orbit(0.5235988f, 750.0f, 0.0f, 140.0f, 115.0f);
        }
        else
        {
            object->character_model->start_orbit(0.5235988f, 480.0f, 0.0f, 90.0f, 110.0f);
        }

        g_update_list->append_node(object->character_model, -1);
    }
}

u8 StatusCharacterWindow::on_triangle()
{
    if (this->color_setup_hint == 0)
    {
        return 0;
    }

    if (this->character_model != 0)
    {
        this->character_model->cancel_request();
        this->model_cancel_pending = 1;
        FieldRecordSelection* selection = this->selection;
        s32 next = static_cast<StatusCharacterEquipment*>(selection->equipment)[selection->current].character_resource_variant + 1;
        StatusVariantSection* section = reinterpret_cast<StatusVariantSection*>(
            resident_find_entry(resident_get_entry_table(resident_get_system()), 1));
        u16 checksum = section->checksum;
        const u8* begin = section->values;
        const u8* end = reinterpret_cast<const u8*>(&section->checksum);
        u8 maximum;

        if (checksum != lib_compute_checksum(section->seed, begin, end - begin))
        {
            maximum = 0;
        }
        else
        {
            maximum = section->values[3];
        }

        next %= maximum + 1;
        selection = this->selection;
        static_cast<StatusCharacterEquipment*>(selection->equipment)[selection->current].character_resource_variant = next;
        this->model_reload_pending = 1;
        return 1;
    }

    status_create_character_model(this);
    this->portrait->visible = 0;
    lib_text_set_resource(this->color_setup_hint, this->get_resource_slot(), STATUS_TEXT_COLOR_CHANGE_HINT, 0);
    return 1;
}

u8 StatusCharacterWindow::on_cancel()
{
    if (g_menu_runtime->menu_controller == 0)
    {
        return 0;
    }

    if (this->character_model != 0)
    {
        this->character_model->cancel_request();
        this->model_cancel_pending = 1;
    }

    this->window_transition_pending = 1;
    return 2;
}

u8 StatusCharacterWindow::on_confirm()
{
    this->window_container->visible = 0;
    StatusResourceState* target = g_menu_runtime->callbacks->status_receiver;

    if (target != 0)
    {
        target->requested_window = STATUS_WINDOW_NAME;
        target->transition_phase = STATUS_TRANSITION_START;
        g_menu_runtime->callbacks->input_enabled = 0;
    }

    if (this->character_model != 0)
    {
        this->character_model->cancel_request();
        this->model_cancel_pending = 1;
    }

    return 1;
}

void status_refresh_portrait(StatusCharacterWindow* object)
{
    u16 selected = object->selection->slots[object->selection->current];

    for (s32 index = 0; index < 8; index++)
    {
        if (selected == object->resource_slots[index])
        {
            break;
        }
    }

    u16 key;

    if (object->alternate_portrait_group != 0)
    {
        key = selected + 14;
    }
    else if (selected == 1 || selected == 2)
    {
        key = selected + 58;
    }
    else
    {
        key = selected + 14;
    }

    void* allocation = field_get_aligned_allocation(g_menu_runtime->slots, key & 0xFF);
    FieldResourceRecord* record = field_find_resource_record(g_menu_runtime->slots, 0);

    if (object->portrait != 0)
    {
        set_status_resource_scale(object->portrait, 1.3f, 1.3f);
    }

    LibImageWidget* display = object->portrait;

    if (display != 0 && record != 0)
    {
        set_status_widget_position(display, object->portrait_x, object->portrait_y);
        replace_image(object->portrait, allocation, record, static_cast<u8>(key));
    }
}

void status_refresh_battle_skill_keys(StatusCharacterWindow* object)
{
    s32 skill_id, mastery_points, mastery_level, points_to_next_level;
    s32 minor_mp_cost, minor_hp_cost, cp_cost, minor_fury_cost, major_damage_scale_minus_one;

    if (object->selection != 0)
    {
        object->assigned_cp = 0;
        FieldRecordSelection* selection = object->selection;
        StatusCharacterEquipment* record = &static_cast<StatusCharacterEquipment*>(selection->equipment)[selection->current];

        if (record != 0)
        {
            for (s32 index = 0; index < 6; index++)
            {
                object->battle_skill_caption_keys[index] = STATUS_TEXT_NONE;
                s32 entry = status_battle_skill_index(record, index);

                if (entry > 0)
                {
                    selection = object->selection;
                    lib_resolve_detail_entry(&static_cast<StatusCharacterEquipment*>(selection->equipment)[selection->current], selection->slots[selection->current], entry - 1,
                                  &skill_id, &mastery_points, &mastery_level, &points_to_next_level);
                    selection = object->selection;
                    func_004095C0(skill_id, &selection->records[selection->current], &static_cast<StatusCharacterEquipment*>(selection->equipment)[selection->current],
                                  &minor_mp_cost, &minor_hp_cost, &cp_cost, &minor_fury_cost, &major_damage_scale_minus_one, 0, 0, 0);
                    object->assigned_cp += cp_cost;
                    object->battle_skill_caption_keys[index] = skill_id + STATUS_TEXT_BATTLE_SKILL_BASE;
                }
                else
                {
                    object->battle_skill_caption_keys[index] = STATUS_TEXT_NONE;
                }
            }
        }
    }
}

/**
 * @brief Create the selected character's portrait, stat rows, equipment, and scrolling displays.
 * @param associated Full resource source word.
 * @return One on completion, or zero if selection or a stat label is unavailable.
 */
s32 StatusCharacterWindow::create_widgets(u32 associated)
{
    FieldRuntimeValues* flags = reinterpret_cast<FieldRuntimeValues*>(
        resident_find_entry(resident_get_entry_table(resident_get_system()), 4));

    if (flags != 0)
    {
        alternate_portrait_group = (flags->flags[0x1E] & 0x10) != 0;
    }

    selection = g_menu_runtime->callbacks->status_receiver->selected_records();

    if (selection == 0)
    {
        return 0;
    }

    selected_slot = selection->slots[selection->current];
    FieldMenuWindow::create_container(associated, 16.0f, 72.0f, 14);
    container = new (0) LibContainer;
    lib_container_init(container, 0, 16.0f, 72.0f, 9, 0.0f, 0x898);
    lib_queue_display_object(g_field_runtime, container);
    LibPanel* panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 608.0f, 392.0f, 88.0f);
    lib_container_attach_widget(container, panel);
    name_x = 12.0f;
    name_y = 12.0f;
    character_name_widget = new (0) LibStringLabel;
    surname_caption = new (0) LibTextWidget;
    name_divider = new (0) LibMarker;
    character_name_widget->init_text_rectangle(name_x, name_y, 0.0f, 0.0f, status_equipment(selection)->character_name, 0);
    lib_container_attach_widget(window_container, character_name_widget);
    status_append_name_widget(reinterpret_cast<StatusWidgetList*>(&string_labels), character_name_widget);
    LibTextExtent* bounds = func_00467950(character_name_widget);
    lib_text_init_resource_rectangle(surname_caption, associated, selected_slot + STATUS_TEXT_CHARACTER_SURNAME_BASE, 0, name_x + bounds->width, name_y, 0.0f, 0.0f);
    status_set_spacing(surname_caption, -1.0f);
    lib_container_attach_widget(window_container, surname_caption);
    lib_text_measure_bounds(surname_caption);
    float divider_y = 26.0f + name_y;
    lib_marker_init_rectangle(name_divider, 12.0f, divider_y, 584.0f, 3.0f);
    status_set_marker_color(name_divider, 0x888888);
    lib_container_attach_widget(window_container, name_divider);

    if (selection->count > 1)
    {
        LibTextWidget* hint = new (0) LibTextWidget;
        hint->init_resource_rectangle(384.0f, name_y, 0.0f, 0.0f, associated, STATUS_TEXT_MEMBER_HINT, 0);
        lib_container_attach_widget(window_container, hint);
    }

    name_entry_hint = new (0) LibTextWidget;
    lib_text_init_resource_rectangle(name_entry_hint, associated, STATUS_TEXT_NAME_HINT, 0, 520.0f, name_y, 0.0f, 0.0f);
    lib_container_attach_widget(window_container, name_entry_hint);
    LibScissorWidget* scissor = new (0) LibScissorWidget;
    LibScissorWidget* reset = new (0) LibScissorWidget;
    lib_scissor_init_rectangle(scissor, 8.0f, 48.0f, 580.0f, 336.0f);
    lib_container_attach_widget(window_container, scissor);
    portrait_x = 316.0f;
    portrait_y = 52.0f;
    portrait = new (0) ItemCreationOptionResourceDisplay;
    u16 resource_key;

    if (alternate_portrait_group)
    {
        resource_key = selected_slot + 14;
    }
    else if (selected_slot == 1 || selected_slot == 2)
    {
        resource_key = selected_slot + 58;
    }
    else
    {
        resource_key = selected_slot + 14;
    }

    portrait->image_buffer = field_get_aligned_allocation(g_menu_runtime->slots, resource_key & 0xFF);
    portrait->image_slot = resource_key;
    portrait->init_image_display(portrait_x, portrait_y, field_find_resource_record(g_menu_runtime->slots, 0));
    portrait->depth_offset = 3;
    lib_container_attach_widget(window_container, portrait);
    StatusVariantSection* variants = reinterpret_cast<StatusVariantSection*>(
        resident_find_entry(resident_get_entry_table(resident_get_system()), 1));
    u8* variant_begin = variants->values;
    u8* variant_end = reinterpret_cast<u8*>(&variants->checksum);
    u8 variant;

    if (variants->checksum != lib_compute_checksum(variants->seed, variant_begin, variant_end - variant_begin))
    {
        variant = 0;
    }
    else
    {
        variant = variants->values[3];
    }

    if (variant > 0)
    {
        color_setup_hint = new (0) LibTextWidget;
        lib_text_init_resource_rectangle(color_setup_hint, associated, STATUS_TEXT_COLOR_SETUP_HINT, 0, 467.0f, 350.0f, 0.0f, 0.0f);
        lib_container_attach_widget(window_container, color_setup_hint);
    }

    float base_y = portrait_y;

    for (s32 index = 0; index < 8; index++)
    {
        u16 identifier = selection->slots[static_cast<s16>(index)];

        if (identifier != 0)
        {
            resource_slots[index] = identifier;
        }
    }

    hp_value = new (0) LibNumberWidget;
    max_hp_value = new (0) LibNumberWidget;
    mp_value = new (0) LibNumberWidget;
    max_mp_value = new (0) LibNumberWidget;
    level_value = new (0) LibNumberWidget;
    experience_value = new (0) LibNumberWidget;
    next_level_experience_value = new (0) LibNumberWidget;
    max_level_caption = new (0) LibTextWidget;
    attack_value = new (0) LibNumberWidget;
    defense_value = new (0) LibNumberWidget;
    agility_value = new (0) LibNumberWidget;
    hit_value = new (0) LibNumberWidget;
    intelligence_value = new (0) LibNumberWidget;
    sp_value = new (0) LibNumberWidget;
    assigned_cp_value = new (0) LibNumberWidget;
    cp_value = new (0) LibNumberWidget;
    skills_label = new (0) LibTextWidget;
    sp_label = new (0) LibTextWidget;
    cp_label = new (0) LibTextWidget;
    cp_separator = new (0) LibTextWidget;
    short_minor_attack_button = new (0) LibTextWidget;
    short_minor_attack_label = new (0) LibTextWidget;
    long_minor_attack_button = new (0) LibTextWidget;
    long_minor_attack_label = new (0) LibTextWidget;
    short_major_attack_button = new (0) LibTextWidget;
    short_major_attack_label = new (0) LibTextWidget;
    long_major_attack_button = new (0) LibTextWidget;
    long_major_attack_label = new (0) LibTextWidget;
    support_skill_1_label = new (0) LibTextWidget;
    support_skill_1_caption = new (0) LibTextWidget;
    support_skill_2_label = new (0) LibTextWidget;
    support_skill_2_caption = new (0) LibTextWidget;
    short_minor_attack_skill_caption = new (0) LibTextWidget;
    long_minor_attack_skill_caption = new (0) LibTextWidget;
    short_major_attack_skill_caption = new (0) LibTextWidget;
    long_major_attack_skill_caption = new (0) LibTextWidget;
    status_append_numeric_widget(reinterpret_cast<StatusWidgetList*>(&numeric_widgets), hp_value);
    status_append_numeric_widget(reinterpret_cast<StatusWidgetList*>(&numeric_widgets), max_hp_value);
    status_append_numeric_widget(reinterpret_cast<StatusWidgetList*>(&numeric_widgets), mp_value);
    status_append_numeric_widget(reinterpret_cast<StatusWidgetList*>(&numeric_widgets), max_mp_value);
    status_append_numeric_widget(reinterpret_cast<StatusWidgetList*>(&numeric_widgets), level_value);
    status_append_numeric_widget(reinterpret_cast<StatusWidgetList*>(&numeric_widgets), experience_value);
    status_append_numeric_widget(reinterpret_cast<StatusWidgetList*>(&numeric_widgets), next_level_experience_value);
    status_append_numeric_widget(reinterpret_cast<StatusWidgetList*>(&numeric_widgets), attack_value);
    status_append_numeric_widget(reinterpret_cast<StatusWidgetList*>(&numeric_widgets), defense_value);
    status_append_numeric_widget(reinterpret_cast<StatusWidgetList*>(&numeric_widgets), agility_value);
    status_append_numeric_widget(reinterpret_cast<StatusWidgetList*>(&numeric_widgets), hit_value);
    status_append_numeric_widget(reinterpret_cast<StatusWidgetList*>(&numeric_widgets), intelligence_value);
    status_append_numeric_widget(reinterpret_cast<StatusWidgetList*>(&numeric_widgets), sp_value);
    status_append_numeric_widget(reinterpret_cast<StatusWidgetList*>(&numeric_widgets), assigned_cp_value);
    status_append_numeric_widget(reinterpret_cast<StatusWidgetList*>(&numeric_widgets), cp_value);
    status_append_text_widget(reinterpret_cast<StatusWidgetList*>(&text_widgets), skills_label);
    status_append_text_widget(reinterpret_cast<StatusWidgetList*>(&text_widgets), sp_label);
    status_append_text_widget(reinterpret_cast<StatusWidgetList*>(&text_widgets), cp_label);
    status_append_text_widget(reinterpret_cast<StatusWidgetList*>(&text_widgets), cp_separator);
    status_append_text_widget(reinterpret_cast<StatusWidgetList*>(&text_widgets), short_minor_attack_button);
    status_append_text_widget(reinterpret_cast<StatusWidgetList*>(&text_widgets), short_minor_attack_label);
    status_append_text_widget(reinterpret_cast<StatusWidgetList*>(&text_widgets), long_minor_attack_button);
    status_append_text_widget(reinterpret_cast<StatusWidgetList*>(&text_widgets), long_minor_attack_label);
    status_append_text_widget(reinterpret_cast<StatusWidgetList*>(&text_widgets), short_major_attack_button);
    status_append_text_widget(reinterpret_cast<StatusWidgetList*>(&text_widgets), short_major_attack_label);
    status_append_text_widget(reinterpret_cast<StatusWidgetList*>(&text_widgets), long_major_attack_button);
    status_append_text_widget(reinterpret_cast<StatusWidgetList*>(&text_widgets), long_major_attack_label);
    status_append_text_widget(reinterpret_cast<StatusWidgetList*>(&text_widgets), support_skill_1_label);
    status_append_text_widget(reinterpret_cast<StatusWidgetList*>(&text_widgets), support_skill_1_caption);
    status_append_text_widget(reinterpret_cast<StatusWidgetList*>(&text_widgets), support_skill_2_label);
    status_append_text_widget(reinterpret_cast<StatusWidgetList*>(&text_widgets), support_skill_2_caption);
    status_append_text_widget(reinterpret_cast<StatusWidgetList*>(&text_widgets), short_minor_attack_skill_caption);
    status_append_text_widget(reinterpret_cast<StatusWidgetList*>(&text_widgets), long_minor_attack_skill_caption);
    status_append_text_widget(reinterpret_cast<StatusWidgetList*>(&text_widgets), short_major_attack_skill_caption);
    status_append_text_widget(reinterpret_cast<StatusWidgetList*>(&text_widgets), long_major_attack_skill_caption);

    for (s32 index = 0; index <= 4; index++)
    {
        LibTextWidget* label = new (0) LibTextWidget;
        lib_text_init_resource_rectangle(label, associated, STATUS_TEXT_HP + index, 1, 16.0f, base_y + 24.0f * static_cast<float>(index), 0.0f, 0.0f);
        label->set_tint(0x806080);
        label->set_scale(0.85f, 0.85f);
        lib_container_attach_widget(window_container, label);
        status_append_text_widget(reinterpret_cast<StatusWidgetList*>(&text_widgets), label);
    }

    FieldRecordSelection* selected = selection;
    s8 current = selected->current;
    StatusCharacterRecord* character = &reinterpret_cast<StatusCharacterRecord*>(selected->records)[current];
    lib_character_recalculate_stats(reinterpret_cast<LibCharacterRecord*>(character),
                                    reinterpret_cast<LibCharacterEquipment*>(&static_cast<StatusCharacterEquipment*>(selected->equipment)[current]), 0, -1);
    s32 hp = status_character(selection)->get_hp();
    s32 mp = status_character(selection)->get_mp();
    s32 maximum_hp = status_character(selection)->get_max_hp();
    s32 maximum_mp = status_character(selection)->get_max_mp();
    character = &reinterpret_cast<StatusCharacterRecord*>(status_record_table(selection))[status_selected_index(selection)];
    s32 level = character->get_level();
    s32 experience = character->get_experience();
    hp_value->init_numeric_resource_rectangle(58.0f, base_y, 60.0f, 24.0f, hp, 0, 0);
    lib_container_attach_widget(window_container, hp_value);
    hp_value->set_scale(0.9f, 0.9f);
    float mp_y = 24.0f + base_y;
    mp_value->init_numeric_resource_rectangle(58.0f, mp_y, 60.0f, 24.0f, mp, 0, 0);
    lib_container_attach_widget(window_container, mp_value);
    mp_value->set_scale(0.9f, 0.9f);
    max_hp_value->init_numeric_resource_rectangle(142.0f, base_y, 60.0f, 24.0f, maximum_hp, 0, 0);
    lib_container_attach_widget(window_container, max_hp_value);
    max_hp_value->set_scale(0.9f, 0.9f);
    max_mp_value->init_numeric_resource_rectangle(142.0f, mp_y, 60.0f, 24.0f, maximum_mp, 0, 0);
    lib_container_attach_widget(window_container, max_mp_value);
    max_mp_value->set_scale(0.9f, 0.9f);
    level_value->init_numeric_resource_rectangle(142.0f, 48.0f + base_y, 60.0f, 24.0f, level, 0, 0);
    lib_container_attach_widget(window_container, level_value);
    level_value->set_scale(0.9f, 0.9f);
    experience_value->init_numeric_resource_rectangle(142.0f, 72.0f + base_y, 60.0f, 24.0f, experience, 0, 0);
    lib_container_attach_widget(window_container, experience_value);
    experience_value->set_scale(0.9f, 0.9f);
    character = status_character(selection);
    s32 total = 0;
    level = character->get_level();
    StatusExperienceTable* table = new (0) StatusExperienceTable;
    s32 remaining_experience = lib_experience_needed(table, level + 1, character, &total);
    float next_y = 96.0f + base_y;
    next_level_experience_value->init_numeric_resource_rectangle(142.0f, next_y, 60.0f, 24.0f, remaining_experience, 0, 0);
    lib_container_attach_widget(window_container, next_level_experience_value);
    next_level_experience_value->set_scale(0.9f, 0.9f);

    if (table != 0)
    {
        delete table;
    }

    lib_text_init_resource_rectangle(max_level_caption, associated, STATUS_TEXT_MAX_LEVEL, 0, 158.0f, next_y, 0.0f, 0.0f);
    max_level_caption->set_scale(0.9f, 0.9f);
    max_level_caption->set_tint(0x508050);
    lib_container_attach_widget(window_container, max_level_caption);
    status_append_text_widget(reinterpret_cast<StatusWidgetList*>(&text_widgets), max_level_caption);

    for (s32 index = 0; index < 2; index++)
    {
        LibTextWidget* separator = new (0) LibTextWidget;
        lib_text_init_resource_rectangle(separator, associated, STATUS_TEXT_SLASH, 0, 128.0f, base_y + 24.0f * static_cast<float>(index), 0.0f, 0.0f);
        separator->set_tint(0x806080);
        separator->set_scale(0.85f, 0.85f);
        lib_container_attach_widget(window_container, separator);
        status_append_text_widget(reinterpret_cast<StatusWidgetList*>(&text_widgets), separator);
    }

    for (s32 key = STATUS_TEXT_ATTACK; key <= STATUS_TEXT_ACCESSORY_2; key++)
    {
        LibTextWidget* label = new (0) LibTextWidget;

        if (label == 0)
        {
            return 0;
        }

        switch (key)
        {
        case STATUS_TEXT_ATTACK:
        case STATUS_TEXT_DEFENSE:
        case STATUS_TEXT_AGILITY:
        case STATUS_TEXT_HIT:
        case STATUS_TEXT_INTELLIGENCE:
            lib_text_init_resource_rectangle(label, associated, key, 1, 234.0f, base_y + 24.0f * static_cast<float>(key - STATUS_TEXT_ATTACK), 0.0f, 0.0f);
            label->set_scale(0.85f, 0.85f);
            break;
        case STATUS_TEXT_WEAPON:
        case STATUS_TEXT_ARMOR:
        case STATUS_TEXT_ACCESSORY_1:
        case STATUS_TEXT_ACCESSORY_2:
            lib_text_init_resource_rectangle(label, associated, key, 1, 16.0f, 2.0f + (180.0f + 48.0f * static_cast<float>(key - STATUS_TEXT_WEAPON)), 0.0f, 0.0f);
            label->set_scale(0.75f, 0.75f);
            break;
        }

        label->set_tint(0x806080);
        lib_container_attach_widget(window_container, label);
        status_append_text_widget(reinterpret_cast<StatusWidgetList*>(&text_widgets), label);
    }

    attack_value->init_numeric_resource_rectangle(294.0f, base_y, 48.0f, 24.0f, status_character(selection)->get_attack(), 0, 0);
    lib_container_attach_widget(window_container, attack_value);
    attack_value->set_scale(0.9f, 0.9f);
    s32 defense = status_character(selection)->get_defense();
    defense_value->init_numeric_resource_rectangle(294.0f, status_row_y(base_y, 1), 48.0f, 24.0f, defense, 0, 0);
    lib_container_attach_widget(window_container, defense_value);
    defense_value->set_scale(0.9f, 0.9f);
    s32 agility = status_character(selection)->get_agility();
    agility_value->init_numeric_resource_rectangle(294.0f, status_row_y(base_y, 2), 48.0f, 24.0f, agility, 0, 0);
    lib_container_attach_widget(window_container, agility_value);
    agility_value->set_scale(0.9f, 0.9f);
    s32 hit = status_character(selection)->get_hit();
    hit_value->init_numeric_resource_rectangle(294.0f, status_row_y(base_y, 3), 48.0f, 24.0f, hit, 0, 0);
    lib_container_attach_widget(window_container, hit_value);
    hit_value->set_scale(0.9f, 0.9f);
    s32 intelligence = status_character(selection)->get_intelligence();
    intelligence_value->init_numeric_resource_rectangle(294.0f, status_row_y(base_y, 4), 48.0f, 24.0f, intelligence, 0, 0);
    lib_container_attach_widget(window_container, intelligence_value);
    intelligence_value->set_scale(0.9f, 0.9f);

    for (s32 index = 0; index < 4; index++)
    {
        equipment_values[index] = new (0) LibItemCodeWidget;
        empty_equipment_captions[index] = new (0) LibTextWidget;
        status_append_item_widget(reinterpret_cast<StatusWidgetList*>(&item_widgets), equipment_values[index]);
        status_append_text_widget(reinterpret_cast<StatusWidgetList*>(&text_widgets), empty_equipment_captions[index]);
    }

    for (s32 index = 0; index < 4; index++)
    {
        float item_y = 204.0f + 48.0f * static_cast<float>(index);
        lib_item_code_init_rectangle(equipment_values[index], 32.0f, item_y, 306.000030517578125f, 20.40000152587890625f, 0, 0, 0);
        equipment_values[index]->set_scale(0.85f, 0.85f);
        status_set_item_flag(equipment_values[index], 1);
        lib_container_attach_widget(window_container, equipment_values[index]);
        lib_text_init_resource_rectangle(empty_equipment_captions[index], associated, STATUS_TEXT_NONE, 0, 32.0f, item_y, 0.0f, 0.0f);
        empty_equipment_captions[index]->set_scale(0.85f, 0.85f);
        lib_container_attach_widget(window_container, empty_equipment_captions[index]);
    }

    status_refresh_battle_skill_keys(this);
    float lower_y = 392.0f + base_y;
    lib_text_init_resource_rectangle(skills_label, associated, STATUS_TEXT_SKILLS, 1, 16.0f, lower_y, 0.0f, 0.0f);
    skills_label->set_tint(0x806080);
    skills_label->set_scale(0.85f, 0.85f);
    lib_container_attach_widget(window_container, skills_label);
    lib_text_init_resource_rectangle(sp_label, associated, STATUS_TEXT_SP, 1, 16.0f, lower_y + 24.0f, 0.0f, 0.0f);
    sp_label->set_tint(0x806080);
    sp_label->set_scale(0.85f, 0.85f);
    lib_container_attach_widget(window_container, sp_label);
    lib_text_init_resource_rectangle(cp_label, associated, STATUS_TEXT_CP, 1, 16.0f, lower_y + 48.0f, 0.0f, 0.0f);
    cp_label->set_tint(0x806080);
    cp_label->set_scale(0.85f, 0.85f);
    lib_container_attach_widget(window_container, cp_label);
    sp_value->init_numeric_resource_rectangle(158.0f, lower_y + 24.0f, 48.0f, 24.0f, 8888, 0, 0);
    sp_value->set_scale(0.9f, 0.9f);
    lib_container_attach_widget(window_container, sp_value);
    assigned_cp_value->init_numeric_resource_rectangle(70.0f, lower_y + 48.0f, 48.0f, 24.0f, 8888, 1, 0);
    assigned_cp_value->set_scale(0.9f, 0.9f);
    lib_container_attach_widget(window_container, assigned_cp_value);
    cp_separator->init_resource_rectangle(130.0f, lower_y + 48.0f, 0.0f, 0.0f, associated, STATUS_TEXT_SLASH, 1);
    cp_separator->set_scale(0.85f, 0.85f);
    lib_container_attach_widget(window_container, cp_separator);
    cp_value->init_numeric_resource_rectangle(158.0f, lower_y + 48.0f, 48.0f, 24.0f, status_equipment(selection)->get_cp(), 0, 0);
    cp_value->set_scale(0.9f, 0.9f);
    lib_container_attach_widget(window_container, cp_value);
    lib_text_init_resource_rectangle(short_minor_attack_button, associated, STATUS_TEXT_MINOR_ATTACK_BUTTON, 0, 16.0f, 553.0f, 0.0f, 0.0f);
    lib_text_init_resource_rectangle(short_minor_attack_label, associated, STATUS_TEXT_SHORT_RANGE, 1, 46.0f, 556.0f, 96.0f, 24.0f);
    short_minor_attack_skill_caption->init_resource_rectangle(124.0f, 556.0f, 0.0f, 0.0f, associated, battle_skill_caption_keys[0], 0);
    short_minor_attack_button->set_scale(0.8f, 0.8f);
    lib_container_attach_widget(window_container, short_minor_attack_button);
    short_minor_attack_label->set_scale(0.8f, 0.8f);
    short_minor_attack_label->set_tint(0x806080);
    short_minor_attack_label->set_horizontal_align(0);
    short_minor_attack_label->set_vertical_align(1);
    lib_container_attach_widget(window_container, short_minor_attack_label);
    short_minor_attack_skill_caption->set_scale(0.9f, 0.9f);
    status_set_spacing(short_minor_attack_skill_caption, -1.0f);
    lib_container_attach_widget(window_container, short_minor_attack_skill_caption);
    lib_text_init_resource_rectangle(long_minor_attack_button, associated, STATUS_TEXT_MINOR_ATTACK_BUTTON, 0, 16.0f, 591.0f, 0.0f, 0.0f);
    lib_text_init_resource_rectangle(long_minor_attack_label, associated, STATUS_TEXT_LONG_RANGE, 1, 46.0f, 594.0f, 96.0f, 24.0f);
    long_minor_attack_skill_caption->init_resource_rectangle(124.0f, 594.0f, 0.0f, 0.0f, associated, battle_skill_caption_keys[1], 0);
    long_minor_attack_button->set_scale(0.8f, 0.8f);
    lib_container_attach_widget(window_container, long_minor_attack_button);
    long_minor_attack_label->set_scale(0.8f, 0.8f);
    long_minor_attack_label->set_tint(0x806080);
    long_minor_attack_label->set_horizontal_align(0);
    long_minor_attack_label->set_vertical_align(1);
    lib_container_attach_widget(window_container, long_minor_attack_label);
    long_minor_attack_skill_caption->set_scale(0.9f, 0.9f);
    status_set_spacing(long_minor_attack_skill_caption, -1.0f);
    lib_container_attach_widget(window_container, long_minor_attack_skill_caption);
    lib_text_init_resource_rectangle(short_major_attack_button, associated, STATUS_TEXT_MAJOR_ATTACK_BUTTON, 0, 16.0f, 629.0f, 0.0f, 0.0f);
    lib_text_init_resource_rectangle(short_major_attack_label, associated, STATUS_TEXT_SHORT_RANGE, 1, 46.0f, 632.0f, 96.0f, 24.0f);
    short_major_attack_skill_caption->init_resource_rectangle(124.0f, 632.0f, 0.0f, 0.0f, associated, battle_skill_caption_keys[2], 0);
    short_major_attack_button->set_scale(0.8f, 0.8f);
    lib_container_attach_widget(window_container, short_major_attack_button);
    short_major_attack_label->set_scale(0.8f, 0.8f);
    short_major_attack_label->set_tint(0x806080);
    short_major_attack_label->set_horizontal_align(0);
    short_major_attack_label->set_vertical_align(1);
    lib_container_attach_widget(window_container, short_major_attack_label);
    short_major_attack_skill_caption->set_scale(0.9f, 0.9f);
    status_set_spacing(short_major_attack_skill_caption, -1.0f);
    lib_container_attach_widget(window_container, short_major_attack_skill_caption);
    lib_text_init_resource_rectangle(long_major_attack_button, associated, STATUS_TEXT_MAJOR_ATTACK_BUTTON, 0, 16.0f, 667.0f, 0.0f, 0.0f);
    lib_text_init_resource_rectangle(long_major_attack_label, associated, STATUS_TEXT_LONG_RANGE, 1, 46.0f, 670.0f, 96.0f, 24.0f);
    long_major_attack_skill_caption->init_resource_rectangle(124.0f, 670.0f, 0.0f, 0.0f, associated, battle_skill_caption_keys[3], 0);
    long_major_attack_button->set_scale(0.8f, 0.8f);
    lib_container_attach_widget(window_container, long_major_attack_button);
    long_major_attack_label->set_scale(0.8f, 0.8f);
    long_major_attack_label->set_tint(0x806080);
    long_major_attack_label->set_horizontal_align(0);
    long_major_attack_label->set_vertical_align(1);
    lib_container_attach_widget(window_container, long_major_attack_label);
    long_major_attack_skill_caption->set_scale(0.9f, 0.9f);
    status_set_spacing(long_major_attack_skill_caption, -1.0f);
    lib_container_attach_widget(window_container, long_major_attack_skill_caption);
    lib_text_init_resource_rectangle(support_skill_1_label, associated, STATUS_TEXT_SUPPORT_1, 1, 16.0f, 708.0f, 96.0f, 24.0f);
    support_skill_1_label->set_scale(0.8f, 0.8f);
    support_skill_1_label->set_tint(0x806080);
    support_skill_1_label->set_horizontal_align(0);
    support_skill_1_label->set_vertical_align(1);
    lib_container_attach_widget(window_container, support_skill_1_label);
    support_skill_1_caption->init_resource_rectangle(124.0f, 708.0f, 0.0f, 0.0f, associated, battle_skill_caption_keys[4], 0);
    support_skill_1_caption->set_scale(0.9f, 0.9f);
    lib_container_attach_widget(window_container, support_skill_1_caption);
    lib_text_init_resource_rectangle(support_skill_2_label, associated, STATUS_TEXT_SUPPORT_2, 1, 16.0f, 746.0f, 96.0f, 24.0f);
    support_skill_2_label->set_scale(0.8f, 0.8f);
    support_skill_2_label->set_tint(0x806080);
    support_skill_2_label->set_horizontal_align(0);
    support_skill_2_label->set_vertical_align(1);
    lib_container_attach_widget(window_container, support_skill_2_label);
    support_skill_2_caption->init_resource_rectangle(124.0f, 746.0f, 0.0f, 0.0f, associated, battle_skill_caption_keys[5], 0);
    support_skill_2_caption->set_scale(0.9f, 0.9f);
    lib_container_attach_widget(window_container, support_skill_2_caption);
    lib_scissor_init_reset(reset, 1);
    lib_container_attach_widget(window_container, reset);
    scroll_marker = new (0) LibListIndicator;
    lib_list_indicator_init(scroll_marker, 588.0f, 8.0f + divider_y, (392.0f - divider_y) - 16.0f, scroll_extent, scroll_position);
    lib_container_attach_widget(window_container, scroll_marker);
    status_refresh_character_display(this);
    return 1;
}

LibListReceiver::~LibListReceiver()
{
}

void StatusCharacterWindow::destroy_window()
{
    container->destroy();
    FieldMenuWindow::destroy_window();
}

/** @brief Release the owned display lists and window base. */
StatusCharacterWindow::~StatusCharacterWindow()
{
}

/** @brief Initialize the character window and its three owned widget lists. */
StatusCharacterWindow::StatusCharacterWindow()
{
    selection = 0;
    character_change_pending = 0;
    character_name_widget = 0;
    hp_value = 0;
    max_hp_value = 0;
    mp_value = 0;
    max_mp_value = 0;
    level_value = 0;
    experience_value = 0;
    next_level_experience_value = 0;
    attack_value = 0;
    defense_value = 0;
    agility_value = 0;
    hit_value = 0;
    intelligence_value = 0;
    skills_label = 0;
    sp_label = 0;
    cp_label = 0;
    sp_value = 0;
    assigned_cp_value = 0;
    cp_separator = 0;
    cp_value = 0;
    short_minor_attack_button = 0;
    short_minor_attack_label = 0;
    long_minor_attack_button = 0;
    long_minor_attack_label = 0;
    short_major_attack_button = 0;
    short_major_attack_label = 0;
    long_major_attack_button = 0;
    long_major_attack_label = 0;
    support_skill_1_label = 0;
    support_skill_1_caption = 0;
    support_skill_2_label = 0;
    support_skill_2_caption = 0;
    short_minor_attack_skill_caption = 0;
    long_minor_attack_skill_caption = 0;
    short_major_attack_skill_caption = 0;
    long_major_attack_skill_caption = 0;
    color_setup_hint = 0;
    battle_skill_caption_keys[0] = STATUS_TEXT_NONE;
    battle_skill_caption_keys[1] = STATUS_TEXT_NONE;
    battle_skill_caption_keys[2] = STATUS_TEXT_NONE;
    battle_skill_caption_keys[3] = STATUS_TEXT_NONE;
    battle_skill_caption_keys[4] = STATUS_TEXT_NONE;
    battle_skill_caption_keys[5] = STATUS_TEXT_NONE;
    assigned_cp = 0;
    surname_caption = 0;
    name_divider = 0;
    selected_slot = 0;
    name_x = 0;
    name_y = 0;
    resource_slots[0] = 0;
    resource_slots[1] = 0;
    resource_slots[2] = 0;
    resource_slots[3] = 0;
    resource_slots[4] = 0;
    resource_slots[5] = 0;
    resource_slots[6] = 0;
    resource_slots[7] = 0;
    portrait_x = 0;
    portrait_y = 0;
    portrait = 0;
    scroll_page = 0;
    scroll_active = 0;
    scroll_marker = 0;
    scroll_extent = 50.0f;
    scroll_position = 0;
    scroll_step = 98.0f;
    alternate_portrait_group = 0;
    character_model = 0;
    model_cancel_pending = 0;
    model_reload_pending = 0;
    window_transition_pending = 0;
    equipment_values[0] = 0;
    empty_equipment_captions[0] = 0;
    equipment_values[1] = 0;
    empty_equipment_captions[1] = 0;
    equipment_values[2] = 0;
    empty_equipment_captions[2] = 0;
    equipment_values[3] = 0;
    empty_equipment_captions[3] = 0;
}

/** @brief Hold the caption until its timer expires, then scroll and wrap it. */
void StatusHelpWindow::update()
{
    StatusHelpWindow* object = this;
    LibTextWidget* target = object->help_caption;
    float x = target->rect.x;
    float y = target->rect.y;
    float width = target->rect.width;
    float height = target->rect.height;

    if (object->scroll_active == 0)
    {
        set_status_record_rectangle(target, object->initial_text_x, y, width, height);
        object->hold_timer++;

        if (!((float)object->hold_timer <= 120.0f))
        {
            object->hold_timer = 0;
            object->scroll_active = 1;
        }

        return;
    }

    x -= 108.0f * g_frame_seconds;

    if (x < object->clip_x - (float)object->scroll_distance)
    {
        x = 2.0f + (object->clip_x + object->clip_width);
    }

    set_status_record_rectangle(target, x, y, width, height);
}

/**
 * @brief Select character or name-entry help and reset the scroll timer.
 * @param key Requested caption key.
 */
void StatusHelpWindow::show_help(s32 key)
{
    StatusHelpWindow* object = this;

    if (key >= STATUS_TEXT_CHARACTER_HELP && key < STATUS_TEXT_NAME_HELP + 1)
    {
        object->hold_timer = 0;
        object->scroll_active = 0;
        lib_text_set_resource(object->help_caption, object->get_resource_slot(), key, 1);
        object->scroll_distance = (s32)lib_text_measure_bounds(object->help_caption)->width + 6;
    }
}

/**
 * @brief Create the captions, scrolling text, and frame geometry.
 * @param associated Full resource source word.
 * @return One when the text and both frames are present, otherwise zero.
 */
s32 StatusHelpWindow::create_widgets(u32 associated)
{
    StatusHelpWindow* object = this;
    object->FieldMenuWindow::create_placed_container(associated, 0, 9, 1400, 16.0f, 16.0f, 0.0f);
    LibTextWidget* label = new (0) LibTextWidget;
    lib_text_init_resource_rectangle(label, static_cast<s32>(associated), STATUS_TEXT_HEADING, 0, 16.0f, 6.0f, 0.0f, 0.0f);
    lib_container_attach_widget(object->window_container, label);
    status_append_text_widget(reinterpret_cast<StatusWidgetList*>(&object->texts), label);
    LibTextWidget* caption = new (0) LibTextWidget;
    lib_text_init_resource_rectangle(caption, static_cast<s32>(associated), STATUS_TEXT_STATUS, 0, 36.0f, 40.0f, 0.0f, 0.0f);
    caption->set_scale(0.65f, 0.65f);
    lib_container_attach_widget(object->window_container, caption);
    status_append_text_widget(reinterpret_cast<StatusWidgetList*>(&object->texts), caption);
    object->help_caption = new (0) LibTextWidget;
    LibScissorWidget* frame = new (0) LibScissorWidget;
    LibScissorWidget* background = new (0) LibScissorWidget;

    if (object->help_caption == 0 || frame == 0 || background == 0)
    {
        return 0;
    }

    object->heading_width = lib_text_measure_bounds(label)->width;
    object->clip_x = 18.0f + object->heading_width;
    float frame_padding = 32.0f;
    object->clip_width = 640.0f - (16.0f + (object->clip_x + frame_padding));
    object->initial_text_x = 24.0f + object->heading_width;
    lib_scissor_init_rectangle(frame, object->clip_x, 0.0f, object->clip_width, 56.0f);
    lib_container_attach_widget(object->window_container, frame);
    status_append_scissor_widget(reinterpret_cast<StatusWidgetList*>(&object->scissors), frame);
    lib_text_init_resource_rectangle(object->help_caption, static_cast<s32>(associated), STATUS_TEXT_CHARACTER_HELP, 0, object->initial_text_x, 6.0f, 0.0f, 0.0f);
    lib_container_attach_widget(object->window_container, object->help_caption);
    status_append_text_widget(reinterpret_cast<StatusWidgetList*>(&object->texts), object->help_caption);
    lib_scissor_init_reset(background, 1);
    lib_container_attach_widget(object->window_container, background);
    status_append_scissor_widget(reinterpret_cast<StatusWidgetList*>(&object->scissors), background);
    object->show_help(STATUS_TEXT_CHARACTER_HELP);
    return 1;
}

/** @brief Destroy the caption window base. */
StatusHelpWindow::~StatusHelpWindow()
{
}

/**
 * @brief Create and attach the three status resource displays.
 * @param associated Full resource source word.
 * @return One after the displays are initialized.
 */
s32 StatusBackgroundWindow::create_widgets(u32 associated)
{
    StatusBackgroundWindow* object = this;
    object->FieldMenuWindow::create_placed_container(associated, 0, 9, 1200, 16.0f, 16.0f, 0.0f);
    ItemCreationOptionResourceDisplay* first = new (0) ItemCreationOptionResourceDisplay;
    ItemCreationOptionResourceDisplay* second = new (0) ItemCreationOptionResourceDisplay;
    ItemCreationOptionResourceDisplay* third = new (0) ItemCreationOptionResourceDisplay;
    void* allocation = field_get_aligned_allocation(g_menu_runtime->slots, 11);
    first->image_buffer = allocation;
    second->image_buffer = allocation;
    third->image_buffer = allocation;
    first->image_slot = 11;
    second->image_slot = 11;
    third->image_slot = 11;
    initialize_status_resource(first, field_find_resource_record(g_menu_runtime->slots, 5), 0.0f, 0.0f);
    initialize_status_resource(second, field_find_resource_record(g_menu_runtime->slots, 6), 256.0f, 0.0f);
    initialize_status_resource(third, field_find_resource_record(g_menu_runtime->slots, 7), 512.0f, 0.0f);
    lib_container_attach_widget(object->window_container, first);
    lib_container_attach_widget(object->window_container, second);
    lib_container_attach_widget(object->window_container, third);
    return 1;
}

/** @brief Destroy the background window base. */
StatusBackgroundWindow::~StatusBackgroundWindow()
{
}

/** @brief Release the status resource, queue this receiver, and clear its allocation slots. */
void StatusResourceState::destroy_menu()
{
    StatusResourceState* object = this;

    if (object->resource != 0)
    {
        lib_release_resource_slot(g_field_runtime, object->resource);
    }

    lib_object_detach_owner(object);
    object->release();
    FieldBufferSlots* slots = g_menu_runtime->slots;

    for (s32 index = 15; index <= 22; index++)
    {
        field_queue_allocation_release(slots, (u8)index);
    }

    field_queue_allocation_release(slots, 59);
    field_queue_allocation_release(slots, 60);
}

/** @brief Submit this receiver to the resident object queue. */
void StatusResourceState::release()
{
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Switch between record and name windows through a timed transition. */
void StatusResourceState::update()
{
    StatusResourceState* object = this;

    switch (object->transition_phase)
    {
    case STATUS_TRANSITION_IDLE:
        break;
    case STATUS_TRANSITION_START:
    {
        start_screen_transition(g_field_context_ref->context->script, 0, 0, 0x80000000, 0, 0, 0, 10.0f, 0.0f, 0.0f);
        FieldColorTransition* effect;
        (effect = g_field_context_ref->context->script->effects.transition)->depth = g_screen_overlay_depth;
        effect->draw_bucket_default = 10;
        object->transition_phase = STATUS_TRANSITION_SWITCH_WINDOW;
        break;
    }
    case STATUS_TRANSITION_SWITCH_WINDOW:
    {
        if ((u8)is_transition_running(g_field_context_ref->context->script->effects.transition) != 0)
        {
            return;
        }

        g_display->set_output(false, false);

        switch (object->requested_window)
        {
        case STATUS_WINDOW_CHARACTER:
            static_cast<StatusHelpWindow*>(g_menu_runtime->callbacks->status_receiver->get_help_window())->show_help(STATUS_TEXT_CHARACTER_HELP);
            g_menu_runtime->callbacks->status_receiver->set_focus_window(object->character_window);
            object->character_window->on_focus_returned();
            object->character_window->set_lists_visible(1, 127);
            object->character_window->set_visible(1);
            break;
        case STATUS_WINDOW_NAME:
        {
            static_cast<StatusHelpWindow*>(g_menu_runtime->callbacks->status_receiver->get_help_window())->show_help(STATUS_TEXT_NAME_HELP);
            StatusNameWindow* window = new (0) StatusNameWindow;
            window->create_widgets((void*)object->resource);
            window->set_parent_window(object->character_window);
            object->FieldMenuController::add_child(window);
            g_menu_runtime->callbacks->status_receiver->set_focus_window(window);
            break;
        }
        }

        start_screen_transition(g_field_context_ref->context->script, 0, 0x80000000, 0, 0, 0, 0, 10.0f, 0.0f, 0.0f);
        FieldColorTransition* effect;
        (effect = g_field_context_ref->context->script->effects.transition)->depth = g_screen_overlay_depth;
        effect->draw_bucket_default = 10;
        object->transition_phase = STATUS_TRANSITION_FINISH;
        g_display->set_output(true, false);
        break;
    }
    case STATUS_TRANSITION_FINISH:
        if ((u8)is_transition_running(g_field_context_ref->context->script->effects.transition) == 0)
        {
            object->transition_phase = STATUS_TRANSITION_IDLE;
            g_menu_runtime->callbacks->input_enabled = 1;
        }

        break;
    }
}

/**
 * @brief Get the text window.
 * @return Stored text window pointer.
 */
void* StatusResourceState::get_help_window()
{
    return help;
}

/**
 * @brief Create and attach the status windows and record selection.
 * @return One after setup succeeds, or zero otherwise.
 */
s32 StatusResourceState::init_windows()
{
    StatusResourceState* object = this;
    StatusBackgroundWindow* background = new (0) StatusBackgroundWindow;
    StatusHelpWindow* text = new (0) StatusHelpWindow;
    object->character_window = new (0) StatusCharacterWindow;
    object->selection = new (0) FieldRecordSelection;

    if ((u8)select_nonzero_entries(object->selection) == 0)
    {
        return 0;
    }

    object->focus = object->character_window;
    background->create_widgets(object->resource);
    object->FieldMenuController::add_child(background);
    background->set_parent_window(0);
    text->create_widgets(object->resource);
    object->FieldMenuController::add_child(text);
    object->help = text;
    text->set_parent_window(background);
    object->character_window->create_widgets(object->resource);
    object->FieldMenuController::add_child(object->character_window);
    object->setup_complete = 1;
    return 1;
}

/**
 * @brief Load the completed status resource and finish receiver setup.
 * @param buffer Completed resource buffer, or null.
 * @return Zero without a buffer, otherwise the receiver setup result.
 */
s32 StatusResourceState::on_resource_loaded(void* buffer)
{
    StatusResourceState* object = this;

    if (buffer == 0)
    {
        return 0;
    }

    StatusAlignedResource* aligned = aligned_status_resource(buffer);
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
    StatusRuntimeResource* runtime = reinterpret_cast<StatusRuntimeResource*>(g_field_runtime);
    runtime->resource = object->resource;
    runtime->code = 0xC351;
    return object->init_windows();
}

/**
 * @brief Report the receiver state.
 * @return One.
 */
u8 StatusResourceState::setup()
{
    return 1;
}

/** @brief Destroy the owned record selection and the Field receiver base. */
StatusResourceState::~StatusResourceState()
{
    if (selection != 0)
    {
        status_delete_owned(selection);
    }
}

/** @brief Initialize the resource handle, selection, and transition state. */
StatusResourceState::StatusResourceState()
{
    resource = 0;
    setup_complete = 0;
    selection = 0;
    character_window = 0;
    requested_window = STATUS_WINDOW_CHARACTER;
    transition_phase = STATUS_TRANSITION_IDLE;
}

/** @brief Leave the status receiver unchanged. */
void StatusResourceState::reserved_slot_5()
{
}

/** @brief Called once the position reaches the target; the base version does nothing. */
void LibMovementState::on_arrived()
{
}

StatusNameWindow::~StatusNameWindow()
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

/** @brief Run the window's per-frame work; the base window does nothing. */
void FieldMenuWindow::update()
{
}

/**
 * @brief Report whether window setup finished.
 * @return Setup flag.
 */
u8 StatusResourceState::windows_ready()
{
    return setup_complete;
}

/**
 * @brief Get the loaded resource handle.
 * @return Resource handle.
 */
u32 StatusResourceState::get_resource_slot()
{
    return resource;
}

/**
 * @brief Report this object's default list kind.
 * @return Always 4.
 */
s32 StatusResourceState::get_default_list_kind()
{
    return 4;
}

/**
 * @brief Get the record selection.
 * @return Owned record selection.
 */
FieldRecordSelection* StatusResourceState::selected_records()
{
    return selection;
}

/**
 * @brief Set the text window.
 * @param value Window pointer to store.
 */
void StatusResourceState::set_help_window(void* value)
{
    help = value;
}

/**
 * @brief Set the receiver byte.
 * @param value Signed byte to store.
 */
void StatusResourceState::set_menu_argument(s8 value)
{
    menu_argument = value;
}

/**
 * @brief Get the receiver byte.
 * @return Stored signed byte.
 */
s8 StatusResourceState::get_menu_argument()
{
    return menu_argument;
}

/**
 * @brief Report the default command result.
 * @return Zero.
 */
s32 StatusResourceState::get_card_task()
{
    return 0;
}

/**
 * @brief Report the default command result.
 * @return Zero.
 */
s32 StatusResourceState::get_save_data()
{
    return 0;
}

/** @brief Leave the resource state unchanged. */
void StatusResourceState::unused_slot_68()
{
}

/** @brief Default receiver callback with no action. */
void StatusResourceState::unused_slot_70()
{
}

/** @brief Default receiver callback with no action. */
void StatusResourceState::unused_slot_74()
{
}

/** @brief Default receiver callback with no action. */
void StatusResourceState::unused_slot_78()
{
}

/**
 * @brief Default receiver callback returning zero.
 * @return Zero.
 */
s32 StatusResourceState::unused_slot_7c()
{
    return 0;
}

/**
 * @brief Default receiver callback returning zero.
 * @return Zero.
 */
s32 StatusResourceState::unused_slot_80()
{
    return 0;
}

/**
 * @brief Default receiver callback returning zero.
 * @return Zero.
 */
s32 StatusResourceState::unused_slot_84()
{
    return 0;
}

/** @brief Allocate the sentinel and initialize the empty list. */
StatusItemWidgetList::StatusItemWidgetList()
{
    head = new (0) StatusWidgetNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

/** @brief Release the list nodes and sentinel storage. */
StatusItemWidgetList::~StatusItemWidgetList()
{
    status_clear_item_widgets(reinterpret_cast<StatusWidgetList*>(this));

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

void status_append_item_widget(StatusWidgetList* list, void* value)
{
    StatusWidgetNode* node = new (0) StatusWidgetNode;

    if (node != 0)
    {
        StatusWidgetNode* tail;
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

void status_clear_item_widgets(StatusWidgetList* list)
{
    StatusWidgetNode* node = list->head->next;

    if (node == 0)
    {
        return;
    }

    while (node != 0)
    {
        StatusWidgetNode* next = node->next;
        delete node;
        node = next;
    }

    list->head->next = 0;
    list->count = 0;
}

void status_append_name_widget(StatusWidgetList* list, void* value)
{
    StatusWidgetNode* node = new (0) StatusWidgetNode;

    if (node != 0)
    {
        StatusWidgetNode* tail;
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

/** @brief Allocate the sentinel and initialize the empty list. */
StatusNumericWidgetList::StatusNumericWidgetList()
{
    head = new (0) StatusWidgetNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

/** @brief Release the list nodes and sentinel storage. */
StatusNumericWidgetList::~StatusNumericWidgetList()
{
    status_clear_numeric_widgets(reinterpret_cast<StatusWidgetList*>(this));

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

void status_append_numeric_widget(StatusWidgetList* list, void* value)
{
    StatusWidgetNode* node = new (0) StatusWidgetNode;

    if (node != 0)
    {
        StatusWidgetNode* tail;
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

void status_clear_numeric_widgets(StatusWidgetList* list)
{
    StatusWidgetNode* node = list->head->next;

    if (node == 0)
    {
        return;
    }

    while (node != 0)
    {
        StatusWidgetNode* next = node->next;
        delete node;
        node = next;
    }

    list->head->next = 0;
    list->count = 0;
}

/** @brief Allocate the sentinel and initialize the empty list. */
StatusTextWidgetList::StatusTextWidgetList()
{
    head = new (0) StatusWidgetNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

/** @brief Release the list nodes and sentinel storage. */
StatusTextWidgetList::~StatusTextWidgetList()
{
    status_clear_text_widgets(reinterpret_cast<StatusWidgetList*>(this));

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

void status_append_text_widget(StatusWidgetList* list, void* value)
{
    StatusWidgetNode* node = new (0) StatusWidgetNode;

    if (node != 0)
    {
        StatusWidgetNode* tail;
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

void status_clear_text_widgets(StatusWidgetList* list)
{
    StatusWidgetNode* node = list->head->next;

    if (node == 0)
    {
        return;
    }

    while (node != 0)
    {
        StatusWidgetNode* next = node->next;
        delete node;
        node = next;
    }

    list->head->next = 0;
    list->count = 0;
}

void* status_list_node_at(void* list, s32 count)
{
    StatusWidgetNode* node = (*(StatusWidgetNode**)list)->next;
    s32 i;

    for (i = 0; i < count; i++)
    {
        if (node == 0)
        {
            return 0;
        }

        node = node->next;
    }

    return node;
}

void status_append_scissor_widget(StatusWidgetList* list, void* value)
{
    StatusWidgetNode* node = new (0) StatusWidgetNode;

    if (node != 0)
    {
        StatusWidgetNode* tail;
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
