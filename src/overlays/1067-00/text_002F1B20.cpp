#include "include_asm.h"
#include "overlays/1067-00/text_002F1B20.h"
#include "overlays/1067-00/text_002CD390.h"
#include "sdk/main/libc_0013C6D0.h"
#include "sdk/main/libc_0013CA60.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "overlays/lib/system_settings.h"
#include "main/entry_table.h"
#include "overlays/1067-00/text_002CEAF0.h"
#include "overlays/1067-00/text_002D3BD0.h"
#include "main/system.h"
#include "main/utility.h"

/**
 * @brief Delete every entry of the object's pointer list and empty it.
 * @param object Object owning the list.
 */
static inline void delete_entries(FieldClass15B9C0* object)
{
    void* entry = 0;

    while (func_002F3290(&object->unk104c, &entry))
    {
        if (entry)
        {
            delete (FieldClass15B9C0Entry*)entry;
            entry = 0;
        }
    }

    func_002F31D0(&object->unk104c);
}

/**
 * @brief Read whether the settings' sealed record has its first byte set, when the record passes its checksum.
 * @param settings System settings.
 * @return Whether the decoded byte is set; zero when the checksum fails.
 */
static inline u8 settings_sealed_flag(LibSystemSettings* settings)
{
    if (settings->sealed_record.checksum != lib_compute_checksum(settings->sealed_record.key * LIB_RECORD_CHECKSUM_KEY_FACTOR,
                                                                 &settings->sealed_record,
                                                                 (u8*)&settings->sealed_record.checksum -
                                                                     (u8*)&settings->sealed_record))
    {
        return 0;
    }

    return (settings->sealed_record.unk00 ^ LIB_RECORD_XOR_BYTE) != 0;
}

/** Partial global state with the field buffer slots at offset 0x20. */
struct FieldGlobal20
{
    u8 unk00[0x20];
    FieldBufferSlots* buffer_slots;
};

extern "C" FieldGlobal20* D_001B643C;
extern "C" void* D_001B64F8;
extern "C" char D_30ED40[];
extern "C" const char D_31B5B0[];
extern "C" const char D_31B5A8[];
extern "C" char D_30EE40[];
extern "C" char D_30EE80[];

/**
 * @brief Set up a one-segment write of the save header under the object's save name.
 * @param object Field object to save.
 * @return Always 1.
 */
extern "C" u8 func_002F1B20(FieldClass15B9C0* object)
{
    object->unkF88[0].name = object->unk100b;
    object->unkF88[0].data = &object->unk80;
    object->unkF88[0].size = sizeof(object->unk80);
    object->unkF88[0].offset = 0;
    object->unkFF8.directory = object->unk100b;
    object->unkFF8.file_count = 1;
    object->unkFF8.unk08 = 0;
    object->unkFF8.files = object->unkF88;
    return 1;
}

/**
 * @brief Pack the object's data for saving: header with CRCs, a header copy, the save name and the write segments.
 * @param object Field object to save.
 * @return Always 1.
 */
