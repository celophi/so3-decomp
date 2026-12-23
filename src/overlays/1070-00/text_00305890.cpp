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

void func_4781A0(void* object);

extern void* D_001B64BC;
extern u8 D_178930[];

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

struct FieldUpdateObject14
{
    u8 unk00[0x14];
    u32 unk14;
    u8 unk18[0x30];
    s32 unk48;
    u8 unk4c[0x24];
    u8 unk70;
};

struct FieldSharedUpdateState514
{
    u8 unk00[0x514];
    u32 unk514;
    u32 unk518;
};

extern FieldSharedUpdateState514* D_001B65B4;

/** Partial receiver containing the object passed to func_137F40 at offset 0x180. */
struct FieldHelperObjectAt180
{
    u8 unk00[0x180];
    void* object;
};

struct FieldSharedStatus149
{
    u8 unk00[0x45];
    u8 unk45;
    u8 unk46[0x103];
    u8 unk149;
};

struct FieldSharedStatus261
{
    u8 unk00[0x45];
    u8 unk45;
    u8 unk46[0x103];
    u8 unk149;
    u8 unk14a[0x117];
    u8 unk261;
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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00305890);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_003059F0);

void func_00305A50(FieldFloatState20* object, float first, float second)
{
    object->unk20 = first;
    object->unk24 = second;
    object->unk28 = 40.0f;
    object->unk2c = 0.0f;
    object->unk44 = 1;
    object->unk124 = 52.0f + first;
    object->unk128 = second;
    object->unk148 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00305A90);

void func_00305B70(FieldSharedStatus149* object, u32 unused, u8 value)
{
    object->unk45 = value;
    object->unk149 = value;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00305B80);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00305C10);

s32 func_00305C20(void* object)
{
    return 4;
}

void func_00305C30(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00305C40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00305D40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_003068E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00306970);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00306B00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00307780);

/** Receiver fields initialized by func_003077E0. */
struct FieldInitializedState3C077E0
{
    void* vtable;
    u8 unk04[0x38];
    u8 state;
};

/**
 * @brief Initialize the receiver's vtable and state after its helper.
 * @param object Receiver to initialize.
 * @return The initialized receiver.
 */
void* func_003077E0(void* object)
{
    FieldInitializedState3C077E0* state = (FieldInitializedState3C077E0*)object;
    func_4781A0(object);
    state->vtable = D_178930;
    state->state = 15;
    return object;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00307820);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_003078D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00307960);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00308000);

s32 func_003081C0(void* receiver, u32 value)
{
    FieldUpdateObject14* object = (FieldUpdateObject14*)receiver;
    object->unk14 = value;
    FieldSharedUpdateState514* state = D_001B65B4;
    state->unk514 = object->unk14;
    state->unk518 = 1;
    object->unk48 = -1;
    object->unk70 = 0;
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_003081F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00308280);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00308310);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_003084E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00308820);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00308940);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_003089E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00308D80);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00308D90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00308E90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_003090B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_003093B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_003094B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00309670);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00309700);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00309BA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00309BB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00309BC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00309BD0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00309C60);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00309E40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00309ED0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00309F40);

void func_0030A0B0(FieldSharedStatus261* object, u32 unused, u8 value)
{
    object->unk45 = value;
    object->unk149 = value;
    object->unk261 = value;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030A0C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030A170);

s32 func_0030A180(void* object)
{
    return 4;
}

u8 func_0030A190(const FieldTwoSlotState* object)
{
    return object->unk66;
}

s16 func_0030A1A0(const FieldTwoSlotState* object, s32 index)
{
    return object->unk5e[index];
}

void func_0030A1B0(FieldTwoSlotState* object, s16 index)
{
    object->unk64 = index;
    object->unk5e[object->unk64] = -1;
    object->unk5c[object->unk64] = 0;
    object->unk7c = 0;
    object->unk80 = 0;
    object->unk66 = 0;
}

/**
 * @brief Report which memory card slots hold a ready card.
 * @return LIB_CARD_SLOT_1 and LIB_CARD_SLOT_2 bits for the ready slots, or zero while the card object isn't ready.
 */
