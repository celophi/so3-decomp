#ifndef SO3_OVERLAYS_1067_00_TEXT_002F1B20_H
#define SO3_OVERLAYS_1067_00_TEXT_002F1B20_H

#include "types.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/character_names.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/memory_card.h"
#include "sdk/main/libc_0013C6D0.h"
#include "sdk/main/libc_0013CA60.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "overlays/1067-00/text_002CD390.h"

/** Item codes in one shop category, with a signed used count. */
typedef struct ShopItemList
{
    u16 item_codes[750];
    s32 count;
} ShopItemList;

/** Shop inventory lists, pending purchases and price adjustments. */
typedef struct ShopTransaction
{
    ShopItemList category_items[8];
    u32 play_time_seconds;
    u32 purchase_total;
    u16 pending_unsellable_count;
    u16 pending_sellable_count;
    u8 purchase_quantities[750];
    u8 shop_id;
    u8 shop_index;
    u8 dynamic_inventory_slot;
    u8 discount_percent;
    u8 unk31fe[2];
} ShopTransaction;

/** Partial target with an unsigned byte state. */
typedef struct FieldByteState0A
{
    u32 unk00;
    u8 unk04[2];
    u8 inventor_id;
    u8 unk07[3];
    u8 unk0a;
} FieldByteState0A;

/** A 32-byte record containing a state target. */
typedef struct FieldStateTargetEntry
{
    FieldByteState0A* target;
    const u16* recipes;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    u32 unk18;
    u8 unk1c;
    u8 unk1d;
    u8 unk1e;
    u8 unk1f;
} FieldStateTargetEntry;

/** Partial receiver containing three target entries and their populated count. */
typedef struct FieldStateTargets
{
    FieldStateTargetEntry entries[3];
    s32 unk60;
    u32 unk64;
    u32 unk68;
    u32 unk6c;
    u32 unk70;
    s32 unk74;
    s32 unk78;
    s32 unk7c;
    u8 unk80[3];
    u8 unk83;
    u8 unk84;
    u8 unk85;
    u8 unk86;
    u8 unk87;
} FieldStateTargets;

#ifdef __cplusplus
/** 0x80-byte save header, with CRC-32s of itself and of the data that follows it. */
struct FieldSaveHeader
{
    char signature[0x10];
    char name[0x18];
    u32 header_crc;
    u32 header_size;
    s32 unk30;
    u32 unk34;
    u32 unk38;
    u32 unk3c;
    s32 unk40;
    u32 unk44;
    u32 unk48;
    s32 unk4c;
    s32 unk50;
    u32 data_crc;
    s32 unk58;
    s32 data_size;
    u8 unk60[8];
    u8 unk68[0x14];
    u8 unk7c;
    u8 unk7d;
    u8 unk7e[2];
};

/** Subtractive random generator state (same scheme as the resident one): last index used and 55 words, word 0 unused. */
struct FieldRandomTable
{
    s32 index;
    u32 table[56];
};

/** Copy of a save header that the Field object keeps at 0x180. */
typedef FieldSaveHeader FieldClass15B9C0Record;

/** Save header copy in FieldClass15B9C0's pointer list at 0x104C. */
typedef FieldSaveHeader FieldClass15B9C0Entry;

/**
 * Partial 0x1280-byte Field object, with vtable D_15B9C0 in main data. It names characters for the
 * message code through its FieldCharacterNames base.
 */
class FieldClass15B9C0 : public FieldCharacterNames, public FieldClass1DD400
{
public:
    /** @brief Clear the buffers and state, and allocate the 300-bit trophy flags. */
    FieldClass15B9C0();

    /** @brief Free the buffers and the list entries. */
    virtual ~FieldClass15B9C0();

    /**
     * @brief Get a character's name from the field runtime's name table.
     * @param index One-based character slot.
     * @return Stored name.
     */
    virtual char* get_character_name(s32 index);

    /**
     * @brief Perform no work.
     * @param arg Unused.
     */
    virtual void func_001DDB30(void* arg);

