#include "include_asm.h"
#include "overlays/lib/scratchpad_texture_cache.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/widget_aggregate.h"
#include "main/resident_data.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/movie_player.h"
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
#include "overlays/lib/memory_card.h"
#include "overlays/lib/character_record.h"
#include "main/system.h"
#include "main/input.h"

#define LIB_ICON_SYS_SIZE 0x3C4
#define LIB_SAVE_DATA_SIZE 0x11ABA2

/** Partial save data manager with vtable D_1721B0 in main data: a memory card, its card files and their request. */
/** Settings the save data keeps outside the system settings' checksums. */
struct LibSaveOptions
{
    u8 widescreen;
    u8 sealed_flag;
    u8 extra_flag;
    u8 universe_unlocked;
    u8 unk18D;
    u8 sound_output;
    u8 unk06[2];
    float speaker_angles[4];
};

/** Start of the save data: the CRCs that check it and the other save files. */
struct LibSaveDataHeader
{
    char title[0x10];
    u32 data_crc;
    u32 extra_data_crc;
    u32 icon_sys_crc;
    u32 unk980_crc;
};

/**
 * @brief Compute a CRC-32 (polynomial 0x04C11DB7, most significant bit first).
 * @param data Bytes.
 * @param size Byte count.
 * @return The CRC.
 */
static inline u32 lib_crc32(const u8* data, s32 size)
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

struct LibClass1721B0 : public LibListObject
{
    /** @brief Start idle with no card, empty file and ID lists, and the save directory name. */
    LibClass1721B0();

    /** @brief Free the flag storage and the value list, then detach. */
    virtual ~LibClass1721B0();

    /**
     * @brief Report the list kind.
     * @return Four.
     */
    virtual s32 get_default_list_kind();

    /** @brief Free the buffers and the memory card object, then queue this object for release. */
    virtual void destroy();

    /** @brief Run the save. */
    virtual void update();

    LibMemoryCard* card;
    s16 unk18;
    s16 unk1a;
    s16 unk1c;
    s16 unk1e;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    u8 unk26[2];
    LibSystemSettings* settings;
    LibClass1721E0 values;
    u16 id_count;
    s16 ids[0x21];
    u8* unk7c;
    LibIconSys* icon_sys;
    LibCardFileBuffer files[37];
    LibCardFileRequest request;
    u8 unk2e4[0x4B4];
    u8* unk798;
    u8* unk79c;
    char directory[0x40];
    u8 entry_buffer[0x80];
    LibCardDirectoryEntry* entry;
    LibBitArray flags;
    u16 unk878;
    s16 unk87a;
    s32 result;
    u8 unk880;
    u8 unk881[3];
    u8* unk884;
    s32 unk888;
    u8 unk88c[0x40];
    u8 unk8cc;
    u8 unk8cd[3];
    u32 unk8d0;
    u8 unk8d4;
    u8 unk8d5[3];
    LibIconSys* unk8d8;
    u8 unk8dc[0x2E];
    u8 unk90a;
    u8 unk90b;
    u8 unk90c[4];
    u8* unk910;
    LibSaveOptions options;
    LibSaveDataHeader header;
    u8 unk94c[0x20];
    s32 unk96c;
    u8 unk970;
    u8 unk971[3];
    s32 unk974;
    u32 unk978;
    s32 unk97c;
    u8* unk980;
    u32 unk984;
    u32 unk988;
    u8 unk98c;
};

/** The icon.sys file name. */
extern "C" char D_004EC440[];

extern "C" char D_004EC3C0[];

extern "C" const char D_004EC340[];

extern "C" const char D_005056E0[];

extern "C" const u8 D_004EC480[];

extern "C" const u8 D_004EC4C0[];

extern "C" const u8 D_004EC4F0[];

extern "C" const u8 D_004EC520[];

extern "C" char D_004EC400[];

/**
 * @brief Free a byte array and clear the pointer to it.
 * @param bytes Pointer to the array, or to null.
 */
static inline void delete_array(u8*& bytes)
{
    if (bytes != 0)
    {
        delete[] bytes;
        bytes = 0;
    }
}

/**
 * @brief Report the list kind.
 * @return Four.
 */
s32 LibClass1721B0::get_default_list_kind()
{
    return 4;
}

extern "C" const char D_004EC300[];

/**
 * @brief Read whether the settings' sealed record has its first byte set, when the record passes its checksum.
 * @param settings System settings.
 * @return Whether the decoded byte is set; zero when the checksum fails.
 */
static inline u8 lib_settings_sealed_flag(LibSystemSettings* settings)
{
    if (settings->sealed_record.checksum != lib_compute_checksum(settings->sealed_record.key * LIB_RECORD_CHECKSUM_KEY_FACTOR, &settings->sealed_record, (u8*)&settings->sealed_record.checksum - (u8*)&settings->sealed_record))
    {
        return 0;
    }

    return (settings->sealed_record.unk00 ^ LIB_RECORD_XOR_BYTE) != 0;
}

/**
 * @brief Read the first byte of the settings' extra protected block when the block passes its checksum.
 * @param settings System settings.
 * @return The byte, or zero when the checksum fails.
 */
static inline u8 lib_settings_extra_flag(LibSystemSettings* settings)
{
    u8* data = &settings->extra_checksum_start;

    if (settings->extra_checksum != lib_compute_checksum(settings->extra_key, data, (u8*)&settings->extra_checksum - data))
    {
        return 0;
    }

    return settings->extra_checksum_start;
}

/**
 * @brief Check whether Universe difficulty is unlocked, trusting the flag only when its checksum passes.
 * @param settings System settings.
 * @return The unlock flag, or zero when the checksum fails.
 */
static inline u8 lib_settings_universe_unlocked(LibSystemSettings* settings)
{
    u8* data = &settings->extra_checksum_start;

    if (settings->extra_checksum != lib_compute_checksum(settings->extra_key, data, (u8*)&settings->extra_checksum - data))
    {
        return 0;
    }

    return settings->universe_unlocked;
}

/**
 * @brief Build the save data: clear its buffer, copy the options from the settings, and fill the header with the title
 * and the CRCs of the options, icon.sys and the extra file (or the loaded ones when there's nothing to compute).
 * @param object Save data manager.
 * @return One, or zero without settings.
 */
