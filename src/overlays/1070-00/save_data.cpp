#include "include_asm.h"
#include "overlays/1070-00/text_00305890.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/memory_card.h"
#include "overlays/1067-00/save_data.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/lib/system_settings.h"
#include "main/utility.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "main/release_queue.h"
#include "main/resident_data.h"
#include "main/input.h"
#include "overlays/1067-00/field_duration.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_0013C6D0.h"
#include "sdk/main/libc_0013CA60.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/credits.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/paired_actors.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/dma_queue.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/transitions.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/render_buffer.h"
#include "main/archive.h"
#include "main/resource_queue.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1070-00/debug_build.h"

extern const char D_3367A0[];

/**
 * @brief Point the memory card request at the first files of the object's file list, in its save directory.
 * @param object Save state.
 * @param file_count Number of files.
 */
static inline void set_card_request(FieldSaveData* object, s32 file_count)
{
    object->request.directory = object->save_name;
    object->request.file_count = file_count;
    object->request.unk08 = 0;
    object->request.files = object->files;
}

extern char g_save_directory_name[];

extern const char g_save_number_format[];

void func_137F40(void* object, s32 start, s32 size);

extern void* D_001B64BC;

struct FieldStatus140
{
    u8 unk00[0x140];
    u8 unk140;
};

struct FieldStatusRoot64BC
{
    u8 unk00[0x20];
    FieldStatus140* unk20;
};

/** Partial receiver containing the object passed to func_137F40 at offset 0x180. */
struct FieldHelperObjectAt180
{
    u8 unk00[0x180];
    void* object;
};

struct FieldHalfword1050
{
    u8 unk00[0x1050];
    u16 unk1050;
};

struct FieldByte121E
{
    u8 unk00[0x121e];
    u8 unk121e;
};

/**
 * @brief Get a header from the object's header list, without a range check.
 * @param object List owner.
 * @param index Zero-based header index.
 * @return The header.
 */
static inline FieldSaveHeader* listed_header(FieldSaveData* object, s32 index)
{
    return *(FieldSaveHeader**)counted_list_node_at(&object->headers, index);
}

/**
 * @brief Add a save header to the header list, replacing the last one with the same save number.
 * @param object Save state.
 * @param entry Header to add.
 */
void add_save_header(FieldSaveData* object, FieldSaveHeader* entry)
{
    s32 found = -1;
    u16 count = object->headers.count;

    for (s32 i = 0; i < count; i++)
    {
        FieldSaveHeader* other = listed_header(object, i);

        if (other && other->save_number == entry->save_number)
        {
            found = i;
        }
    }

    if (found != -1)
    {
        FieldSaveHeader* replaced = listed_header(object, found);

        if (replaced)
        {
            delete replaced;
        }

        object->headers.remove_save_header_node(found);
    }

    object->headers.append_save_header_node(entry);
}