    u8 unk08[0x78];
    FieldSaveHeader unk80;
    FieldSaveHeader unk100;
    FieldClass15B9C0Record* unk180;
    u8 unk184[0x7C];
    FieldSaveHeader unk200;
    LibSystemSettings* unk280;
    LibCharacterRecord* unk284;
    u32 unk288;
    u32 unk28c;
    u32 unk290;
    u32 unk294;
    void* unk298;
    u32 unk29c;
    s32 unk2a0;
    s32 unk2a4;
    u8* unk2a8;
    u8* unk2ac;
    u8* unk2b0;
    u8* unk2b4;
    u8* unk2b8;
    u8 unk2bc[0xCC0];
    u8* unkF7C;
    LibIconSys* unkF80;
    u8* unkF84;
    LibCardFileBuffer unkF88[7];
    LibCardFileRequest unkFF8;
    u8 unk1008;
    u8 unk1009;
    u8 unk100a;
    char unk100b[0x40];
    u8 unk104b;
    FieldClass15B9F8 unk104c;
    s16 unk1058;
    s16 unk105a;
    s16 unk105c;
    s16 unk105e;
    u8 unk1060;
    u8 unk1061[3];
    u32 unk1064;
    u32 unk1068;
    u8 unk106c[4];
    s32 unk1070;
    u8 unk1074[0xC];
    FieldVec4A unk1080;
    float unk1090;
    float unk1094;
    s32 unk1098;
    u8 unk109c[4];
    u8 unk10a0;
    u8* unk10a4;
    u8 unk10a8[0x18];
    u8 unk10c0[0x40];
    u32 unk1100;
    u32 unk1104;
    u32 unk1108;
    u32 unk110c;
    u32 unk1110;
    u8 unk1114;
    u8* unk1118;
    u8* unk111c;
    void* unk1120;
    s32 unk1124;
    FieldRandomTable unk1128;
    s32 unk120c;
    u8 unk1210;
    u32 unk1214;
    u8 unk1218;
    u8 unk1219[5];
    u8 unk121e;
    u8* unk1220;
    LibTrophyFlags unk1224;
    u8 unk1244;
    u32 unk1248;
    u8 unk124c;
    u8 unk124d;
    s32 unk1250;
    void* unk1254;
    u8 unk1258[8];
    u8 unk1260[0x20];
};
#endif

#ifdef __cplusplus
/**
 * @brief Clear the file list and the memory card request.
 * @param object Object to clear.
 */
static inline void field_save_clear_files(FieldClass15B9C0* object)
{
    object->unkF88[0].name = 0;
    object->unkF88[0].data = 0;
    object->unkF88[0].size = 0;
    object->unkF88[0].offset = 0;
    object->unkF88[1].name = 0;
    object->unkF88[1].data = 0;
    object->unkF88[1].size = 0;
    object->unkF88[1].offset = 0;
    object->unkF88[2].name = 0;
    object->unkF88[2].data = 0;
    object->unkF88[2].size = 0;
    object->unkF88[2].offset = 0;
    object->unkF88[3].name = 0;
    object->unkF88[3].data = 0;
    object->unkF88[3].size = 0;
    object->unkF88[3].offset = 0;
    object->unkF88[4].name = 0;
    object->unkF88[4].data = 0;
    object->unkF88[4].size = 0;
    object->unkF88[4].offset = 0;
    object->unkF88[5].name = 0;
    object->unkF88[5].data = 0;
    object->unkF88[5].size = 0;
    object->unkF88[5].offset = 0;
    object->unkF88[6].name = 0;
    object->unkF88[6].data = 0;
    object->unkF88[6].size = 0;
    object->unkF88[6].offset = 0;
    object->unkFF8.directory = 0;
    object->unkFF8.file_count = 0;
    object->unkFF8.unk08 = 0;
    object->unkFF8.files = 0;
}

/**
 * @brief Store a name, with an optional suffix, in the object's 64-byte name buffer.
 * @param object Object owning the buffer.
 * @param name Name to copy; ignored when null or too long.
 * @param suffix Text appended after the name, or null.
 */
