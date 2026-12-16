#include "include_asm.h"
#include "types.h"


#include "overlays/1067-00/text_002636B0.h"
#include "overlays/1067-00/field_duration.h"
#include "overlays/1067-00/text_002CD390.h"
#include "overlays/1067-00/text_001E1590.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/string_label.h"
#include "overlays/1067-00/grid_marker.h"
#include "main/system.h"
#include "main/object.h"
#include "main/resident_data.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/text_widget.h"
#include "overlays/1067-00/text_marker.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/draw_widget.h"
#include "overlays/1067-00/text_00212560.h"
#include "overlays/1067-00/text_002D5260.h"
#include "overlays/1067-00/text_002D3BD0.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/1067-00/text_0020E4B0.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/lib/list_indicator_inlines.h"
#include "overlays/lib/message_window_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "overlays/1067-00/text_002DA0D0.h"
#include "main/sound.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/experience_table.h"
#include "overlays/1067-00/hp_mp_gauge.h"

class FieldClass1542D0;

extern "C" void func_00266820(FieldClass1542D0* window, u16 direction);

extern "C" u16 func_00266B90(FieldClass1542D0* window, u16 category);

extern "C" u8 func_0023B3B0(FieldState23B3A0* selector, u16 direction);

extern "C" s32 func_0023B530(FieldClass153130* selector, u8 columns, u8 rows, u8 snap, u16 value, u8 wrap, float x, float y,
                             float x_step, float y_step);

extern "C" void func_00264580(FieldCountedList* list);

extern "C" void func_00264460(FieldCountedList* list, void* value);

extern "C" FieldListNode* func_00264600(FieldCountedList* list, void* value, FieldListNode* after);

extern "C" s32 func_00264650(FieldCountedList* list, void** value);

extern "C" s32 func_002644F0(FieldCountedList* list, FieldListNode* node);

/** Menu manager prefix holding the active window directory. */
struct FieldMenuManager
{
    u8 unk00[0x14];
    FieldClass153E30* unk14;
    u8 unk18[2];
    u16 unk1a;
    u8 unk1c[0xE];
    s16 unk2a;
    u8 unk2c[0x34];
    u8 unk60;
    u8 unk61;
    u8 unk62;
    u8 unk63[0x25];
    u8 unk88;
};

/** Field session state with the queued character refresh flag. */
struct FieldWindowSession
{
    u8 unk00[0x6E];
    u8 refresh_characters;
};

/** Field runtime prefix containing the menu manager. */
struct FieldWindowRuntime
{
    u8 unk00[0xC];
    FieldWindowSession* session;
    FieldMenuManager* unk10;
    u8 unk14[0xC];
    FieldBufferSlots* buffers;
};

extern "C" FieldWindowRuntime* D_001B643C;

/** Header of a loaded menu resource. */
struct FieldAlignedResource
{
    u8 unk00[0x40];
    s32 size;
};

/** Inclusive range of item codes. */
struct FieldCodeRange
{
    s16 first;
    s16 last;
};

extern "C" FieldCodeRange D_303C80[5];

extern "C" s32 func_0026E2E0(s32 code);

/**
 * @brief Round a resource buffer up to its 128-byte aligned header.
 * @param buffer Completed resource buffer.
 * @return The aligned header.
 */
static inline FieldAlignedResource* aligned_resource(void* buffer)
{
    return reinterpret_cast<FieldAlignedResource*>((reinterpret_cast<u32>(buffer) + 127) & ~127);
}

extern "C" s32 field_play_menu_sound(FieldMenuManager* manager, s16 sound);


/** Partial receiver and guarded nested state for the constant reset. */

/**
 * @brief Get the duration in seconds.
 * @return Hours, minutes and seconds combined.
 */
s32 FieldDuration::get_seconds() const
{
    s32 total = 0;

    total += hours * 3600;
    total += minutes * 60;
    total += seconds;
    return total;
}

void FieldDuration::set_unk00(u32 value)
{
    unk00 = value;
}

/**
 * @brief Split seconds into hours, minutes, and seconds, capped at 999:59:59.
 * @param value Unsigned duration in seconds; zero clears every field.
 */
void FieldDuration::set_seconds(u32 value)
{
    split_seconds(value);
}

u32 FieldDuration::get_play_seconds()
{
    return resident_input_get_seconds(g_input_system);
}

s16 FieldDuration::second_digit(s32 position)
{
    if (seconds <= 0)
    {
        return 0;
    }

    switch (position)
    {
    case 0:
        return seconds;
    case 1:
        return seconds % 10;
    case 2:
        return seconds / 10;
    case 3:
        break;
    }

    return -1;
}

s16 FieldDuration::minute_digit(s32 position)
{
    if (minutes <= 0)
    {
        return 0;
    }

    switch (position)
    {
    case 0:
        return minutes;
    case 1:
        return minutes % 10;
    case 2:
        return minutes / 10;
    case 3:
        break;
    }

    return -1;
}

s16 FieldDuration::hour_digit(s32 position)
{
    s16 value = hours;

    if (value <= 0)
    {
        return 0;
    }

    switch (position)
    {
    case 0:
        return value;
    case 1:
        return value % 10;
    case 2:
        value %= 100;
        return value / 10;
    case 3:
        return value / 100;
    }

    return -1;
}

void FieldDuration::reset_seconds(u32 value)
{
    unk00 = hours = minutes = seconds = 0;
    split_seconds(value);
}

void FieldDuration::load_play_time()
{
    u32 value = resident_input_get_seconds(g_input_system);

    if (value == 0)
    {
        unk00 = hours = minutes = seconds = 0;
    }
    else
    {
        split_seconds(value);
    }
}

FieldDuration::~FieldDuration()
{
}

FieldDuration::FieldDuration()
{
    unk00 = hours = minutes = seconds = 0;
}

void func_00263C70(FieldObject153E20* object, void* value)
{
    object->unk20 = value;
}

void func_00263C80(FieldObject153E20* object, void* value)
{
    object->unk24 = value;
}

void* func_00263C90(const FieldObject153E20* object)
{
    return object->unk24;
}

void func_00263CA0(FieldObject153E20* object, s8 value)
{
    object->unk28 = value;
}

s8 func_00263CB0(const FieldObject153E20* object)
{
    return object->unk28;
}

s32 func_00263CC0(void* object)
{
    return 0;
}

s32 func_00263CD0(void* object)
{
    return 0;
}

s32 func_00263CE0(void* object)
{
    return 0;
}

s32 func_00263CF0(void* object)
{
    return 0;
}

void func_00263D00(void* object)
{
}

s32 func_00263D10(void* object)
{
    return 0;
}

void func_00263D20(void* object)
{
}

void func_00263D30(void* object)
{
}

void func_00263D40(void* object)
{
}

s32 func_00263D50(void* object)
{
    return 0;
}

s32 func_00263D60(void* object)
{
    return 0;
}

s32 func_00263D70(void* object)
{
    return 0;
}

void FieldClass153E30::func_slot5c()
{
    if (unk2c != 0)
    {
        static_cast<FieldObject23CEA0*>(unk2c)->destroy();
    }

    if (unk30 != 0)
    {
        unk30->func_001DD7B0();
    }

    void* child = 0;

    while (func_00264650(&unk14, &child))
    {
        static_cast<FieldClass15AE70*>(child)->func_slot0c();
    }
}

void FieldClass153E30::func_00263E20(u32 flag)
{
    for (FieldListNode* node = unk14.head->next; node != 0; node = node->next)
    {
        static_cast<FieldClass15AE70*>(node->value)->func_slot18(flag, 0x7F);
    }
}

void func_00263E80(void* object)
{
}

void FieldClass153E30::func_00263E90()
{
    if (unk29 == 1)
    {
        FieldObject23CEA0* grid = static_cast<FieldObject23CEA0*>(unk2c);

        if (grid->is_moving() == false)
        {
            grid->position.x = -128.0f;
            grid->position.y = -128.0f;
            grid->arrived = 1;
            grid->geometry_dirty = 1;
            unk29 = 0;
        }
    }

    if (windows_ready() != false)
    {
        for (FieldListNode* node = unk14.head->next; node != 0; node = node->next)
        {
            static_cast<FieldClass15AE70*>(node->value)->func_slot5c();
        }
    }
}

/** @brief Perform the default window hook at slot 0x5C. */
void FieldClass15AE70::func_slot5c()
{
}

s32 FieldClass153E30::remove_child(void* value)
{
    if (value == 0)
    {
        return 0;
    }

    FieldListNode* node = func_00264600(&unk14, value, 0);

    if (node != 0)
    {
        func_002644F0(&unk14, node);
        static_cast<FieldClass15AE70*>(value)->func_slot0c();
    }

    return 1;
}

s32 FieldClass153E30::add_child(void* value)
{
    if (value == 0)
    {
        return 0;
    }

    func_00264460(&unk14, value);
    return 1;
}

extern "C" s32 func_00264010(FieldClass153E30* receiver)
{
    void* child = 0;

    while (func_00264650(&receiver->unk14, &child))
    {
        static_cast<FieldClass15AE70*>(child)->func_slot0c();
    }

    return 1;
}

s32 FieldClass153E30::func_00264080()
{
    FieldClass15AE70* child = 0;

    while (func_00264650(&unk14, reinterpret_cast<void**>(&child)))
    {
        if (child != 0)
        {
            delete child;
            child = 0;
        }
    }

    return 1;
}

/**
 * @brief Create the shared cursor grid and the cursor parker, and queue the parker for updates.
 * @return One on success, or zero when an allocation or the parker's cursor fails.
 */
u8 FieldClass153E30::func_00264110()
{
    unk2c = new (0) FieldObject23CEA0;

    if (unk2c == 0)
    {
        return 0;
    }

    func_0023CEB0(static_cast<FieldObject23CEB0*>(unk2c), -128.0f, -128.0f);
    FieldObject23CEA0* grid = static_cast<FieldObject23CEA0*>(unk2c);
    grid->alpha = 64.0f;
    grid->geometry_dirty = 1;
    unk30 = new (0) FieldClass153270;

    if (unk30 == 0)
    {
        return 0;
    }

    if (!(u8)unk30->func_0023C360())
    {
        return 0;
    }

    g_update_list->append_node(unk30, -1);
    return 1;
}

/** @brief Release the callback receiver through its slot 0x5C handler. */
void FieldClass153E30::func_001DD7B0()
{
    func_slot5c();
}

FieldClass153E30::~FieldClass153E30()
{
}

FieldClass153E30::FieldClass153E30()
{
    unk20 = 0;
    unk28 = -128;
    unk24 = 0;
    unk2c = 0;
    unk29 = 0;
    unk30 = 0;
}