extern "C" s32 func_0040E3B0(LibClass1721B0* object)
{
    if (!object->settings)
    {
        return 0;
    }

    if (!object->unk910)
    {
        object->unk910 = new (0) u8[object->unk96c];
    }

    memset_guess(object->unk910, 0, object->unk96c);
    memset_guess(&object->options, 0, object->unk978);
    object->options.widescreen = object->settings->widescreen;
    object->options.sealed_flag = lib_settings_sealed_flag(object->settings);
    object->options.extra_flag = lib_settings_extra_flag(object->settings);
    object->options.universe_unlocked = lib_settings_universe_unlocked(object->settings);
    object->options.unk18D = object->settings->unk18D;
    object->options.sound_output = object->settings->sound_output;
    object->options.speaker_angles[0] = object->settings->speaker_angles[0];
    object->options.speaker_angles[1] = object->settings->speaker_angles[1];
    object->options.speaker_angles[2] = object->settings->speaker_angles[2];
    object->options.speaker_angles[3] = object->settings->speaker_angles[3];
    memcpy_guess(object->unk910 + (u8)object->unk974, &object->options, object->unk978);
    memset_guess(&object->header, 0, object->unk974);
    strcpy_guess(object->header.title, D_004EC300);
    object->header.extra_data_crc = lib_crc32(reinterpret_cast<u8*>(&object->options), object->unk978);

    if (object->icon_sys && object->unk98c == 1)
    {
        object->header.icon_sys_crc = lib_crc32(reinterpret_cast<u8*>(object->icon_sys), sizeof(LibIconSys));
    }
    else if (object->unk970)
    {
        object->header.icon_sys_crc = object->unk984;
    }
    else
    {
        object->header.icon_sys_crc = 0;
    }

    if (object->unk7c)
    {
        object->header.unk980_crc = lib_crc32(object->unk7c, 0xB3B0);
    }
    else if (object->unk970)
    {
        object->header.unk980_crc = object->unk988;
    }
    else
    {
        object->header.unk980_crc = 0;
    }

    object->header.data_crc = lib_crc32(reinterpret_cast<u8*>(&object->header), object->unk974);
    memcpy_guess(object->unk910, &object->header, object->unk974);
    return 1;
}

/**
 * @brief Clear the icon.sys buffer, allocate and clear the 0xB3B0-byte buffer and the save data buffer when missing,
 * and point the file request at all three.
 * @param object Save data manager.
 * @return One, or zero when an allocation fails.
 */
s32 func_0040E7F0(LibClass1721B0* object)
{
    if (object->icon_sys)
    {
        memset_guess(object->icon_sys, 0, LIB_ICON_SYS_SIZE);
    }

    u32 size = object->unk974 + object->unk978;

    if (object->unk79c == 0)
    {
        object->unk79c = new (0) u8[size];

        if (object->unk79c == 0)
        {
            return 0;
        }
    }

    if (object->unk79c)
    {
        memset_guess(object->unk79c, 0, size);
    }

    if (object->unk980 == 0)
    {
        object->unk980 = new (0) u8[0xB3B0];

        if (object->unk980 == 0)
        {
            return 0;
        }
    }

    if (object->unk980)
    {
        memset_guess(object->unk980, 0, 0xB3B0);
    }

    object->files[0].name = D_004EC440;
    object->files[0].data = object->icon_sys;
    object->files[0].size = LIB_ICON_SYS_SIZE;
    object->files[0].offset = 0;
    object->files[1].name = D_004EC3C0;
    object->files[1].data = object->unk980;
    object->files[1].size = 0xB3B0;
    object->files[1].offset = 0;
    object->files[2].name = object->directory;
    object->files[2].data = object->unk79c;
    object->files[2].size = size;
    object->files[2].offset = 0;
    object->request.directory = object->directory;
    object->request.file_count = 3;
    object->request.unk08 = 0;
    object->request.files = object->files;
    object->unk1a = 0;
    return 1;
}

/**
 * @brief Check the loaded save data, icon.sys and the 0xB3B0-byte buffer against the CRCs in the save data's header,
 * keeping the last two CRCs.
 * @param object Save data manager.
 * @return One when every CRC matches.
 */
extern "C" s32 func_0040E930(LibClass1721B0* object)
{
    LibSaveDataHeader* header = reinterpret_cast<LibSaveDataHeader*>(object->unk79c);

    if (!header)
    {
        return 0;
    }

    if (!object->icon_sys)
    {
        return 0;
    }

    if (!object->unk980)
    {
        return 0;
    }

    u32 data_crc = header->data_crc;
    u32 extra_data_crc = header->extra_data_crc;
    u32 icon_sys_crc = header->icon_sys_crc;
    u32 unk980_crc = header->unk980_crc;
    header->data_crc = 0;

    if (data_crc != lib_crc32(object->unk79c, object->unk974))
    {
        return 0;
    }

    if (extra_data_crc != lib_crc32(object->unk79c + object->unk974, object->unk978))
    {
        return 0;
    }

    if (icon_sys_crc == 0)
    {
        return 0;
    }

    u32 icon_crc = lib_crc32(reinterpret_cast<u8*>(object->icon_sys), sizeof(LibIconSys));

    if (icon_sys_crc != icon_crc)
    {
        return 0;
    }

    if (unk980_crc == 0)
    {
        return 0;
    }

    u32 unk980_check = lib_crc32(object->unk980, object->unk97c);

    if (unk980_crc != unk980_check)
    {
        return 0;
    }

    object->unk984 = icon_crc;
    object->unk988 = unk980_check;
    return 1;
}

/**
 * @brief Record in the settings' unk25_bit6 and unk18D whether the loaded trophy flags were valid.
 * @param object Save data manager.
 * @param value Whether the checksum held.
 */
static inline void set_trophy_flags_valid(LibClass1721B0* object, bool value)
{
    if (object->settings)
    {
        object->settings->unk25_bit6 = value;
    }

    if (object->settings)
    {
        object->settings->unk18D = value;
    }
}

/**
 * @brief Copy the trophy flags, trophy key and checksum out of the loaded save data into the settings, record in the
 * settings whether their checksum holds, and free the save data.
 * @param object Save data manager.
 * @return Whether the checksum holds; zero when no save data is loaded.
 */
extern "C" s32 func_0040EC10(LibClass1721B0* object)
{
    u8* data = object->unk79c;

    if (!data)
    {
        return 0;
    }

    s32 valid;

    if (*reinterpret_cast<s32*>(data) == 0)
    {
        valid = 0;
    }
    else
    {
        u8* source = data + 0x4B4;
        LibTrophyFlags* flags = &object->settings->trophy_flags;
        u8 bits[(LIB_TROPHY_COUNT + 7) / 8];
        memset_guess(bits, 0, sizeof(bits));
        memcpy_guess(bits, source, sizeof(bits));

        for (s32 i = 0; i < LIB_TROPHY_COUNT; i++)
        {
            u32 byte = (u32)i >> 3;
            u32 bit = i & 7;

            if (bits[i / 8] & (1 << (i % 8)))
            {
                flags->flags.bytes[byte] |= 1LL << bit;
            }
            else
            {
                flags->flags.bytes[byte] &= ~(1LL << bit);
            }
        }

        flags->trophy_key = *reinterpret_cast<s32*>(data);
        memcpy_guess(&flags->checksum_seed, source + sizeof(bits), 8);
        u32 seed = flags->checksum_seed;
        u32 checksum;
        lib_trophy_flags_checksum(flags, &seed, &checksum);
        valid = flags->checksum == checksum;
    }

    if (valid)
    {
        set_trophy_flags_valid(object, true);
    }
    else
    {
        set_trophy_flags_valid(object, false);
    }

    if (object->unk79c)
    {
        delete[] object->unk79c;
        object->unk79c = 0;
    }

    return valid;
}