static inline void field_save_set_name(FieldClass15B9C0* object, const char* name, const char* suffix)
{
    if (strlen(name) + 1 <= sizeof(object->unk100b) && name)
    {
        memset_guess(object->unk100b, 0, sizeof(object->unk100b));
        strcpy_guess(object->unk100b, name);

        if (suffix)
        {
            strcat(object->unk100b, suffix);
        }
    }
}

/**
 * @brief Compute a CRC-32 (polynomial 0x04C11DB7, most significant bit first).
 * @param data Bytes.
 * @param size Byte count.
 * @return The CRC.
 */
static inline u32 save_crc32(const u8* data, s32 size)
{
    u32 crc = 0xFFFFFFFF;

    for (s32 i = 0; i < size; i++)
    {
        crc ^= data[i] << 24;

        for (s32 bit = 0; bit < 8; bit++)
        {
            if (crc & 0x80000000)
            {
                crc = (crc << 1) ^ 0x4C11DB7;
            }
            else
            {
                crc <<= 1;
            }
        }
    }

    return ~crc;
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Follow count list links from the object's first node.
 * @return The node reached, or null if traversal ends early.
 */
void* func_002F3250(void* object, s32 count);

/**
 * @brief Read a byte from the current global target.
 * @param object Field object; unused.
 * @return The target byte at offset 0x140.
 */
u8 func_002F2880(void* object);

#ifdef __cplusplus
/**
 * @brief Delete every node after the head node and reset the count.
 * @param list List to clear.
 */
void func_002F31D0(FieldCountedList* list);

/**
 * @brief Delete every entry of the object's pointer list and empty it.
 * @param object Object owning the list.
 */
void func_002F2890(FieldClass15B9C0* object);

/**
 * @brief Append a value at the tail of the list.
 * @param list List to extend.
 * @param value Value to append.
 */
void func_002F30A0(FieldCountedList* list, void* value);

/**
 * @brief Unlink and delete the node at an index.
 * @param list List to remove from.
 * @param index Zero-based node index.
 * @return One when the node existed, otherwise zero.
 */
s32 func_002F3130(FieldCountedList* list, s32 index);

/**
 * @brief Remove the first value from the list.
 * @param list List to take from.
 * @param value Receives the removed value.
 * @return One when a value was removed, otherwise zero.
 */
s32 func_002F3290(FieldCountedList* list, void** value);

/**
 * @brief Look up the resident entries and game state the object works with.
 * @param object Field object receiving the entries.
 * @return One when every entry was found, otherwise zero.
 */
s32 func_002F2740(FieldClass15B9C0* object);

/**
 * @brief Reset the list cursor and find the largest value at 0x3C among the list entries.
 * @param object Object owning the list.
 */
void func_002F2340(FieldClass15B9C0* object);

/**
 * @brief Get the object's memory card request.
 * @param object Field object.
 * @return Address of the request.
 */
LibCardFileRequest* func_002EF000(FieldClass15B9C0* object);

/**
 * @brief Load step run before a card transfer.
 * @param object Field object.
 * @return Nonzero when the transfer can start.
 */
u8 func_002EFFF0(FieldClass15B9C0* object);

/**
 * @brief Pack the object's data for saving: header with CRCs, a header copy, the save name and the write segments.
 * @param object Field object to save.
 * @return Always 1.
 */
u8 func_002F1B60(FieldClass15B9C0* object);

/**
 * @brief Fill the save header and write the save data after it.
 * @param object Field object to save.
 * @param data Save data buffer.
 * @return Byte count written.
 */
s32 func_002F17F0(FieldClass15B9C0* object, u8* data);

/**
 * @brief Fill the icon.sys buffer before saving with the extra files.
 * @param object Field object to save.
 * @return One.
 */
s32 func_002F0EF0(FieldClass15B9C0* object);

/**
 * @brief Encode or decode the save data in place (zero-run packing plus a seeded scramble).
 * @param object Field object to save.
 * @param data Save data buffer.
 * @param length Buffer size.
 * @param encode One to encode with a new seed, zero to decode with the stored one.
 * @return Resulting byte count, or -1 when the work buffer cannot be allocated.
 */
s32 func_002F0750(FieldClass15B9C0* object, u8* data, u32 length, u8 encode);
}
#endif

#endif