FieldClass153EC0::FieldClass153EC0()
{
    head = new (0) FieldListNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldClass153EC0::~FieldClass153EC0()
{
    func_00264580(this);

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Append a value at the tail of the list.
 * @param list List to extend.
 * @param value Value to append.
 */
extern "C" void func_00264460(FieldCountedList* list, void* value)
{
    FieldListNode* node = new (0) FieldListNode;

    if (node != 0)
    {
        FieldListNode* tail;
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

/**
 * @brief Unlink and free a node.
 * @param list List holding the node.
 * @param node Node to remove.
 * @return One when the node was found, otherwise zero.
 */
extern "C" s32 func_002644F0(FieldCountedList* list, FieldListNode* node)
{
    FieldListNode* previous = list->head;
    FieldListNode* current = previous->next;

    if (current == 0 || node == 0)
    {
        return 0;
    }

    while (current != node)
    {
        if (current->next == 0)
        {
            return 0;
        }

        previous = current;
        current = current->next;
    }

    previous->next = current->next;
    delete current;
    list->count--;
    return 1;
}

/**
 * @brief Delete every node after the head node and reset the count.
 * @param list List to clear.
 */
extern "C" void func_00264580(FieldCountedList* list)
{
    FieldListNode* node = list->head->next;

    if (node == 0)
    {
        return;
    }

    while (node != 0)
    {
        FieldListNode* next = node->next;
        delete node;
        node = next;
    }

    list->head->next = 0;
    list->count = 0;
}

/**
 * @brief Find the node holding a value.
 * @param list List to search.
 * @param value Value to find.
 * @param after Node to search after, or null to search from the start.
 * @return The matching node, or null.
 */
extern "C" FieldListNode* func_00264600(FieldCountedList* list, void* value, FieldListNode* after)
{
    FieldListNode* node = list->head->next;

    if (after != 0)
    {
        node = after->next;
    }

    while (node != 0)
    {
        if (value == node->value)
        {
            return node;
        }

        node = node->next;
    }

    return 0;
}

/**
 * @brief Remove the first value from the list.
 * @param list List to take from.
 * @param value Receives the removed value.
 * @return One when a value was removed, otherwise zero.
 */
extern "C" s32 func_00264650(FieldCountedList* list, void** value)
{
    FieldListNode* node = list->head->next;

    if (node != 0)
    {
        *value = node->value;
    }
    else
    {
        return 0;
    }

    list->head->next = node->next;
    delete node;
    list->count--;
    return 1;
}

/**
 * @brief Store the window control byte.
 * @param value Value to store.
 */
void FieldClass15AE70::func_slot24(u8 value)
{
    unk0c = value;
}

/**
 * @brief Read the window control byte.
 * @return Stored value.
 */
u8 FieldClass15AE70::func_slot28()
{
    return unk0c;
}

/**
 * @brief Store the byte state code.
 * @param value Value to store.
 */
void FieldClass15AE70::func_slot2c(u8 value)
{
    unk08 = value;
}

/**
 * @brief Store the halfword state flags.
 * @param value Value to store.
 */
void FieldClass15AE70::func_slot34(u16 value)
{
    unk0a = value;
}

/**
 * @brief Store the alternate window pointer.
 * @param associated Value to store.
 */
void FieldClass15AE70::func_slot48(void* associated)
{
    unk9c = associated;
}

/**
 * @brief Return the alternate window pointer.
 * @return Stored value.
 */
void* FieldClass15AE70::func_slot4c()
{
    return unk9c;
}

/**
 * @brief Store the resource source word.
 * @param value Value to store.
 */
void FieldClass15AE70::func_slot50(u32 value)
{
    unk04 = value;
}

/**
 * @brief Return the resource source word.
 * @return Stored value.
 */
u32 FieldClass15AE70::func_slot54()
{
    return unk04;
}

/**
 * @brief Return the nested display container.
 * @return Stored value.
 */
LibContainer* FieldClass15AE70::func_slot58()
{
    return unk10;
}

/**
 * @brief Perform the default message hook.
 * @param text_key Message key; unused by the base hook.
 */
void FieldClass15AE70::func_slot60(s32 text_key)
{
}

/** @brief Perform the default window hook at slot 0x64. */
void FieldClass15AE70::func_slot64()
{
}

/** @brief Perform the default window hook at slot 0x68. */
void FieldClass15AE70::func_slot68()
{
}

/** @brief Perform the default window hook at slot 0x6C. */
void FieldClass15AE70::func_slot6c()
{
}

/** @brief Perform the default window hook at slot 0x70. */
void FieldClass15AE70::func_slot70()
{
}

/** @brief Perform the default window hook at slot 0x74. */
void FieldClass15AE70::func_slot74()
{
}

/** @brief Perform the default no-op hook at vtable slot 0x78. */
void FieldClass15AE70::func_slot78()
{
}

/** @brief Perform the default no-op hook at vtable slot 0x7C. */
void FieldClass15AE70::func_slot7c()
{
}

/** @brief Perform the default no-op hook at vtable slot 0x80. */
void FieldClass15AE70::func_slot80()
{
}

/** @brief Perform the default no-op hook at vtable slot 0x84. */
void FieldClass15AE70::func_slot84()
{
}

/** @brief Perform the default no-op hook at vtable slot 0x88. */
void FieldClass15AE70::func_slot88()
{
}

/** @brief Perform the default no-op hook at vtable slot 0x8C. */
void FieldClass15AE70::func_slot8c()
{
}

/** @brief Perform the default no-op hook at vtable slot 0x90. */
void FieldClass15AE70::func_slot90()
{
}

/** @brief Perform the default no-op hook at vtable slot 0x94. */
void FieldClass15AE70::func_slot94()
{
}

/** @brief Perform the default no-op hook at vtable slot 0x98. */
void FieldClass15AE70::func_slot98()
{
}

/** @brief Perform the default no-op hook at vtable slot 0x9C. */
void FieldClass15AE70::func_slot9c()
{
}

/** @brief Perform the default window hook at slot 0xA0. */
void FieldClass15AE70::func_slota0()
{
}

/** @brief Perform the default window hook at slot 0xA4. */
void FieldClass15AE70::func_slota4()
{
}

/** @brief Perform the default window hook at slot 0xA8. */
void FieldClass15AE70::func_slota8()
{
}

/** @brief Perform the default window hook at slot 0xAC. */
void FieldClass15AE70::func_slotac()
{
}

/**
 * @brief Return the default result for the window hook at slot 0xB8.
 * @return Zero.
 */
u8 FieldClass15AE70::func_slotb8()
{
    return 0;
}

/**
 * @brief Return the default result for the window hook at slot 0xBC.
 * @return Zero.
 */
u8 FieldClass15AE70::func_slotbc()
{
    return 0;
}

/**
 * @brief Return the default result for the window hook at slot 0xC0.
 * @return Zero.
 */
s32 FieldClass15AE70::func_slotc0()
{
    return 0;
}

/**
 * @brief Return the default result for the window hook at slot 0xC4.
 * @return Zero.
 */
s32 FieldClass15AE70::func_slotc4()
{
    return 0;
}

/**
 * @brief Return the default result for the window hook at slot 0xC8.
 * @return Zero.
 */
s32 FieldClass15AE70::func_slotc8()
{
    return 0;
}

/**
 * @brief Return the default result for the window hook at slot 0xCC.
 * @return Zero.
 */
s32 FieldClass15AE70::func_slotcc()
{
    return 0;
}

/**
 * @brief Return the default result for the window hook at slot 0xD0.
 * @return Zero.
 */
s32 FieldClass15AE70::func_slotd0()
{
    return 0;
}

/**
 * @brief Return the default result for the window hook at slot 0xD4.
 * @return Zero.
 */
s32 FieldClass15AE70::func_slotd4()
{
    return 0;
}

/**
 * @brief Return the default result for the window hook at slot 0xD8.
 * @return Zero.
 */
s32 FieldClass15AE70::func_slotd8()
{
    return 0;
}

/**
 * @brief Return the default result for the window hook at slot 0xDC.
 * @return Zero.
 */
s32 FieldClass15AE70::func_slotdc()
{
    return 0;
}

/** @brief Perform the default window hook at slot 0xE0. */
void FieldClass15AE70::func_slote0()
{
}

/** @brief Perform the default window hook at slot 0xE4. */
void FieldClass15AE70::func_slote4()
{
}

/**
 * @brief Read the auxiliary control byte.
 * @return Stored value.
 */
u8 FieldClass15AE70::func_slote8()
{
    return unk0d;
}

/**
 * @brief Store the auxiliary control byte.
 * @param value Value to store.
 */
void FieldClass15AE70::func_slotec(u8 value)
{
    unk0d = value;
}

/** @brief Perform the default window hook at slot 0xF0. */
void FieldClass15AE70::func_slotf0()
{
}

extern "C" void func_0026ECC0(FieldCountedList* list, void* value);

extern "C" void func_0026EB60(FieldCountedList* list, void* value);

extern "C" void func_0026E970(FieldCountedList* list, void* value);

extern "C" void func_0026E850(FieldCountedList* list, void* value);

extern "C" void func_0026EC30(FieldCountedList* list, void* value);

extern "C" void func_0026EA90(FieldCountedList* list, void* value);

extern "C" void func_0026EA00(FieldCountedList* list, void* value);

extern "C" void func_0026E8E0(FieldCountedList* list, void* value);

extern "C" void func_0026E4E0(FieldCountedList* list, void* value);

extern "C" s32 func_0023BE70(FieldClass1531D0* grid, s16 value, s8 limit, float x, float y);

/**
 * @brief Work out a character's statistics again from the level, skills and equipment.
 * @param record Character record to update.
 * @param equipment Character equipment record.
 * @param candidate Item to try on in place of an equipped one, or null.
 * @param slot Slot the candidate goes in, or -1.
 * @return One, or zero when either record is null.
 */
extern "C" s32 lib_character_recalculate_stats(LibCharacterRecord* record, LibCharacterEquipment* equipment, ItemCreationAllocationRecord* candidate, s32 slot);

/** Partial FieldClass15AE70 window with vtable D_153ED0 in main data. */
class FieldClass153ED0 : public FieldClass15AE70
{
public:
    /** @brief Create the window. */
    FieldClass153ED0()
    {
    }

    /** @brief Destroy the window. */
    virtual ~FieldClass153ED0();

    /**
     * @brief Restore the parent window and hide this window.
     * @return One.
     */
    virtual u8 func_slotb0();

    /**
     * @brief Restore the parent window and hide this window.
     * @return Two.
     */
    virtual u8 func_slotb4();

    /**
     * @brief Create the panel and its text.
     * @param slot Resource slot for the text.
     * @return One after creating the displays, or zero when the panel allocation fails.
     */
    virtual s32 func_slotf4(u32 slot);
};

/**
 * @brief Restore the parent window and hide this window.
 * @return Two.
 */
u8 FieldClass153ED0::func_slotb4()
{
    FieldClass15AE70* parent = static_cast<FieldClass15AE70*>(func_slot44());

    if (parent != 0)
    {
        parent->func_slot64();
        D_001B643C->unk10->unk14->func_00263C70(parent);
    }

    func_slot18(0, 0x7F);
    return 2;
}

/**
 * @brief Restore the parent window and hide this window.
 * @return One.
 */
u8 FieldClass153ED0::func_slotb0()
{
    FieldClass15AE70* parent = static_cast<FieldClass15AE70*>(func_slot44());

    if (parent != 0)
    {
        parent->func_slot64();
        D_001B643C->unk10->unk14->func_00263C70(parent);
    }

    func_slot18(0, 0x7F);
    return 1;
}

/**
 * @brief Create the panel and its text.
 * @param slot Resource slot for the text.
 * @return One after creating the displays, or zero when the panel allocation fails.
 */
s32 FieldClass153ED0::func_slotf4(u32 slot)
{
    FieldClass15AE70::func_slot10(slot, 80.0f, 200.0f, 6);
    LibPanel* panel = new (0) LibPanel;

    if (!panel)
    {
        return 0;
    }

    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 500.0f, 112.0f, 88.0f);
    panel->unk8a = 1;
    panel->needs_redraw = 1;
    lib_container_attach_widget(FieldClass15AE70::unk10, panel);
    func_0026ECC0(&unk14, panel);
    LibTextWidget* text = new (0) LibTextWidget;
    text->init_resource_rectangle(16.0f, 12.0f, 500.0f, 100.0f, slot, 0xBE7, 0);
    func_0026EB60(&unk2c, text);
    lib_container_attach_widget(FieldClass15AE70::unk10, text);
    return 1;
}

FieldClass153ED0::~FieldClass153ED0()
{
}

/** @brief Queue the window for release through its callback-transform base. */
void FieldClass153FD0::destroy()
{
    resident_enqueue_object(g_resident_release_queues, static_cast<LibCallbackTransform*>(this));
}

/** @brief Play the menu sound and notify the attached window when the text ends. */
void FieldClass153FD0::func_00461970()
{
    if (window != 0)
    {
        field_play_menu_sound(D_001B643C->unk10, 1);
        window->func_slotb4();
    }
}

inline LibMessageWindow::~LibMessageWindow()
{
}

inline ItemCreationClass1746A0::~ItemCreationClass1746A0()
{
}

// TODO: The game calls the member destructors here instead of inlining them, which only an inline depth of one
// reproduces.
#pragma push
#pragma inline_depth(1)
/** @brief Destroy the window. */
FieldClass153FD0::~FieldClass153FD0()
{
}
#pragma pop

// TODO: The game calls LibContainer's constructor here instead of inlining it, which only an inline depth of one
// reproduces; I don't know what the original did here.
#pragma push
#pragma inline_depth(1)
/**
 * @brief Create the window attached to another window.
 * @param attached Window notified when the text ends.
 */
FieldClass153FD0::FieldClass153FD0(FieldClass15AE70* attached) : window(0)
{
    window = attached;
}
#pragma pop

/** Field category window with vtable D_1542D0 in main data: a selector over categories that fills a list window. Partial. */
class FieldClass1542D0 : public FieldClass15AE70
{
public:
    /**
     * @brief Create the category window for a menu controller.
     * @param owner Controller that owns the window.
     */
    FieldClass1542D0(FieldClass154AD0* owner)
    {
        selector = 0;
        marker = 0;
        count = 0;
        controller = owner;
        entry = 0;
    }

    /** @brief Destroy the window. */
    virtual ~FieldClass1542D0();

    /** @brief Step the category selector back. */
    virtual void func_slot68();

    /** @brief Step the category selector forward. */
    virtual void func_slot6c();

    virtual u8 func_slotb0();

    /**
     * @brief Close the window and hand focus back to its parent.
     * @return Always 2.
     */
    virtual u8 func_slotb4();

    /**
     * @brief Create the category panel, its rows, the selector and the marker.
     * @param slot Resource slot for the text.
     * @return One when the resident entry is present, or zero otherwise.
     */
    virtual s32 func_slotf4(u32 slot);

    FieldState23B3A0* selector;
    FieldObject23B950* marker;
    u16 count;
    u8 unkb2[2];
    void* entry;
    FieldClass154AD0* controller;
};

/**
 * @brief Highlight the selected category's text and move the marker to it.
 * @param window Category window.
 * @param selected Selected category index.
 */
static inline void highlight_category(FieldClass1542D0* window, u16 selected)
{
    if (window->selector != 0)
    {
        for (s32 i = 0; i < window->count; i++)
        {
            LibTextWidget* text = static_cast<LibTextWidget*>(static_cast<FieldListNode*>(func_0026EBF0(&window->unk2c, i))->value);

            if (i == selected)
            {
                text->set_tint(0x288080);
                func_0023B7E0(window->marker, reinterpret_cast<FieldTarget23B850*>(text));
            }
            else
            {
                text->set_tint(0x808080);
            }
        }
    }
}

/**
 * @brief Collect the selected category's item codes and store their count in the list window.
 * @param window Category window.
 */
static inline void fill_list(FieldClass1542D0* window)
{
    u16 category = func_0023B3A0(window->selector);
    memset_guess(window->controller->unk58, 0, sizeof(window->controller->unk58));
    u16 count = func_00266B90(window, category);
    FieldClass1541B0* list = static_cast<FieldClass1541B0*>(window->func_slot4c());

    if (list != 0)
    {
        list->unk88 = count;
    }
}

/** Four packed panel colors copied as one aligned block. */
union FieldPanelColors
{
    unsigned __int128 packed;
    LibWidgetColors4C5590 colors;
} __attribute__((aligned(16)));

extern "C" const FieldPanelColors D_303CA0;

extern "C" void func_44B210(LibCallbackTransform* object);

// TODO: the other units declare key and mode before the floats; only this order matches the call here.
extern "C" s32 func_461FA0(LibMessageWindow* window, u32 source, float x, float y, float width, float height, s32 key,
                           u32 mode, bool flag);

/** Field item detail window with vtable D_1540B0 in main data: name, description and a message window. Partial. */
class FieldClass1540B0 : public FieldClass15AE70
{
public:
    /**
     * @brief Create the detail window for a menu controller.
     * @param owner Controller that owns the window.
     */
    FieldClass1540B0(FieldClass154AD0* owner)
    {
        controller = owner;
        index = 0;
        x = 0.0f;
        y = 0.0f;
        message = 0;
        code = 0;
        unkc8 = 0;
    }

    /** @brief Destroy the window. */
    virtual ~FieldClass1540B0();

    /** @brief Check whether this window is the controller's current one; nothing else is done. */
    virtual void func_slot5c();

    /**
     * @brief Close the details and give the input back to the list window.
     * @return Always 2.
     */
    virtual u8 func_slotb4();

    /**
     * @brief Create the detail panels and the name and description text.
     * @param slot Resource slot for the text.
     * @return One after creating the displays, or zero when the resident entry is missing.
     */
    virtual s32 func_slotf4(u32 slot);

    /** @brief Mark the item codes unlocked by the one being shown as known, and clear the shown code. */
    void func_00264ED0();

    /**
     * @brief Show the selected item's name, description and message, or close them and refresh the list.
     * @param visible Nonzero to show the details.
     */
    void show_details(u32 visible);

    FieldClass154AD0* controller;
    LibTextWidget* name;
    LibTextWidget* description;
    FieldClass153FD0* message;
    u16 index;
    u8 unkba[2];
    float x;
    float y;
    u16 code;
    u8 unkc6[2];
    void* unkc8;
};

extern "C" u16 D_302AA0[];

/**
 * @brief Put a key at the front of the recent key list unless it's already listed, dropping the oldest.
 * @param section Resident entry 4.
 * @param key Key to add.
 */
static inline void add_recent_key(FieldNameSection* section, s32 key)
{
    for (s32 i = 0; i < 20; i++)
    {
        if (section->recent_keys[i] == key)
        {
            return;
        }
    }

    for (s32 i = 19; i > 0; i--)
    {
        section->recent_keys[i] = section->recent_keys[i - 1];
    }

    section->recent_keys[0] = key;
}

/** Bit position of an item code's flag inside its byte. */
enum FieldCodeFlagShift
{
    FIELD_CODE_FLAG_SHIFT_FIRST = 0,
    FIELD_CODE_FLAG_SHIFT_LAST = 7
};

/**
 * @brief Get the byte holding an item code's packed flag.
 * @param values Runtime values holding the flags.
 * @param code Item code.
 * @return The flag byte.
 */
static inline u8* code_flag_byte(FieldRuntimeValues* values, s32 code)
{
    return &values->unk04[(u16)code / 8];
}

/**
 * @brief Test one flag of a byte.
 * @param bits Flag byte.
 * @param shift Bit position.
 * @return Whether the flag is set.
 */
static inline bool test_code_flag(const u8* bits, FieldCodeFlagShift shift)
{
    return (*bits & (1 << shift)) != 0;
}

/**
 * @brief Set the masked flags of a byte.
 * @param bits Flag byte.
 * @param mask Flags to set.
 */
static inline void set_code_flags(u8* bits, s32 mask)
{
    s32 rest = *bits & ~mask;
    *bits = rest | mask;
}

/**
 * @brief Mark the item codes unlocked by the one being shown as known, add them to the recent key list, and clear the
 * shown code. D_302AA0 holds zero-terminated lists, each a code followed by the codes it unlocks.
 */
void FieldClass1540B0::func_00264ED0()
{
    if (!code)
    {
        return;
    }

    s32 i = 0;

    for (;;)
    {
        s32 key = D_302AA0[i];

        if (!key)
        {
            break;
        }

        if (code == key)
        {
            i++;

            for (;;)
            {
                s32 linked = D_302AA0[i];

                if (!linked)
                {
                    i++;
                    break;
                }

                FieldRuntimeValues* values = static_cast<FieldRuntimeValues*>(unkc8);

                if (values)
                {
                    // TODO: The shift only matches as an enum; as an s32 the mask ends up in the wrong register.
                    FieldCodeFlagShift shift = static_cast<FieldCodeFlagShift>(linked % 8);

                    if (test_code_flag(code_flag_byte(values, linked), shift) == 0)
                    {
                        s32 mask = 1 << shift;
                        set_code_flags(code_flag_byte(values, linked), mask);
                        add_recent_key(static_cast<FieldNameSection*>(unkc8), (s16)linked);
                    }
                }

                i++;
            }
        }
        else
        {
            for (;;)
            {
                if (!D_302AA0[i])
                {
                    i++;
                    break;
                }

                i++;
            }
        }
    }

    code = 0;
}

/** @brief Check whether this window is the controller's current one; nothing else is done. */
void FieldClass1540B0::func_slot5c()
{
    if (D_001B643C->unk10->unk14->func_00261150() != this)
    {
        return;
    }
}

/**
 * @brief Show the selected item's name, description and message, or close them and refresh the list.
 * @param visible Nonzero to show the details.
 */
void FieldClass1540B0::show_details(u32 visible)
{
    func_slot20(visible);

    if (visible)
    {
        code = controller->unk58[index];
        lib_text_set_resource(name, func_slot54(), code + 40000, 0);
        lib_text_set_resource(description, func_slot54(), code + 20000, 0);
        message = new (0) FieldClass153FD0(this);
        func_461FA0(message, func_slot54(), 28.0f, 132.0f, 584.0f, 324.0f, code + 30000, 0x10000, false);
        LibMessageWindowText& text = message->text;
        text.unk524 = text.unk52c = 0.0f;
        lib_queue_display_object(g_field_runtime, message);
    }
    else if (message)
    {
        func_44B210(&static_cast<LibCallbackTransform&>(*message));
        message->destroy();
        message = 0;
        func_00264ED0();
        FieldClass1541B0* list = static_cast<FieldClass1541B0*>(func_slot44());
        fill_list(static_cast<FieldClass1542D0*>(list->func_slot44()));
        list->func_slot108(list->FieldClass15AE60::unk8c);
        list->func_slot10c(1, 1);
    }
}

/**
 * @brief Close the details and give the input back to the list window.
 * @return Always 2.
 */
u8 FieldClass1540B0::func_slotb4()
{
    show_details(0);
    FieldClass1541B0* list = static_cast<FieldClass1541B0*>(func_slot44());
    list->func_slot10c(1, 1);
    fill_list(static_cast<FieldClass1542D0*>(list->func_slot44()));
    list->func_slot108(list->FieldClass15AE60::unk8c);
    list->func_slot110(1);
    list->func_slot10c(1, 1);
    D_001B643C->unk10->unk14->func_00263C70(list);
    return 2;
}

void func_00265490(FieldObject15AD40* object, u8 value)
{
    object->unk12C = value;
}

/**
 * @brief Create the detail panels and the name and description text.
 * @param slot Resource slot for the text.
 * @return One after creating the displays, or zero when the resident entry is missing.
 */
s32 FieldClass1540B0::func_slotf4(u32 slot)
{
    unkc8 = reinterpret_cast<void*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 4));

    if (unkc8 == 0)
    {
        return 0;
    }

    x = 28.0f;
    y = 82.0f;
    FieldClass15AE70::func_slot10(slot, x, y, 6);
    LibPanel* panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 584.0f, 374.0f, 128.0f);
    lib_container_attach_widget(FieldClass15AE70::unk10, panel);
    FieldPanelColors colors = D_303CA0;
    panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 584.0f, 64.0f, 128.0f);
    lib_panel_set_colors(panel, &colors.colors);
    lib_container_attach_widget(FieldClass15AE70::unk10, panel);
    name = new (0) LibTextWidget;
    lib_text_init_resource_rectangle(name, slot, 0xBE4, 1, 17.0f, 0.0f, 556.0f, 64.0f);
    name->set_scale(1.4f, 1.4f);
    name->set_horizontal_align(0);
    name->set_vertical_align(1);
    name->set_glyph_spacing(-1.0f);
    lib_container_attach_widget(FieldClass15AE70::unk10, name);
    description = new (0) LibTextWidget;
    lib_text_init_resource_rectangle(description, slot, 0xBE4, 1, 14.0f, 0.0f, 556.0f, 64.0f);
    description->set_scale(1.4f, 1.4f);
    description->set_horizontal_align(2);
    description->set_vertical_align(1);
    description->set_glyph_spacing(-1.0f);
    lib_container_attach_widget(FieldClass15AE70::unk10, description);
    show_details(0);
    return 1;
}

FieldClass1540B0::~FieldClass1540B0()
{
}


void FieldClass1541B0::set_scroll_position(float start)
{
    s32 row = 0;
    float y = start + 16.0f;

    do
    {
        LibWidget* row_widget = unk48[row];
        row_widget->unk18.unk00 = name_x;
        row_widget->unk18.unk04 = y;
        row_widget->needs_redraw = 1;
        row_widget = values[row];
        row_widget->unk18.unk00 = 32.0f;
        row_widget->unk18.unk04 = y;
        row_widget->needs_redraw = 1;
        y += 28.0f;
        row++;
    } while (row <= 14);
}

void FieldClass1541B0::refresh_rows(s32 start)
{
    for (s32 i = 0; i <= 14; i++)
    {
        s32 index = i + start;

        if (index >= 199)
        {
            break;
        }

        u16 code = controller->unk58[static_cast<u16>(index)];

        if (code == 0)
        {
            break;
        }

        lib_text_set_resource(static_cast<LibTextWidget*>(unk48[i]), func_slot54(), code + 10000, 0);
        lib_text_set_resource(values[i], func_slot54(), code + 20000, 0);
        static_cast<LibTextWidget*>(unk48[i])->set_tint(0x808080);
        values[i]->set_tint(0x808080);
        s32 bit = func_0026E2E0(static_cast<u16>(code));

        if (bit != -1)
        {
            s32 word = bit / 32 + 200;

            if (word >= 200 && word < 220 && !(runtime_values->unk188[word] & (1 << (bit % 32))))
            {
                static_cast<LibTextWidget*>(unk48[i])->set_tint(0x508050);
                values[i]->set_tint(0x508050);
            }
        }
    }
}

// TODO: Only level 4 shares the slot offset between the scroll loops' tests and bodies like the game does.
#pragma push
#pragma optimization_level 4
/**
 * @brief Show a category: size the visible rows, hide every row, then pull the category's saved scroll start and
 *        selected row back inside the list before applying them.
 * @param category Category to show.
 */