/**
 * @brief Check the trophy flags against their stored checksum.
 * @param flags Trophy flags.
 * @return Nonzero when the checksum holds.
 */
static inline s32 lib_trophy_flags_checksum_holds(LibTrophyFlags* flags)
{
    u32 seed = flags->checksum_seed;
    u32 checksum;
    lib_trophy_flags_checksum(flags, &seed, &checksum);
    return flags->checksum == checksum;
}

/**
 * @brief Copy the settings' trophy flags with their checksum seed and checksum into the trophy buffer when their
 * checksum holds and their trophy key matches the save's; otherwise clear the flags.
 * @param object Save data manager.
 * @return One when the buffer was filled.
 */
extern "C" s32 func_0040EE30(LibClass1721B0* object)
{
    LibTrophyFlags* flags = &object->settings->trophy_flags;

    if (!flags)
    {
        return 0;
    }

    if (!flags)
    {
        return 0;
    }

    if (!lib_trophy_flags_checksum_holds(flags))
    {
        flags->flags.clear();
        return 0;
    }

    memset_guess(object->unk2e4, 0, sizeof(object->unk2e4));
    *reinterpret_cast<s32*>(object->unk2e4) = flags->trophy_key;

    if (*reinterpret_cast<s32*>(object->unk2e4) != *reinterpret_cast<s32*>(object->unk88c))
    {
        return 0;
    }

    object->unk888 = flags->flags.size;
    u32* seal = &flags->checksum_seed;
    u8* bytes = flags->flags.bytes;

    if (object->unk884 == 0)
    {
        object->unk884 = new (0) u8[object->unk888 + 8];
    }

    if (!object->unk884)
    {
        return 0;
    }

    memcpy_guess(object->unk884, bytes, object->unk888);
    memcpy_guess(object->unk884 + object->unk888, seal, 8);
    return 1;
}

/**
 * @brief Append a value and its ID.
 * @param object Receiver.
 * @param value Value to append; null is refused.
 * @param id ID, 0 to 299.
 * @return One when both were added, otherwise zero.
 */
extern "C" s32 func_0040F020(LibClass1721B0* object, void* value, s32 id)
{
    if (id < 0)
    {
        return 0;
    }

    if (id >= 300)
    {
        return 0;
    }

    if (value == 0)
    {
        return 0;
    }

    func_00411CC0(&object->values, value);
    object->ids[object->id_count] = id;
    object->id_count++;
    return 1;
}

/**
 * @brief Report which memory card slots are ready.
 * @param object Save data manager.
 * @return Bit 0 for slot 1 and bit 1 for slot 2, or zero while the card isn't ready.
 */
u16 func_0040F0B0(LibClass1721B0* object)
{
    LibMemoryCard* card = object->card;

    if (!card->ready)
    {
        return 0;
    }

    u16 mask = 0;
    LibMemoryCardSlot* slots = card->slots;

    if (slots[0].card_state == LIB_MEMORY_CARD_STATE_READY)
    {
        mask |= 0x1;
    }

    if (slots[1].card_state == LIB_MEMORY_CARD_STATE_READY)
    {
        mask |= 0x2;
    }

    return mask;
}

/**
 * @brief Start a card operation in a mode on slot 0 or 1, resetting the transfer state.
 * @param object Save data manager.
 * @param slot Memory card slot, 0 or 1.
 * @param mode Operation mode stored in unk878; modes 6 and 14 clear extra state.
 * @return One when started; zero without a memory card or for another slot.
 */
s32 func_0040F110(LibClass1721B0* object, u16 slot, u16 mode)
{
    if (object->card == 0)
    {
        return 0;
    }

    bool valid;

    if (slot != 0 && slot != 1)
    {
        valid = false;
    }
    else
    {
        valid = true;
    }

    if (!valid)
    {
        return 0;
    }

    if (object->unk90b == 1 && object->unk20 == 4 && mode == 16)
    {
        object->unk970 = 1;
    }
    else
    {
        object->unk970 = 0;
        object->unk984 = 0;
        object->unk988 = 0;
    }

    object->unk878 = mode;
    object->unk1c = slot;
    object->unk1e = -1;
    object->unk18 = 0;
    object->unk20 = 0;
    object->unk22 = 0;
    object->unk24 = 0;
    object->unk87a = 0;

    if (mode == 6)
    {
        object->unk880 = 0;
        object->unk8d0 = 0;
    }

    if (mode == 14)
    {
        object->unk8cd[slot] = 0;
    }

    return 1;
}

/**
 * @brief Store unk20 and reset the transfer state; a negative value also frees the two buffers.
 * @param object Save data manager.
 * @param value New unk20.
 */
void func_0040F210(LibClass1721B0* object, s16 value)
{
    object->unk20 = value;
    object->unk18 = 0;
    object->unk1c = -1;
    object->unk87a = 1;

    if (object->unk878 == 6)
    {
        if (object->unk20 > 0)
        {
            if (object->unk880)
            {
                object->unk880 = 0;
            }
            else
            {
                object->unk880 = 1;
            }
        }
        else
        {
            object->unk880 = 0;
        }
    }

    if (value < 0)
    {
        if (object->unk798 != 0)
        {
            delete_array(object->unk798);
        }

        if (object->unk79c != 0)
        {
            delete_array(object->unk79c);
        }
    }
}

/**
 * @brief Clear the two card files and point the file request at them.
 * @param object Save data manager.
 * @return One.
 */
s32 func_0040F2E0(LibClass1721B0* object)
{
    for (s32 i = 0; i < 0x40; i++)
    {
        object->unk88c[i] = 0;
    }

    object->files[0].name = object->directory;
    object->files[0].data = object->unk88c;
    object->files[0].size = 0x40;
    object->files[0].offset = 0;

    for (s32 i = 0; i < sizeof(object->unk8dc); i++)
    {
        object->unk8dc[i] = 0;
    }

    object->files[1].name = object->directory;
    object->files[1].data = object->unk8dc;
    object->files[1].size = 0x2E;
    object->files[1].offset = 0x4B4;
    object->request.directory = object->directory;
    object->request.file_count = 2;
    object->request.unk08 = 0;
    object->request.files = object->files;
    object->unk1a = 0;
    return 1;
}