extern "C" u8 func_002F1B60(FieldClass15B9C0* object)
{
    func_002F2340(object);
    object->unk1064++;
    object->unk1068++;
    memset_guess(&object->unk80, 0, sizeof(object->unk80));
    func_002F17F0(object, object->unk2ac);
    s32 size = func_002F0750(object, object->unk2ac, object->unk2a4, 1);
    object->unk80.data_size = size;
    object->unk80.unk50 = object->unk120c;
    object->unk80.unk7d = 1;
    object->unk80.data_crc = save_crc32(object->unk2ac, size);
    object->unk80.header_crc = save_crc32((u8*)&object->unk80, sizeof(object->unk80));
    memcpy_guess(&object->unk200, &object->unk80, sizeof(object->unk80));
    object->unk200.unk58 = 0;
    object->unk200.header_crc = 0;
    object->unk200.unk7d = 0;

    u8 suffix[0x40];
    memset_guess(suffix, 0, sizeof(suffix));
    suffix[0] = '-';
    sprintf_guess((char*)suffix + 1, D_31B5A8, object->unk105e);
    field_save_set_name(object, D_30ED40, (const char*)suffix);

    object->unkF88[0].name = object->unk100b;
    object->unkF88[0].data = &object->unk200;
    object->unkF88[0].size = sizeof(object->unk200);
    object->unkF88[0].offset = 0;

    if (size < object->unk2a4)
    {
        object->unkF88[1].name = object->unk100b;
        object->unkF88[1].data = object->unk2ac;
        object->unkF88[1].size = size;
        object->unkF88[1].offset = sizeof(object->unk200);
        object->unkF88[2].name = object->unk100b;
        object->unkF88[2].data = 0;
        object->unkF88[2].size = object->unk2a4 - size;
        object->unkF88[2].offset = size + sizeof(object->unk200);
        object->unkF88[3].name = object->unk100b;
        object->unkF88[3].data = &object->unk80;
        object->unkF88[3].size = sizeof(object->unk80);
        object->unkF88[3].offset = 0;
        object->unkFF8.directory = object->unk100b;
        object->unkFF8.file_count = 4;
        object->unkFF8.unk08 = 0;
        object->unkFF8.files = object->unkF88;
    }
    else
    {
        object->unkF88[1].name = object->unk100b;
        object->unkF88[1].data = object->unk2ac;
        object->unkF88[1].size = object->unk2a4;
        object->unkF88[1].offset = sizeof(object->unk200);
        object->unkF88[2].name = object->unk100b;
        object->unkF88[2].data = &object->unk80;
        object->unkF88[2].size = sizeof(object->unk80);
        object->unkF88[2].offset = 0;
        object->unkFF8.directory = object->unk100b;
        object->unkFF8.file_count = 3;
        object->unkFF8.unk08 = 0;
        object->unkFF8.files = object->unkF88;
    }

    return 1;
}

/**
 * @brief Pack the object's data for saving with the field buffer and the 0x3C4-byte state as extra files.
 * @param object Field object to save.
 * @return Always 1.
 */