void FieldClass1541B0::func_slot108(u8 category)
{
    row_count = 0;

    if (FieldClass15AE60::unk88 >= 13)
    {
        row_count = 13;
    }
    else
    {
        row_count = FieldClass15AE60::unk88;
    }

    func_002CE420(&static_cast<FieldStateCE420&>(*this), 1, row_count, 378, 28);

    for (s32 i = 0; i <= 14; i++)
    {
        unk48[i]->visible = 0;
        values[i]->visible = 0;
    }

    FieldClass15AE60::unk8c = category;

    while (FieldClass15AE60::unk88 < saved_start[FieldClass15AE60::unk8c] + 13)
    {
        if (saved_start[FieldClass15AE60::unk8c] <= 0)
        {
            break;
        }

        saved_start[FieldClass15AE60::unk8c]--;

        if (saved_selected[FieldClass15AE60::unk8c] > 0)
        {
            saved_selected[FieldClass15AE60::unk8c]--;
        }
    }

    while (saved_start[FieldClass15AE60::unk8c] + saved_selected[FieldClass15AE60::unk8c] >= FieldClass15AE60::unk88)
    {
        if (saved_selected[FieldClass15AE60::unk8c] <= 0)
        {
            break;
        }

        saved_selected[FieldClass15AE60::unk8c]--;
    }

    configure_selection(FieldClass15AE60::unk88, saved_start[FieldClass15AE60::unk8c], saved_selected[FieldClass15AE60::unk8c]);
    this->category = category;
}
#pragma pop

u8 FieldClass1541B0::func_slotb4()
{
    func_slot10c(0, 0);
    saved_start[FieldClass15AE60::unk8c] = FieldClass15AE60::unk22;
    saved_selected[FieldClass15AE60::unk8c] = FieldClass15AE60::unk28;
    FieldClass1542D0* parent = static_cast<FieldClass1542D0*>(func_slot44());
    parent->func_slot20(1);
    highlight_category(parent, func_0023B3A0(parent->selector));

    D_001B643C->unk10->unk14->func_00263C70(parent);
    return 2;
}

/**
 * @brief Remove every copy of a key from the recent key list, closing the gap.
 * @param section Resident entry 4.
 * @param key Key to remove.
 */
static inline void remove_recent_key(FieldNameSection* section, s16 key)
{
    for (s32 i = 0; i < 20; i++)
    {
        if (section->recent_keys[i] == key)
        {
            section->recent_keys[i] = 0;

            for (s32 j = i; j < 19; j++)
            {
                section->recent_keys[j] = section->recent_keys[j + 1];
            }

            section->recent_keys[19] = 0;
        }
    }
}

/**
 * @brief Read one of the controller's item codes.
 * @param controller Menu controller.
 * @param index Item index.
 * @return Item code.
 */
static inline u16 controller_code(FieldClass154AD0* controller, u16 index)
{
    return controller->unk58[index];
}

/**
 * @brief Open the details for the selected item, drop it from the recent key list and set its seen flag.
 * @return Three while unk88 is clear, otherwise one.
 */
u8 FieldClass1541B0::func_slotb0()
{
    if (!FieldClass15AE60::unk88)
    {
        return 3;
    }

    func_slot110(0);
    FieldClass1540B0* details = static_cast<FieldClass1540B0*>(func_slot4c());
    u16 index = FieldClass15AE60::unk24;
    details->index = index;
    details->show_details(1);
    D_001B643C->unk10->unk14->func_00263C70(details);
    u16* keys = 0;

    if (runtime_values)
    {
        keys = reinterpret_cast<u16*>(reinterpret_cast<FieldNameSection*>(runtime_values)->recent_keys);
    }

    saved_start[FieldClass15AE60::unk8c] = FieldClass15AE60::unk22;
    saved_selected[FieldClass15AE60::unk8c] = FieldClass15AE60::unk28;
    u16 code = controller_code(controller, index);
    s32 i = 0;
    u16* key = keys;

    for (; i < 20; i++, key++)
    {
        if (runtime_values && keys && *key == code)
        {
            remove_recent_key(reinterpret_cast<FieldNameSection*>(runtime_values), code);
        }
    }

    s32 bit = func_0026E2E0(code);

    if (bit != -1)
    {
        s32 word = bit / 32 + 200;

        if (word >= 200 && word < 220)
        {
            FieldRuntimeValues* values = runtime_values;
            u32 value = values->unk188[word];
            value |= 1 << (bit % 32);
            values->unk188[word] = value;
        }
    }

    return 1;
}

void FieldClass1541B0::func_slot5c()
{
    if (D_001B643C->unk10->unk14->func_00261150() != this)
    {
        return;
    }

    FieldClass15AD40::func_slot5c();
    LibWidget* row = unk48[FieldClass15AE60::unk28];

    if (row == 0)
    {
        return;
    }

    if (row_count > 0)
    {
        set_selection_marker(static_cast<LibDrawWidget*>(row), 0x808080);
    }
    else
    {
        set_selection_marker(0, 0x808080);
    }
}

void FieldClass1541B0::func_slot10c(u32 value, u32 alternate)
{
    if (panel != 0)
    {
        panel->visible = value;
    }

    // TODO: guessed shape; only the explicit mask gives the row loop's single hoisted byte conversion.
    for (s32 i = 0; i < row_count; i++)
    {
        unk48[i]->visible = value & 0xFF;
        values[i]->visible = value & 0xFF;
    }

    if (row_count == 13 && controller->unk58[row_count] != 0)
    {
        unk48[row_count]->visible = value;
        values[row_count]->visible = value;
    }

    if (value != 0)
    {
        if (selection_marker != 0)
        {
            selection_marker->unk3d = 1;
        }
    }
    else if (selection_marker != 0)
    {
        selection_marker->unk3d = 0;
    }

    if (FieldClass15AE60::unk04 != 0)
    {
        FieldClass15AE60::unk04->visible = value;

        if (alternate != 0)
        {
            LibClass175030* cursor = static_cast<LibClass175030*>(FieldClass15AE60::unk04);
            cursor->LibMovementState::alpha = 128.0f;
            cursor->needs_redraw = 1;
        }
        else
        {
            LibClass175030* cursor = static_cast<LibClass175030*>(FieldClass15AE60::unk04);
            cursor->LibMovementState::alpha = 64.0f;
            cursor->needs_redraw = 1;
        }
    }

    if (FieldClass15AE60::unk00 != 0)
    {
        FieldClass15AE60::unk00->visible = value;
    }
}

/**
 * @brief Offset a column position.
 * @param origin Column position.
 * @param offset Distance to add.
 * @return The shifted position.
 */
static inline float shifted_position(float origin, float offset)
{
    return origin + offset;
}

/**
 * @brief Create the list panel, its two text columns, the cursor and the scroll indicator.
 * @param associated Resource slot for the text.
 * @return One after creating the widgets, or zero when the resident entry is missing.
 */
s32 FieldClass1541B0::func_slot104(u32 associated)
{
    runtime_values = reinterpret_cast<FieldRuntimeValues*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 4));

    if (runtime_values == 0)
    {
        return 0;
    }

    name_x = 16.0f;
    FieldClass15AE70::func_slot10(associated, 184.0f, 72.0f, 7);
    panel = new (0) LibPanel;

    if (panel)
    {
        lib_panel_init_rectangle(static_cast<LibPanel*>(panel), 1, 0.0f, 0.0f, 440.0f, 392.0f, 88.0f);
        panel->visible = 0;
        lib_container_attach_widget(FieldClass15AE70::unk10, panel);
    }

    ItemCreationClass1746A0* scissor = new (0) ItemCreationClass1746A0;
    ItemCreationClass1746A0* frame = new (0) ItemCreationClass1746A0;
    lib_scissor_init_rectangle(scissor, 14.0f, 10.0f, 410.0f, 368.0f);
    lib_container_attach_widget(FieldClass15AE70::unk10, scissor);

    for (s32 index = 0; index < 15; index++)
    {
        unk48[index] = new (0) LibTextWidget;
        float y = 16.0f + 28.0f * index;
        static_cast<LibTextWidget*>(unk48[index])->init_resource_rectangle(name_x, y, 0.0f, 0.0f, associated, 0xBE5, 0);
        LibDrawWidget* display = static_cast<LibDrawWidget*>(unk48[index]);
        display->unk88 = -1.0f;
        display->needs_redraw = 1;
        display = static_cast<LibDrawWidget*>(unk48[index]);
        display->set_scale(0.9f, 0.9f);
        lib_container_attach_widget(FieldClass15AE70::unk10, unk48[index]);
        unk48[index]->visible = 0;
        values[index] = new (0) LibTextWidget;
        values[index]->init_resource_rectangle(shifted_position(name_x, 14.0f), y, 382.0f, 24.0f * 0.9f, associated, 0xBE5, 0);
        display = values[index];
        display->unk88 = -1.0f;
        display->needs_redraw = 1;
        values[index]->set_scale(0.9f, 0.9f);
        values[index]->set_horizontal_align(2);
        values[index]->set_vertical_align(1);
        lib_container_attach_widget(FieldClass15AE70::unk10, values[index]);
        values[index]->visible = 0;
    }

    lib_scissor_init_reset(frame, 1);
    lib_container_attach_widget(FieldClass15AE70::unk10, frame);
    FieldStateCE420::unk34 = name_x;
    FieldStateCE420::unk38 = 28.0f;
    FieldStateCE420::unk04 = new (0) ItemCreationClass175030;
    lib_moving_widget_init_position(static_cast<ItemCreationClass175030*>(FieldStateCE420::unk04), name_x, 28.0f);
    lib_container_attach_widget(FieldClass15AE70::unk10, FieldStateCE420::unk04);
    FieldStateCE420::unk04->visible = 0;
    FieldStateCE420::unk00 = new (0) LibListIndicator;
    lib_list_indicator_init(static_cast<LibListIndicator*>(FieldStateCE420::unk00), 416.0f, 16.0f, 362.0f, 10.0f, 0.0f);
    lib_container_attach_widget(FieldClass15AE70::unk10, FieldStateCE420::unk00);
    FieldStateCE420::unk00->visible = 0;
    func_002CE420(&static_cast<FieldStateCE420&>(*this), 1, 13, 378, 28);
    unk2b = 3;
    unk84 = 0;
    unk85 = 0;
    func_slot10c(0, 0);
    return 1;
}

/** @brief Destroy the list window. */
FieldClass1541B0::~FieldClass1541B0()
{
}

/**
 * @brief Create the list window for a menu controller.
 * @param owner Controller that owns the window.
 */
FieldClass1541B0::FieldClass1541B0(FieldClass154AD0* owner)
{
    FieldStateCE420::unk3c = 1;
    controller = 0;
    controller = owner;
    name_x = 0.0f;
    panel = 0;

    for (s32 i = 0; i < 14; i++)
    {
        values[i] = 0;
    }

    // TODO: The game builds and destroys an unused FieldClass15AD40 temporary here; I don't know why.
    FieldClass15AD40();
    runtime_values = 0;
    row_count = 0;
    category = 0;

    for (s32 i = 0; i < 5; i++)
    {
        saved_start[i] = 0;
        saved_selected[i] = 0;
    }
}

/**
 * @brief Step the category selector and refill the list window for the new category.
 * @param window Category window.
 * @param direction Direction passed to the selector.
 */
extern "C" void func_00266820(FieldClass1542D0* window, u16 direction)
{
    if (window->selector == 0)
    {
        return;
    }

    if (func_0023B3B0(window->selector, direction) == 1)
    {
        return;
    }

    u16 selected = func_0023B3A0(window->selector);
    highlight_category(window, selected);
    FieldClass1541B0* list = static_cast<FieldClass1541B0*>(window->func_slot4c());

    if (list == 0)
    {
        return;
    }

    fill_list(window);
    list->func_slot108(selected);
}

void FieldClass1542D0::func_slot6c()
{
    func_00266820(this, 1);
}

void FieldClass1542D0::func_slot68()
{
    func_00266820(this, 0);
}

u8 FieldClass1542D0::func_slotb4()
{
    func_slot20(0);
    FieldClass15AE70* parent = static_cast<FieldClass15AE70*>(func_slot44());

    if (parent != 0)
    {
        parent->func_slot64();
        D_001B643C->unk10->unk14->func_00263C70(parent);
    }

    return 2;
}

u8 FieldClass1542D0::func_slotb0()
{
    if (controller == 0)
    {
        return 0;
    }

    func_slot20(0);
    u16 selected = func_0023B3A0(selector);
    FieldClass1541B0* list = static_cast<FieldClass1541B0*>(func_slot4c());
    fill_list(this);
    list->func_slot108(selected);
    list->func_slot10c(1, 1);
    list->func_slot110(1);
    D_001B643C->unk10->unk14->func_00263C70(list);
    return 1;
}

extern "C" u16 D_3026C0[];
extern "C" u16 D_3027B0[];
extern "C" u16 D_3028D0[];
extern "C" u16 D_302940[];

/**
 * @brief Check whether the resident entry's bit for an item code is set.
 * @param window Category window.
 * @param code Item code.
 * @return Whether the bit is set, or false without an entry.
 */
static inline bool owns_item(FieldClass1542D0* window, u16 code)
{
    return window->entry ? (static_cast<const FieldRuntimeValues*>(window->entry)->unk04[code / 8] & (1 << (code % 8))) != 0 : false;
}

/**
 * @brief Store an item code in the controller's list, leaving the slot alone for code 0x26B.
 * @param controller Controller that owns the list.
 * @param index List slot.
 * @param code Item code.
 */
static inline void store_code(FieldClass154AD0* controller, u16 index, u16 code)
{
    if (code != 0x26B)
    {
        controller->unk58[index] = code;
    }
}

#pragma push
#pragma optimization_level 4
// TODO: Only matches at optimization level 4; I don't know what the rest of the file does differently.
/**
 * @brief Fill the controller's item list with the recently used items, or with the owned items of one category.
 * @param window Category window.
 * @param category Zero for the recent items, 1 to 4 for a category table.
 * @return Number of items in the list.
 */
extern "C" u16 func_00266B90(FieldClass1542D0* window, u16 category)
{
    if (!window->controller)
    {
        return 0;
    }

    u16 count = 0;
    s32 index = 0;

    switch (category)
    {
    case 0:
    {
        FieldNameSection* section = static_cast<FieldNameSection*>(window->entry);

        if (section)
        {
            s32 i;
            s16* key = section->recent_keys;

            for (i = 0; i < 20; i++, key++)
            {
                u16 code = *key;

                if (code != 0 && code != 0x26B)
                {
                    store_code(window->controller, count, code);
                    count++;
                }
            }
        }

        break;
    }

    case 1:
        while (true)
        {
            u16 code = D_3026C0[index];

            if (code == 0)
            {
                break;
            }

            if (owns_item(window, code))
            {
                store_code(window->controller, count, D_3026C0[index]);
                count++;
            }

            index++;
        }

        break;

    case 2:
        while (true)
        {
            u16 code = D_3027B0[index];

            if (code == 0)
            {
                break;
            }

            if (owns_item(window, code))
            {
                store_code(window->controller, count, D_3027B0[index]);
                count++;
            }

            index++;
        }

        break;

    case 3:
        while (true)
        {
            u16 code = D_3028D0[index];

            if (code == 0)
            {
                break;
            }

            if (owns_item(window, code))
            {
                store_code(window->controller, count, D_3028D0[index]);
                count++;
            }

            index++;
        }

        break;

    case 4:
        while (true)
        {
            u16 code = D_302940[index];

            if (code == 0)
            {
                break;
            }

            if (owns_item(window, code))
            {
                store_code(window->controller, count, D_302940[index]);
                count++;
            }

            index++;
        }

        break;
    }

    return count;
}
#pragma pop

/** Screen position or spacing for a selector. */
struct FieldSelectorPoint
{
    float x;
    float y;

    /**
     * @brief Store both coordinates.
     * @param x Horizontal coordinate.
     * @param y Vertical coordinate.
     */
    FieldSelectorPoint(float x, float y) : x(x), y(y)
    {
    }
};

/**
 * @brief Set up a single-column selector that snaps to its entries and wraps around.
 * @param selector Selector to set up.
 * @param rows Row count.
 * @param value Selected row.
 * @param origin Position of the first row.
 * @param x_step Horizontal spacing.
 * @param y_step Vertical spacing.
 */
static inline void setup_column_selector(FieldClass153130* selector, u8 rows, u16 value, const FieldSelectorPoint& origin, float x_step, float y_step)
{
    func_0023B530(selector, 1, rows, 1, value, 1, origin.x, origin.y, x_step, y_step);
}

/**
 * @brief Set up a single-column selector that snaps to its entries and wraps around.
 * @param selector Selector to set up.
 * @param rows Row count.
 * @param value Selected row.
 * @param origin Position of the first row.
 * @param step Spacing between rows.
 */
static inline void setup_column_selector(FieldClass153130* selector, u8 rows, u16 value, const FieldSelectorPoint& origin, const FieldSelectorPoint& step)
{
    setup_column_selector(selector, rows, value, origin, step.x, step.y);
}

/**
 * @brief Create the category panel, its rows, the selector and the marker.
 * @param slot Resource slot for the text.
 * @return One when the resident entry is present, or zero otherwise.
 */
s32 FieldClass1542D0::func_slotf4(u32 slot)
{
    FieldClass15AE70::func_slot10(slot, 168.0f, 284.0f, 7);
    LibPanel* panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 1, 0.0f, 0.0f, 272.0f, 188.0f, 88.0f);
    lib_container_attach_widget(FieldClass15AE70::unk10, panel);
    count = 5;

    for (s32 i = 0; i < count; i++)
    {
        float y = 16.0f + 32.0f * i;
        LibTextWidget* text = new (0) LibTextWidget;
        text->init_resource_rectangle(54.0f, y, 0.0f, 0.0f, slot, i + 0xBDF, 0);
        text->set_scale(0.9f, 0.9f);
        lib_container_attach_widget(FieldClass15AE70::unk10, text);
        func_0026EB60(reinterpret_cast<FieldCountedList*>(&unk2c), text);
        ItemCreationOptionResourceDisplay* display = new (0) ItemCreationOptionResourceDisplay;

        if (display)
        {
            display->unkcc = field_get_aligned_allocation(D_001B643C->buffers, 0);
            display->unkd0 = 0;
            display->func_002D6440(12.0f, y, field_find_resource_record(D_001B643C->buffers, 0x31));
            lib_container_attach_widget(FieldClass15AE70::unk10, display);
        }
    }

    selector = reinterpret_cast<FieldState23B3A0*>(new (0) FieldClass153130);
    setup_column_selector(reinterpret_cast<FieldClass153130*>(selector), count, 0, FieldSelectorPoint(12.0f, 28.0f), 0.0f, 32.0f);
    lib_container_attach_widget(FieldClass15AE70::unk10, reinterpret_cast<FieldClass153130*>(selector));
    LibTextWidget* first = static_cast<LibTextWidget*>(static_cast<FieldListNode*>(func_0026EBF0(&unk2c, 0))->value);
    marker = reinterpret_cast<FieldObject23B950*>(new (0) FieldClass153170);
    func_0023B850(reinterpret_cast<FieldObject23B850*>(marker), reinterpret_cast<FieldTarget23B850*>(first), 0x288080);
    marker->unk5C = 1;
    lib_container_attach_widget(FieldClass15AE70::unk10, reinterpret_cast<FieldClass153170*>(marker));
    highlight_category(this, 0);
    entry = reinterpret_cast<void*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 4));
    return entry != 0;
}