/**
 * @brief Clear the icon.sys buffer, reallocate and clear the save data buffer and point the file request at both.
 * @param object Save data manager.
 * @return One.
 */
s32 func_0040F3E0(LibClass1721B0* object)
{
    if (object->icon_sys)
    {
        memset_guess(object->icon_sys, 0, LIB_ICON_SYS_SIZE);
    }

    if (object->unk798 != 0)
    {
        delete_array(object->unk798);
    }

    if (object->unk79c != 0)
    {
        delete_array(object->unk79c);
    }

    if (object->unk79c == 0)
    {
        object->unk79c = new (0) u8[LIB_SAVE_DATA_SIZE];
    }

    memset_guess(object->unk79c, 0, LIB_SAVE_DATA_SIZE);
    object->files[0].name = D_004EC440;
    object->files[0].data = object->icon_sys;
    object->files[0].size = LIB_ICON_SYS_SIZE;
    object->files[0].offset = 0;
    object->files[1].name = object->directory;
    object->files[1].data = object->unk79c;
    object->files[1].size = LIB_SAVE_DATA_SIZE;
    object->files[1].offset = 0;
    object->request.directory = object->directory;
    object->request.file_count = 2;
    object->request.unk08 = 0;
    object->request.files = object->files;
    object->unk1a = 0;
    return 1;
}

/**
 * @brief Point the file request at the save's files for writing: the two header blocks, one trophy record per listed
 * ID, the trophy flags, the extra file and icon.sys.
 * @param object Save data manager.
 * @return One, or zero without a memory card or when the trophy flags don't check out.
 */
extern "C" s32 func_0040F4F0(LibClass1721B0* object)
{
    if (!object->card)
    {
        return 0;
    }

    u8 ready = func_0040EE30(object);

    if (!ready)
    {
        return 0;
    }

    func_00432710(object->card, 2);
    func_0040F940(object);
    object->files[0].name = object->directory;
    object->files[0].data = object->unk88c;
    object->files[0].size = 0x40;
    object->files[0].offset = 0;
    object->files[1].name = object->directory;
    object->files[1].data = object->unk884;
    object->files[1].size = 0x2E;
    object->files[1].offset = 0x4B4;

    for (s32 i = 0; i < object->id_count; i++)
    {
        object->files[i + 2].name = object->directory;
        object->files[i + 2].data = *static_cast<void**>(func_00411DD0(&object->values, i));
        object->files[i + 2].size = LIB_TROPHY_RECORD_SIZE;
        object->files[i + 2].offset = object->ids[i] * LIB_TROPHY_RECORD_SIZE + 0x4E2;
    }

    object->files[object->id_count + 2].name = object->directory;
    object->files[object->id_count + 2].data = object->unk2e4;
    object->files[object->id_count + 2].size = sizeof(object->unk2e4);
    object->files[object->id_count + 2].offset = 0;
    object->files[object->id_count + 3].name = D_004EC400;
    object->files[object->id_count + 3].data = object->unk7c;
    object->files[object->id_count + 3].size = 0x7F16;
    object->files[object->id_count + 3].offset = 0;
    object->files[object->id_count + 4].name = D_004EC440;
    object->files[object->id_count + 4].data = object->icon_sys;
    object->files[object->id_count + 4].size = LIB_ICON_SYS_SIZE;
    object->files[object->id_count + 4].offset = 0;
    object->request.directory = object->directory;
    object->request.file_count = object->id_count + 5;
    object->request.unk08 = 0;
    object->request.files = object->files;
    object->unk1a = 0;
    return 1;
}

/** One encoded trophy record. */
struct LibTrophyRecordBuffer
{
    u8 bytes[LIB_TROPHY_RECORD_SIZE];
};

/**
 * @brief Build a fresh save: free the old buffers, fill a new save data buffer with the trophy key and 300 copies of
 * an empty trophy record, and point the file request at the four save files.
 * @param object Save data manager.
 * @return One, or zero without a memory card or when the allocation fails.
 */
extern "C" s32 func_0040F740(LibClass1721B0* object)
{
    if (!object->card)
    {
        return 0;
    }

    func_00432710(object->card, 0x202);
    func_0040F940(object);

    if (object->unk798 != 0)
    {
        delete_array(object->unk798);
    }

    if (object->unk79c != 0)
    {
        delete_array(object->unk79c);
    }

    if (!object->unk798)
    {
        object->unk798 = new (0) u8[0x11ABA2];
    }

    if (!object->unk798)
    {
        return 0;
    }

    memset_guess(object->unk798, 0, 0x11ABA2);
    s32 key = object->settings->trophy_flags.trophy_key;
    memcpy_guess(object->unk798, &key, sizeof(key));
    LibTrophyRecordBuffer* record = new (0) LibTrophyRecordBuffer;
    memset_guess(record, 0, sizeof(*record));
    lib_trophy_record_encode(record);
    u8* copy = object->unk798 + 0x4E2;

    for (s32 i = 0; i < LIB_TROPHY_COUNT; i++)
    {
        memcpy_guess(copy, record, sizeof(*record));
        copy += sizeof(*record);
    }

    delete record;
    object->files[0].name = D_004EC440;
    object->files[0].data = object->unk8d8;
    object->files[0].size = LIB_ICON_SYS_SIZE;
    object->files[0].offset = 0;
    object->files[1].name = object->directory;
    object->files[1].data = object->unk798;
    object->files[1].size = 0x11ABA2;
    object->files[1].offset = 0;
    object->files[2].name = D_004EC400;
    object->files[2].data = object->unk7c;
    object->files[2].size = 0x7F16;
    object->files[2].offset = 0;
    object->files[3].name = D_004EC440;
    object->files[3].data = object->icon_sys;
    object->files[3].size = LIB_ICON_SYS_SIZE;
    object->files[3].offset = 0;
    object->request.directory = object->directory;
    object->request.file_count = 4;
    object->request.unk08 = 0;
    object->request.files = object->files;
    object->unk1a = 0;
    return 1;
}

/**
 * @brief Fill the icon.sys buffer: header, background, lights, title and the save's icon file for all three views.
 * @param object Save data manager.
 * @return One.
 */
