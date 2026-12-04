#ifndef SO3_OVERLAYS_LIB_SAVE_DATA_H
#define SO3_OVERLAYS_LIB_SAVE_DATA_H

#include "types.h"
#include "main/item_category.h"
#include "main/main.h"
#include "include_asm.h"
#include "main/resident_data.h"
#include "main/sound.h"
#include "main/sound_stream.h"
#include "main/stream_thread.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_0013C6D0.h"
#include "sdk/main/libc_0013CA60.h"
#include "sdk/main/libkernl_00121940.h"
#include "clamp.h"
#include "main/system.h"
#include "main/input.h"
#include "overlays/lib/character.h"

#ifdef __cplusplus
struct LibClass1721B0;
struct LibTrophyFlags;
#else
typedef struct LibClass1721B0 LibClass1721B0;
typedef struct LibTrophyFlags LibTrophyFlags;
#endif

#define LIB_TROPHY_COUNT 300
#define LIB_TROPHY_RECORD_SIZE 0xF10
#ifdef __cplusplus

#define LIB_SETTINGS_GRID_SIZE 10
/** Node of a linked list of values; the head node holds no value. */
typedef struct LibValueNode
{
    void* value;
    struct LibValueNode* next;

    ~LibValueNode()
    {
    }
} LibValueNode;

/** Linked value list with its head node and value count. */
typedef struct LibValueList
{
    LibValueNode* head;
    s32 count;
} LibValueList;

/** Masks and sizes used when sealing the saved record. */
enum LibSealedRecordConstants
{
    LIB_RECORD_XOR_BYTE = 0xD7,
    LIB_RECORD_XOR_HALFWORD = 0xF393,
    LIB_RECORD_XOR_WORD = 0x7CE3C7F7,
    LIB_RECORD_ENCODED_TAIL_SIZE = 76,
    LIB_RECORD_CHECKSUM_KEY_FACTOR = 37
};

/**
 * @brief 0xB4-byte saved record that is kept XOR-encoded, with a checksum over the encoded bytes.
 * @note Only the encoding is known; the fields are still unnamed.
 */
typedef struct LibSealedRecord
{
    u8 unk00;
    u16 unk02;
    u32 unk04;
    u32 unk08;
    u32 unk0C;
    u32 unk10;
    u32 unk14;
    u32 unk18;
    u32 unk1C;
    u32 unk20;
    u32 unk24;
    u32 unk28;
    u32 unk2C;
    u32 unk30;
    u32 unk34;
    u32 unk38;
    u32 unk3C;
    u32 unk40;
    u32 unk44;
    u32 unk48;
    u32 unk4C;
    u32 unk50;
    u32 unk54;
    u32 unk58;
    u8 unk5C[8];
    u8 encoded_tail[LIB_RECORD_ENCODED_TAIL_SIZE];
    u16 checksum;
    u8 key;
    u8 sealed;
} LibSealedRecord;

/** Resident entry table keys of the saved system data. */
enum
{
    LIB_ENTRY_SYSTEM_SETTINGS = 1,
    LIB_ENTRY_RECORD_OUTPUTS = 2,
    LIB_ENTRY_RECORD_INPUTS = 3,
    LIB_ENTRY_08 = 8,
    LIB_ENTRY_PADDING = 9
};
#endif

typedef struct ByteSetterOwnertext_004095C0
{
    u8 unk00[0x6];
    u8 unk06;
    u8 unk07[0x1];
    u8 unk08;
    u8 unk09;
    u8 unk0a[0x16];
    s16 unk20;
    u8 unk22[0x10];
    u8 unk32;
    u8 unk33;
    u8 unk34[0x8A0];
    u8 unk8d4;
    u8 unk8d5[0x35];
    u8 unk90a;
} ByteSetterOwnertext_004095C0;

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Follow count list links from the object's first node.
 * @return The node reached, or null if traversal ends early.
 */
void* func_00411DD0(void* object, s32 count);

/**
 * @brief Report which memory card slots are ready.
 * @param object Save data manager.
 * @return Bit 0 for slot 1 and bit 1 for slot 2, or zero while the card isn't ready.
 */
u16 func_0040F0B0(LibClass1721B0* object);

/**
 * @brief Start a card operation in a mode on slot 0 or 1, resetting the transfer state.
 * @param object Save data manager.
 * @param slot Memory card slot, 0 or 1.
 * @param mode Operation mode stored in unk878; modes 6 and 14 clear extra state.
 * @return One when started; zero without a memory card or for another slot.
 */
s32 func_0040F110(LibClass1721B0* object, u16 slot, u16 mode);

/**
 * @brief Store unk20 and reset the transfer state; a negative value also frees the two buffers.
 * @param object Save data manager.
 * @param value New unk20.
 */
void func_0040F210(LibClass1721B0* object, s16 value);

/**
 * @brief Clear the two card files and point the file request at them.
 * @param object Save data manager.
 * @return One.
 */
s32 func_0040F2E0(LibClass1721B0* object);

/**
 * @brief Clear the icon.sys buffer, reallocate and clear the save data buffer and point the file request at both.
 * @param object Save data manager.
 * @return One.
 */
s32 func_0040F3E0(LibClass1721B0* object);

/**
 * @brief Fill the icon.sys buffer: header, background, lights, title and the save's icon file for all three views.
 * @param object Save data manager.
 * @return One.
 */
s32 func_0040F940(LibClass1721B0* object);