ItemCreationClass175110::~ItemCreationClass175110()
{
}

FieldClass1542D0::~FieldClass1542D0()
{
}

/** Field choice window with vtable D_1543D0 in main data: a grid of text choices with a cursor and marker. Partial. */

class FieldClass1543D0 : public FieldClass15AE70
{
public:
    /** @brief Create the window with no widgets at the origin. */
    FieldClass1543D0()
    {
        grid = 0;
        cursor = 0;
        origin.x = 0.0f;
        origin.y = 0.0f;
    }

    /** @brief Destroy the window. */
    virtual ~FieldClass1543D0();

    /**
     * @brief Set the position the window opens from.
     * @param x Horizontal position.
     * @param y Vertical position.
     */
    void set_origin(float x, float y)
    {
        origin.x = x;
        origin.y = y;
    }

    /** @brief While this is the current window, park the cursor once it has arrived. */
    virtual void func_slot5c();

    /** @brief Move the grid selection in direction zero and highlight the selected choice. */
    virtual void func_slot68();

    /** @brief Move the grid selection in direction one and highlight the selected choice. */
    virtual void func_slot6c();

    /**
     * @brief Switch to state 8 with a flag for the selected choice.
     * @return Always 1.
     */
    virtual u8 func_slotb0();

    /**
     * @brief Close the window and hand focus back to its parent.
     * @return Always 2.
     */
    virtual u8 func_slotb4();

    /**
     * @brief Create the option panel, its three labels, the grid, the cursor and the marker.
     * @param slot Resource slot for the text.
     * @return One after creating the displays, or zero when an allocation fails.
     */
    virtual s32 func_slotf4(u32 slot);

    /**
     * @brief Create the three resource displays down the window's left edge.
     * @return One after creating them, or zero when an allocation fails.
     */
    s32 create_resource_displays();

    FieldObject23CEA0* grid;
    LibSelectionCursor* cursor;
    FieldObject23BE00* marker;
    LibPoint2 origin;
};

void FieldClass1543D0::func_slot5c()
{
    if (D_001B643C->unk10->unk14->func_00261150() != this)
    {
        return;
    }

    if (cursor->is_moving() == false)
    {
        cursor->unkad = 0;
        LibSelectionCursor* current = cursor;
        current->position.x = -128.0f;
        current->position.y = -128.0f;
        current->arrived = 1;
        current->geometry_dirty = 1;
    }
}

void FieldClass1543D0::func_slot6c()
{
    if (static_cast<s16>(grid->process_direction(1)) == 1)
    {
        return;
    }

    s32 index = 0;
    s32 selected = grid->unk114;
    FieldListNode* node = unk2c.head->next;

    for (; node != 0; node = node->next, index++)
    {
        LibTextWidget* text = static_cast<LibTextWidget*>(node->value);

        if (index == selected)
        {
            func_0023B9B0(marker, index, lib_text_measure_bounds(text)->width);
            text->set_tint(0x288080);
        }
        else
        {
            text->set_tint(0x808080);
        }
    }
}

void FieldClass1543D0::func_slot68()
{
    if (static_cast<s16>(grid->process_direction(0)) == 1)
    {
        return;
    }

    s32 index = 0;
    s32 selected = grid->unk114;
    FieldListNode* node = unk2c.head->next;

    for (; node != 0; node = node->next, index++)
    {
        LibTextWidget* text = static_cast<LibTextWidget*>(node->value);

        if (index == selected)
        {
            func_0023B9B0(marker, index, lib_text_measure_bounds(text)->width);
            text->set_tint(0x288080);
        }
        else
        {
            text->set_tint(0x808080);
        }
    }
}

u8 FieldClass1543D0::func_slotb4()
{
    FieldClass15AE70::func_slot18(0, 0x7F);
    static_cast<FieldClass15AE70*>(func_slot44())->func_slot64();
    FieldClass153E30* windows = D_001B643C->unk10->unk14;
    windows->func_00263C70(func_slot44());
    field_queue_window_removal(reinterpret_cast<FieldWindowRemovalContext*>(D_001B643C->unk10), this);
    return 2;
}

u8 FieldClass1543D0::func_slotb0()
{
    s16 flags = 0;

    switch (grid->unk114)
    {
    case 0:
        flags = 1;
        break;
    case 1:
        flags = 2;
        break;
    case 2:
        flags = 4;
        break;
    }

    set_state(8, flags);
    return 1;
}

/**
 * @brief Create the three resource displays down the window's left edge.
 * @return One after creating them, or zero when an allocation fails.
 */
s32 FieldClass1543D0::create_resource_displays()
{
    for (s32 i = 0; i < 3; i++)
    {
        ItemCreationOptionResourceDisplay* display = new (0) ItemCreationOptionResourceDisplay;

        if (!display)
        {
            return 0;
        }

        display->unkcc = field_get_aligned_allocation(D_001B643C->buffers, 0);
        display->unkd0 = 0;
        float y = 16.0f + 32.0f * i;

        switch (i)
        {
        case 0:
            display->func_002D6440(16.0f, y, field_find_resource_record(D_001B643C->buffers, 0x1E));
            break;
        case 1:
            display->func_002D6440(16.0f, y, field_find_resource_record(D_001B643C->buffers, 0x1C));
            break;
        case 2:
            display->func_002D6440(16.0f, y, field_find_resource_record(D_001B643C->buffers, 0x1D));
            break;
        }

        lib_container_attach_widget(FieldClass15AE70::unk10, display);
    }

    return 1;
}

/**
 * @brief Create the option panel, its three labels, the grid, the cursor and the marker.
 * @param slot Resource slot for the text.
 * @return One after creating the displays, or zero when an allocation fails.
 */
s32 FieldClass1543D0::func_slotf4(u32 slot)
{
    FieldClass15AE70::func_slot10(slot, 168.0f, 282.0f, 7);
    LibPanel* panel = new (0) LibPanel;
    LibTextWidget* first = new (0) LibTextWidget;
    LibTextWidget* second = new (0) LibTextWidget;
    LibTextWidget* third = new (0) LibTextWidget;
    grid = new (0) FieldObject23CEA0;
    cursor = new (0) FieldObject23CEA0;
    marker = new (0) FieldObject23BE00;

    if (!panel || !grid || !first || !second || !third || !cursor)
    {
        return 0;
    }

    lib_panel_init_rectangle(panel, 1, 0.0f, 0.0f, 170.0f, 128.0f, 88.0f);
    lib_container_attach_widget(FieldClass15AE70::unk10, panel);
    func_0026ECC0(&unk14, panel);
    first->init_resource_rectangle(58.0f, 19.0f, 0.0f, 0.0f, slot, 0xBD8, 0);
    second->init_resource_rectangle(58.0f, 51.0f, 0.0f, 0.0f, slot, 0xBD9, 0);
    third->init_resource_rectangle(58.0f, 83.0f, 0.0f, 0.0f, slot, 0xBDA, 0);
    first->set_scale(0.9f, 0.9f);
    second->set_scale(0.9f, 0.9f);
    third->set_scale(0.9f, 0.9f);
    lib_container_attach_widget(FieldClass15AE70::unk10, first);
    lib_container_attach_widget(FieldClass15AE70::unk10, second);
    lib_container_attach_widget(FieldClass15AE70::unk10, third);
    func_0026EB60(&unk2c, first);
    func_0026EB60(&unk2c, second);
    func_0026EB60(&unk2c, third);
    func_0023CE80(reinterpret_cast<FieldObject23CE80*>(grid), 1, 3);
    func_0023CE60(reinterpret_cast<FieldObject23CE80*>(grid), 0.0f, 32.0f);
    grid->unkF2 = 0;
    func_0023CF50(reinterpret_cast<FieldObject23CEB0*>(grid), 0, 184.0f, 301.0f);
    func_0026E970(&unk74, grid);
    func_0023CEB0(reinterpret_cast<FieldObject23CEB0*>(cursor), -128.0f, -128.0f);
    func_0026E970(&unk74, cursor);
    cursor->unkad = 0;
    func_0023BB20(marker, reinterpret_cast<FieldObject23CEB0*>(grid), 0x288080, 58.0f, 19.0f, 48.0f, 1.0f);
    lib_container_attach_widget(FieldClass15AE70::unk10, marker);
    func_0026E850(&unk8c, marker);
    create_resource_displays();
    s32 index = 0;
    s32 selected = grid->unk114;
    FieldListNode* node = unk2c.head->next;

    for (; node != 0; node = node->next, index++)
    {
        LibTextWidget* text = static_cast<LibTextWidget*>(node->value);

        if (index == selected)
        {
            func_0023B9B0(marker, index, lib_text_measure_bounds(text)->width);
            text->set_tint(0x288080);
        }
        else
        {
            text->set_tint(0x808080);
        }
    }

    return 1;
}


FieldClass1543D0::~FieldClass1543D0()
{
}

/** Field choice window with vtable D_1544D0 in main data: a grid of text choices with a marker. Partial. */
class FieldClass1544D0 : public FieldClass15AE70
{
public:
    /** @brief Create the window with nothing selected, no widgets, at the origin. */
    FieldClass1544D0()
    {
        selected = -1;
        origin.x = 0.0f;
        origin.y = 0.0f;
        grid = 0;
        cursor = 0;
        marker = 0;
        selected_width = 0.0f;
    }

    /** @brief Destroy the window. */
    virtual ~FieldClass1544D0();

    /**
     * @brief Set the position the window opens from.
     * @param x Horizontal position.
     * @param y Vertical position.
     */
    void set_origin(float x, float y)
    {
        origin.x = x;
        origin.y = y;
    }

    /** @brief While this is the current window, settle the cursor and follow the grid selection. */
    virtual void func_slot5c();

    /** @brief Move the grid selection in direction zero while the menu accepts input. */
    virtual void func_slot68();

    /** @brief Move the grid selection in direction one while the menu accepts input. */
    virtual void func_slot6c();

    /**
     * @brief Confirm the selected choice unless the system is marked as tampered.
     * @return One.
     */
    virtual u8 func_slotb0();

    /**
     * @brief Hide this window, restore its parent and queue this window for removal.
     * @return Two.
     */
    virtual u8 func_slotb4();

    /**
     * @brief Tint every choice and remember the selected choice's width.
     * @param selected Selected choice index.
     */
    void update_choices(s32 selected);

    /**
     * @brief Create the four resource displays of the choice window.
     * @return One after creating them, or zero when an allocation fails.
     */
    s32 create_resource_displays();

    /**
     * @brief Create the choice panel, its two labels, the marker, the grid and the cursor.
     * @param slot Resource slot for the text.
     * @return One after creating the displays, or zero when an allocation fails.
     */
    virtual s32 func_slotf4(u32 slot);

    FieldObject23CEA0* grid;
    LibSelectionCursor* cursor;
    s16 selected;
    u8 unkb2[2];
    LibPoint2 origin;
    float selected_width;
    FieldObject23BE00* marker;
};

/**
 * @brief Tint every choice and remember the selected choice's width.
 * @param selected Selected choice index.
 */
void FieldClass1544D0::update_choices(s32 selected)
{
    s32 index = 0;

    for (FieldListNode* node = unk2c.head->next; node != 0; node = node->next, index++)
    {
        LibTextWidget* text = static_cast<LibTextWidget*>(node->value);

        if (!D_001B643C->unk10->unk88)
        {
            if (index == 0)
            {
                text->set_tint(0x505050);
            }
            else
            {
                text->set_tint(0x288080);
            }
        }
        else if (index == selected)
        {
            text->set_tint(0x288080);
            selected_width = text->extent.width;
        }
        else
        {
            text->set_tint(0x808080);
        }
    }
}

/** @brief While this is the current window, settle the cursor and follow the grid selection. */
void FieldClass1544D0::func_slot5c()
{
    if (D_001B643C->unk10->unk14->func_00261150() != this)
    {
        return;
    }

    bool moving = cursor->is_moving();

    if (!moving)
    {
        cursor->unkad = 0;
        LibSelectionCursor* current = cursor;
        current->position.x = -128.0f;
        current->position.y = -128.0f;
        current->arrived = 1;
        current->geometry_dirty = 1;
    }

    s32 index = grid->unk114;
    update_choices(index);
    func_0023B9B0(marker, index, selected_width);
}

/** @brief Move the grid selection in direction one while the menu accepts input. */
void FieldClass1544D0::func_slot6c()
{
    if (!D_001B643C->unk10->unk88)
    {
        return;
    }

    if (static_cast<s16>(grid->process_direction(1)) == 1)
    {
        return;
    }
}

/** @brief Move the grid selection in direction zero while the menu accepts input. */
void FieldClass1544D0::func_slot68()
{
    if (!D_001B643C->unk10->unk88)
    {
        return;
    }

    if (static_cast<s16>(grid->process_direction(0)) == 1)
    {
        return;
    }
}

/**
 * @brief Hide this window, restore its parent and queue this window for removal.
 * @return Two.
 */
u8 FieldClass1544D0::func_slotb4()
{
    FieldClass15AE70::func_slot18(0, 0x7F);
    static_cast<FieldClass15AE70*>(func_slot44())->func_slot64();
    FieldClass153E30* windows = D_001B643C->unk10->unk14;
    windows->func_00263C70(func_slot44());
    field_queue_window_removal(reinterpret_cast<FieldWindowRemovalContext*>(D_001B643C->unk10), this);
    return 2;
}

/**
 * @brief Confirm the selected choice unless the system is marked as tampered.
 * @return One.
 */
u8 FieldClass1544D0::func_slotb0()
{
    if (*resident_get_system()->status != RESIDENT_STATUS_TAMPERED)
    {
        selected = grid->unk114;
        D_001B643C->unk10->unk1a = selected + 1;
        set_state(7, selected + 1);
    }

    return 1;
}

/**
 * @brief Create the four resource displays of the choice window.
 * @return One after creating them, or zero when an allocation fails.
 */
s32 FieldClass1544D0::create_resource_displays()
{
    for (s32 i = 0; i < 4; i++)
    {
        ItemCreationOptionResourceDisplay* display = new (0) ItemCreationOptionResourceDisplay;

        if (!display)
        {
            return 0;
        }

        display->unkcc = field_get_aligned_allocation(D_001B643C->buffers, 0);
        display->unkd0 = 0;

        // TODO: The game tests the display a second time here; I don't know why.
        if (!display)
        {
            return 0;
        }

        switch (i)
        {
        case 0:
            display->func_002D6440(16.0f, 16.0f, field_find_resource_record(D_001B643C->buffers, 9));
            break;
        case 1:
            display->func_002D6440(16.0f, 48.0f, field_find_resource_record(D_001B643C->buffers, 9));
            break;
        case 2:
            display->func_002D6440(16.0f, 16.0f, field_find_resource_record(D_001B643C->buffers, 0xB));
            break;
        case 3:
            display->func_002D6440(16.0f, 48.0f, field_find_resource_record(D_001B643C->buffers, 0xA));
            break;
        }

        lib_container_attach_widget(FieldClass15AE70::unk10, display);
    }

    return 1;
}

/**
 * @brief Create the choice panel, its two labels, the marker, the grid and the cursor.
 * @param slot Resource slot for the text.
 * @return One after creating the displays, or zero when an allocation fails.
 */
s32 FieldClass1544D0::func_slotf4(u32 slot)
{
    FieldClass15AE70::func_slot10(slot, 168.0f, 348.0f, 7);
    LibPanel* panel = new (0) LibPanel;
    LibTextWidget* first = new (0) LibTextWidget;
    LibTextWidget* second = new (0) LibTextWidget;
    grid = new (0) FieldObject23CEA0;
    cursor = new (0) FieldObject23CEA0;

    if (!panel || !first || !second || ((grid == 0) | (cursor == 0)))
    {
        return 0;
    }

    lib_panel_init_rectangle(panel, 1, 0.0f, 0.0f, 128.0f, 92.0f, 88.0f);
    func_0026ECC0(&unk14, panel);
    lib_container_attach_widget(FieldClass15AE70::unk10, panel);
    first->init_resource_rectangle(58.0f, 16.0f, 0.0f, 0.0f, slot, 0xBD6, 0);
    second->init_resource_rectangle(58.0f, 48.0f, 0.0f, 0.0f, slot, 0xBD7, 0);

    if (!D_001B643C->unk10->unk88)
    {
        first->set_tint(0x505050);
    }

    first->set_scale(0.9f, 0.9f);
    second->set_scale(0.9f, 0.9f);
    lib_container_attach_widget(FieldClass15AE70::unk10, first);
    lib_container_attach_widget(FieldClass15AE70::unk10, second);
    func_0026EB60(&unk2c, first);
    func_0026EB60(&unk2c, second);
    marker = new (0) FieldObject23BE00;
    selected_width = 43.2f;
    func_0023BB20(marker, reinterpret_cast<FieldObject23CEB0*>(grid), 0x288080, 58.0f, 16.0f, selected_width, 1.0f);
    lib_container_attach_widget(FieldClass15AE70::unk10, marker);
    func_0026E850(&unk8c, marker);
    func_0023CE80(reinterpret_cast<FieldObject23CE80*>(grid), 1, 2);
    func_0023CE60(reinterpret_cast<FieldObject23CE80*>(grid), 0.0f, 32.0f);
    grid->unkF2 = 0;

    if (!D_001B643C->unk10->unk88)
    {
        func_0023CF50(reinterpret_cast<FieldObject23CEB0*>(grid), 1, 184.0f, 364.0f);
        func_0023B9B0(marker, 1, 43.2f);
    }
    else
    {
        func_0023CF50(reinterpret_cast<FieldObject23CEB0*>(grid), 0, 184.0f, 364.0f);
    }

    func_0026E970(&unk74, grid);
    func_0023CEB0(reinterpret_cast<FieldObject23CEB0*>(cursor), -128.0f, -128.0f);
    cursor->unkad = 0;
    func_0026E970(&unk74, cursor);
    return static_cast<u8>(create_resource_displays()) != 0;
}


FieldClass1544D0::~FieldClass1544D0()
{
}