extern "C" s32 func_0040F940(LibClass1721B0* object)
{
    if (object->icon_sys)
    {
        memset_guess(object->icon_sys, 0, LIB_ICON_SYS_SIZE);
    }

    object->icon_sys->magic[0] = 'P';
    object->icon_sys->magic[1] = 'S';
    object->icon_sys->magic[2] = '2';
    object->icon_sys->magic[3] = 'D';
    char title[sizeof(object->icon_sys->title)];
    char unused[sizeof(object->icon_sys->title)];
    memset_guess(title, 0, sizeof(title));
    memset_guess(unused, 0, sizeof(unused));
    strcpy_guess(title, D_004EC340);
    strcat(title, D_005056E0);
    strcpy_guess(object->icon_sys->title, title);
    object->icon_sys->title_line_offset = 10;
    object->icon_sys->background_alpha = 0x40;
    memcpy_guess(object->icon_sys->background_colors, D_004EC480, sizeof(object->icon_sys->background_colors));
    memcpy_guess(object->icon_sys->light_directions, D_004EC4C0, sizeof(object->icon_sys->light_directions));
    memcpy_guess(object->icon_sys->light_colors, D_004EC4F0, sizeof(object->icon_sys->light_colors));
    memcpy_guess(object->icon_sys->ambient_color, D_004EC520, sizeof(object->icon_sys->ambient_color));
    memcpy_guess(object->icon_sys->list_icon, D_004EC400, strlen(D_004EC400));
    memcpy_guess(object->icon_sys->copy_icon, D_004EC400, strlen(D_004EC400));
    memcpy_guess(object->icon_sys->delete_icon, D_004EC400, strlen(D_004EC400));
    return 1;
}

/**
 * @brief Clear the byte at receiver offset 0x8D4.
 * @param object Receiver.
 * @return The halfword at receiver offset 0x20.
 */
s16 func_0040FAE0(void* object)
{
    ByteSetterOwnertext_004095C0* receiver = static_cast<ByteSetterOwnertext_004095C0*>(object);
    receiver->unk8d4 = 0;
    return receiver->unk20;
}

/** Store the byte at receiver offset 0x8D4. */
void func_0040FAF0(void* object, u8 value)
{
    ByteSetterOwnertext_004095C0* receiver = static_cast<ByteSetterOwnertext_004095C0*>(object);
    receiver->unk8d4 = value;
}

/** Store the byte at receiver offset 0x90A. */
void func_0040FB00(void* object, u8 value)
{
    ByteSetterOwnertext_004095C0* receiver = static_cast<ByteSetterOwnertext_004095C0*>(object);
    receiver->unk90a = value;
}

extern "C" s16 func_004110C0(LibClass1721B0* object);

extern "C" s16 func_00411250(LibClass1721B0* object);

/** Directory name the save data lives in. */
extern "C" const char D_004EC2C0[];

/** Suffix appended to the directory name. */
extern "C" const char D_00505700[];

/** Suffix appended to the directory name for the save check. */
extern "C" const char D_00505708[];

/**
 * @brief Join two strings into a buffer when they fit, leaving the buffer alone otherwise.
 * @param buffer Destination.
 * @param size Size of the destination.
 * @param first First string, or null to do nothing.
 * @param second String appended to the first, or null.
 */
static inline void lib_join_name(char* buffer, u32 size, const char* first, const char* second)
{
    if (first != 0 && strlen(first) + strlen(second) + 1 <= size)
    {
        memset_guess(buffer, 0, size);
        strcpy_guess(buffer, first);

        if (second != 0)
        {
            strcat(buffer, second);
        }
    }
}

/**
 * @brief Run the next step of the card file transfer: start it, then poll for its result.
 * @param object Save data manager.
 * @return One once the transfer has finished, zero while it runs, -1 without a card or between steps.
 */
static inline s16 lib_save_transfer(LibClass1721B0* object)
{
    s16 status = -1;

    if (object->card)
    {
        switch (object->unk1a)
        {
        case 0:
            status = lib_memory_card_start_transfer(object->card, object->unk1c, &object->request);

            if (status == 0)
            {
                object->unk1a++;
            }

            break;
        case 1:
            status = lib_memory_card_get_result(object->card, object->unk1c, &object->result);

            if (status != 0 && status == 1)
            {
                object->unk1a = -1;
            }

            break;
        }
    }

    return status;
}

/**
 * @brief Point the write request at the save directory and the save file, when there's a card.
 * @param object Save data manager.
 * @return Whether the request was set up.
 */
static inline bool lib_save_prepare_write(LibClass1721B0* object)
{
    if (!object->card)
    {
        return false;
    }

    func_0040E3B0(object);
    object->files[0].name = object->directory;
    object->files[0].data = object->unk910;
    object->files[0].size = object->unk96c;
    object->files[0].offset = 0;
    object->request.directory = object->directory;
    object->request.file_count = 1;
    object->request.unk08 = 0;
    object->request.files = object->files;
    object->unk1a = 0;
    return true;
}