extern "C" u8 func_002F1E60(FieldClass15B9C0* object)
{
    object->unk1250 = 0;
    func_002F0EF0(object);
    memcpy_guess(object->unkF84, object->unkF80, 0x3C4);
    object->unk1120 = field_get_aligned_buffer_slot(D_001B643C->buffer_slots, 0);
    object->unk1124 = field_get_buffer_slot_size(D_001B643C->buffer_slots, 0);
    func_002F2340(object);
    object->unk1064++;
    object->unk1068++;
    memset_guess(object->unk180, 0, sizeof(FieldClass15B9C0Record));
    memset_guess(&object->unk80, 0, sizeof(object->unk80));
    func_002F17F0(object, object->unk2ac);
    s32 size = func_002F0750(object, object->unk2ac, object->unk2a4, 1);
    object->unk80.data_size = size;
    object->unk80.unk50 = object->unk120c;
    object->unk80.unk7d = settings_sealed_flag(object->unk280);
    object->unk80.data_crc = save_crc32(object->unk2ac, size);
    object->unk80.header_crc = save_crc32((u8*)&object->unk80, sizeof(object->unk80));
    memcpy_guess(object->unk180, &object->unk80, sizeof(object->unk80));

    u8 suffix[0x40];
    memset_guess(suffix, 0, sizeof(suffix));
    suffix[0] = '-';
    sprintf_guess((char*)suffix + 1, D_31B5A8, object->unk105e);
    field_save_set_name(object, D_30ED40, (const char*)suffix);

    memcpy_guess(&object->unk200, &object->unk80, sizeof(object->unk80));
    object->unk200.unk58 = 0;
    object->unk200.header_crc = 0;
    object->unk200.unk7d = 0;
    object->unkF88[0].name = object->unk100b;
    object->unkF88[0].data = &object->unk200;
    object->unkF88[0].size = sizeof(object->unk200);
    object->unkF88[0].offset = 0;

    if (object->unk1244)
    {
        object->unkF88[1].name = object->unk100b;
        object->unkF88[1].data = object->unk2ac;
        object->unkF88[1].size = object->unk2a4;
        object->unkF88[1].offset = sizeof(object->unk200);
        object->unkF88[2].name = D_30EE40;
        object->unkF88[2].data = object->unk1120;
        object->unkF88[2].size = object->unk1124;
        object->unkF88[2].offset = 0;
        object->unkF88[3].name = D_30EE80;
        object->unkF88[3].data = object->unkF84;
        object->unkF88[3].size = 0x3C4;
        object->unkF88[3].offset = 0;
        object->unkFF8.directory = object->unk100b;
        object->unkFF8.file_count = 4;
        object->unkFF8.unk08 = 0;
        object->unkFF8.files = object->unkF88;
        object->unk1250 = object->unk2a4;
    }
    else if (size < object->unk2a4)
    {
        object->unkF88[1].name = object->unk100b;
        object->unkF88[1].data = object->unk2ac;
        object->unkF88[1].size = size;
        object->unkF88[1].offset = sizeof(object->unk200);
        object->unkF88[2].name = object->unk100b;
        object->unkF88[2].data = 0;
        object->unkF88[2].size = object->unk2a4 - size;
        object->unkF88[2].offset = size + sizeof(object->unk200);
        object->unkF88[3].name = D_30EE40;
        object->unkF88[3].data = object->unk1120;
        object->unkF88[3].size = object->unk1124;
        object->unkF88[3].offset = 0;
        object->unkF88[4].name = D_30EE80;
        object->unkF88[4].data = object->unkF84;
        object->unkF88[4].size = 0x3C4;
        object->unkF88[4].offset = 0;
        object->unkF88[5].name = object->unk100b;
        object->unkF88[5].data = &object->unk80;
        object->unkF88[5].size = sizeof(object->unk80);
        object->unkF88[5].offset = 0;
        object->unkFF8.directory = object->unk100b;
        object->unkFF8.file_count = 6;
        object->unkFF8.unk08 = 0;
        object->unkFF8.files = object->unkF88;
        object->unk1250 = size;
    }
    else
    {
        object->unkF88[1].name = object->unk100b;
        object->unkF88[1].data = object->unk2ac;
        object->unkF88[1].size = object->unk2a4;
        object->unkF88[1].offset = sizeof(object->unk200);
        object->unkF88[2].name = D_30EE40;
        object->unkF88[2].data = object->unk1120;
        object->unkF88[2].size = object->unk1124;
        object->unkF88[2].offset = 0;
        object->unkF88[3].name = D_30EE80;
        object->unkF88[3].data = object->unkF84;
        object->unkF88[3].size = 0x3C4;
        object->unkF88[3].offset = 0;
        object->unkF88[4].name = object->unk100b;
        object->unkF88[4].data = &object->unk80;
        object->unkF88[4].size = sizeof(object->unk80);
        object->unkF88[4].offset = 0;
        object->unkFF8.directory = object->unk100b;
        object->unkFF8.file_count = 5;
        object->unkFF8.unk08 = 0;
        object->unkFF8.files = object->unkF88;
        object->unk1250 = object->unk2a4;
    }

    object->unk1008 = 1;
    return 1;
}

/**
 * @brief Reset the list cursor and find the largest value at 0x3C among the list entries.
 * @param object Object owning the list.
 */
extern "C" void func_002F2340(FieldClass15B9C0* object)
{
    object->unk105c = -1;
    object->unk1064 = 0;
    object->unk1068 = 0;
    s32 count = object->unk104c.count;

    if (count)
    {
        for (s32 index = 0; index < count; index++)
        {
            FieldClass15B9C0Entry* entry = *(FieldClass15B9C0Entry**)func_002F3250(&object->unk104c, index);

            if (entry && entry->unk3c > object->unk1068)
            {
                object->unk1068 = entry->unk3c;
            }
        }
    }
}

/**
 * @brief Store a name, with an optional suffix, in the object's 64-byte name buffer.
 * @param object Object owning the buffer.
 * @param name Name to copy; ignored when null or too long.
 * @param suffix Text appended after the name, or null.
 */
extern "C" void func_002F23E0(FieldClass15B9C0* object, const char* name, const char* suffix)
{
    field_save_set_name(object, name, suffix);
}

/**
 * @brief Perform no work.
 * @param arg Unused.
 */
void FieldClass15B9C0::func_001DDB30(void* arg)
{
}

/**
 * @brief Size and allocate the object's buffers, empty its list and set its save name.
 * @param object Field object to set up.
 * @param mode Nonzero to also allocate the second data buffer.
 * @return One when the resident entries were found, otherwise zero.
 */