/** Field ticker window with vtable D_1545D0 in main data: a text line that holds, then scrolls left and wraps. Partial. */
class FieldClass1545D0 : public FieldClass15AE70
{
public:
    /** @brief Clear the ticker state. */
    FieldClass1545D0();

    /** @brief Destroy the window. */
    virtual ~FieldClass1545D0();

    /** @brief Hold the text at its start position, then scroll it left and wrap it around. */
    virtual void func_slot5c();

    /**
     * @brief Show a ticker message and restart scrolling.
     * @param text_key Message key; keys outside 3002..3021 are ignored.
     */
    virtual void func_slot60(s32 text_key);

    /**
     * @brief Create the title, the help line, the clipped scrolling text and the list indicator.
     * @param slot Resource slot for the text.
     * @return One after creating the displays, or zero when an allocation fails.
     */
    virtual s32 func_slotf4(u32 slot);

    /**
     * @brief Move the list indicator by one step, clamped to 0..100, and swap the labels at the ends.
     * @param direction Positive to step back, otherwise to step forward.
     */
    void scroll(float direction);

    LibTextWidget* text;
    s32 width;
    u8 unkb0;
    s16 timer;
    u8 scrolling;
    LibListIndicator* indicator;
    LibTextWidget* upper_label;
    LibTextWidget* lower_label;
    float step;
    float position;
    u32 unkcc;
    u8 unkd0;
    float unkd4;
    float start_x;
    float left;
    float span;
};

/**
 * @brief Move the list indicator by one step, clamped to 0..100, and swap the labels at the ends.
 * @param direction Positive to step back, otherwise to step forward.
 */
void FieldClass1545D0::scroll(float direction)
{
    if (direction > 0.0f)
    {
        position -= step;
    }
    else
    {
        position += step;
    }

    if (position < 0.0f)
    {
        position = 0.0f;
    }

    if (position > 100.0f)
    {
        position = 100.0f;
    }

    indicator->set_position(position);

    if (position < 10.0f)
    {
        lib_text_set_resource(upper_label, func_slot54(), 0x7FA, 0);
    }
    else if (position > 40.0f)
    {
        lib_text_set_resource(lower_label, func_slot54(), 0x7FB, 0);
    }
    else
    {
        lib_text_set_resource(upper_label, func_slot54(), 0x7EA, 0);
        lib_text_set_resource(lower_label, func_slot54(), 0x7EB, 0);
    }
}

void FieldClass1545D0::func_slot5c()
{
    LibTextWidget* label = text;
    float x = label->unk18.unk00;
    float y = label->unk18.unk04;
    float w = label->unk18.unk08;
    float h = label->unk18.unk0c;

    if (!scrolling)
    {
        label->set_rect(start_x, y, w, h);
        timer++;

        if (timer > 120.0f)
        {
            timer = 0;
            scrolling = 1;
        }

        return;
    }

    x -= 108.0f * g_frame_seconds;

    if (x < left - width)
    {
        x = 2.0f + (left + span);
    }

    label->set_rect(x, y, w, h);
}

void FieldClass1545D0::func_slot60(s32 text_key)
{
    if (text_key >= 0xBBA && text_key < 0xBCE)
    {
        scrolling = 0;
        timer = 0;
        lib_text_set_resource(text, func_slot54(), text_key, 0);
        width = static_cast<s32>(lib_text_measure_bounds(text)->width) + 6;
    }
}

/**
 * @brief Create the title, the help line, the clipped scrolling text and the list indicator.
 * @param slot Resource slot for the text.
 * @return One after creating the displays, or zero when an allocation fails.
 */
s32 FieldClass1545D0::func_slotf4(u32 slot)
{
    FieldClass15AE70::func_slot10(slot, 16.0f, 16.0f, 19);
    LibTextWidget* title = new (0) LibTextWidget;
    LibTextWidget* help = new (0) LibTextWidget;
    title->init_resource_rectangle(16.0f, 6.0f, 0.0f, 0.0f, slot, 0xBB8, 0);
    lib_container_attach_widget(FieldClass15AE70::unk10, title);
    func_0026EB60(&unk2c, title);
    help->init_resource_rectangle(36.0f, 40.0f, 0.0f, 0.0f, slot, 0xBDE, 0);
    help->set_scale(0.65f, 0.65f);
    lib_container_attach_widget(FieldClass15AE70::unk10, help);
    func_0026EB60(&unk2c, help);
    unkd4 = lib_text_measure_bounds(title)->width;
    left = 18.0f + unkd4;
    float margin = 32.0f;
    span = 640.0f - (16.0f + (left + margin));
    start_x = 24.0f + unkd4;
    text = new (0) LibTextWidget;
    ItemCreationClass1746A0* clip = new (0) ItemCreationClass1746A0;
    ItemCreationClass1746A0* reset = new (0) ItemCreationClass1746A0;

    if (!text || !clip || !reset)
    {
        return 0;
    }

    lib_scissor_init_rectangle(clip, left, 0.0f, span, 56.0f);
    lib_container_attach_widget(FieldClass15AE70::unk10, clip);
    func_0026EC30(&unk20, clip);
    text->init_resource_rectangle(start_x, 6.0f, 0.0f, 0.0f, slot, 0xBBA, 0);
    lib_container_attach_widget(FieldClass15AE70::unk10, text);
    func_0026EB60(&unk2c, text);
    lib_scissor_init_reset(reset, 1);
    lib_container_attach_widget(FieldClass15AE70::unk10, reset);
    func_0026EC30(&unk20, reset);
    func_slot60(0xBBA);
    indicator = new (0) LibListIndicator;
    upper_label = new (0) LibTextWidget;
    lower_label = new (0) LibTextWidget;

    if (!indicator || !upper_label || !lower_label)
    {
        return 0;
    }

    step = 12.5f;
    position = 0.0f;
    float right = left + span;
    upper_label->init_resource_rectangle(right - 12.0f, 44.0f, 0.0f, 0.0f, slot, 0x7FA, 0);
    lower_label->init_resource_rectangle(right - 12.0f, 370.0f, 0.0f, 0.0f, slot, 0x7EB, 0);
    lib_container_attach_widget(FieldClass15AE70::unk10, upper_label);
    lib_container_attach_widget(FieldClass15AE70::unk10, lower_label);
    func_0026EB60(&unk2c, upper_label);
    func_0026EB60(&unk2c, lower_label);
    upper_label->set_scale(1.1f, 1.1f);
    lower_label->set_scale(1.1f, 1.1f);
    unkd0 = 0;
    upper_label->visible = 0;
    lower_label->visible = 0;
    lib_list_indicator_init(indicator, right, 68.0f, 328.0f, 3.0f * step, position);
    lib_container_attach_widget(FieldClass15AE70::unk10, indicator);
    return 1;
}


FieldClass1545D0::~FieldClass1545D0()
{
}

FieldClass1545D0::FieldClass1545D0()
{
    text = 0;
    width = 1;
    unkb0 = 0;
    scrolling = 0;
    timer = 0;
    indicator = 0;
    step = 0;
    position = 0;
    unkcc = 0;
    upper_label = 0;
    lower_label = 0;
    unkd0 = 0;
    unkd4 = 0.0f;
    start_x = 0.0f;
    left = 0.0f;
    span = 0.0f;
}

/** Field status window with vtable D_1546D0 in main data: play time, two protected counters and fol. Partial. */
class FieldClass1546D0 : public FieldClass15AE70
{
public:
    /** @brief Create the status window. */
    FieldClass1546D0()
    {
        blink = 0;
        last_second = 0;
        duration = 0;
    }

    /** @brief Destroy the window and its duration. */
    virtual ~FieldClass1546D0();

    /** @brief Refresh the numbers and blink the clock separators once a second. */
    virtual void func_slot5c();

    /**
     * @brief Create the panel, the labels and resource displays, the play time digits and the two counters.
     * @param slot Resource slot for the text.
     * @return One after creating the displays, or zero when an allocation fails.
     */
    virtual s32 func_slotf4(u32 slot);

    /**
     * @brief Read the protected counter, from the sealed record when the settings flag and difficulty select it.
     * @return The decoded counter, capped at 99999 when read from the sealed record; zero when a checksum fails.
     */
    s32 func_002691A0();

    u8 blink;
    s32 last_second;
    FieldDuration* duration;
};

/**
 * @brief Read the settings' difficulty when the settings block passes its checksum.
 * @param settings System settings.
 * @return The difficulty, or zero when the checksum fails.
 */
static inline u8 checked_difficulty(LibSystemSettings* settings)
{
    if (settings->checksum != lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        return 0;
    }

    return settings->difficulty;
}

/**
 * @brief Decode the settings' protected word at offset 0x30 when the settings block passes its checksum.
 * @param settings System settings.
 * @return The decoded word, or zero when the checksum fails.
 */
static inline s32 checked_unk30(LibSystemSettings* settings)
{
    if (settings->checksum != lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        return 0;
    }

    return settings->unk30 ^ LIB_RECORD_XOR_WORD;
}

/**
 * @brief Read the protected counter, from the sealed record when the settings flag and difficulty select it.
 * @return The decoded counter, capped at 99999 when read from the sealed record; zero when a checksum fails.
 */
s32 FieldClass1546D0::func_002691A0()
{
    LibSystemSettings* settings = reinterpret_cast<LibSystemSettings*>(g_field_context_ref->unk04);
    u8 sealed;

    if ((u8)settings->unk25_bit6 == false || checked_difficulty(settings) == false)
    {
        sealed = 0;
    }
    else
    {
        sealed = 1;
    }

    LibSealedRecord* record = 0;
    LibSystemSettings* system = reinterpret_cast<LibSystemSettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1));

    if (system)
    {
        record = &system->sealed_record;
    }

    if (!record)
    {
        sealed = 0;
    }

    s32 value;

    if (sealed == 1)
    {
        if (record->checksum != lib_compute_checksum(record->key * LIB_RECORD_CHECKSUM_KEY_FACTOR, record, (u8*)&record->checksum - (u8*)record))
        {
            value = 0;
        }
        else
        {
            value = record->unk04 ^ LIB_RECORD_XOR_WORD;
        }

        if (value > 99999)
        {
            value = 99999;
        }
    }
    else
    {
        value = checked_unk30(reinterpret_cast<LibSystemSettings*>(g_field_context_ref->unk04));
    }

    return value;
}


/**
 * @brief Decode the settings' protected word at offset 0x2C when the settings block passes its checksum.
 * @param settings System settings.
 * @return The decoded word, or zero when the checksum fails.
 */
static inline u32 checked_unk2c(LibSystemSettings* settings)
{
    if (settings->checksum != lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        return 0;
    }

    return settings->unk2C ^ LIB_RECORD_XOR_WORD;
}

/**
 * @brief Decode the settings' fol when the settings block passes its checksum.
 * @param settings System settings.
 * @return The decoded fol, or zero when the checksum fails.
 */
static inline u32 checked_fol(LibSystemSettings* settings)
{
    if (settings->checksum != lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        return 0;
    }

    return settings->encoded_fol ^ LIB_RECORD_XOR_WORD;
}

/** @brief Refresh the numbers and blink the clock separators once a second. */
void FieldClass1546D0::func_slot5c()
{
    if (static_cast<FieldClass15AE70*>(D_001B643C->unk10->unk14->func_00261150())->func_slot28() == 1)
    {
        return;
    }

    duration->set_unk00(checked_unk2c(reinterpret_cast<LibSystemSettings*>(g_field_context_ref->unk04)));
    duration->set_seconds(duration->get_play_seconds());
    u32 hours = duration->hour_digit(0);
    LibObject174F20* number = static_cast<LibObject174F20*>(static_cast<FieldListNode*>(func_0026EB20(&unk38, 0))->value);
    number->numeric_value = hours;
    number->needs_redraw = 1;
    u32 minutes_tens = duration->minute_digit(2);
    number = static_cast<LibObject174F20*>(static_cast<FieldListNode*>(func_0026EB20(&unk38, 1))->value);
    number->numeric_value = minutes_tens;
    number->needs_redraw = 1;
    u32 minutes_units = duration->minute_digit(1);
    number = static_cast<LibObject174F20*>(static_cast<FieldListNode*>(func_0026EB20(&unk38, 2))->value);
    number->numeric_value = minutes_units;
    number->needs_redraw = 1;
    u32 seconds_tens = duration->second_digit(2);
    number = static_cast<LibObject174F20*>(static_cast<FieldListNode*>(func_0026EB20(&unk38, 3))->value);
    number->numeric_value = seconds_tens;
    number->needs_redraw = 1;
    u32 seconds_units = duration->second_digit(1);
    number = static_cast<LibObject174F20*>(static_cast<FieldListNode*>(func_0026EB20(&unk38, 4))->value);
    number->numeric_value = seconds_units;
    number->needs_redraw = 1;
    u32 fol = checked_fol(reinterpret_cast<LibSystemSettings*>(g_field_context_ref->unk04));
    number = static_cast<LibObject174F20*>(static_cast<FieldListNode*>(func_0026EB20(&unk38, 5))->value);
    number->numeric_value = fol;
    number->needs_redraw = 1;
    u32 counter = func_002691A0();
    number = static_cast<LibObject174F20*>(static_cast<FieldListNode*>(func_0026EB20(&unk38, 6))->value);
    number->numeric_value = counter;
    number->needs_redraw = 1;
    s32 second = duration->second_digit(0);

    if (second != last_second)
    {
        FieldListNode* node = static_cast<FieldListNode*>(func_0026EBF0(&unk2c, 3));
        static_cast<LibWidget*>(node->value)->visible = 1;
        node = static_cast<FieldListNode*>(func_0026EBF0(&unk2c, 4));
        static_cast<LibWidget*>(node->value)->visible = 1;
        blink = 0;
    }
    else if (blink < 30)
    {
        FieldListNode* node = static_cast<FieldListNode*>(func_0026EBF0(&unk2c, 3));
        static_cast<LibWidget*>(node->value)->visible = 1;
        node = static_cast<FieldListNode*>(func_0026EBF0(&unk2c, 4));
        static_cast<LibWidget*>(node->value)->visible = 1;
    }
    else
    {
        FieldListNode* node = static_cast<FieldListNode*>(func_0026EBF0(&unk2c, 3));
        static_cast<LibWidget*>(node->value)->visible = 0;
        node = static_cast<FieldListNode*>(func_0026EBF0(&unk2c, 4));
        static_cast<LibWidget*>(node->value)->visible = 0;

        if (blink >= 60)
        {
            blink = 0;
        }
    }

    last_second = second;
    blink++;
}

/**
 * @brief Create the panel, the labels and resource displays, the play time digits and the two counters.
 * @param slot Resource slot for the text.
 * @return One after creating the displays, or zero when an allocation fails.
 */
s32 FieldClass1546D0::func_slotf4(u32 slot)
{
    FieldClass15AE70::func_slot10(slot, 16.0f, 416.0f, 8);
    LibPanel* panel = new (0) LibPanel;
    duration = new (0) FieldDuration;

    if (!panel || !duration)
    {
        return 0;
    }

    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 608.0f, 48.0f, 88.0f);
    lib_container_attach_widget(FieldClass15AE70::unk10, panel);

    for (s32 i = 0; i < 3; i++)
    {
        LibTextWidget* label = new (0) LibTextWidget;

        if (!label)
        {
            return 0;
        }

        float x = 200.0f * i;
        label->init_resource_rectangle(16.0f + x, 12.0f, 0.0f, 0.0f, slot, i + 0xBD2, 0);
        label->set_tint(0x806080);
        lib_container_attach_widget(FieldClass15AE70::unk10, label);
        func_0026EB60(&unk2c, label);
        label->set_scale(0.95f, 0.95f);
        label->visible = 0;
        ItemCreationOptionResourceDisplay* display = new (0) ItemCreationOptionResourceDisplay;

        if (!display)
        {
            return 0;
        }

        display->unkcc = field_get_aligned_allocation(D_001B643C->buffers, 0);
        display->unkd0 = 0;

        switch (i)
        {
        case 0:
            display->func_002D6440(12.0f + x, 12.0f, field_find_resource_record(D_001B643C->buffers, 0x1A));
            break;
        case 1:
            display->func_002D6440(12.0f + x, 12.0f, field_find_resource_record(D_001B643C->buffers, 0x19));
            break;
        case 2:
            display->func_002D6440(12.0f + x, 12.0f, field_find_resource_record(D_001B643C->buffers, 0x18));
            break;
        }

        lib_container_attach_widget(FieldClass15AE70::unk10, display);
    }

    for (s32 i = 0; i < 2; i++)
    {
        LibTextWidget* separator = new (0) LibTextWidget;

        if (!separator)
        {
            return 0;
        }

        if (i == 0)
        {
            separator->init_resource_rectangle(99.0f, 10.0f, 0.0f, 0.0f, slot, 0x7E4, 0);
        }
        else
        {
            separator->init_resource_rectangle(141.0f, 10.0f, 0.0f, 0.0f, slot, 0x7E4, 0);
        }

        lib_container_attach_widget(FieldClass15AE70::unk10, separator);
        func_0026EB60(&unk2c, separator);
        separator->set_scale(0.95f, 0.95f);
    }

    duration->set_unk00(checked_unk2c(reinterpret_cast<LibSystemSettings*>(g_field_context_ref->unk04)));
    duration->set_seconds(duration->get_play_seconds());

    for (s32 i = 0; i < 5; i++)
    {
        LibObject174F20* digit = new (0) LibObject174F20;

        if (!digit)
        {
            return 0;
        }

        switch (i)
        {
        case 0:
            lib_numeric_widget_init_rectangle(digit, duration->hour_digit(0), 0, 0, 50.0f, 12.0f, 42.0f, 24.0f);
            break;
        case 1:
            lib_numeric_widget_init_rectangle(digit, duration->minute_digit(2), 0, 0, 106.0f, 12.0f, 14.0f, 24.0f);
            break;
        case 2:
            lib_numeric_widget_init_rectangle(digit, duration->minute_digit(1), 0, 0, 120.0f, 12.0f, 14.0f, 24.0f);
            break;
        case 3:
            lib_numeric_widget_init_rectangle(digit, duration->second_digit(2), 0, 0, 148.0f, 12.0f, 14.0f, 24.0f);
            break;
        case 4:
            lib_numeric_widget_init_rectangle(digit, duration->second_digit(1), 0, 0, 162.0f, 12.0f, 14.0f, 24.0f);
            break;
        }

        lib_container_attach_widget(FieldClass15AE70::unk10, digit);
        func_0026EA90(&unk38, digit);
        digit->set_scale(0.95f, 0.95f);
    }

    LibObject174F20* fol = new (0) LibObject174F20;

    if (!fol)
    {
        return 0;
    }

    lib_numeric_widget_init_rectangle(fol, checked_fol(reinterpret_cast<LibSystemSettings*>(g_field_context_ref->unk04)), slot, 0, 250.0f, 12.0f, 126.0f, 24.0f);
    lib_container_attach_widget(FieldClass15AE70::unk10, fol);
    func_0026EA90(&unk38, fol);
    fol->set_scale(0.95f, 0.95f);
    LibObject174F20* counter = new (0) LibObject174F20;

    if (!counter)
    {
        return 0;
    }

    lib_numeric_widget_init_rectangle(counter, func_002691A0(), slot, 0, 450.0f, 12.0f, 126.0f, 24.0f);
    lib_container_attach_widget(FieldClass15AE70::unk10, counter);
    func_0026EA90(&unk38, counter);
    counter->set_scale(0.95f, 0.95f);
    return 1;
}