/** @brief Run the save. */
void LibClass1721B0::update()
{
    if (settings && card && card->ready && unk1c != -1)
    {
        s32 state = unk1e;

        if (unk87a != 1)
        {
            state = (s16)card->slots[unk1c].card_state;

            if (unk1e != state)
            {
                unk1e = state;
                unk18 = 1;
                return;
            }
        }

        switch ((u16)unk18)
        {
        case 0:
            break;
        case 1:
            if (state != 2)
            {
                func_0040F210(this, -10);
                break;
            }

            // TODO: Casting the s16 slot index is what makes the reused index sign-extend; find the original form.
            unk22 = card->slots[(s16)unk1c].formatted;

            if (unk22 == 0)
            {
                if (unk878 == 0xE)
                {
                    unk1a = 0;
                    unk18 = 0xE;
                    break;
                }

                func_0040F210(this, -2);
                break;
            }

            unk24 = card->slots[unk1c].free_space;
            unk18 = 2;
            unk8d0 = 0;
            break;
        case 2:
            if (unk90b == 1)
            {
                lib_join_name(directory, sizeof(directory), D_004EC2C0, D_00505708);
            }

            if ((s16)lib_memory_card_probe_file(card, unk1c, directory, 0, 1, reinterpret_cast<u8*>(entry)) != -1)
            {
                unk18 = 3;
            }

            break;
        case 3:
        {
            s16 status = lib_memory_card_get_result(card, unk1c, &result);

            if (status == 0)
            {
                break;
            }

            if (status != 1)
            {
                break;
            }

            if (unk90b == 0)
            {
                if (result >= 0)
                {
                    unk8d0 = result;

                    if (unk878 == 6)
                    {
                        if (result == 0)
                        {
                            if (!unk880)
                            {
                                if (unk24 < 0x4B0)
                                {
                                    func_0040F210(this, -3);
                                    break;
                                }

                                func_0040F210(this, 1);
                                break;
                            }

                            func_0040F740(this);
                            unk18 = 8;
                            break;
                        }

                        if (!unk880)
                        {
                            func_0040F2E0(this);
                            func_00431730(card);
                            func_004317B0(card, 1);
                            unk18 = 0x90;
                            break;
                        }

                        unk18 = 0xA;
                        break;
                    }

                    if (unk878 == 0xA)
                    {
                        if (result == 0)
                        {
                            s32 count = 0;

                            for (s32 i = 0; i < 300; i++)
                            {
                                if ((settings->trophy_flags.flags.bytes[(u32)i >> 3] >> (i & 7)) & 1)
                                {
                                    count++;
                                }

                                if (count > 2)
                                {
                                    func_0040F210(this, -11);
                                    return;
                                }
                            }

                            if (!unk880)
                            {
                                func_0040F210(this, 1);
                                break;
                            }

                            func_0040F740(this);
                            unk18 = 8;
                            break;
                        }

                        if (!unk880)
                        {
                            func_0040F210(this, 2);
                            break;
                        }

                        unk18 = 0xA;
                        break;
                    }

                    if (unk878 == 0xC)
                    {
                        if (result == 0)
                        {
                            func_0040F210(this, -12);
                            break;
                        }

                        if (!unk880)
                        {
                            func_0040F2E0(this);
                            unk18 = 0x60;
                            break;
                        }

                        func_0040F3E0(this);
                        unk18 = 0x1A;
                        break;
                    }

                    if (unk878 == 8)
                    {
                        if (!unk8cd[unk1c])
                        {
                            if (!unk880)
                            {
                                func_0040F210(this, 1);
                                break;
                            }

                            func_0040F740(this);
                            unk18 = 8;
                            break;
                        }

                        func_0040F740(this);
                        unk18 = 8;
                    }

                    break;
                }

                if (unk24 < 0x4B0)
                {
                    func_0040F210(this, -3);
                }
                else if (result == -2)
                {
                    func_0040F210(this, -3);
                }
                else if (result == -4)
                {
                    func_0040F210(this, -4);
                }
                else if (result == -5)
                {
                    func_0040F210(this, -5);
                }
                else
                {
                    func_0040F210(this, -10);
                }

                break;
            }

            if (unk90b != 1)
            {
                break;
            }

            if (result >= 0)
            {
                if (result == 0)
                {
                    func_0040F210(this, 1);
                    break;
                }

                if (unk970)
                {
                    unk18 = 0x10;
                    break;
                }

                if ((u8)func_0040E7F0(this))
                {
                    unk18 = 0x16;
                    break;
                }

                func_0040F210(this, -10);
                break;
            }

            if (result == -2)
            {
                func_0040F210(this, -3);
            }
            else if (result == -4)
            {
                func_0040F210(this, -4);
            }
            else if (result == -5)
            {
                func_0040F210(this, -5);
            }
            else
            {
                func_0040F210(this, -10);
            }

            break;
        }
        case 8:
        {
            s16 status = func_00411250(this);

            if (status != 1)
            {
                break;
            }

            if (result >= 0)
            {
                set_trophy_flags_valid(this, true);
                unk18 = 0xA;
            }
            else
            {
                func_0040F210(this, result);
            }

            break;
        }
        case 0xA:
            func_0040F2E0(this);
            unk18 = 0x70;
        case 0x70:
            if (lib_save_transfer(this) == 1)
            {
                if ((u8)func_0040F4F0(this))
                {
                    unk18 = 0x40;
                }
                else
                {
                    func_0040F210(this, -13);
                }
            }

            break;
        case 0x60:
            if (lib_save_transfer(this) == 1)
            {
                if (*reinterpret_cast<s32*>(unk88c) == 0)
                {
                    func_0040F210(this, -13);
                }
                else
                {
                    func_0040F210(this, 3);
                }
            }

            break;
        case 0xE:
        {
            s16 status = -1;

            if (card)
            {
                switch (unk1a)
                {
                case 0:
                    status = func_004325A0(card, unk1c);

                    if (status == 0)
                    {
                        unk1a++;
                    }

                    break;
                case 1:
                    status = lib_memory_card_get_result(card, unk1c, &result);

                    if (status != 0 && status == 1)
                    {
                        unk1a = -1;
                    }

                    break;
                }
            }

            if (status == 1)
            {
                if (result == 0)
                {
                    unk8cd[unk1c] = 1;
                }

                func_0040F210(this, result);
            }

            break;
        }
        case 0x40:
            if (func_00411250(this) == 1)
            {
                func_0040F210(this, result);
            }

            break;
        case 0x30:
            if (lib_save_transfer(this) == 1)
            {
                if (result == -200)
                {
                    func_0040F3E0(this);
                    unk18 = 0x30;
                }
                else
                {
                    func_0040F210(this, result);
                }
            }

            break;
        case 0x1A:
            if (lib_save_transfer(this) != 1)
            {
                break;
            }

            // TODO: These two return where the others break; that keeps their exit branches unchained.
            if (result < -10)
            {
                func_0040F210(this, -10);
                set_trophy_flags_valid(this, false);
                return;
            }

            if (result == -4)
            {
                func_0040F210(this, -14);
                set_trophy_flags_valid(this, false);
                return;
            }

            if (result == -200)
            {
                func_0040F3E0(this);
                unk18 = 0x1A;
                break;
            }

            if ((u8)func_0040EC10(this) == 1)
            {
                func_0040F210(this, result);
                break;
            }

            func_0040F210(this, -14);
            set_trophy_flags_valid(this, false);
            break;
        case 0x10:
            if (lib_save_prepare_write(this) == false)
            {
                func_0040F210(this, -1);
                break;
            }

            unk18 = 0x18;
        case 0x18:
        {
            s16 status = -1;

            if (card)
            {
                switch (unk1a)
                {
                case 0:
                    status = func_004324D0(card, unk1c, &request);

                    if (status == 0)
                    {
                        unk1a++;
                    }

                    break;
                case 1:
                    status = lib_memory_card_get_result(card, unk1c, &result);

                    if (status != 0 && status == 1)
                    {
                        unk1a = -1;
                    }

                    break;
                }
            }

            if (status == 1)
            {
                func_0040F210(this, result);
            }

            break;
        }
        case 0x16:
            if (lib_save_transfer(this) == 1)
            {
                if (result == -200)
                {
                    unk18 = 0x30;
                }
                else if (result >= 0)
                {
                    if ((u8)func_0040E930(this))
                    {
                        func_0040F210(this, 4);
                    }
                    else
                    {
                        func_0040F210(this, -13);
                    }
                }
                else
                {
                    func_0040F210(this, result);
                }
            }

            break;
        case 0x90:
        {
            if (func_004110C0(this) != 1)
            {
                break;
            }

            if (result < -10)
            {
                func_0040F210(this, -10);
                break;
            }

            bool failed = false;

            if (result < 0 && result >= -10)
            {
                failed = true;
            }

            s32 first = func_00431770(card, 1);
            s32 second = func_00431770(card, 2);

            if (first != 0x40)
            {
                failed = true;
            }

            if (second != 0x3C4)
            {
                failed = true;
            }
            else
            {
                if (!(entry->attributes & 8))
                {
                    failed = true;
                }

                if (failed == false && reinterpret_cast<u8*>(icon_sys)[0] != 'P')
                {
                    failed = true;
                }

                if (failed == false && reinterpret_cast<u8*>(icon_sys)[1] != 'S')
                {
                    failed = true;
                }

                if (failed == false && reinterpret_cast<u8*>(icon_sys)[2] != '2')
                {
                    failed = true;
                }

                if (failed == false && reinterpret_cast<u8*>(icon_sys)[3] != 'D')
                {
                    failed = true;
                }

                if (failed == false)
                {
                    u8* data = unk88c;

                    if (*reinterpret_cast<s32*>(data) == 0)
                    {
                        failed = true;
                    }
                    else
                    {
                        LibTrophyFlags check;
                        check.flags.resize(LIB_TROPHY_COUNT);
                        check.flags.clear();
                        u8 bits[(LIB_TROPHY_COUNT + 7) / 8];

                        for (s32 i = 0; i < (s32)sizeof(bits); i++)
                        {
                            bits[i] = 0;
                        }

                        for (s32 i = 0; i < (s32)sizeof(bits); i++)
                        {
                            bits[i] = unk8dc[i];
                        }

                        for (s32 i = 0; i < LIB_TROPHY_COUNT; i++)
                        {
                            u32 byte = (u32)i >> 3;
                            u32 bit = i & 7;

                            if (bits[i / 8] & (1 << (i % 8)))
                            {
                                check.flags.bytes[byte] |= 1LL << bit;
                            }
                            else
                            {
                                check.flags.bytes[byte] &= ~(1LL << bit);
                            }
                        }

                        check.trophy_key = *reinterpret_cast<s32*>(data);
                        // TODO: &check.checksum_seed gets reused for the seed read; find the original form.
                        memcpy_guess(reinterpret_cast<u8*>(&check) + 0x18, &unk8dc[sizeof(bits)], 8);

                        if (!lib_trophy_flags_checksum_holds(&check))
                        {
                            failed = true;
                        }
                    }
                }
            }

            if (failed == false)
            {
                func_0040F210(this, 2);
                break;
            }

            if ((s32)unk8d0 <= 0)
            {
                if (unk24 < 0x4B0)
                {
                    func_0040F210(this, -3);
                }
                else
                {
                    func_0040F210(this, 4);
                }

                break;
            }

            if (unk90a == 1)
            {
                func_0040F210(this, -16);
                break;
            }

            if (unk24 < 0x4B0)
            {
                if (unk8d4)
                {
                    func_0040F210(this, 4);
                }
                else
                {
                    func_0040F210(this, -3);
                }

                break;
            }

            // TODO: Returning here instead of breaking keeps the last branch to the exit.
            func_0040F210(this, 4);
            return;
        }
        }
    }
}