extern "C" u8 func_002F2470(FieldClass15B9C0* object, u8 mode)
{
    u8 found = func_002F2740(object);

    object->unk2a4 = 0;
    object->unk2a0 = 0;
    object->unk2a0 = 0x1A8;
    object->unk2a4 += object->unk2a0;
    object->unk2a4 += 0x620;
    object->unk2a4 += 0x8A0;
    object->unk2a4 += 0xDAE0;
    object->unk2a4 += 0x17F0;
    object->unk2a4 += 0x5C;
    object->unk2a4 += 0x117C4;
    object->unk2a4 += 0xA0;

    if (!found)
    {
        return 0;
    }

    object->unkF80 = new (0) LibIconSys;
    object->unkF84 = new (0) u8[0x3C4];
    object->unk2a8 = new (0) u8[object->unk2a4];
    object->unk180 = new (0) FieldClass15B9C0Record;

    if (mode)
    {
        object->unk124c = 1;
        object->unk2b4 = new (0) u8[object->unk2a4];
        memset_guess(object->unk2b4, 0, object->unk2a4);
        object->unk2b8 = object->unk2b4;
    }

    memset_guess(object->unkF80, 0, 0x3C4);
    memset_guess(object->unkF84, 0, 0x3C4);
    memset_guess(object->unk2a8, 0, object->unk2a4);
    object->unk2ac = object->unk2b0 = object->unk2a8;
    field_save_clear_files(object);
    delete_entries(object);
    field_save_set_name(object, D_30ED40, D_31B5B0);
    memset_guess(object->unk180, 0, sizeof(FieldClass15B9C0Record));
    return 1;
}

/**
 * @brief Look up the resident entries and game state the object works with.
 * @param object Field object receiving the entries.
 * @return One when every entry was found, otherwise zero.
 */
extern "C" s32 func_002F2740(FieldClass15B9C0* object)
{
    ResidentEntryTable* table = resident_get_entry_table(resident_get_system());

    object->unk280 = (LibSystemSettings*)resident_find_entry(table, LIB_ENTRY_SYSTEM_SETTINGS);
    object->unk284 = (LibCharacterRecord*)resident_find_entry(table, 2);
    object->unk288 = resident_find_entry(table, 3);
    object->unk28c = resident_find_entry(table, 4);
    object->unk290 = resident_find_entry(table, 6);
    object->unk294 = resident_find_entry(table, 0x9525090);
    object->unk298 = D_001B64F8;
    object->unk29c = resident_find_entry(resident_get_entry_table(resident_get_system()), 0x76505730);

    if (object->unk280 == 0 || object->unk284 == 0 || object->unk288 == 0 || object->unk28c == 0 ||
        object->unk290 == 0 || object->unk294 == 0 || object->unk298 == 0 || object->unk29c == 0)
    {
        return 0;
    }

    return 1;
}

extern "C" u8 func_002F2880(void* object)
{
    return D_001B643C->buffer_slots->unk140;
}

/**
 * @brief Delete every entry of the object's pointer list and empty it.
 * @param object Object owning the list.
 */
extern "C" void func_002F2890(FieldClass15B9C0* object)
{
    delete_entries(object);
}

/** @brief Free the buffers and the list entries. */
FieldClass15B9C0::~FieldClass15B9C0()
{
    if (unkF80)
    {
        if (unkF80)
        {
            delete unkF80;
            unkF80 = 0;
        }
    }

    if (unkF84)
    {
        if (unkF84)
        {
            delete[] unkF84;
            unkF84 = 0;
        }
    }

    if (unk2a8)
    {
        if (unk2a8)
        {
            delete[] unk2a8;
            unk2a8 = 0;
        }
    }

    if (unk2b4)
    {
        if (unk2b4)
        {
            delete[] unk2b4;
            unk2b4 = 0;
        }
    }

    delete_entries(this);

    if (unk10a4)
    {
        if (unk10a4)
        {
            delete[] unk10a4;
            unk10a4 = 0;
        }
    }

    if (unk1118)
    {
        if (unk1118)
        {
            delete[] unk1118;
            unk1118 = 0;
        }
    }

    if (unk111c)
    {
        if (unk111c)
        {
            delete[] unk111c;
            unk111c = 0;
        }
    }

    if (unk180)
    {
        if (unk180)
        {
            delete unk180;
            unk180 = 0;
        }
    }

    if (unk1220)
    {
        if (unk1220)
        {
            delete unk1220;
            unk1220 = 0;
        }
    }
}