FieldClass1546D0::~FieldClass1546D0()
{
    if (duration)
    {
        delete duration;
        duration = 0;
    }
}

u8 FieldClass1547D0::func_slotb4()
{
    if (stepping)
    {
        return 0;
    }

    selected = stepper->value;
    selected_index = stepper->index;
    static_cast<FieldClass15AE70*>(func_slot44())->func_slot64();
    func_slot18(0, 4);
    FieldClass153E30* windows = D_001B643C->unk10->unk14;
    windows->func_00263C70(func_slot44());
    static_cast<FieldClass15AE70*>(func_slot44())->func_slot58()->set_codes_and_z(9, 0, 0.0f, 0, 0);
    static_cast<FieldClass15AE70*>(static_cast<FieldClass15AE70*>(func_slot44())->func_slot44())->func_slot58()->set_codes_and_z(9, 0, 0.0f, 0, 0);
    return 2;
}

u8 FieldClass1547D0::func_slotb0()
{
    if (stepping)
    {
        return 0;
    }

    selected = stepper->value;

    if (!static_cast<u8>(character_ids[selected]))
    {
        return 3;
    }

    D_001B643C->unk10->unk62 = selected;

    switch (mode)
    {
    case 3:
        set_state(2, 0x80);
        break;
    case 4:
        set_state(3, 0x80);
        break;
    case 0:
        set_state(4, mode_flags);
        break;
    }

    return 1;
}

void FieldClass1547D0::func_slot6c()
{
    if (stepping)
    {
        return;
    }

    if (stepper->value == 7)
    {
        return;
    }

    s16 result = stepper->process_direction(1);

    if (result == 1)
    {
        return;
    }

    // TODO: guessed shape; the empty branch keeps the repeated compare against 1 the original has.
    if (result == 1)
    {
    }
    else if (result == 3)
    {
        stepping = 1;
        velocity = -step;
        position++;
    }
}

void FieldClass1547D0::func_slot68()
{
    if (stepping)
    {
        return;
    }

    if (!stepper->value)
    {
        return;
    }

    s16 result = stepper->process_direction(0);

    if (result == 1)
    {
        return;
    }

    // TODO: guessed shape; the empty branch keeps the repeated compare against 1 the original has.
    if (result == 1)
    {
    }
    else if (result == 2)
    {
        stepping = 1;
        velocity = step;
        position--;
    }
}


/**
 * @brief Set a clip widget's rectangle and mark it for redrawing.
 * @param clip Clip widget.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param width Clip width.
 * @param height Clip height.
 */
static inline void set_clip_rect(ItemCreationClass1746A0* clip, float x, float y, float width, float height)
{
    clip->unk18.unk00 = x;
    clip->unk18.unk04 = y;
    clip->unk18.unk08 = width;
    clip->unk18.unk0c = height;
    clip->unk50 = 0;
    clip->needs_redraw = 1;
}

/**
 * @brief Set a clip widget's rectangle to three rows of the given step and mark it for redrawing.
 * @param clip Clip widget.
 * @param y Vertical position.
 * @param width Clip width.
 * @param step Row step.
 */
static inline void set_clip_rows(ItemCreationClass1746A0* clip, float y, float width, float step)
{
    clip->unk18.unk00 = 0.0f;
    clip->unk18.unk04 = y;
    clip->unk18.unk08 = width;
    clip->unk18.unk0c = 3.0f * step;
    clip->unk50 = 0;
    clip->needs_redraw = 1;
}

/** @brief Pulse the character markers, show the ticker labels while focused, and run the list step. */
void FieldClass1547D0::func_slot5c()
{
    for (s32 i = 0; i < 24; i++)
    {
        ItemCreationOptionResourceDisplay* marker = unk114[i];

        if (marker)
        {
            float brightness = unk174;
            marker->unk50.unk44 = brightness;
            marker->unk50.unk48 = brightness;
            marker->unk50.unk4c = brightness;
            marker->needs_redraw = 1;

            if (unk178)
            {
                unk174 += 0.2f;

                if (unk174 > 128.0f)
                {
                    unk178 = 0;
                }
            }
            else
            {
                unk174 -= 0.2f;

                if (unk174 < 64.0f)
                {
                    unk178 = 1;
                }
            }
        }
    }

    FieldClass1545D0* ticker = unkf4;

    if (ticker->unkd0 == 1)
    {
        ticker->unkd0 = 0;
        ticker->upper_label->visible = 0;
        ticker->lower_label->visible = 0;
    }

    if (D_001B643C->unk10->unk14->func_00261150() != this)
    {
        return;
    }

    ticker = unkf4;

    if (!ticker->unkd0)
    {
        ticker->unkd0 = 1;
        ticker->upper_label->visible = 0;
        ticker->lower_label->visible = 0;
    }

    func_slot18(1, 4);

    if (!stepping)
    {
        return;
    }

    if (!stepping)
    {
        return;
    }

    LibCallbackTransform& transform = *FieldClass15AE70::unk10;
    float distance = 16.0f;
    float x = transform.translation.x;
    float y = transform.translation.y;

    if (velocity > 0.0f)
    {
        y += distance;
    }
    else
    {
        y -= distance;
    }

    transform.set_position(x, y);

    if (velocity < 0.0f)
    {
        distance *= -1.0f;
    }

    unkee++;

    distance = distance >= 0.0f ? distance : -distance;
    float speed = velocity >= 0.0f ? velocity : -velocity;

    if (unkee >= static_cast<u16>(speed / distance))
    {
        unkf4->scroll(velocity);
        stepping = 0;
        velocity = 0.0f;
        unkee = 0;
        set_clip_rows(unkf0, step * position, unkdc, step);
    }
    else
    {
        set_clip_rect(unkf0, 0.0f, 78.0f - y, unkdc, 3.0f * step);
    }
}

/**
 * @brief Set both drawing scales of a resource display to one value and mark it for redraw.
 * @param display Resource display.
 * @param scale Horizontal and vertical scale.
 */
static inline void set_display_scale(ItemCreationOptionResourceDisplay* display, float scale)
{
    display->unk50.unk34 = scale;
    display->unk50.unk30 = scale;
    display->needs_redraw = 1;
}

/**
 * @brief Set a resource display's horizontal and vertical drawing scales and mark it for redraw.
 * @param display Resource display.
 * @param x Horizontal scale.
 * @param y Vertical scale.
 */
static inline void set_display_scale(ItemCreationOptionResourceDisplay* display, float x, float y)
{
    display->unk50.unk30 = x;
    display->unk50.unk34 = y;
    display->needs_redraw = 1;
}

/**
 * @brief Set a resource display's drawing origin and mark it for redraw.
 * @param display Resource display.
 * @param x Horizontal origin.
 * @param y Vertical origin.
 */
static inline void set_display_origin(ItemCreationOptionResourceDisplay* display, float x, float y)
{
    display->unk50.unk20 = x;
    display->unk50.unk24 = y;
    display->needs_redraw = 1;
}

/**
 * @brief Read a record's flags when the flags and experience pass their checksum.
 * @param record Character record.
 * @return Flags, or five for a failed checksum.
 */
static inline s32 character_flags(const LibCharacterRecord* record)
{
    if (record->flags_experience_checksum != flags_experience_checksum(record))
    {
        return 5;
    }

    return record->encoded_flags ^ 0x7DE3F7E3;
}

/**
 * @brief Create the row stepper and place it at the middle of the first row.
 * @param window Window that owns the stepper.
 * @return True unless the allocation failed.
 */
static inline bool create_stepper(FieldClass1547D0* window)
{
    float y = 78.0f + window->step / 2.0f;
    window->stepper = new (0) FieldClass1531D0;

    if (!window->stepper)
    {
        return false;
    }

    func_0023CE80(reinterpret_cast<FieldObject23CE80*>(window->stepper), 1, 3);
    func_0023CE60(reinterpret_cast<FieldObject23CE80*>(window->stepper), 0.0f, window->step);
    window->stepper->unkF2 = 0;
    window->stepper->unk119 = 0;
    func_0023BE70(window->stepper, 0, 8, 204.0f, y);
    window->stepper->step = 1;
    func_0026E8E0(&window->unk80, window->stepper);
    return true;
}

// TODO: Only matches at optimization level 4; I don't know what the rest of the file does differently.
#pragma push
#pragma optimization_level 4
/**
 * @brief Create a panel for every party slot: the portrait, name, labels, level, experience, HP, MP, gauge and status
 * icons, or the empty text, then the row stepper.
 * @param slot Resource slot for the text.
 * @return One after creating the displays, or zero when an allocation fails.
 */
s32 FieldClass1547D0::func_slotf4(u32 slot)
{
    if (load_characters() == 0)
    {
        return 0;
    }

    unkdc = 436.0f;
    step = 112.0f;
    FieldClass15AE70::func_slot10(slot, 172.0f, 78.0f, 10);
    unkf0 = new (0) ItemCreationClass1746A0;
    ItemCreationClass1746A0* reset = new (0) ItemCreationClass1746A0;

    if (!unkf0 || !reset)
    {
        return 0;
    }

    lib_scissor_init_rectangle(unkf0, 0.0f, 0.0f, unkdc, 3.0f * step);
    lib_container_attach_widget(FieldClass15AE70::unk10, unkf0);

    for (s32 row = 0; row < 8; row++)
    {
        LibPanel* panel = new (0) LibPanel;

        if (!panel)
        {
            return 0;
        }

        lib_panel_init_rectangle(panel, 0, 0.0f, step * row, unkdc, step, 88.0f);
        lib_container_attach_widget(FieldClass15AE70::unk10, panel);
        func_0026ECC0(&unk14, panel);
        s32 id = lib_character_id(&records[row]);

        if (records[row].stat_limit_type == 0 && id != 0)
        {
            ItemCreationOptionResourceDisplay* portrait = new (0) ItemCreationOptionResourceDisplay;
            void* allocation;

            if (character_flags(&records[row]) & 5)
            {
                allocation = field_get_aligned_allocation(D_001B643C->buffers, (u8)(id + 0x30));
            }
            else
            {
                allocation = field_get_aligned_allocation(D_001B643C->buffers, (u8)id);
            }

            FieldResourceRecord* record = field_find_resource_record(D_001B643C->buffers, 4);
            portrait->unkcc = allocation;
            portrait->unkd0 = id;
            portrait->func_002D6440(18.0f, 16.0f + step * row, record);
            lib_container_attach_widget(FieldClass15AE70::unk10, portrait);
            LibStringLabel* name = new (0) LibStringLabel;
            name->init_text_rectangle(94.0f, 18.0f + step * row, 192.0f * 0.85f, 24.0f * 0.85f, record_inputs[row].character_name, 0);
            name->set_horizontal_align(0);
            name->set_vertical_align(1);
            name->set_scale(0.85f, 0.85f);
            lib_container_attach_widget(FieldClass15AE70::unk10, name);
            func_0026EA00(&unk44, name);

            if (character_flags(&records[row]) & 5)
            {
                name->set_tint(0x505080);
            }

            for (s32 i = 0; i < 6; i++)
            {
                LibTextWidget* label = new (0) LibTextWidget;

                if (!label)
                {
                    return 0;
                }

                label->set_scale(0.95f, 0.95f);

                switch (i)
                {
                case 0:
                    label->init_resource_rectangle(94.0f, 50.0f + step * row, 0.0f, 0.0f, slot, 0xBD0, 0);
                    break;
                case 1:
                    label->init_resource_rectangle(94.0f, 78.0f + step * row, 0.0f, 0.0f, slot, 0xBD1, 0);
                    break;
                case 2:
                    label->init_resource_rectangle(264.0f, 50.0f + step * row, 0.0f, 0.0f, slot, 0xBCE, 0);
                    break;
                case 3:
                    label->init_resource_rectangle(264.0f, 78.0f + step * row, 0.0f, 0.0f, slot, 0xBCF, 0);
                    break;
                case 4:
                    label->init_resource_rectangle(358.0f, 50.0f + step * row, 0.0f, 0.0f, slot, 0x7E7, 0);
                    break;
                case 5:
                    label->init_resource_rectangle(358.0f, 78.0f + step * row, 0.0f, 0.0f, slot, 0x7E7, 0);
                    break;
                }

                label->set_tint(0x806080);
                lib_container_attach_widget(FieldClass15AE70::unk10, label);
                func_0026EB60(&unk2c, label);
            }

            lib_character_recalculate_stats(&records[row], &record_inputs[row], 0, -1);
            s32 level = lib_character_level(&records[row]);
            LibObject174F20* level_number = new (0) LibObject174F20;
            LibObject174F20* hp_number = new (0) LibObject174F20;
            LibObject174F20* max_hp_number = new (0) LibObject174F20;
            LibObject174F20* mp_number = new (0) LibObject174F20;
            LibObject174F20* max_mp_number = new (0) LibObject174F20;
            LibObject174F20* next_number = 0;
            LibTextWidget* next_text = 0;

            if (level == 255)
            {
                next_text = new (0) LibTextWidget;
            }
            else
            {
                next_number = new (0) LibObject174F20;
            }

            if (!name || !level_number || !hp_number || !max_hp_number || !mp_number || !max_mp_number || (!next_number && !next_text))
            {
                return 0;
            }

            level_number->set_scale(0.95f, 0.95f);
            hp_number->set_scale(0.95f, 0.95f);
            max_hp_number->set_scale(0.95f, 0.95f);
            mp_number->set_scale(0.95f, 0.95f);
            max_mp_number->set_scale(0.95f, 0.95f);

            if (next_number)
            {
                next_number->set_scale(0.95f, 0.95f);
            }

            if (next_text)
            {
                next_text->set_scale(0.95f, 0.95f);
            }

            lib_numeric_widget_init_rectangle(level_number, level, 0, 0, 150.0f, 50.0f + step * row, 108.0f, 22.8f);
            lib_container_attach_widget(FieldClass15AE70::unk10, level_number);
            s32 total = 0;
            LibExperienceTable* table = new (0) LibExperienceTable;
            s32 needed = func_004028C0(table, level + 1, &records[row], &total);

            if (level < 255)
            {
                lib_numeric_widget_init_rectangle(next_number, needed, 0, 0, 150.0f, 78.0f + step * row, 108.0f, 22.8f);
                lib_container_attach_widget(FieldClass15AE70::unk10, next_number);
            }
            else
            {
                next_text->init_resource_rectangle(150.0f, 78.0f + step * row, 108.0f, 22.8f, slot, 0xBE6, 0);
                next_text->set_tint(0x508050);
                lib_container_attach_widget(FieldClass15AE70::unk10, next_text);
            }

            if (table)
            {
                delete table;
            }

            s32 hp = character_hp(&records[row]);
            lib_numeric_widget_init_rectangle(hp_number, hp, 0, 0, 296.0f, 50.0f + step * row, 60.0f, 22.8f);
            lib_container_attach_widget(FieldClass15AE70::unk10, hp_number);

            if (hp == 0)
            {
                hp_number->set_tint(0x505080);
            }

            s32 max_hp = character_max_hp(&records[row]);
            lib_numeric_widget_init_rectangle(max_hp_number, max_hp, 0, 0, 368.0f, 50.0f + step * row, 60.0f, 22.8f);
            lib_container_attach_widget(FieldClass15AE70::unk10, max_hp_number);
            s32 mp = character_mp(&records[row]);
            lib_numeric_widget_init_rectangle(mp_number, mp, 0, 0, 296.0f, 78.0f + step * row, 60.0f, 22.8f);
            lib_container_attach_widget(FieldClass15AE70::unk10, mp_number);

            if (mp == 0)
            {
                mp_number->set_tint(0x505080);
            }

            s32 max_mp = character_max_mp(&records[row]);
            lib_numeric_widget_init_rectangle(max_mp_number, max_mp, 0, 0, 368.0f, 78.0f + step * row, 60.0f, 22.8f);
            lib_container_attach_widget(FieldClass15AE70::unk10, max_mp_number);
            level_number->set_horizontal_align(2);
            hp_number->set_horizontal_align(2);
            max_hp_number->set_horizontal_align(2);
            mp_number->set_horizontal_align(2);
            max_mp_number->set_horizontal_align(2);

            if (next_number)
            {
                next_number->set_horizontal_align(2);
            }

            if (next_text)
            {
                next_text->set_horizontal_align(2);
            }

            FieldClass159AB0* gauge = new (0) FieldClass159AB0;
            gauge->func_002BDF70(id, 0.0f, 0.0f);
            gauge->func_002BD190(1, 0, 0, 0.0f, 0.0f, 0.0f);
            gauge->func_002BDF60(298.0f, 16.0f + (50.0f + step * row));
            gauge->row_spacing = 28.0f;
            gauge->func_002BC370(0x80);
            gauge->FieldClass159A70::unk04 = FieldClass15AE70::unk10;
            gauge->set_scissor(172, 78, (s32)unkdc, (s32)(3.0f * step));
            lib_queue_display_object(g_field_runtime, gauge);
            func_0026E4E0(&objects, gauge);
            void* icons = field_get_aligned_allocation(D_001B643C->buffers, 0);
            s32 count = 0;

            for (s32 i = 0; i < 3; i++)
            {
                ItemCreationOptionResourceDisplay* icon = new (0) ItemCreationOptionResourceDisplay;
                icon->unkcc = icons;
                icon->unkd0 = 0;

                switch (i)
                {
                case 0:
                    if (character_flags(&records[row]) & 2)
                    {
                        record = field_find_resource_record(D_001B643C->buffers, 0x28);
                        set_display_scale(icon, 0.9f);
                        icon->func_002D6440(332.0f + 32.0f * i, 16.0f + step * row, record);
                        unk114[count++] = icon;
                    }

                    break;
                case 1:
                    if (character_flags(&records[row]) & 8)
                    {
                        record = field_find_resource_record(D_001B643C->buffers, 0x27);
                        set_display_scale(icon, 0.9f);
                        icon->func_002D6440(332.0f + 32.0f * i, 16.0f + step * row, record);
                        unk114[count++] = icon;
                    }

                    break;
                case 2:
                    if (character_flags(&records[row]) & 4)
                    {
                        record = field_find_resource_record(D_001B643C->buffers, 0x26);
                        set_display_scale(icon, 0.9f);
                        icon->func_002D6440(332.0f + 32.0f * i, 16.0f + step * row, record);
                        unk114[count++] = icon;
                    }

                    break;
                case 3:
                    if (character_flags(&records[row]) & 5)
                    {
                        record = field_find_resource_record(D_001B643C->buffers, 0x29);
                        icon->func_002D6440(94.0f, 16.0f + step * row, record);
                        set_display_scale(icon, 2.0f);
                        icon->draw_alpha = 96.0f;
                        icon->needs_redraw = 1;
                    }

                    break;
                }

                lib_container_attach_widget(FieldClass15AE70::unk10, icon);
            }
        }
        else
        {
            LibTextWidget* empty = new (0) LibTextWidget;

            if (!empty)
            {
                return 0;
            }

            empty->init_resource_rectangle(0.0f, step * row, unkdc, step, slot, 0xBDB, 0);
            empty->set_horizontal_align(1);
            empty->set_vertical_align(1);
            lib_container_attach_widget(FieldClass15AE70::unk10, empty);
            func_0026EB60(&unk2c, empty);
        }
    }

    if (create_stepper(this) == false)
    {
        return 0;
    }

    func_slot18(0, 4);
    lib_scissor_init_reset(reset, 1);
    lib_container_attach_widget(FieldClass15AE70::unk10, reset);
    func_0026EC30(&unk20, reset);
    return 1;
}
#pragma pop