/**
 * @brief Advance the icon.sys write: start the transfer, then rewrite the icon file and transfer it, then wait for
 *        it; a failure sets the step (unk1a) to -1.
 * @param object Save data manager.
 * @return The last card call's result, or -1 without a card.
 */
extern "C" s16 func_004110C0(LibClass1721B0* object)
{
    s16 result = -1;

    if (object->card != 0)
    {
        switch (object->unk1a)
        {
        case 0:
            result = lib_memory_card_start_transfer(object->card, object->unk1c, &object->request);

            if (result == 0)
            {
                object->unk1a++;
            }

            break;
        case 1:
            result = lib_memory_card_get_result(object->card, object->unk1c, &object->result);

            if (result != 0 && result == 1)
            {
                if (object->result >= 0)
                {
                    if (object->icon_sys)
                    {
                        memset_guess(object->icon_sys, 0, sizeof(LibIconSys));
                    }

                    func_004317B0(object->card, 2);
                    object->files[0].name = D_004EC440;
                    object->files[0].data = object->icon_sys;
                    object->files[0].size = sizeof(LibIconSys);
                    object->files[0].offset = 0;
                    object->request.directory = object->directory;
                    object->request.file_count = 1;
                    object->request.unk08 = 0;
                    object->request.files = object->files;
                    result = lib_memory_card_start_transfer(object->card, object->unk1c, &object->request);

                    if (result == 0)
                    {
                        object->unk1a++;
                    }
                }
                else
                {
                    object->unk1a = -1;
                }
            }

            break;
        case 2:
            result = lib_memory_card_get_result(object->card, object->unk1c, &object->result);

            if (result != 0 && result == 1)
            {
                object->unk1a = -1;
            }

            break;
        }

    }

    return result;
}

/**
 * @brief Advance the save directory check: read the card's directory, wait, look the save's entry up, wait, mark
 *        the entry and write it back, wait.
 * @param object Save data manager.
 * @return The last card call's result, or -1 without a card.
 */
extern "C" s16 func_00411250(LibClass1721B0* object)
{
    s16 result = -1;

    if (object->card != 0)
    {
        switch (object->unk1a)
        {
        case 0:
            result = func_004324D0(object->card, object->unk1c, &object->request);

            if (result == 0)
            {
                object->unk1a++;
            }

            break;
        case 1:
            result = lib_memory_card_get_result(object->card, object->unk1c, &object->result);

            if (result != 0 && result == 1 && result >= 0)
            {
                result = -1;
                object->unk1a++;
            }

            break;
        case 2:
            result = lib_memory_card_probe_file(object->card, object->unk1c, object->directory, 0, 1,
                                                reinterpret_cast<u8*>(object->entry));

            if (result != -1)
            {
                object->unk1a++;
            }

            break;
        case 3:
            result = lib_memory_card_get_result(object->card, object->unk1c, &object->result);

            if (result != 0 && result == 1 && result >= 0)
            {
                result = -1;
                object->unk1a++;
            }

            break;
        case 4:
            object->entry->attributes |= 8;
            result = func_004323E0(object->card, object->unk1c, object->directory, 4,
                                   reinterpret_cast<u8*>(object->entry));

            if (result != -1)
            {
                object->unk1a++;
            }

            break;
        case 5:
            result = lib_memory_card_get_result(object->card, object->unk1c, &object->result);

            if (result != 0 && result == 1)
            {
                object->unk1a++;
            }

            break;
        }
    }

    return result;
}

/** Lib's main update list. */
extern "C" LibUpdateList* g_update_list;

/**
 * @brief Create the memory card object with both slots open, the icon buffers and the 300 save flags.
 * @param object Save data manager.
 * @param mode Stored at unk90b.
 * @return One, or zero when an allocation failed.
 */