/**
 * @brief Clear the icon.sys buffer, allocate and clear the 0xB3B0-byte buffer and the save data buffer when missing,
 * and point the file request at all three.
 * @param object Save data manager.
 * @return One, or zero when an allocation fails.
 */
s32 func_0040E7F0(LibClass1721B0* object);

/** Store the byte at receiver offset 0x8D4. */
void func_0040FAF0(void* object, u8 value);

/** Store the byte at receiver offset 0x90A. */
void func_0040FB00(void* object, u8 value);

/**
 * @brief Clear the byte at receiver offset 0x8D4.
 * @param object Receiver.
 * @return The halfword at receiver offset 0x20.
 */
s16 func_0040FAE0(void* object);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

extern "C" {
/**
 * @brief Append a value at the tail of a list.
 * @param list List to extend.
 * @param value Value to append.
 */
void func_00411CC0(LibValueList* list, void* value);

/**
 * @brief Delete every node after the head node and reset the count.
 * @param list List to clear.
 */
void func_00411D50(LibValueList* list);
}

#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Compute the trophy flags' checksum from a seed: each flag, flipped by the seed's low bit, weighted by the
 *        next value of the seed sequence, plus the trophy key mixed with the final seed.
 * @param flags Trophy flags.
 * @param seed Seed.
 * @param checksum Receives the checksum.
 */
void lib_trophy_flags_checksum(LibTrophyFlags* flags, const u32* seed, u32* checksum);
#ifdef __cplusplus

/**
 * @brief Store a trophy record's checksum in its first word, then encode the record in place.
 * @param record Decoded record (LIB_TROPHY_RECORD_SIZE bytes).
 */
void lib_trophy_record_encode(void* record);
#endif

/**
 * @brief Compute the seeded checksum over a byte range.
 * @param seed Initial checksum seed.
 * @param data Bytes to checksum.
 * @param size Signed byte count.
 * @return Low sixteen bits of the resulting checksum.
 */
u16 lib_compute_checksum(u16 seed, const void* data, s32 size);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/** Value list with vtable D_001721E0 in main data. */
class LibClass1721E0 : public LibValueList
{
public:
    /** @brief Allocate the head node and start empty. */
    LibClass1721E0();

    /** @brief Delete every node, then the head node. */
    virtual ~LibClass1721E0();
};
/** Bit array whose bytes come before the vptr (vtable D_1721D0 in main data). */
class LibBitArray
{
public:
    s32 count;
    s32 size;
    u8* bytes;
    u8 borrowed;

    /** @brief Start with no bytes. */
    LibBitArray()
    {
        bytes = 0;
        borrowed = 0;
    }

    /** @brief Free the bytes unless they're borrowed. */
    virtual ~LibBitArray()
    {
        if (!borrowed)
        {
            delete[] bytes;
        }
    }

    /**
     * @brief Replace the bytes with new ones for a bit count.
     * @param bits Number of bits.
     */
    void resize(s32 bits)
    {
        if (!borrowed)
        {
            delete[] bytes;
        }

        count = bits;
        size = (bits + 7) >> 3;
        bytes = new (0) u8[size];
        borrowed = 0;
    }

    /** @brief Clear every byte. */
    void clear()
    {
        s32 total = size;

        for (s32 i = 0; i < total; i++)
        {
            bytes[i] = 0;
        }
    }
};

/** The battle trophy flags kept with the system settings, one bit per trophy, under their own checksum. */
struct LibTrophyFlags
{
    ~LibTrophyFlags()
    {
    }

    LibBitArray flags;
    s32 trophy_key;
    u32 checksum_seed;
    u32 checksum;
};

/** Partial 0x1C8-byte system settings (resident entry 1), with option bits and two checksummed blocks. */
struct LibSystemSettings
{
    LibSystemSettings()
    {
    }

    u16 confirm_buttons;
    u16 cancel_buttons;
    u16 alternate_buttons;
    u16 extra_buttons;
    u16 unk08[4];
    u32 unk10[4];
    u8 unk20;
    u8 unk21;
    u8 unk22;
    u8 unk23;
    u8 unk24_low : 2;
    u8 unk24_mid : 2;
    u8 unk24_bit4 : 1;
    u8 vibration : 1;
    u8 unk24_bit6 : 1;
    u8 event_skip : 1;
    u8 unk25_low : 1;
    u8 unk25_bit1 : 1;
    u8 voice_mode : 2;
    u8 continue_selected : 2;
    u8 unk25_bit6 : 1;
    u8 unk25_bit7 : 1;
    u8 checksum_start;
    u8 unk27;
    u8 difficulty;
    u8 unk29[3];
    u32 unk2C;
    u32 unk30;
    u32 encoded_fol;
    u32 unk38;
    u32 unk3C;
    u8 unk40[LIB_SETTINGS_GRID_SIZE][LIB_SETTINGS_GRID_SIZE];
    u16 checksum;
    u16 key;
    LibFactorCounts factor_counts;
    LibSealedRecord sealed_record;
    u32 unk188;
    u8 widescreen;
    u8 unk18D;
    u8 sound_output;
    u8 unk18F;
    float speaker_angles[4];
    u8 extra_checksum_start;
    u8 universe_unlocked;
    u8 fourth_dimension_unlocked;
    u8 color_unlock_level;
    u16 extra_checksum;
    u16 extra_key;
    LibTrophyFlags trophy_flags;
};
#endif

#endif