void func_0030B080(void* object)
{
    FieldHelperObjectAt180* state = (FieldHelperObjectAt180*)object;
    func_137F40(state->object, 0, 0x80);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/save_data", func_0030B0B0);

u16 func_0030BAC0(const FieldHalfword1050* object)
{
    return object->unk1050;
}

/**
 * @brief Set or clear one trophy flag.
 * @param flags Trophy flags.
 * @param index Flag index.
 * @param enabled Nonzero to set the flag, zero to clear it.
 */
static inline void set_trophy_flag(LibTrophyFlags* flags, u32 index, s32 enabled)
{
    u32 byte_index = index / 8;
    u32 bit_index = index % 8;
    u8 mask;

    if (enabled)
    {
        mask = 1ULL << bit_index;
        flags->flags.bytes[byte_index] |= mask;
    }
    else
    {
        mask = ~(1ULL << bit_index);
        flags->flags.bytes[byte_index] &= mask;
    }
}

enum
{
    SAVE_MAX_FILES = 50,
    SAVE_TROPHY_FILE_SIZE = 0x4E2,
    SAVE_TROPHY_BITS_OFFSET = 0x4B4
};

/**
 * @brief Copy the trophy flags read from the card into the system settings.
 * @param object Save state holding the loaded trophy file.
 */
void restore_trophy_flags(FieldSaveData* object)
{
    if (object->trophy_data)
    {
        u8* source = object->trophy_data + SAVE_TROPHY_BITS_OFFSET;
        LibTrophyFlags* flags = &object->settings->trophy_flags;
        u8 bits[0x26];

        memset(bits, 0, sizeof(bits));
        memcpy(bits, source, sizeof(bits));

        for (s32 i = 0; i < LIB_TROPHY_COUNT; i++)
        {
            set_trophy_flag(flags, i, bits[i / 8] & (1 << (i % 8)));
        }

        flags->trophy_key = *(s32*)object->trophy_data;
        memcpy(&flags->checksum_seed, source + sizeof(bits), 8);
        object->settings->collection_loaded = 1;
        object->settings->unk18D = 1;
    }
}

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma opt_rebuildconditionals off
/**
 * @brief Copy the trophy flags read from the card into the save state's own trophy flags and check their checksum.
 * @param object Save state holding the loaded trophy file.
 * @return One when the loaded flags pass their checksum, otherwise zero.
 */
s32 check_loaded_trophies(FieldSaveData* object)
{
    if (*(s32*)object->trophy_data == 0)
    {
        return 0;
    }

    u8* source = object->trophy_data + SAVE_TROPHY_BITS_OFFSET;
    u8 bits[0x26];

    memset(bits, 0, sizeof(bits));
    memcpy(bits, source, sizeof(bits));

    LibTrophyFlags* flags = &object->trophy_flags;

    for (s32 i = 0; i < LIB_TROPHY_COUNT; i++)
    {
        set_trophy_flag(flags, i, bits[i / 8] & (1 << (i % 8)));
    }

    object->trophy_flags.trophy_key = *(s32*)object->trophy_data;
    memcpy(&object->trophy_flags.checksum_seed, source + sizeof(bits), 8);

    u32 seed = object->trophy_flags.checksum_seed;
    u32 checksum;
    lib_trophy_flags_checksum(&object->trophy_flags, &seed, &checksum);

    if (object->trophy_flags.checksum == checksum)
    {
        return 1;
    }

    return 0;
}
#pragma pop

extern const char g_trophy_file_suffix[];

/**
 * @brief Name the save after the trophy file and set up a one-file request that reads it.
 * @param object Save state.
 * @return 1 once set up, 0 when the buffer can't be allocated.
 */
u8 request_trophy_file(FieldSaveData* object)
{
    field_save_set_name(object, g_save_directory_name, g_trophy_file_suffix);

    if (object->trophy_data == 0)
    {
        object->trophy_data = new (1716, D_3367A0) u8[SAVE_TROPHY_FILE_SIZE];

        if (object->trophy_data == 0)
        {
            return 0;
        }
    }

    memset(object->trophy_data, 0, SAVE_TROPHY_FILE_SIZE);
    object->files[0].name = object->save_name;
    object->files[0].data = object->trophy_data;
    object->files[0].size = SAVE_TROPHY_FILE_SIZE;
    object->files[0].offset = 0;
    set_card_request(object, 1);
    object->trophy_requested = 1;
    return 1;
}

u8 func_0030BE80(const FieldByte121E* object)
{
    return object->unk121e;
}

void* func_0030BE90(const FieldHalfwordByteState105A* object, s16 index)
{
    s32 count = object->unk1050;

    if (index < 0 || count < index)
    {
        return 0;
    }

    return func_003100B0(&object->unk104c, index)->value;
}

void func_0030BEF0(FieldHalfwordByteState105A* object, void* value)
{
    func_0030FED0(&object->unk104c, value);
}

void func_0030BF10(FieldHalfwordByteState105A* object, s16 value, u8 state)
{
    object->unk105e = value;
    object->unk1060 = state;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/save_data", func_0030BF20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/save_data", func_0030BF80);

void* func_0030C120(void* object)
{
    return (u8*)object + 0xFF8;
}

void func_0030C130(FieldHalfwordByteState105A* object, s16 value)
{
    if (value > 50)
    {
        object->unk105a = 50;
    }

    object->unk105a = value;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/save_data", func_0030C150);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/save_data", func_0030C1C0);

/**
 * @brief Compare the first bytes of two strings.
 * @param a First string, or null.
 * @param b Second string, or null.
 * @param size Byte count.
 * @return Zero when the bytes match; size when either string is null, size + 1 on a mismatch.
 */
static inline s32 header_compare(const char* a, const char* b, s32 size)
{
    if (a == 0 || b == 0)
    {
        return size;
    }

    for (s32 i = 0; i < size; i++)
    {
        if (a[i] != b[i])
        {
            return size + 1;
        }
    }

    return 0;
}

extern u8 g_save_signature[];

/**
 * @brief Check a header's signature and CRC; the CRC is cleared while it is computed and stays cleared when it fails.
 * @param header Save header.
 * @return Whether both hold.
 */
static inline bool header_valid(FieldSaveHeader* header)
{
    bool ok = false;

    if (header_compare((const char*)g_save_signature, (const char*)header, strlen((const char*)g_save_signature)) == 0)
    {
        u32 crc = header->header_crc;

        if (header->valid_mark == SAVE_HEADER_VALID_MARK)
        {
            header->valid_mark = 0;
        }

        header->header_crc = 0;

        if (crc == save_crc32((u8*)header, sizeof(*header)))
        {
            header->header_crc = crc;
            ok = true;
            header->valid_mark = SAVE_HEADER_VALID_MARK;
        }
        else
        {
            header->header_crc = 0;
        }
    }

    return ok;
}

/**
 * @brief Validate the loaded header and the second buffer's CRC, then decode it; the buffer is freed on failure.
 * @param mode Unused.
 * @return One when the data decoded completely, zero otherwise.
 */
u8 FieldSaveData::validate_and_decode_second(s32 mode)
{
    if (header_valid(&loaded_header) == 0)
    {
        return 0;
    }

    u32 crc = loaded_header.data_crc;
    u32 actual = save_crc32(read_data, loaded_header.data_size);

    if (actual != crc)
    {
        if (read_data)
        {
            delete[] read_data;
            read_data = 0;
        }

        return 0;
    }

    scramble_seed = loaded_header.scramble_seed;

    s32 size = scramble_save_data(read_data, data_size, 0);

    if (size != data_size)
    {
        if (read_data)
        {
            delete[] read_data;
            read_data = 0;
        }

        return 0;
    }

    return 1;
}

/**
 * @brief Validate the file header and mark it valid when it passes.
 * @param object Save state.
 * @return One when the header is valid, zero otherwise.
 */
u8 validate_file_header(FieldSaveData* object)
{
    if (header_valid(object->file_header) == 0)
    {
        return 0;
    }

    object->file_header->valid_mark = SAVE_HEADER_VALID_MARK;
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/save_data", func_0030C830);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/save_data", request_selected_save__FP13FieldSaveData);

/** Words in a subtractive random table, numbered from 1. */
enum
{
    RANDOM_WORDS = 55
};

/**
 * @brief Regenerate the 55 words of a subtractive random table.
 * @param random Random state.
 */
static inline void refresh_random_table(FieldRandomTable* random)
{
    for (s32 i = 1; i <= 24; i++)
    {
        random->table[i] -= random->table[i + 31];
    }

    for (s32 i = 25; i <= RANDOM_WORDS; i++)
    {
        random->table[i] -= random->table[i - 24];
    }
}

/**
 * @brief Seed the object's subtractive random sequence used to scramble the save data.
 * @param seed Seed.
 */
void FieldSaveData::seed_random(u32 seed)
{
    random.table[RANDOM_WORDS] = seed;
    u32 value = 1;

    for (s32 i = 1; i <= RANDOM_WORDS - 1; i++)
    {
        s32 index = (21 * i) % RANDOM_WORDS;
        random.table[index] = value;
        value = seed - value;
        seed = random.table[index];
    }

    refresh_random_table(&random);
    refresh_random_table(&random);
    refresh_random_table(&random);
    random.index = RANDOM_WORDS;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/save_data", func_0030D590);

/**
 * @brief Check a save header's signature and CRC.
 * @param object Save state (unused).
 * @param record Header to check.
 * @return Whether both hold.
 */
bool is_header_valid(FieldSaveData* object, FieldSaveHeader* record)
{
    return header_valid(record);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/save_data", func_0030DD60);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/save_data", func_0030E0A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/save_data", func_0030E5F0);

/**
 * @brief Set up a one-segment write of the save header under the object's save name.
 * @param object Field object to save.
 * @return Always 1.
 */
u8 func_0030E8C0(FieldSaveData* object)
{
    object->files[0].name = object->save_name;
    object->files[0].data = &object->save_header;
    object->files[0].size = sizeof(object->save_header);
    object->files[0].offset = 0;
    object->request.directory = object->save_name;
    object->request.file_count = 1;
    object->request.unk08 = 0;
    object->request.files = object->files;
    return 1;
}

/**
 * @brief Pack the save data and set up its write: the pending header, the data, and the save header last.
 * @return Always 1.
 */
u8 FieldSaveData::pack_save_data()
{
    find_largest_save_count();
    written_save_number++;
    save_count++;
    memset(&save_header, 0, sizeof(save_header));
    write_save(write_data);
    s32 size = scramble_save_data(write_data, data_size, 1);
    save_header.data_size = size;
    save_header.scramble_seed = scramble_seed;
    save_header.game_cleared = 1;
    save_header.data_crc = save_crc32(write_data, size);
    save_header.header_crc = save_crc32((u8*)&save_header, sizeof(save_header));
    memcpy(&pending_header, &save_header, sizeof(save_header));
    pending_header.save_id = 0;
    pending_header.header_crc = 0;
    pending_header.game_cleared = 0;

    u8 suffix[0x40];
    memset(suffix, 0, sizeof(suffix));
    suffix[0] = '-';
    sprintf((char*)suffix + 1, g_save_number_format, save_number);
    field_save_set_name(this, g_save_directory_name, (const char*)suffix);

    files[0].name = save_name;
    files[0].data = &pending_header;
    files[0].size = sizeof(pending_header);
    files[0].offset = 0;

    if (size < data_size)
    {
        files[1].name = save_name;
        files[1].data = write_data;
        files[1].size = size;
        files[1].offset = sizeof(pending_header);
        files[2].name = save_name;
        files[2].data = 0;
        files[2].size = data_size - size;
        files[2].offset = size + sizeof(pending_header);
        files[3].name = save_name;
        files[3].data = &save_header;
        files[3].size = sizeof(save_header);
        files[3].offset = 0;
        set_card_request(this, 4);
    }
    else
    {
        files[1].name = save_name;
        files[1].data = write_data;
        files[1].size = data_size;
        files[1].offset = sizeof(pending_header);
        files[2].name = save_name;
        files[2].data = &save_header;
        files[2].size = sizeof(save_header);
        files[2].offset = 0;
        set_card_request(this, 3);
    }

    return 1;
}

extern char g_icon_sys_file_name[];

extern const char g_save_icon_file_name[];

/**
 * @brief Read whether the settings' sealed record says the game was cleared, when the record passes its checksum.
 * @param settings System settings.
 * @return Whether the game was cleared; zero when the checksum fails.
 */
static inline u8 settings_game_cleared(LibSystemSettings* settings)
{
    if (settings->sealed_record.checksum != lib_compute_checksum(settings->sealed_record.key * LIB_RECORD_CHECKSUM_KEY_FACTOR,
                                                                 &settings->sealed_record,
                                                                 (u8*)&settings->sealed_record.checksum -
                                                                     (u8*)&settings->sealed_record))
    {
        return 0;
    }

    return (settings->sealed_record.game_cleared ^ LIB_RECORD_XOR_BYTE) != 0;
}

extern FieldMenuRuntime* g_menu_runtime;

/**
 * @brief Pack the save data and set up its write together with the icon file and the icon.sys copy: the pending
 * header, the data (all of it, and no save header, when a new file is created), the icon files, and the save header
 * last.
 * @param object Save state.
 * @return Always 1.
 */
u8 pack_save_with_icons(FieldSaveData* object)
{
    object->written_size = 0;
    object->fill_icon_sys();
    memcpy(object->icon_sys_copy, object->icon_sys, sizeof(LibIconSys));
    object->icon_data = g_menu_runtime->buffers->get_aligned_buffer_slot(0);
    object->icon_size = g_menu_runtime->buffers->get_buffer_slot_size(0);
    object->find_largest_save_count();
    object->written_save_number++;
    object->save_count++;
    memset(object->file_header, 0, sizeof(FieldSaveHeader));
    memset(&object->save_header, 0, sizeof(object->save_header));
    object->write_save(object->write_data);
    s32 size = object->scramble_save_data(object->write_data, object->data_size, 1);
    object->save_header.data_size = size;
    object->save_header.scramble_seed = object->scramble_seed;
    object->save_header.game_cleared = settings_game_cleared(object->settings);
    object->save_header.data_crc = save_crc32(object->write_data, size);
    object->save_header.header_crc = save_crc32((u8*)&object->save_header, sizeof(object->save_header));
    memcpy(object->file_header, &object->save_header, sizeof(object->save_header));

    u8 suffix[0x40];
    memset(suffix, 0, sizeof(suffix));
    suffix[0] = '-';
    sprintf((char*)suffix + 1, g_save_number_format, object->save_number);
    field_save_set_name(object, g_save_directory_name, (const char*)suffix);

    memcpy(&object->pending_header, &object->save_header, sizeof(object->save_header));
    object->pending_header.save_id = 0;
    object->pending_header.header_crc = 0;
    object->pending_header.game_cleared = 0;
    object->files[0].name = object->save_name;
    object->files[0].data = &object->pending_header;
    object->files[0].size = sizeof(object->pending_header);
    object->files[0].offset = 0;

    if (object->create_file)
    {
        object->files[1].name = object->save_name;
        object->files[1].data = object->write_data;
        object->files[1].size = object->data_size;
        object->files[1].offset = sizeof(object->pending_header);
        object->files[2].name = const_cast<char*>(g_save_icon_file_name);
        object->files[2].data = object->icon_data;
        object->files[2].size = object->icon_size;
        object->files[2].offset = 0;
        object->files[3].name = g_icon_sys_file_name;
        object->files[3].data = object->icon_sys_copy;
        object->files[3].size = sizeof(LibIconSys);
        object->files[3].offset = 0;
        set_card_request(object, 4);
        object->written_size = object->data_size;
    }
    else if (size < object->data_size)
    {
        object->files[1].name = object->save_name;
        object->files[1].data = object->write_data;
        object->files[1].size = size;
        object->files[1].offset = sizeof(object->pending_header);
        object->files[2].name = object->save_name;
        object->files[2].data = 0;
        object->files[2].size = object->data_size - size;
        object->files[2].offset = size + sizeof(object->pending_header);
        object->files[3].name = const_cast<char*>(g_save_icon_file_name);
        object->files[3].data = object->icon_data;
        object->files[3].size = object->icon_size;
        object->files[3].offset = 0;
        object->files[4].name = g_icon_sys_file_name;
        object->files[4].data = object->icon_sys_copy;
        object->files[4].size = sizeof(LibIconSys);
        object->files[4].offset = 0;
        object->files[5].name = object->save_name;
        object->files[5].data = &object->save_header;
        object->files[5].size = sizeof(object->save_header);
        object->files[5].offset = 0;
        set_card_request(object, 6);
        object->written_size = size;
    }
    else
    {
        object->files[1].name = object->save_name;
        object->files[1].data = object->write_data;
        object->files[1].size = object->data_size;
        object->files[1].offset = sizeof(object->pending_header);
        object->files[2].name = const_cast<char*>(g_save_icon_file_name);
        object->files[2].data = object->icon_data;
        object->files[2].size = object->icon_size;
        object->files[2].offset = 0;
        object->files[3].name = g_icon_sys_file_name;
        object->files[3].data = object->icon_sys_copy;
        object->files[3].size = sizeof(LibIconSys);
        object->files[3].offset = 0;
        object->files[4].name = object->save_name;
        object->files[4].data = &object->save_header;
        object->files[4].size = sizeof(object->save_header);
        object->files[4].offset = 0;
        set_card_request(object, 5);
        object->written_size = object->data_size;
    }

    object->save_packed = 1;
    return 1;
}

/**
 * @brief Reset the list cursor and find the largest value at 0x3C among the list entries.
 */
void FieldSaveData::find_largest_save_count()
{
    unk105c = -1;
    written_save_number = 0;
    this->save_count = 0;
    s32 count = headers.count;

    if (count)
    {
        for (s32 index = 0; index < count; index++)
        {
            FieldSaveHeader* entry = *(FieldSaveHeader**)counted_list_node_at(&headers, index);

            if (entry && entry->save_count > save_count)
            {
                save_count = entry->save_count;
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
void func_0030F180(FieldSaveData* object, const char* name, const char* suffix)
{
    field_save_set_name(object, name, suffix);
}

void func_0030F200(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/save_data", func_0030F210);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/save_data", func_0030F520);

u8 func_0030F690(void)
{
    return ((FieldStatusRoot64BC*)D_001B64BC)->unk20->unk140;
}

/**
 * @brief Delete every save header read from the card and empty the header list.
 * @param object Save state.
 */
static inline void delete_entries(FieldSaveData* object)
{
    void* entry = 0;

    while (object->headers.pop_save_header_node(&entry))
    {
        if (entry)
        {
            delete (FieldSaveHeader*)entry;
            entry = 0;
        }
    }

    object->headers.clear_save_header_nodes();
}

/**
 * @brief Delete every save header read from the card and empty the header list.
 * @param object Save state.
 */
void clear_save_headers(FieldSaveData* object)
{
    delete_entries(object);
}

/** @brief Free the buffers and the list entries. */
FieldSaveData::~FieldSaveData()
{
    if (icon_sys)
    {
        if (icon_sys)
        {
            delete icon_sys;
            icon_sys = 0;
        }
    }

    if (icon_sys_copy)
    {
        if (icon_sys_copy)
        {
            delete[] icon_sys_copy;
            icon_sys_copy = 0;
        }
    }

    if (data_buffer)
    {
        if (data_buffer)
        {
            delete[] data_buffer;
            data_buffer = 0;
        }
    }

    if (loaded_buffer)
    {
        if (loaded_buffer)
        {
            delete[] loaded_buffer;
            loaded_buffer = 0;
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

    if (file_header)
    {
        if (file_header)
        {
            delete file_header;
            file_header = 0;
        }
    }

    if (trophy_data)
    {
        if (trophy_data)
        {
            delete trophy_data;
            trophy_data = 0;
        }
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/save_data", func_0030F930);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/save_data", __dt__14LibTrophyFlagsFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/save_data", func_0030FDB0);

/** @brief Release the list nodes and head node storage. */
FieldSaveHeaderList::~FieldSaveHeaderList()
{
    clear_save_header_nodes();

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/save_data", func_0030FED0);

/**
 * @brief Unlink and delete the node at an index.
 * @param index Zero-based node index.
 * @return One when the node existed, otherwise zero.
 */
s32 FieldCountedList::remove_save_header_node(s32 index)
{
    FieldListNode* previous = head;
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
    count--;
    return 1;
}

/**
 * @brief Delete every node after the head node and reset the count.
 */
void FieldCountedList::clear_save_header_nodes()
{
    FieldListNode* node = head->next;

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

    head->next = 0;
    count = 0;
}

FieldIndexedListNode* func_003100B0(const FieldIndexedList* list, s32 index)
{
    FieldIndexedListNode* node = list->head->next;

    for (s32 i = 0; i < index; i++)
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
 * @brief Remove the first value from the list.
 * @param value Receives the removed value.
 * @return One when a value was removed, otherwise zero.
 */
s32 FieldCountedList::pop_save_header_node(void** value)
{
    FieldListNode* node = head->next;

    if (node != 0)
    {
        *value = node->value;
    }
    else
    {
        return 0;
    }

    head->next = node->next;
    delete node;
    count--;
    return 1;
}