extern "C" s32 func_00411420(LibClass1721B0* object, u8 mode)
{
    object->card = new (0) LibMemoryCard;

    if (object->card == 0)
    {
        return 0;
    }

    lib_memory_card_init(object->card, g_update_list);
    lib_memory_card_open_slot(object->card, 0, 0, 0);
    lib_memory_card_open_slot(object->card, 1, 1, 0);
    object->unk18 = 0;
    object->icon_sys = new (0) LibIconSys;

    if (object->icon_sys == 0)
    {
        return 0;
    }

    if (object->icon_sys)
    {
        memset_guess(object->icon_sys, 0, sizeof(LibIconSys));
    }

    object->flags.resize(300);
    object->flags.clear();
    object->unk90b = mode;
    object->unk8d8 = new (0) LibIconSys;

    if (object->unk8d8 == 0)
    {
        return 0;
    }

    memset_guess(object->unk8d8, 0, sizeof(LibIconSys));
    return 1;
}

/**
 * @brief Free a block and clear the pointer to it, when there is one.
 * @param block Pointer to the block.
 */
static inline void lib_delete_block(u8*& block)
{
    if (block)
    {
        delete block;
        block = 0;
    }
}

/**
 * @brief Free an icon buffer and clear the pointer to it, when there is one.
 * @param block Pointer to the buffer.
 */
static inline void lib_delete_block(LibIconSys*& block)
{
    if (block)
    {
        delete block;
        block = 0;
    }
}

/**
 * @brief Free an array and clear the pointer to it, when there is one.
 * @param block Pointer to the array.
 */
static inline void lib_delete_array(u8*& block)
{
    if (block)
    {
        delete[] block;
        block = 0;
    }
}

/** @brief Free the buffers and the memory card object, then queue this object for release. */
void LibClass1721B0::destroy()
{
    func_00411D50(&values);

    if (unk884)
    {
        lib_delete_block(unk884);
    }

    if (icon_sys)
    {
        lib_delete_block(icon_sys);
    }

    if (unk798)
    {
        lib_delete_array(unk798);
    }

    if (unk79c)
    {
        lib_delete_array(unk79c);
    }

    if (card)
    {
        lib_object_detach_owner(card);
        card->destroy();
    }

    if (unk910)
    {
        lib_delete_array(unk910);
    }

    if (unk980)
    {
        lib_delete_array(unk980);
    }

    if (unk8d8)
    {
        lib_delete_block(unk8d8);
    }

    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Free the flag storage and the value list, then detach. */
LibClass1721B0::~LibClass1721B0()
{
}

LibClass1721B0::LibClass1721B0()
{
    card = 0;
    unk18 = 0;
    unk1c = -1;
    unk1e = -1;
    unk20 = -1;
    unk87a = -1;
    unk878 = 0;
    result = -1;
    icon_sys = 0;
    unk798 = 0;
    unk79c = 0;
    unk1a = -1;
    id_count = 0;
    unk7c = 0;
    settings = 0;
    settings = reinterpret_cast<LibSystemSettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), LIB_ENTRY_SYSTEM_SETTINGS));

    for (s32 i = 0; i < 37; i++)
    {
        files[i].name = 0;
        files[i].data = 0;
        files[i].size = 0;
        files[i].offset = 0;
    }

    request.directory = 0;
    request.file_count = 0;
    request.unk08 = 0;
    request.files = 0;
    id_count = 0;

    for (s32 i = 0; i < 0x20; i++)
    {
        ids[i] = -1;
    }

    memset_guess(entry_buffer, 0, sizeof(entry_buffer));
    entry = reinterpret_cast<LibCardDirectoryEntry*>((reinterpret_cast<u32>(entry_buffer) + 0x3F) & ~0x3F);
    lib_join_name(directory, sizeof(directory), D_004EC2C0, D_00505700);
    unk880 = 0;
    unk884 = 0;
    unk888 = 0;
    unk90b = 0;
    unk90c[0] = 0;
    unk90c[1] = 0;
    unk910 = 0;
    unk96c = 0;
    unk970 = 0;
    unk974 = 0x40;
    unk978 = 0x18;
    unk97c = 0xB3B0;
    unk96c = unk974 + unk978;
    unk980 = 0;
    unk984 = 0;
    unk988 = 0;
    unk98c = 0;
    unk8cc = 0;

    for (s32 i = 0; i < 0x40; i++)
    {
        unk88c[i] = 0;
    }

    unk8cd[0] = 0;
    unk8cd[1] = 0;
    unk8d0 = 0;
    unk8d4 = 0;
    unk8d8 = 0;
    unk90a = 0;

    for (s32 i = 0; i < sizeof(unk8dc); i++)
    {
        unk8dc[i] = 0;
    }
}

/** @brief Allocate the head node and start empty. */
LibClass1721E0::LibClass1721E0()
{
    head = new (0) LibValueNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

/** @brief Delete every node, then the head node. */
LibClass1721E0::~LibClass1721E0()
{
    func_00411D50(this);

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
extern "C" void func_00411CC0(LibValueList* list, void* value)
{
    LibValueNode* node = new (0) LibValueNode;

    if (node != 0)
    {
        LibValueNode* tail;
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
 * @param list List to clear.
 */
extern "C" void func_00411D50(LibValueList* list)
{
    LibValueNode* node = list->head->next;

    if (node == 0)
    {
        return;
    }

    while (node != 0)
    {
        LibValueNode* next = node->next;
        delete node;
        node = next;
    }

    list->head->next = 0;
    list->count = 0;
}

extern "C" void* func_00411DD0(void* object, s32 count)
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

/** @brief Destroy the panel. */
inline LibClass1722E0::~LibClass1722E0()
{
}

/** @brief Release the widget storage and destroy its base. */
inline ItemCreationClass1746A0::~ItemCreationClass1746A0()
{
}

/** @brief Destroy the indicator. */
inline LibListIndicator::~LibListIndicator()
{
}

/** @brief Release the widget storage and destroy its bases. */
inline ItemCreationClass175030::~ItemCreationClass175030()
{
}

/** @brief Release the widget storage and destroy its base. */
inline ItemCreationClass172600::~ItemCreationClass172600()
{
}

/** @brief Release the widget storage and destroy its base. */
inline ItemCreationClass172870::~ItemCreationClass172870()
{
}

// TODO: the list's destructor inlines LibClass172320's but calls LibClass1723F0's, and LibClass172320's own copy
// inlines LibClass1723F0's but calls the widgets', so I've scoped the inline depth to one around these two.
#pragma push
#pragma inline_depth(1)

/** @brief Destroy the aggregate and the container. */
inline LibClass172320::~LibClass172320()
{
}
#pragma pop

// TODO: the compiler emits its out-of-line copies of inline destructors with whatever inline depth is set here at
// the end of the file. The list aggregate's copies (LibClass172320, LibClass1723F0) only match at depth one.
#pragma inline_depth(1)