/** @brief Clear the buffers and state, and allocate the 300-bit trophy flags. */
FieldClass15B9C0::FieldClass15B9C0()
{
    memset_guess(&unk80, 0, sizeof(unk80));
    unk280 = 0;
    unk284 = 0;
    unk288 = 0;
    unk28c = 0;
    unk290 = 0;
    unk294 = 0;
    unk298 = 0;
    unk2a0 = 0;
    unk2a4 = 0;
    unk2a8 = 0;
    unk2ac = 0;
    unk2b0 = 0;
    memset_guess(unk2bc, 0, sizeof(unk2bc));
    unkF7C = (u8*)(((u32)unk2bc + 0x3F) & ~0x3F);
    unkF80 = 0;
    unkF84 = 0;
    field_save_clear_files(this);

    unk1008 = 0;
    unk1009 = 0;
    unk100a = 0;
    memset_guess(unk100b, 0, sizeof(unk100b));
    unk1058 = -1;
    unk105a = 0;
    unk105c = -1;
    unk105e = -1;
    unk1064 = 0;
    unk1068 = 0;
    unk1070 = 0;
    *(unsigned __int128*)&unk1080 = 0;
    unk1090 = 0.0f;
    unk1094 = 0.0f;
    unk1098 = 0;
    unk1258[0] = 1;
    unk1258[1] = 2;
    unk1258[2] = 4;
    unk1258[3] = 8;
    unk1258[4] = 0x10;
    unk1258[5] = 0x20;
    unk1258[6] = 0x40;
    unk1258[7] = 0x80;
    unk10a0 = 0;
    unk10a4 = 0;
    memset_guess(unk10a8, 0, sizeof(unk10a8));
    unk1100 = 0;
    unk1104 = 0x40;
    unk1108 = 0x18;
    unk1100 = unk1104 + unk1108;
    unk110c = 0;
    unk1110 = 0;
    unk1114 = 0;
    unk1118 = 0;
    unk111c = 0;
    unk1120 = 0;
    unk1124 = 0;
    unk180 = 0;
    unk1210 = 0;
    unk1214 = 0;
    unk1218 = 0;
    memset_guess(&unk100, 0, sizeof(unk100));
    unk121e = 0;
    unk1220 = 0;
    unk1224.flags.resize(300);
    unk1224.flags.clear();
    lib_trophy_flags_update_checksum(&unk1224);
    unk1244 = 0;
    unk1248 = 0;
    unk124d = 1;
    memset_guess(&unk200, 0, sizeof(unk200));
    unk2b4 = 0;
    unk2b8 = 0;
    unk124c = 0;
    unk1250 = 0;
    unk1254 = 0;
}

/** @brief Allocate the head node and initialize the empty list. */
FieldClass15B9F8::FieldClass15B9F8()
{
    head = new (0) FieldListNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

/** @brief Release the list nodes and head node storage. */
FieldClass15B9F8::~FieldClass15B9F8()
{
    func_002F31D0(this);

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
extern "C" void func_002F30A0(FieldCountedList* list, void* value)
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
 * @brief Unlink and delete the node at an index.
 * @param list List to remove from.
 * @param index Zero-based node index.
 * @return One when the node existed, otherwise zero.
 */
extern "C" s32 func_002F3130(FieldCountedList* list, s32 index)
{
    FieldListNode* previous = list->head;
    FieldListNode* node = previous->next;

    if (node == 0)
    {
        return 0;
    }

    for (s32 i = 0; i < index; i++)
    {
        if (node->next == 0)
        {
            return 0;
        }

        previous = node;
        node = node->next;
    }

    previous->next = node->next;
    delete node;
    list->count--;
    return 1;
}

/**
 * @brief Delete every node after the head node and reset the count.
 * @param list List to clear.
 */
extern "C" void func_002F31D0(FieldCountedList* list)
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

extern "C" void* func_002F3250(void* object, s32 count)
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
 * @brief Remove the first value from the list.
 * @param list List to take from.
 * @param value Receives the removed value.
 * @return One when a value was removed, otherwise zero.
 */
extern "C" s32 func_002F3290(FieldCountedList* list, void** value)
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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F1B20", func_002F3300);