u16 FieldSaveLoadTask::get_ready_slots() const
{
    LibMemoryCardSlot* slots;
    u16 mask;

    if (!card->ready)
    {
        return 0;
    }

    slots = card->slots;
    mask = 0;

    if (slots[0].card_type == LIB_MEMORY_CARD_TYPE_PS2)
    {
        mask |= LIB_CARD_SLOT_1;
    }

    if (slots[1].card_type == LIB_MEMORY_CARD_TYPE_PS2)
    {
        mask |= LIB_CARD_SLOT_2;
    }

    return mask;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", advance_load__17FieldSaveLoadTaskFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", advance_save__17FieldSaveLoadTaskFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030A450);

/** Steps of FieldSaveLoadTask::update. */
enum
{
    SAVE_TASK_IDLE,
    SAVE_TASK_PROBE,
    SAVE_TASK_LIST,
    SAVE_TASK_READ_HEADERS,
    SAVE_TASK_WRITE,
    SAVE_TASK_READ
};

/**
 * @brief Pick the slot to use after a slot reported its result, or start another round of checks.
 * @param object Card task.
 * @param slot Slot that reported.
 */
static inline void check_slot_results(FieldSaveLoadTask* object, s32 slot)
{
    if (slot == 1)
    {
        if (object->slot_results[1] < 0)
        {
            object->slot = 0;
            object->card_type = -1;
        }
        else
        {
            object->finished = 1;
            object->step = SAVE_TASK_IDLE;
            return;
        }
    }

    if (slot == 0)
    {
        if (object->slot_results[0] < 0)
        {
            object->slot = 1;
            object->card_type = -1;
        }
        else
        {
            object->finished = 1;
            object->step = SAVE_TASK_IDLE;
            return;
        }
    }

    if (object->retry_count < 2)
    {
        if (object->slot_results[0] < 0 && object->slot_results[1] < 0 && object->slot_done[0] == 1 && object->slot_done[1] == 1)
        {
            object->slot_results[0] = -1;
            object->slot_done[0] = 0;
            object->slot_results[1] = -1;
            object->slot_done[1] = 0;
            object->slot = 0;
            object->card_type = -1;
            object->retry_count++;
        }
    }
    else if (object->slot_done[0] && object->slot_done[1])
    {
        object->finished = 1;
        object->step = SAVE_TASK_IDLE;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", record_slot_result__17FieldSaveLoadTaskFis);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030ABC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", release__17FieldSaveLoadTaskFv);

FieldSaveLoadTask::~FieldSaveLoadTask()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030AEA0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030B0B0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", restore_trophy_flags__FP13FieldSaveData);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030BC20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030BD80);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030BF20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030BF80);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030C150);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030C1C0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030C830);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", request_selected_save__FP13FieldSaveData);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", seed_random__13FieldSaveDataFUi);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030D590);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030DD60);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030E0A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030E5F0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", pack_save_data__13FieldSaveDataFv);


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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", pack_save_with_icons__FP13FieldSaveData);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030F210);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030F520);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030F930);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", __dt__14LibTrophyFlagsFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030FDB0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030FED0);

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

/** @brief Destroy the object. */
FieldSavePrompt::~FieldSavePrompt()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00310200);

/** @brief Detach and release the card task, then delete this object. */
void FieldSavePrompt::release()
{
    if (card_task != 0)
    {
        lib_object_detach_owner(card_task);
        card_task->release();
        card_task = 0;
    }

    delete this;
}

/** @brief Clear the card task and the step, and script variable 0. */
FieldSavePrompt::FieldSavePrompt()
{
    step = 0;
    card_task = 0;
    g_field_context_ref->context->script->variables[0] = 0;
}

/** @brief Destroy the object. */
FieldCreditsScene::~FieldCreditsScene()
{
}

s32 func_003106C0(void* object)
{
    return 9;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_003106D0);

void func_003108C0(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_003108D0);

/** @brief Detach this object, destroy its model and delete this object. */
void FieldImageQuad::release()
{
    lib_object_detach_owner(this);

    if (model != 0)
    {
        lib_object_detach_owner(this);
        model->destroy();
    }

    model = 0;
    delete this;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_003109B0);

/** @brief Destroy the model. */
FieldImageQuad::~FieldImageQuad()
{
    if (model != 0)
    {
        model->destroy();
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", scroll__12FieldCreditsFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", fade_lines__12FieldCreditsFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_003115A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00311CF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00312190);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_003130A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00313B90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00314010);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00314C00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", measure_script__12FieldCreditsFPCff);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_003156E0);