/**
 * @brief Find the character records and collect the ids of the filled party slots.
 * @return One when both resident record blocks exist; otherwise zero.
 */
u8 FieldClass1547D0::load_characters()
{
    ResidentEntryTable* table = resident_get_entry_table(resident_get_system());
    records = reinterpret_cast<LibCharacterRecord*>(resident_find_entry(table, 2));
    record_inputs = reinterpret_cast<LibCharacterEquipment*>(resident_find_entry(table, 3));

    if (!records || !record_inputs)
    {
        return 0;
    }

    for (s32 i = 0; i < 8; i++)
    {
        s32 id = records[i].character_id;

        if (id != 0)
        {
            character_ids[i] = id;
            character_count++;
        }
    }

    return 1;
}

void FieldClass1547D0::func_slot0c()
{
    FieldListObject* item = 0;

    while (func_0026E5F0(&objects, &item))
    {
        item->func_001DD7B0();
    }

    func_0026E570(&objects);
    FieldClass15AE70::func_slot0c();
}

FieldClass1547D0::~FieldClass1547D0() {}

FieldClass1547D0::FieldClass1547D0()
{
    character_count = 0;
    records = 0;
    record_inputs = 0;
    memset_guess(character_ids, 0, sizeof(character_ids));
    stepper = 0;
    step = 0.0f;
    unkdc = 0;
    selected = 0;
    selected_index = 0;
    mode = -1;
    mode_flags = -1;
    stepping = 0;
    velocity = 0.0f;
    unkee = 0;
    unkf0 = 0;
    unkf4 = 0;
    position = 0;
    memset_guess(unk10a, 0, sizeof(unk10a));
    unk108 = 0;

    for (s32 i = 0; i < 24; i++)
    {
        unk114[i] = 0;
    }

    unk174 = 128.0f;
    unk178 = 0;
}

/** @brief Snap the attached marker to full brightness and mark it active. */
void FieldClass1548D0::func_slot64()
{
    FieldWindowMarker* inner = marker;

    if (inner != 0)
    {
        inner->value = 128.0f;
        inner->active = 1;
    }
}

extern "C" void func_420D20(FieldObject23B950* object, u32 color);

/**
 * @brief Highlight the selected row and dim the others, skipping row 8 in modes 2 and 3.
 * @param selected Selected row index.
 */
void FieldClass1548D0::highlight_row(s32 selected)
{
    s32 index = 0;
    FieldListNode* node = unk2c.head->next;

    if (row_marker)
    {
        func_420D20(row_marker, 0x288080);
    }

    for (; node; node = node->next, index++)
    {
        LibDrawWidget* row = static_cast<LibDrawWidget*>(node->value);

        if (index == selected)
        {
            if ((index == 8 && unkc6 == 2) || (index == 8 && unkc6 == 3))
            {
                if (row_marker)
                {
                    func_0023B7E0(row_marker, reinterpret_cast<FieldTarget23B850*>(row));
                    func_420D20(row_marker, 0x505050);
                }
            }
            else
            {
                if (row_marker)
                {
                    func_0023B7E0(row_marker, reinterpret_cast<FieldTarget23B850*>(row));
                }

                row->tint = 0x288080;
                row->needs_redraw = 1;
            }
        }
        else if ((index != 8 || unkc6 != 2) && (index != 8 || unkc6 != 3))
        {
            row->tint = 0x808080;
            row->needs_redraw = 1;
        }
    }
}

/**
 * @brief Set state 0xFF with flag 0x80.
 * @return Always 2.
 */
u8 FieldClass1548D0::func_slotb4()
{
    set_state(0xFF, 0x80);
    return 2;
}

/**
 * @brief Set the marker's brightness and mark it active.
 * @param marker Marker to update.
 * @param value Brightness.
 */
static inline void set_marker_brightness(FieldWindowMarker* marker, float value)
{
    marker->value = value;
    marker->active = 1;
}

/**
 * @brief Put the selection cursor at a position without moving there, and mark it for redraw.
 * @param grid Selection cursor.
 * @param x Horizontal position.
 * @param y Vertical position.
 */
static inline void snap_cursor(LibSelectionCursor* grid, float x, float y)
{
    grid->position.x = x;
    grid->position.y = y;
    grid->arrived = 1;
    grid->geometry_dirty = 1;
}

/**
 * @brief Confirm the selected row: open the party window in the row's mode, the category list, or the system window.
 * @return Zero while the marker isn't ready, three for an unavailable row, otherwise one.
 */
u8 FieldClass1548D0::func_slotb0()
{
    // TODO: guessed shape; only a bool local gives the game's materialised sltu/xori test.
    bool not_ready = !marker->ready;

    if (not_ready == true)
    {
        return 0;
    }

    u8 selection = func_0023B3A0(reinterpret_cast<FieldState23B3A0*>(marker));

    switch (selection)
    {
    case 0:
    case 1:
    case 3:
    case 4:
    {
        FieldClass1547D0* party = static_cast<FieldClass1547D0*>(static_cast<FieldClass15AE70*>(func_slot44())->func_slot44());

        if (selection == 0 || selection == 1)
        {
            party->mode = 0;
            party->mode_flags = selection + 1;
        }
        else
        {
            party->mode = selection;
        }

        set_marker_brightness(marker, 64.0f);
        const LibPoint2& point = marker->position;
        FieldObject23CEA0* grid = static_cast<FieldObject23CEA0*>(D_001B643C->unk10->unk14->unk2c);
        snap_cursor(grid, point.x, point.y);
        snap_cursor(grid, 204.0f, 64.0f + (78.0f + 128.0f * party->selected_index));
        D_001B643C->unk10->unk14->unk29 = 1;
        FieldClass15AE70::unk10->set_codes_and_z(0xB, 0, 0.0f, 0, 0);
        static_cast<FieldClass15AE70*>(func_slot44())->func_slot58()->set_codes_and_z(0xB, 0, 0.0f, 0, 0);
        D_001B643C->unk10->unk14->func_00263C70(party);
        D_001B643C->unk10->unk2a = selection;
        break;
    }
    case 8:
        if (unkc6 == 0)
        {
            return 3;
        }

        if (unkc6 == 3)
        {
            return 3;
        }

        if (unkc6 == 2)
        {
            if (controller)
            {
                unkd0 = controller->unk1f4;

                if (unkd0)
                {
                    set_marker_brightness(marker, 64.0f);
                    D_001B643C->unk10->unk14->func_00263C70(unkd0);
                    unkd0->func_slot18(1, 0x7F);
                    resident_sound_play(g_sound, 8, 0, 0, 0x7F, 0x40, 0);
                }

                return 0;
            }
        }
        else
        {
            D_001B643C->unk10->unk60 = 0;
            set_state(0xFF, 0x80);
            FieldClass15B830* loader = new FieldClass15B830;

            if (loader)
            {
                g_update_list->append_node(loader, -1);
            }
        }

        break;
    case 7:
        if (controller)
        {
            category_window = controller->unk48;

            if (category_window)
            {
                set_marker_brightness(marker, 64.0f);
                FieldClass1542D0* window = category_window;
                window->func_slot20(1);
                highlight_category(window, func_0023B3A0(window->selector));
                D_001B643C->unk10->unk14->func_00263C70(category_window);
            }
        }

        break;
    default:
        func_slot24(1);
        break;
    }

    return 1;
}

/**
 * @brief Snap a cursor to a position, then onto its grid's position, and show it.
 * @param cursor Selection cursor.
 * @param grid Grid the cursor belongs to.
 * @param from Starting position.
 */
static inline void open_cursor(LibSelectionCursor* cursor, FieldObject23CEA0* grid, const LibPoint2& from)
{
    snap_cursor(cursor, from.x, from.y);
    snap_cursor(cursor, grid->position.x, grid->position.y);
    cursor->unkad = 1;
}

/**
 * @brief Open a choice window at a position under its owner and move its cursor onto the grid.
 * @param owner Window that opens it.
 * @param window Choice window.
 * @param point Position it opens from.
 */
template <class T>
static inline void open_choice_window(FieldClass1548D0* owner, T* window, const LibPoint2& point)
{
    window->set_origin(point.x, point.y);
    window->func_slotf4(owner->func_slot54());
    window->func_slot40(owner);
    D_001B643C->unk10->unk14->add_child(window);
    D_001B643C->unk10->unk14->func_00263C70(window);
    open_cursor(window->cursor, window->grid, point);
    owner->func_slot24(0);
}

/**
 * @brief Open a newly allocated choice window, unless the allocation failed.
 * @param owner Window that opens it.
 * @param window Choice window, or null.
 * @param point Position it opens from.
 */
template <class T>
static inline void open_new_choice_window(FieldClass1548D0* owner, T* window, const LibPoint2& point)
{
    if (window == 0)
    {
        return;
    }

    window->set_origin(point.x, point.y);
    window->func_slotf4(owner->func_slot54());
    window->func_slot40(owner);
    D_001B643C->unk10->unk14->add_child(window);
    D_001B643C->unk10->unk14->func_00263C70(window);
    open_cursor(window->cursor, window->grid, point);
    owner->func_slot24(0);
}

/**
 * @brief Light the owner's marker and get its position.
 * @param owner Window whose marker to light.
 * @return The marker's position.
 */
static inline const LibPoint2& light_marker(FieldClass1548D0* owner)
{
    set_marker_brightness(owner->marker, 64.0f);
    return owner->marker->position;
}

/** @brief While this is the focused window, follow the marker's row and open the row's choice window once it's confirmed. */
void FieldClass1548D0::func_slot5c()
{
    if (D_001B643C->unk10->unk14->func_00261150() != this)
    {
        return;
    }

    // TODO: guessed shape; only a bool local gives the game's materialised sltu/xori test.
    bool not_ready = !marker->ready;

    if (not_ready)
    {
        return;
    }

    unka8 = func_0023B3A0(reinterpret_cast<FieldState23B3A0*>(marker));

    if (unka8 != unka9)
    {
        unka9 = unka8;
        highlight_row(unka8);
        FieldClass15AE70* help = static_cast<FieldClass15AE70*>(D_001B643C->unk10->unk14->func_00263C90());

        if (help)
        {
            help->func_slot60(unka8 + 0xBBA);
        }

        s32 selected = unka8;
        float width = 0.0f;
        s32 index = 0;

        for (FieldListNode* node = unk2c.head->next; node != 0; node = node->next, index++)
        {
            LibTextWidget* text = static_cast<LibTextWidget*>(node->value);

            if (index == selected)
            {
                width = lib_text_measure_bounds(text)->width;
                break;
            }
        }

        selected_width = width;
    }

    s16 selection = func_0023B3A0(reinterpret_cast<FieldState23B3A0*>(marker));

    if (!func_slot28())
    {
        return;
    }

    D_001B643C->unk10->unk2a = selection;

    if (!marker->ready)
    {
        return;
    }

    switch (selection)
    {
    case 2:
        set_state(5, 0x80);
        break;
    case 5:
        set_state(6, 0x80);
        break;
    case 9:
    {
        if (D_001B643C->unk10->unk14->func_00261150() != this)
        {
            return;
        }

        set_marker_brightness(marker, 64.0f);
        FieldClass1544D0* window = new (0) FieldClass1544D0;

        if (window == 0)
        {
            return;
        }

        open_choice_window(this, window, marker->position);
        break;
    }
    case 6:
        if (D_001B643C->unk10->unk14->func_00261150() != this)
        {
            return;
        }

        // TODO: guessed shape; the game reads the marker's position before the allocation but numbers it after.
        open_new_choice_window(this, new (0) FieldClass1543D0, light_marker(this));
        break;
    case 8:
        break;
    }
}

/**
 * @brief Run the base list handler on every list.
 * @param flag Flag passed to the handler.
 */
void FieldClass1548D0::func_slotf8(u32 flag)
{
    FieldClass15AE70::func_slot18(flag, 0x7F);
}

/** @brief Run the shared slot handler with its flag set. */
void FieldClass1548D0::func_slot6c()
{
    move_selection(1);
}

/** @brief Run the shared slot handler with its flag clear. */
void FieldClass1548D0::func_slot68()
{
    move_selection(0);
}

/**
 * @brief Move the selection, jumping between rows 7 and 9 when row 8 is unavailable.
 * @param direction Zero moves back, one moves forward.
 */
void FieldClass1548D0::move_selection(u16 direction)
{
    if (func_slot28())
    {
        return;
    }

    if (!marker)
    {
        return;
    }

    // TODO: guessed shape; only a bool local gives the game's materialised sltu/xori test.
    bool not_ready = !marker->ready;

    if (not_ready)
    {
        return;
    }

    unka8 = func_0023B3A0(reinterpret_cast<FieldState23B3A0*>(marker));

    if (unka8 == 7 && direction == 1 && !unkc6)
    {
        field_play_menu_sound(D_001B643C->unk10, 0);
        func_0023B280(reinterpret_cast<FieldObject23B280*>(marker), 9);
        return;
    }

    if (unka8 == 9 && direction == 0 && !unkc6)
    {
        field_play_menu_sound(D_001B643C->unk10, 0);
        func_0023B280(reinterpret_cast<FieldObject23B280*>(marker), 7);
        return;
    }

    if (func_0023B3B0(reinterpret_cast<FieldState23B3A0*>(marker), direction) == 1)
    {
        return;
    }
}

/**
 * @brief Add the extra resource display that sits beside some rows.
 * @param window Window that owns the display.
 * @param buffers Resource buffers.
 * @param allocation Shared drawing allocation.
 * @param y Row position.
 */
static inline void attach_row_extra(FieldClass1548D0* window, FieldBufferSlots* buffers, void* allocation, float y)
{
    ItemCreationOptionResourceDisplay* extra = new (0) ItemCreationOptionResourceDisplay;
    extra->unkcc = allocation;
    extra->unkd0 = 0;
    extra->func_002D6440(144.0f, y, field_find_resource_record(buffers, 0x23));
    lib_container_attach_widget(window->FieldClass15AE70::unk10, extra);
}

/**
 * @brief Get the window runtime's resource buffers.
 * @return The resource buffers.
 */
static inline FieldBufferSlots* window_buffers()
{
    return D_001B643C->buffers;
}

/**
 * @brief Create the resource display for one row, plus its extra display on rows six, seven and nine.
 * @param row Row index.
 * @param x Horizontal position.
 * @param y Row position.
 * @return One after creating the display, or zero when the allocation fails.
 */
s32 FieldClass1548D0::create_row_display(s16 row, float x, float y)
{
    ItemCreationOptionResourceDisplay* display = new (0) ItemCreationOptionResourceDisplay;

    if (!display)
    {
        return 0;
    }

    // TODO: The game tests the display a second time here; I don't know why.
    if (display)
    {
        FieldBufferSlots* buffers = window_buffers();
        void* allocation = field_get_aligned_allocation(buffers, 0);
        display->unkcc = allocation;
        display->unkd0 = 0;

        switch (row)
        {
        case 0:
            display->func_002D6440(x, y, field_find_resource_record(buffers, 0x11));
            break;
        case 1:
            display->func_002D6440(x, y, field_find_resource_record(buffers, 0x13));
            break;
        case 2:
            display->func_002D6440(x, y, field_find_resource_record(buffers, 0xF));
            break;
        case 3:
            display->func_002D6440(x, y, field_find_resource_record(buffers, 0xE));
            break;
        case 4:
            display->func_002D6440(x, y, field_find_resource_record(buffers, 0x17));
            break;
        case 5:
            display->func_002D6440(x, y, field_find_resource_record(buffers, 0xC));
            break;
        case 6:
            display->func_002D6440(x, y, field_find_resource_record(buffers, 0x1B));
            attach_row_extra(this, buffers, allocation, y);
            break;
        case 7:
            display->func_002D6440(x, y, field_find_resource_record(buffers, 0x31));
            attach_row_extra(this, buffers, allocation, y);
            break;
        case 8:
            display->func_002D6440(x, y, field_find_resource_record(buffers, 0x1F));
            break;
        case 9:
            display->func_002D6440(x, y, field_find_resource_record(buffers, 0x9));
            attach_row_extra(this, buffers, allocation, y);
            break;
        }

        lib_container_attach_widget(FieldClass15AE70::unk10, display);
    }

    return 1;
}

/** Resident entry 4 as the item window reads it. Partial. */
struct FieldItemWindowFlags
{
    u8 unk00[0x16];
    u8 unk16;

    /**
     * @brief Test bit 2 of unk16.
     * @return True when the bit is set.
     */
    bool unk16_bit2() const
    {
        return (unk16 & 4) != 0;
    }

    /**
     * @brief Test bit 3 of unk16.
     * @return True when the bit is set.
     */
    bool unk16_bit3() const
    {
        return (unk16 & 8) != 0;
    }
};

/**
 * @brief Create the panel, the ten rows with their displays, the selector and the row marker.
 * @param slot Resource slot for the text.
 * @return One after creating the displays, or zero when a row allocation fails.
 */
s32 FieldClass1548D0::func_slotf4(u32 slot)
{
    FieldItemWindowFlags* flags = reinterpret_cast<FieldItemWindowFlags*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 4));

    bool first = flags->unk16_bit2();
    bool shown = flags->unk16_bit3();

    if (first == true && shown == false)
    {
        unkdc = 0;
    }
    else
    {
        unkdc = 1;
    }

    FieldClass15AE70::func_slot10(slot, 16.0f, 72.0f, 9);
    LibPanel* panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 168.0f, 340.0f, 88.0f);
    lib_container_attach_widget(FieldClass15AE70::unk10, panel);

    for (s32 i = 0; i < 10; i++)
    {
        LibTextWidget* text = new (0) LibTextWidget;

        if (!text)
        {
            return 0;
        }

        float y = 16.0f + 32.0f * i;
        text->init_resource_rectangle(56.0f, (24.0f - 24.0f * 0.9f) + y, 0.0f, 0.0f, slot, i + 0xBC4, 0);
        text->set_scale(0.9f * 0.95f, 0.9f * 0.95f);
        text->set_glyph_spacing(-1.0f);
        lib_container_attach_widget(FieldClass15AE70::unk10, text);
        func_0026EB60(&unk2c, text);

        if (i == 8 && unkc6 == 0)
        {
            text->visible = 0;
            text->unk3d = 0;
            continue;
        }

        if (i == 8 && unkc6 == 2)
        {
            text->set_tint(0x505050);
        }

        if (i == 8 && unkc6 == 3)
        {
            text->set_tint(0x505050);
        }

        create_row_display(i, 12.0f, y);
    }

    unka8 = D_001B643C->unk10->unk2a;
    marker = reinterpret_cast<FieldWindowMarker*>(new (0) FieldClass153130);
    setup_column_selector(reinterpret_cast<FieldClass153130*>(marker), 10, unka8, FieldSelectorPoint(16.0f, 28.0f), FieldSelectorPoint(0.0f, 32.0f));
    lib_container_attach_widget(FieldClass15AE70::unk10, reinterpret_cast<FieldClass153130*>(marker));
    row_marker = reinterpret_cast<FieldObject23B950*>(new (0) FieldClass153170);
    LibTextWidget* row = static_cast<LibTextWidget*>(static_cast<FieldListNode*>(func_0026EBF0(&unk2c, unka8))->value);
    func_0023B850(reinterpret_cast<FieldObject23B850*>(row_marker), reinterpret_cast<FieldTarget23B850*>(row), 0x288080);
    lib_container_attach_widget(FieldClass15AE70::unk10, reinterpret_cast<FieldClass153170*>(row_marker));
    return 1;
}

void FieldClass1548D0::func_slot0c()
{
    FieldClass15AE70::func_slot0c();
    FieldListObject* item = 0;

    while (func_0026E7E0(&objects, &item))
    {
        item->func_001DD7B0();
    }
}

FieldClass1548D0::~FieldClass1548D0() {}

/**
 * @brief Create the window for a menu controller.
 * @param owner Controller that owns the window.
 */
FieldClass1548D0::FieldClass1548D0(FieldClass154AD0* owner)
{
    unka8 = -1;
    unka9 = -1;
    unkac = 0;
    unkc4 = 0;
    unkc6 = 0;

    // TODO: guessed shape; the game compares the flag's truth value against 1 and stores the controller twice.
    if ((func_00217600(g_field_context_ref->context->unk38, 0x66A) != 0) == true)
    {
        unkc6 = 1;
    }

    ResidentContext* context = g_field_context_ref->context;

    if (unkc6 && (context->unkd0 & 1))
    {
        unkc6 = 3;
    }

    controller = 0;
    controller = owner;
    category_window = 0;
    marker = 0;
    row_marker = 0;
    unkdc = 0;
}


/** Partial FieldClass15AE70 window with vtable D_1549D0 in main data. */
class FieldClass1549D0 : public FieldClass15AE70
{
public:
    /** @brief Create the banner window. */
    FieldClass1549D0()
    {
        displays[0] = 0;
        displays[1] = 0;
        displays[2] = 0;
        banner = 0;
        unkb8 = 0;
    }

    /** @brief Destroy the window. */
    virtual ~FieldClass1549D0();

    /**
     * @brief Create the banner, scaled for the screen shape, and the three resource displays under it.
     * @param slot Resource slot for the window.
     * @return Always one.
     */
    virtual s32 func_slotf4(u32 slot);

    ItemCreationOptionResourceDisplay* displays[3];
    ItemCreationOptionResourceDisplay* banner;
    u32 unkb8;
};

/**
 * @brief Create the banner, scaled for the screen shape, and the three resource displays under it.
 * @param slot Resource slot for the window.
 * @return Always one.
 */
s32 FieldClass1549D0::func_slotf4(u32 slot)
{
    FieldClass15AE70::func_slot10(slot, 16.0f, 16.0f, 20);
    banner = new (0) ItemCreationOptionResourceDisplay;
    banner->unkcc = field_get_aligned_allocation(D_001B643C->buffers, 12);
    banner->unkd0 = 12;
    banner->func_002D6440(120.0f, 104.0f, field_find_resource_record(D_001B643C->buffers, 0));
    set_display_scale(banner, 1.4f);
    u8 widescreen = 0;
    void* table = resident_get_entry_table(resident_get_system());

    if (table)
    {
        LibSystemSettings* settings = reinterpret_cast<LibSystemSettings*>(resident_find_entry(table, 1));

        if (settings)
        {
            widescreen = settings->widescreen;
        }
    }

    if (banner)
    {
        set_display_origin(banner, 128.0f, 128.0f);
        banner->set_position(320.0f, 240.0f);

        if (widescreen)
        {
            set_display_scale(banner, 1.05f, 1.4f);
        }
        else
        {
            set_display_scale(banner, 1.4f, 1.4f);
        }
    }

    lib_container_attach_widget(FieldClass15AE70::unk10, banner);
    displays[0] = new (0) ItemCreationOptionResourceDisplay;
    displays[1] = new (0) ItemCreationOptionResourceDisplay;
    displays[2] = new (0) ItemCreationOptionResourceDisplay;
    void* allocation = field_get_aligned_allocation(D_001B643C->buffers, 11);
    displays[0]->unkcc = allocation;
    displays[1]->unkcc = allocation;
    displays[2]->unkcc = allocation;
    displays[0]->unkd0 = 11;
    displays[1]->unkd0 = 11;
    displays[2]->unkd0 = 11;
    displays[0]->func_002D6440(0.0f, 0.0f, field_find_resource_record(D_001B643C->buffers, 5));
    displays[1]->func_002D6440(256.0f, 0.0f, field_find_resource_record(D_001B643C->buffers, 6));
    displays[2]->func_002D6440(512.0f, 0.0f, field_find_resource_record(D_001B643C->buffers, 7));
    lib_container_attach_widget(FieldClass15AE70::unk10, displays[0]);
    lib_container_attach_widget(FieldClass15AE70::unk10, displays[1]);
    lib_container_attach_widget(FieldClass15AE70::unk10, displays[2]);
    return 1;
}

FieldClass1549D0::~FieldClass1549D0()
{
}

/**
 * @brief Create the menu windows, link them to each other and add them as children.
 * @return One after creating every window, or zero when an allocation fails.
 */
s32 FieldClass154AD0::init_windows()
{
    FieldClass1549D0* banner = new (0) FieldClass1549D0;
    FieldClass1545D0* help = new (0) FieldClass1545D0;
    unk1ec = new (0) FieldClass1548D0(this);
    unk1f0 = new (0) FieldClass1546D0;
    unk1e8 = new (0) FieldClass1547D0;
    unk48 = new (0) FieldClass1542D0(this);
    unk50 = new (0) FieldClass1541B0(this);
    unk54 = new (0) FieldClass1540B0(this);
    unk1f4 = new (0) FieldClass153ED0;

    if (!banner || !help || !unk1ec || !unk1f0 || !unk1e8 || !unk1f4)
    {
        return 0;
    }

    banner->func_slotf4(resource_slot);
    FieldClass153E30::add_child(banner);
    unk1f0->func_slotf4(resource_slot);
    FieldClass153E30::add_child(unk1f0);
    unk1e8->func_slotf4(resource_slot);
    FieldClass153E30::add_child(unk1e8);
    unk1e8->unkf4 = help;
    help->func_slotf4(resource_slot);
    FieldClass153E30::add_child(help);
    FieldClass153E30::unk24 = help;
    unk1ec->func_slotf4(resource_slot);
    FieldClass153E30::add_child(unk1ec);
    unk1f4->func_slot40(unk1ec);
    unk1f4->func_slotf4(resource_slot);
    FieldClass153E30::add_child(unk1f4);
    unk48->func_slot40(unk1ec);
    unk48->func_slot48(unk50);
    unk48->func_slotf4(resource_slot);
    FieldClass153E30::add_child(unk48);
    unk50->func_slot40(unk48);
    unk50->func_slot48(unk54);
    unk50->func_slot104(resource_slot);
    FieldClass153E30::add_child(unk50);
    unk54->func_slot40(unk50);
    unk54->func_slotf4(resource_slot);
    FieldClass153E30::add_child(unk54);
    unk48->func_slot20(0);
    unk54->show_details(0);
    banner->func_slot40(0);
    help->func_slot40(unk1ec);
    unk1ec->func_slot40(unk1f0);
    unk1f0->func_slot40(unk1e8);
    unk1e8->func_slot40(unk1ec);
    FieldClass153E30::unk20 = unk1ec;
    unk1fc = 1;
    unk1fe = 2;
    windows_ready_flag = 1;
    unk1f4->func_slot18(0, 0x7F);
    return 1;
}

s32 FieldClass154AD0::on_resource_loaded(void* buffer)
{
    if (buffer == 0)
    {
        return 0;
    }

    FieldAlignedResource* aligned = aligned_resource(buffer);
    s32 size = aligned->size + 0x80;
    void* previous = resident_get_allocation_heap();
    void* heap = g_field_context_ref->context->unk70;
    void* probe = resident_heap_allocate(heap, size);

    if (probe != 0)
    {
        resident_heap_release(probe);
        resident_exchange_allocation_heap(heap);
    }

    resource_slot = lib_load_resource_slot(g_field_runtime, aligned);
    resident_exchange_allocation_heap(previous);
    return init_windows();
}

/**
 * @brief Apply a queued menu selection and a queued character refresh, then create the shared cursor.
 * @return One on success, or zero when an allocation or the cursor fails.
 */
u8 FieldClass154AD0::func_00264110()
{
    FieldMenuManager* manager = D_001B643C->unk10;
    u16 queued = manager->unk1a;
    s32 selection = (queued >> 8) & 0xFF;

    if (selection)
    {
        manager->unk2a = selection;
        D_001B643C->unk10->unk1a = queued & 0xFF;
    }

    if (D_001B643C->session->refresh_characters)
    {
        reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38)->refresh_field_character_state();
        D_001B643C->session->refresh_characters = 0;
    }

    return FieldClass153E30::func_00264110();
}

void FieldClass154AD0::func_slot5c()
{
    if (unk1f8 != 0)
    {
        unk1f8->func_001DD7B0();
    }

    if (resource_slot != 0)
    {
        lib_release_resource_slot(g_field_runtime, resource_slot);
    }

    FieldClass153E30& receiver = *this;
    lib_object_detach_owner(&receiver);
    func_001DD7B0();
    FieldClass153E30::func_slot5c();
}

/** @brief Submit the receiver to the resident object queue. */
void FieldClass154AD0::func_001DD7B0()
{
    FieldClass153E30* entry = this;
    resident_enqueue_object(g_resident_release_queues, entry);
}

/** @brief Destroy the controller and its bases. */
FieldClass154AD0::~FieldClass154AD0()
{
}

FieldClass154AD0::FieldClass154AD0()
{
    resource_slot = 0;
    windows_ready_flag = 0;
    unk1e8 = 0;
    unk1ec = 0;
    unk1f0 = 0;
    unk40 = 0;
    unk1f8 = 0;
    unk1fe = 0;
    unk1fc = 0;
    unk44 = 0;
    unk4c = 0;
    unk48 = 0;
    unk50 = 0;
    unk54 = 0;

    for (s32 i = 0; i < 200; i++)
    {
        unk58[i] = 0;
    }
}

/**
 * @brief Map an item code to its index in the flagged item ranges.
 * @param code Item code; three codes are first remapped to their replacements.
 * @return Index across the ranges, or -1 when the code is in none of them.
 */
extern "C" s32 func_0026E2E0(s32 code)
{
    if (code == 0x2BB)
    {
        code = 0x673;
    }

    if (code == 0x3B3)
    {
        code = 0x674;
    }

    if (code == 0x447)
    {
        code = 0x675;
    }

    s32 index = 0;

    for (s32 i = 0; i < 5; i++)
    {
        if (code >= D_303C80[i].first && code <= D_303C80[i].last)
        {
            index += code - D_303C80[i].first;
            return index;
        }

        index += D_303C80[i].last - D_303C80[i].first;
    }

    return -1;
}

void func_0026E390(void* object)
{
}

/**
 * @brief Return the default result for the window hook at slot 0xB0.
 * @return Zero.
 */
u8 FieldClass15AE70::func_slotb0()
{
    return 0;
}

/**
 * @brief Return the default result for the window hook at slot 0xB4.
 * @return Zero.
 */
u8 FieldClass15AE70::func_slotb4()
{
    return 0;
}

/**
 * @brief Report whether window setup finished.
 * @return Setup flag.
 */
u8 FieldClass154AD0::windows_ready()
{
    return windows_ready_flag;
}

/**
 * @brief Return the loaded resource slot.
 * @return Resource slot.
 */
u32 FieldClass154AD0::get_resource_slot()
{
    return resource_slot;
}

FieldClass154BA0::FieldClass154BA0()
{
    head = new (0) FieldListNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldClass154BA0::~FieldClass154BA0()
{
    func_0026E570(this);

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Append a value at the tail of a list.
 * @param list List to extend.
 * @param value Value to append.
 */
extern "C" void func_0026E4E0(FieldCountedList* list, void* value)
{
    FieldListNode* node = new (0) FieldListNode;

    if (node != 0)
    {
        FieldListNode* tail;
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

/**
 * @brief Delete every node after the head node and reset the count.
 * @param object List to clear.
 */
extern "C" void func_0026E570(void* object)
{
    FieldCountedList* list = (FieldCountedList*)object;
    FieldListNode* node = list->head->next;

    if (node == 0)
    {
        return;
    }

    while (node != 0)
    {
        FieldListNode* next = node->next;
        delete node;
        node = next;
    }

    list->head->next = 0;
    list->count = 0;
}

/**
 * @brief Remove the first object from a list.
 * @param object List to take from.
 * @param item Receives the removed object.
 * @return One when an object was removed, otherwise zero.
 */
extern "C" s32 func_0026E5F0(void* object, FieldListObject** item)
{
    FieldCountedList* list = (FieldCountedList*)object;
    FieldListNode* node = list->head->next;

    if (node != 0)
    {
        *item = (FieldListObject*)node->value;
    }
    else
    {
        return 0;
    }

    list->head->next = node->next;
    delete node;
    list->count--;
    return 1;
}

FieldClass154B90::FieldClass154B90()
{
    head = new (0) FieldListNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldClass154B90::~FieldClass154B90()
{
    func_0026E760(this);

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Delete every node after the head node and reset the count.
 * @param object List to clear.
 */
extern "C" void func_0026E760(void* object)
{
    FieldCountedList* list = (FieldCountedList*)object;
    FieldListNode* node = list->head->next;

    if (node == 0)
    {
        return;
    }

    while (node != 0)
    {
        FieldListNode* next = node->next;
        delete node;
        node = next;
    }

    list->head->next = 0;
    list->count = 0;
}

/**
 * @brief Remove the first object from a list.
 * @param object List to take from.
 * @param item Receives the removed object.
 * @return One when an object was removed, otherwise zero.
 */
extern "C" s32 func_0026E7E0(void* object, FieldListObject** item)
{
    FieldCountedList* list = (FieldCountedList*)object;
    FieldListNode* node = list->head->next;

    if (node != 0)
    {
        *item = (FieldListObject*)node->value;
    }
    else
    {
        return 0;
    }

    list->head->next = node->next;
    delete node;
    list->count--;
    return 1;
}

/**
 * @brief Append a value at the tail of a list.
 * @param list List to extend.
 * @param value Value to append.
 */
extern "C" void func_0026E850(FieldCountedList* list, void* value)
{
    FieldListNode* node = new (0) FieldListNode;

    if (node != 0)
    {
        FieldListNode* tail;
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

/**
 * @brief Append a value at the tail of a list.
 * @param list List to extend.
 * @param value Value to append.
 */
extern "C" void func_0026E8E0(FieldCountedList* list, void* value)
{
    FieldListNode* node = new (0) FieldListNode;

    if (node != 0)
    {
        FieldListNode* tail;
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

/**
 * @brief Append a value at the tail of a list.
 * @param list List to extend.
 * @param value Value to append.
 */
extern "C" void func_0026E970(FieldCountedList* list, void* value)
{
    FieldListNode* node = new (0) FieldListNode;

    if (node != 0)
    {
        FieldListNode* tail;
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

/**
 * @brief Append a value at the tail of a list.
 * @param list List to extend.
 * @param value Value to append.
 */
extern "C" void func_0026EA00(FieldCountedList* list, void* value)
{
    FieldListNode* node = new (0) FieldListNode;

    if (node != 0)
    {
        FieldListNode* tail;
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

/**
 * @brief Append a value at the tail of a list.
 * @param list List to extend.
 * @param value Value to append.
 */
extern "C" void func_0026EA90(FieldCountedList* list, void* value)
{
    FieldListNode* node = new (0) FieldListNode;

    if (node != 0)
    {
        FieldListNode* tail;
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

void* func_0026EB20(void* object, s32 count)
{
    void* node;
    s32 traversed;
    node = *(void**)(*(u8**)object + 4);
    traversed = 0;

    while (traversed < count)
    {
        if (node == 0)
        {
            return 0;
        }

        node = *(void**)((u8*)node + 4);
        traversed += 1;
    }

    return node;
}

/**
 * @brief Append a value at the tail of a list.
 * @param list List to extend.
 * @param value Value to append.
 */
extern "C" void func_0026EB60(FieldCountedList* list, void* value)
{
    FieldListNode* node = new (0) FieldListNode;

    if (node != 0)
    {
        FieldListNode* tail;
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

void* func_0026EBF0(void* object, s32 count)
{
    void* node;
    s32 traversed;
    node = *(void**)(*(u8**)object + 4);
    traversed = 0;

    while (traversed < count)
    {
        if (node == 0)
        {
            return 0;
        }

        node = *(void**)((u8*)node + 4);
        traversed += 1;
    }

    return node;
}

/**
 * @brief Append a value at the tail of a list.
 * @param list List to extend.
 * @param value Value to append.
 */
extern "C" void func_0026EC30(FieldCountedList* list, void* value)
{
    FieldListNode* node = new (0) FieldListNode;

    if (node != 0)
    {
        FieldListNode* tail;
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

/**
 * @brief Append a value at the tail of a list.
 * @param list List to extend.
 * @param value Value to append.
 */
extern "C" void func_0026ECC0(FieldCountedList* list, void* value)
{
    FieldListNode* node = new (0) FieldListNode;

    if (node != 0)
    {
        FieldListNode* tail;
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

