#include "include_asm.h"
#include "overlays/lib/scratchpad_texture_cache.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/code_widgets.h"
#include "overlays/lib/disc_effects.h"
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

#define LIB_GAME_DATA_RESOURCE 10
#define LIB_GAME_STATE_RECORD0C_FIXED_ID 29
#define LIB_RECORD0C_ITEM_TYPE_COUNT 200
#define LIB_ENTRY_VALUE_TABLE 0x76505730
#define LIB_VALUE_TABLE_COUNT 51

typedef struct HalfwordSetterOwnertext_004095C0
{
    u8 unk00[0x2];
    u16 unk02;
    u8 unk04[0x2C];
    u16 unk30;
} HalfwordSetterOwnertext_004095C0;

typedef struct WordSetterOwnertext_004095C0
{
    u32 unk00;
} WordSetterOwnertext_004095C0;

/** Starting halfword and byte of one LibGameStateRecord34. */
typedef struct LibGameStateInitial34
{
    u16 unk00;
    u8 unk02;
    u8 unk03;
} LibGameStateInitial34;

/** 0xA0-byte table the game keeps in the resident entry table under LIB_ENTRY_VALUE_TABLE. */
typedef struct LibValueTable
{
    u32 unk00;
    u16 values[LIB_VALUE_TABLE_COUNT];
    u8 order[LIB_VALUE_TABLE_COUNT];
} LibValueTable;

/** Factor ID and the value func_0040D680 adds for it. */
typedef struct LibFactorValue
{
    u16 factor;
    u16 value;
} LibFactorValue;

/** Starting values of LibValueTable::values, falling from 850 to 1. */
extern "C" const u16 D_00501D30[LIB_VALUE_TABLE_COUNT];

/** Item types func_0040BF50 picks from, one row per LibGameStateRecord0C ID minus one; zero entries are skipped. */
extern "C" const u16 D_00501EE0[][LIB_RECORD0C_ITEM_TYPE_COUNT];

/** Fol paid by func_0040C4C0, indexed by a record's place plus an offset for how few records are ranked. */
extern "C" const u16 D_005055D0[];

/** Factor values, ended by a zero factor. */
extern "C" const LibFactorValue D_005055A0[];

/** LibGameStateTimer::bitset_mask for each catalog category. */
extern "C" const u16 D_005055C0[];

/** Eleven codes; func_0040B360 maps a code to its one-based position here. */
extern "C" const u8 D_00505620[11];

/** Starting word of each LibGameStateRecord0C below LIB_GAME_STATE_RECORD0C_FIXED_ID; all zero in the shipped data. */
extern "C" const u16 D_00505630[];

/** Starting values of the LibGameStateRecord34 entries. */
extern "C" const LibGameStateInitial34 D_00505670[];

/**
 * @brief Start a game state timer.
 * @param timer Free timer.
 * @param item_type One-based item type ID.
 * @param mask Bitsets to mark when the timer finishes.
 */
static inline void start_timer(LibGameStateTimer* timer, u16 item_type, u16 mask)
{
    timer->item_type = item_type;
    timer->bitset_mask = mask;
    timer->elapsed = 0;
}

/**
 * @brief Finish a game state timer: mark its item type in the bitsets it names, flag the item type and free the timer.
 * @param state Game state.
 * @param timer Running timer.
 */
static inline void finish_timer(LibGameState* state, LibGameStateTimer* timer)
{
    u16 item_type = timer->item_type;
    u32 mask = timer->bitset_mask;
    LibGameStateBitset* bitset = state->bitsets;

    for (s32 i = 0; i < LIB_GAME_STATE_BITSET_COUNT; i++)
    {
        if (mask & 1)
        {
            s32 index = item_type - 1;
            bitset->bits[index / 8] |= 1 << (index & 7);
            bitset->count++;
        }

        bitset++;
        mask >>= 1;
    }

    s32 type_index = item_type - 1;
    ItemCreationCategoryRecord* record = &state->item_types[type_index];
    record->flags |= 0x10;
    state->unk1172e++;
    timer->item_type = 0;
}

/**
 * @brief Read the stored Fol after validating the settings checksum.
 * @param settings System settings.
 * @return Decoded Fol, or zero when the checksum is invalid.
 */
static inline u32 settings_fol(LibSystemSettings* settings)
{
    u16 checksum = settings->checksum;
    u32 value;

    if (checksum != lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        value = 0;
    }
    else
    {
        value = settings->encoded_fol ^ LIB_RECORD_XOR_WORD;
    }

    return value;
}

/**
 * @brief Store a new Fol amount, limited to 0 through 99999999, when the settings checksum is valid, and reseal the checksum.
 * @param settings System settings.
 * @param value Fol to store.
 */
static inline void set_settings_fol(LibSystemSettings* settings, s32 value)
{
    u16 checksum = settings->checksum;

    if (checksum == lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        value += 40597;
        value = clamp(value, 40597, 100040596);
        value -= 40597;
        settings->encoded_fol = value ^ LIB_RECORD_XOR_WORD;
        settings->key = resident_next_random_word();
        settings->checksum = lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start);
    }
}

/**
 * @brief Collect a category's allocations that have no equipped owner.
 * @param state Resident allocation records, category links and category entries.
 * @param records Output array receiving unequipped allocation pointers.
 * @param category One-based category ID from one through seven hundred fifty.
 * @return Number of allocations collected, or zero for an invalid or empty category.
 */
static inline s32 collect_unequipped(const void* state, ItemCreationAllocationRecord** records, u16 category)
{
    const LibGameState* inventory = (const LibGameState*)state;
    bool valid = false;
    s32 category_index = category;

    if (category > 0 && category < 751)
    {
        valid = true;
    }

    s32 count;
    s32 identifier;

    if (!valid)
    {
        return 0;
    }

    category_index--;
    const ItemCreationCategoryRecord* category_record = (const ItemCreationCategoryRecord*)((const u8*)inventory +
        category_index * sizeof(ItemCreationCategoryRecord) + sizeof(inventory->allocations) + sizeof(inventory->links));
    identifier = category_record->allocation_list_head;
    count = 0;

    while (identifier != 0)
    {
        const LibAllocationEquipmentView* allocation;
        s32 index = (s16)identifier - 1;
        allocation = &inventory->allocations[index];
        u8 equipped_owner = allocation->equipped_owner;

        if (equipped_owner == 0)
        {
            *records++ = (ItemCreationAllocationRecord*)allocation;
            count++;
        }

        identifier = inventory->links[index].next;
    }

    return count;
}

/**
 * @brief Lower the stored count of each of an allocation's factors by one.
 * @param record Allocation record whose factors are counted.
 */
static inline void lower_factor_counts(const ItemCreationAllocationRecord* record)
{
    LibFactorCounts* counts =
        &reinterpret_cast<LibSystemSettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), LIB_ENTRY_SYSTEM_SETTINGS))->factor_counts;

    for (s32 i = 0; i < 8; i++)
    {
        s32 factor = func_0040D930(record, i);

        if (factor)
        {
            lib_factor_count_lower(counts, (u16)factor);
        }
    }
}

/**
 * @brief Raise the stored count of each of an allocation's factors by one.
 * @param record Allocation record whose factors are counted.
 */
static inline void raise_factor_counts(const ItemCreationAllocationRecord* record)
{
    LibFactorCounts* counts =
        &reinterpret_cast<LibSystemSettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), LIB_ENTRY_SYSTEM_SETTINGS))->factor_counts;

    for (s32 i = 0; i < 8; i++)
    {
        s32 factor = func_0040D930(record, i);

        if (factor)
        {
            lib_factor_count_raise(counts, (u16)factor);
        }
    }
}

/**
 * @brief Check whether an item type has an inventor.
 * @param record Item type record.
 * @return True when the inventor ID is nonzero.
 */
static inline bool has_inventor(const ItemCreationCategoryRecord* record)
{
    if (record->inventor_id)
    {
        return true;
    }

    return false;
}

/**
 * @brief Check whether a game state timer has an item type.
 * @param timer Timer to check.
 * @return True when the timer is running.
 */
static inline bool timer_active(const LibGameStateTimer* timer)
{
    if (timer->item_type)
    {
        return true;
    }

    return false;
}

/** One section of the game table resource: its offset from the start of the decoded resource and its size. */
struct LibTableSection
{
    u32 offset;
    u32 size;
};

/** Decoded game table resource (archive key 0x42C): a header, then its section list. */
struct LibTableResource
{
    u8 unk00[8];
    LibTableSection sections[13];
};

extern "C" u8* D_001B64B0;
extern "C" u8* D_001B64B4;
extern "C" u8* D_001B64BC;
extern "C" u8* D_001B64E0;
extern "C" u16* D_001B64E4;
extern "C" u8* D_001B64E8;

/**
 * @brief Load and decode the game table resource at a random 16-byte offset inside a fresh allocation, then point
 *        the table globals into it.
 */
void func_0040AFA0(void)
{
    // TODO: The game reads both of these before setting them, so whatever the registers hold feeds the offset.
    u32 noise;
    u32 seed;
    u32 seconds = resident_input_get_seconds(resident_system_get_input(resident_get_system()));
    seed += seed + seconds;
    seed = noise + (TIMER0_COUNT + (seed + resident_next_random_word()));
    D_001B64AC = malloc_guess(0x2442);
    D_001B64B0 = static_cast<u8*>(D_001B64AC) + (seed & 0xF) * 16;
    FlushCache(0);
    u8* data = static_cast<u8*>(memalign(0x80, resident_get_resource_size(g_resource_archive, 0x42C)));
    FlushCache(0);
    resident_queue_resource_request(g_resource_queue, 0x42C, data, 0x80002000, 0x34BC0, 0, 0, 0, 1);

    while (resident_find_resource_request(g_resource_queue, 0x42C, (u32)data, 0x80002000, 0xFFFFFFFF, 0))
    {
    }

    resident_decode_resource_block(g_resident_resource_decoder, reinterpret_cast<ResidentResourceHeader*>(data),
                                   D_001B64B0, 0);
    free_guess(data);
    LibTableResource* resource = reinterpret_cast<LibTableResource*>(D_001B64B0);
    D_001B64C4 = D_001B64B0 + resource->sections[0].offset;
    D_00507C00[1] = 0;
    D_001B64C8 = D_001B64C4 + 0x500;
    D_00507C00[0] = D_001B64C4 + 0x122;
    D_00507C00[2] = D_001B64C4 + 0x190;
    D_00507C00[3] = D_001B64C4 + 0x1FE;
    D_00507C00[4] = D_001B64C4 + 0x26C;
    D_00507C00[5] = D_001B64C4 + 0x2DA;
    D_00507C00[6] = D_001B64C4 + 0x348;
    D_00507C00[7] = D_001B64C4 + 0x3B6;
    D_00507C00[8] = D_001B64C4 + 0x424;
    D_00507C00[9] = D_001B64C4 + 0x492;
    D_001B64C0 = D_001B64B0 + resource->sections[1].offset;
    D_001B64BC = D_001B64B0 + resource->sections[2].offset;
    D_001B64B8 = reinterpret_cast<LibProtectedStatEntry*>(D_001B64B0 + resource->sections[3].offset);
    D_001B64B4 = D_001B64B0 + resource->sections[4].offset;
    D_001B64CC = reinterpret_cast<LibCodeList*>(D_001B64B0 + resource->sections[5].offset);
    D_001B64D0 = reinterpret_cast<LibCodeTable*>(D_001B64B0 + resource->sections[6].offset);
    D_001B64D4 = D_001B64B0 + resource->sections[7].offset;
    D_001B64D8 = D_001B64B0 + resource->sections[8].offset;
    D_001B64DC = D_001B64B0 + resource->sections[9].offset;
    D_001B64E0 = D_001B64B0 + resource->sections[10].offset;
    D_001B64E4 = reinterpret_cast<u16*>(D_001B64B0 + resource->sections[11].offset);
    D_001B64E8 = D_001B64B0 + resource->sections[12].offset;
    D_001B64A8 = 0;
}

/** @brief Remove the value table from the resident entry table and free it. */
void func_0040B1F0(void)
{
    ResidentEntryTable* table = resident_get_entry_table(resident_get_system());
    void* entry = reinterpret_cast<void*>(resident_find_entry(table, LIB_ENTRY_VALUE_TABLE));
    resident_remove_entry(table, LIB_ENTRY_VALUE_TABLE);
    operator delete(entry);
}

/**
 * @brief Create the value table and store it in the resident entry table.
 * @return One when it was stored, or zero when the table is full.
 */
u32 func_0040B250()
{
    LibValueTable* table = new (0) LibValueTable;
    table->unk00 = 0;

    for (s32 i = 0; i < LIB_VALUE_TABLE_COUNT; i++)
    {
        table->values[i] = D_00501D30[i];
        table->order[i] = i == 0 ? LIB_VALUE_TABLE_COUNT : i;
    }

    return resident_store_entry(resident_get_entry_table(resident_get_system()), table, LIB_ENTRY_VALUE_TABLE);
}

/**
 * @brief Read the five-bit unk14 field of a D_00504AA0 factor record.
 * @param id One-based record ID, below 0x2C0.
 * @return The field, or zero for an invalid ID.
 */
s32 func_0040B2F0(s32 id)
{
    s32 value = 0;
    u16 index = id;

    if (index > 0 && index < 0x2C0)
    {
        value = D_00504AA0[index - 1].unk14;
    }

    return value;
}

/**
 * @brief Look up one of the eleven codes at D_00505620 by its one-based position.
 * @param id One-based position, 1 to 11.
 * @return The code, or zero for an invalid position.
 */
s32 func_0040B330(s32 id)
{
    s32 code = 0;

    if (id > 0 && id < 12)
    {
        code = D_00505620[id - 1];
    }

    return code;
}

/**
 * @brief Find a code's one-based position in the eleven codes at D_00505620.
 * @param code Code to look for.
 * @return The last matching position, or zero when the code isn't listed.
 */
s32 func_0040B360(s32 code)
{
    s32 id = 0;
    const u8* entry = D_00505620;

    for (s32 i = 0; i < 11; i++)
    {
        if (*entry == code)
        {
            id = i + 1;
        }

        entry++;
    }

    return id;
}

/**
 * @brief Decode the item catalog and reset the resident game state for a new game.
 * @param data Game data resource, or null to load it from the archive here.
 * @return One on success, or zero when the catalog can't be loaded or decoded.
 */
s32 lib_reset_game_state(u8* data)
{
    u8* buffer = 0;

    if (data == 0)
    {
        ResidentArchive* archive = resident_get_archive(resident_get_system());
        buffer = static_cast<u8*>(memalign(RESIDENT_RESOURCE_ALIGNMENT, resident_get_resource_size(archive, LIB_GAME_DATA_RESOURCE)));

        if (buffer == 0)
        {
            return 0;
        }

        FlushCache(0);

        if (!resident_archive_read_resource(archive, buffer, LIB_GAME_DATA_RESOURCE, 0))
        {
            return 0;
        }

        data = buffer;
    }

    if (!resident_decode_resource_block(resident_system_get_decoder(resident_get_system()), reinterpret_cast<ResidentResourceHeader*>(data), D_001B64F0, 0))
    {
        return 0;
    }

    if (buffer != 0)
    {
        free_guess(buffer);
        FlushCache(0);
    }

    LibGameState* state = lib_game_state();
    memset_guess(state, 0, sizeof(LibGameState));
    LibAllocationEquipmentView* allocation = state->allocations;

    for (s32 i = 0; i < LIB_ALLOCATION_COUNT; i++)
    {
        func_0040B6D0(allocation);
        allocation++;
    }

    ItemCreationCategoryRecord* item_type = state->item_types;

    for (s32 i = 0; i < ITEM_TYPE_COUNT; i++)
    {
        func_0040B6C0(item_type, i);
        item_type++;
    }

    const u16* value = D_00505630;
    LibGameStateRecord0C* record = state->unk10d88;

    for (s32 i = 0; i < LIB_GAME_STATE_RECORD0C_COUNT; i++)
    {
        func_0040B6B0(record, i + 1);

        if (!func_0040B6A0(record))
        {
            func_0040B690(record, *value);
            func_0040B680(record, 1);
        }
        else if (i + 1 == LIB_GAME_STATE_RECORD0C_FIXED_ID)
        {
            func_0040B670(record, 3);
        }

        value++;
        record++;
    }

    const LibGameStateInitial34* initial = D_00505670;
    LibGameStateRecord34* entry = state->unk10f50;

    for (s32 i = 0; i < LIB_GAME_STATE_RECORD34_COUNT; i++)
    {
        func_0040B660(entry, i + 1);
        func_0040B650(entry, initial->unk00);
        func_0040B640(entry, initial->unk02);
        initial++;
        entry++;
    }

    state->unk116a0 = 18000;
    state->unk116a4 = 36000;
    state->unk116ac = 108000;
    state->timer_limit = 18000;
    FlushCache(0);
    return 1;
}

/** Store the byte at receiver offset 0x33. */
void func_0040B640(void* object, u8 value)
{
    ByteSetterOwnertext_004095C0* receiver = static_cast<ByteSetterOwnertext_004095C0*>(object);
    receiver->unk33 = value;
}

/** Store the low halfword at receiver offset 0x30. */
void func_0040B650(void* object, u32 value)
{
    HalfwordSetterOwnertext_004095C0* receiver = static_cast<HalfwordSetterOwnertext_004095C0*>(object);
    receiver->unk30 = value;
}

/** Store the byte at receiver offset 0x32. */
void func_0040B660(void* object, u8 value)
{
    ByteSetterOwnertext_004095C0* receiver = static_cast<ByteSetterOwnertext_004095C0*>(object);
    receiver->unk32 = value;
}

/** Store the byte at receiver offset 0x8. */
void func_0040B670(void* object, u8 value)
{
    ByteSetterOwnertext_004095C0* receiver = static_cast<ByteSetterOwnertext_004095C0*>(object);
    receiver->unk08 = value;
}

/** Store the byte at receiver offset 0x9. */
void func_0040B680(void* object, u8 value)
{
    ByteSetterOwnertext_004095C0* receiver = static_cast<ByteSetterOwnertext_004095C0*>(object);
    receiver->unk09 = value;
}

/** Store the word at receiver offset 0x0. */
void func_0040B690(void* object, u32 value)
{
    WordSetterOwnertext_004095C0* receiver = static_cast<WordSetterOwnertext_004095C0*>(object);
    receiver->unk00 = value;
}

/** Return whether the byte at receiver offset 0x6 is at least 0x1D. */
s32 func_0040B6A0(void* object)
{
    ByteSetterOwnertext_004095C0* receiver = static_cast<ByteSetterOwnertext_004095C0*>(object);
    return (receiver->unk06 < 0x1D) ^ 1;
}

/** Store the byte at receiver offset 0x6. */
void func_0040B6B0(void* object, u8 value)
{
    ByteSetterOwnertext_004095C0* receiver = static_cast<ByteSetterOwnertext_004095C0*>(object);
    receiver->unk06 = value;
}

/** Store the low halfword at receiver offset 0x2. */
void func_0040B6C0(void* object, u16 value)
{
    HalfwordSetterOwnertext_004095C0* receiver = static_cast<HalfwordSetterOwnertext_004095C0*>(object);
    receiver->unk02 = value;
}

/**
 * @brief Clear an allocation record, give it a random checksum shift and store its checksum.
 * @param record Allocation record.
 */
void func_0040B6D0(void* record)
{
    ItemCreationAllocationRecord* allocation = static_cast<ItemCreationAllocationRecord*>(record);
    *(unsigned __int128*)allocation = 0;
    allocation->checksum_shift = resident_next_random_word() & 3;
    allocation->checksum = allocation->calculate_checksum();
}

/**
 * @brief Allocate the item catalog buffer and the resident game state.
 * @return One when the game state was allocated; zero when either allocation fails.
 */
s32 func_0040B760()
{
    u8* buffer = new (0) u8[0x5E7C];

    if (buffer == 0)
    {
        return 0;
    }

    D_001B64EC = buffer;
    D_001B64F0 = reinterpret_cast<ItemCreationCategoryDefinition*>((reinterpret_cast<u32>(buffer) + 0x7F) & ~0x7F);
    // The catalog's byte size is added as an element count, so this points far past the buffer.
    D_001B64F4 = D_001B64F0 + sizeof(ItemCreationCategoryDefinition) * ITEM_TYPE_COUNT;
    D_001B64F8 = reinterpret_cast<ResidentObject1B64F8*>(new (0) LibGameState);
    return D_001B64F8 != 0;
}

/**
 * @brief Run the game state's func_0040BB00 and func_0040C690 updates and restart its random countdown.
 * @param state Game state.
 */
void func_0040B7E0(LibGameState* state)
{
    if (func_0040BB00(state))
    {
        state->unk117a4 = 1;
    }

    func_0040C690(state);
    state->unk116a8 = 0;
    state->unk117a5 = 1;
}

/**
 * @brief Advance the game state by one frame: its two countdowns and every running LibGameStateTimer.
 * @param state Game state.
 * @return Nonzero when an update or a finished timer changed the state this frame.
 */
u8 func_0040B840(LibGameState* state)
{
    state->unk117a4 = 0;

    if (--state->unk116a8 <= 0)
    {
        if (!state->unk117a5)
        {
            if (func_0040BB00(state))
            {
                state->unk117a4 = 1;
            }

            func_0040C690(state);
        }

        for (s32 i = 0; i < state->unk117a2; i++)
        {
            s32 index = state->unk11760[i] - 1;
            state->unk10d88[index].unk0a = 0;
        }

        func_0040BF50(state);
        state->unk116a8 = state->unk116a0 + resident_random_below(state->unk116a4);
        state->unk117a5 = 0;
    }

    if (--state->unk116b0 <= 0)
    {
        func_0040C4C0(state);
        state->unk116b0 = state->unk116ac;
    }

    LibGameStateTimer* timer = state->timers;

    for (s32 i = 0; i < LIB_GAME_STATE_TIMER_COUNT; i++)
    {
        if (timer_active(timer))
        {
            if (++timer->elapsed >= state->timer_limit)
            {
                finish_timer(state, timer);
                state->unk117a4 = 1;
            }
        }

        timer++;
    }

    return state->unk117a4;
}

/** One 6-byte inventor record of D_00501DA0. */
struct LibInventorEntry
{
    u8 unk00[2];
    u8 skill;
    u8 unk03;
    s8 cost_bonus;
    u8 unk05;
};

extern "C" LibInventorEntry D_00501DA0[];

/**
 * @brief Let each working inventor try to create its item: on a skill roll it pays its cost (for paid work), adds the
 * item's difficulty to its progress and either creates the item or raises the item's shop stock.
 * @param state Game state.
 * @return One when an item was created.
 */
u8 func_0040BB00(LibGameState* state)
{
    u8 created = 0;
    LibSystemSettings* settings =
        reinterpret_cast<LibSystemSettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), LIB_ENTRY_SYSTEM_SETTINGS));
    s32 fol = settings_fol(settings);

    for (s32 i = 0; i < state->unk117a2; i++)
    {
        u8 inventor = state->unk11760[i];
        LibGameStateRecord0C* record = &state->unk10d88[inventor - 1];

        if (record->unk0a == 1)
        {
            // TODO: paid is declared ahead of its assignment only for the game's spill slot and load order.
            u8 paid;
            LibInventorEntry* entry = &D_00501DA0[inventor - 1];
            u16 item_type = record->unk04;
            paid = record->unk08 == 2;
            s32 skill = entry->skill;
            s32 bonus = entry->cost_bonus;
            u32 price = func_00414130(&state->item_types[item_type - 1]) / 10;
            s32 percent = bonus + (resident_random_below(11) + 0x5F);
            s32 cost = 0.5f + price * (float)percent / 100.0f;
            cost = cost > 0 ? cost : 1;
            u32 points = D_001B64F0[item_type - 1].creation_difficulty;
            bool success = (s32)resident_random_below(100) < skill + 45 - (s32)points;

            if (success)
            {
                if (paid)
                {
                    if (fol < cost)
                    {
                        continue;
                    }

                    fol -= cost;
                }

                points += record->unk00;
                points = points < 100000000 ? points : 99999999;
                record->unk00 = points;

                if (func_0040C300(state, item_type, inventor, paid, 1))
                {
                    func_0040C180(state, item_type);
                    created = 1;
                }
                else
                {
                    s32 range = 100 - D_001B64F0[item_type - 1].creation_difficulty;
                    s32 gain = (range / 20 + resident_random_below(range / 2)) / 6 + 1;
                    ItemCreationCategoryRecord* category = &state->item_types[item_type - 1];
                    s32 stock = gain + category->shop_stock;

                    if (stock < 0)
                    {
                        stock = 0;
                    }
                    else if (stock > 99)
                    {
                        stock = 99;
                    }

                    category->shop_stock = stock;
                }
            }
        }
    }

    set_settings_fol(settings, fol);
    return created;
}

/**
 * @brief Pick 11 to 15 random LibGameStateRecord0C entries with unk08 and unk09 set and unk0a clear, give each a random
 * listed item type from its D_00501EE0 row and list their IDs in unk11760.
 * @param state Game state.
 */
void func_0040BF50(LibGameState* state)
{
    u8 candidates[LIB_GAME_STATE_RECORD0C_FIXED_ID - 1];
    u16 items[LIB_RECORD0C_ITEM_TYPE_COUNT];
    s32 count = 0;
    u8* candidate = candidates;
    LibGameStateRecord0C* record = state->unk10d88;

    for (s32 i = 0; i < LIB_GAME_STATE_RECORD0C_FIXED_ID - 1; i++)
    {
        if (record->unk08 && record->unk09 && !record->unk0a)
        {
            *candidate++ = record->unk06;
            count++;
        }

        record++;
    }

    s32 picked = 0;

    if (count > 0)
    {
        s32 limit = resident_random_below(5) + 11;

        if (count < limit)
        {
            limit = count;
        }

        u8* slot = state->unk11760;

        do
        {
            s32 pick = resident_random_below(count);
            u8* entry = &candidates[pick];
            u8 id = *entry;
            s32 index = id - 1;
            const u16* source = D_00501EE0[index];
            s32 item_count = 0;
            u16* item = items;

            for (s32 j = 0; j < LIB_RECORD0C_ITEM_TYPE_COUNT; j++)
            {
                u16 item_type = *source;

                if (item_type > 0 && !D_001B64F0[item_type - 1].unused)
                {
                    *item++ = item_type;
                    item_count++;
                }

                source++;
            }

            u16 chosen = items[resident_random_below(item_count)];
            LibGameStateRecord0C* chosen_record = &state->unk10d88[index];
            chosen_record->unk0a = 1;
            chosen_record->unk04 = chosen;
            count--;
            picked++;
            *slot++ = id;

            for (; pick < count; pick++)
            {
                entry[0] = entry[1];
                entry++;
            }
        } while (picked < limit);
    }

    state->unk117a2 = picked;
}

/**
 * @brief Start a game state timer for an item type, finishing the most recently started timer when none is free.
 * @param state Game state.
 * @param item_type One-based item type ID.
 */
void func_0040C180(LibGameState* state, u16 item_type)
{
    LibGameStateTimer* free_timer = 0;
    u32 newest = 0xFFFFFFFF;
    LibGameStateTimer* newest_timer;
    LibGameStateTimer* timer = state->timers;

    for (s32 i = 0; i < LIB_GAME_STATE_TIMER_COUNT; i++)
    {
        if (timer_active(timer))
        {
            if (timer->elapsed < newest)
            {
                newest = timer->elapsed;
                newest_timer = timer;
            }
        }
        else
        {
            free_timer = timer;
            break;
        }

        timer++;
    }

    if (free_timer == 0)
    {
        finish_timer(state, newest_timer);
        free_timer = newest_timer;
    }

    start_timer(free_timer, item_type, D_005055C0[D_001B64F0[item_type - 1].category]);
}

/**
 * @brief Give an item type its inventor, set its flags and add a random amount to its shop stock.
 * @param state Game state.
 * @param item_type One-based item type ID.
 * @param inventor_id Inventor to record.
 * @param set_flag04 Nonzero to set flag 0x04 on the item type.
 * @param set_flag08 Nonzero to set flag 0x08 and count the item type in unk11726 (flag 0x04 set) or unk1172a.
 * @return One when the inventor was recorded; zero for an unlimited-stock item type or one that already has an inventor.
 */
s32 func_0040C300(LibGameState* state, u16 item_type, u8 inventor_id, u8 set_flag04, s32 set_flag08)
{
    ItemCreationCategoryRecord* record = &state->item_types[item_type - 1];

    if (D_001B64F0[record->catalog_index].unlimited_stock || has_inventor(record))
    {
        return 0;
    }

    record->inventor_id = inventor_id;

    if (set_flag04)
    {
        record->flags |= 0x4;
    }

    if (set_flag08)
    {
        record->flags |= 0x8;
        u8 flag04 = record->flags & 0x4;

        if (flag04)
        {
            state->unk11726++;
        }
        else
        {
            state->unk1172a++;
        }
    }

    record->flags &= ~0x2;
    s32 range = 100 - D_001B64F0[item_type - 1].creation_difficulty;
    s32 stock = (range / 20 + resident_random_below(range / 2)) / 6 + 1;
    stock += record->shop_stock;

    if (stock < 0)
    {
        stock = 0;
    }
    else if (stock > 99)
    {
        stock = 99;
    }

    record->shop_stock = stock;
    return 1;
}

/**
 * @brief Add a D_005055D0 payout for each ranked LibGameStateRecord0C with unk08 of at least 2 to the stored Fol.
 * @param state Game state.
 */
void func_0040C4C0(LibGameState* state)
{
    s32 total = 0;
    s32 offset = 30 - state->record0c_order_count;

    if (offset < 0)
    {
        offset = 0;
    }

    u8* order = state->record0c_order;

    for (s32 i = 0; i < state->record0c_order_count; i++, order++)
    {
        s32 index = *order - 1;
        LibGameStateRecord0C* record = &state->unk10d88[index];

        if (record->unk08 >= 2)
        {
            total += D_005055D0[offset + (record->unk07 - 1)];
        }
    }

    if (total > 0)
    {
        LibSystemSettings* settings =
            reinterpret_cast<LibSystemSettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), LIB_ENTRY_SYSTEM_SETTINGS));
        s32 fol = settings_fol(settings);
        set_settings_fol(settings, fol + total);
    }
}

/** A LibGameStateRecord0C's ID and unk00 while the records are ranked. */
typedef struct LibGameStateRank
{
    s32 id;
    s32 value;
} LibGameStateRank;

/**
 * @brief Swap two ranking entries.
 * @param first First entry.
 * @param second Second entry.
 */
static inline void swap_ranks(LibGameStateRank* first, LibGameStateRank* second)
{
    s32 id = first->id;
    s32 value = first->value;
    first->id = second->id;
    first->value = second->value;
    second->id = id;
    second->value = value;
}

/**
 * @brief Rank the used LibGameStateRecord0C entries by unk00, highest first: list their IDs in record0c_order, give
 * each its place in unk07 (equal values share one) and count them in record0c_order_count.
 * @param state Game state.
 */
extern "C" void func_0040C690(LibGameState* state)
{
    LibGameStateRank ranks[LIB_GAME_STATE_RECORD0C_COUNT];
    LibGameStateRecord0C* record = state->unk10d88;
    LibGameStateRank* rank = ranks;

    for (s32 i = 0; i < LIB_GAME_STATE_RECORD0C_COUNT; i++)
    {
        s32 id = 0;
        s32 value = -1;

        if (record->unk08)
        {
            id = record->unk06;
            value = record->unk00;
        }

        rank->id = id;
        rank->value = value;
        record->unk07 = 0;
        rank++;
        record++;
    }

    for (s32 i = 0; i <= LIB_GAME_STATE_RECORD0C_COUNT - 2; i++)
    {
        for (s32 j = LIB_GAME_STATE_RECORD0C_COUNT - 1; j >= i + 1; j--)
        {
            LibGameStateRank* current = &ranks[j];
            LibGameStateRank* previous = current - 1;

            if (previous->value < current->value)
            {
                swap_ranks(current, previous);
            }
        }
    }

    s32 count = 0;
    s32 place = 0;
    s32 previous = 0;
    LibGameStateRank* entry = ranks;
    u8* order = state->record0c_order;

    for (s32 i = 0; i < LIB_GAME_STATE_RECORD0C_COUNT; i++)
    {
        s32 id = entry->id;
        *order = id;

        if (id)
        {
            if (entry->value != previous)
            {
                previous = entry->value;
                place = i + 1;
            }

            s32 index = (u8)id - 1;
            state->unk10d88[index].unk07 = place;
            count++;
        }

        entry++;
        order++;
    }

    state->record0c_order_count = count;
}

/**
 * @brief Record which character has an allocation equipped and update its item type's counts.
 * @param inventory Resident game state.
 * @param identifier One-based allocation ID.
 * @param owner One-based character number, or zero to unequip.
 * @return One when the allocation is in use; zero for an invalid ID or a free allocation.
 */
s32 lib_allocation_set_equipped_owner(ResidentObject1B64F8* inventory, s16 identifier, s32 owner)
{
    LibGameState* state = reinterpret_cast<LibGameState*>(inventory);
    bool valid = false;

    if (identifier > 0 && identifier <= LIB_ALLOCATION_COUNT)
    {
        valid = true;
    }

    ItemCreationAllocationRecord* record;

    if (valid)
    {
        record = reinterpret_cast<ItemCreationAllocationRecord*>(&state->allocations[identifier - 1]);
    }
    else
    {
        record = 0;
    }

    if (record == 0 || !record->allocated)
    {
        return 0;
    }

    reinterpret_cast<LibAllocationEquipmentView*>(record)->equipped_owner = owner;
    func_0040D050(state, record->definition_index() + 1);
    return 1;
}

/**
 * @brief Remove the first unequipped allocation of an item type through func_0040C9F0.
 * @param state Game state.
 * @param item_type One-based item type ID.
 * @return func_0040C9F0's result, or zero when the item type has no unequipped allocation.
 */
s32 func_0040C8F0(LibGameState* state, u16 item_type)
{
    ItemCreationAllocationRecord* records[100];

    if (collect_unequipped(state, records, item_type) == 0)
    {
        return 0;
    }

    return func_0040C9F0(state, lib_allocation_get_identifier(records[0]));
}

/**
 * @brief Read the one-based item type of an allocation.
 * @param record Allocation record.
 * @return Item type ID, or one when the record's checksum differs.
 */
static inline u16 allocation_item_type(ItemCreationAllocationRecord* record)
{
    return record->definition_index() + 1;
}

/**
 * @brief Remove an allocation in use from its item type's list and update the factor and inventory counts.
 * @param object Game state.
 * @param identifier One-based allocation ID.
 * @return One on success, or zero when the ID is invalid or the allocation is free.
 */
extern "C" s32 func_0040C9F0(void* object, s16 identifier)
{
    LibGameState* state = static_cast<LibGameState*>(object);
    bool valid = false;

    if (identifier > 0 && identifier <= LIB_ALLOCATION_COUNT)
    {
        valid = true;
    }

    ItemCreationAllocationRecord* record =
        valid ? reinterpret_cast<ItemCreationAllocationRecord*>(&state->allocations[identifier - 1]) : 0;

    if (record == 0 || !allocation_in_use(record))
    {
        return 0;
    }

    u16 item_type = allocation_item_type(record);
    lower_factor_counts(record);
    record->allocated = 0;

    s32 type_index = item_type - 1;

    if (D_001B64F0[type_index].unsellable)
    {
        state->unk11722--;
    }
    else
    {
        state->unk11724--;
    }

    LibInventoryAllocationLinks* link = &state->links[identifier - 1];
    s16 previous = link->previous;
    s16 next = link->next;

    if (previous > 0)
    {
        s32 index = previous - 1;
        LibInventoryAllocationLinks* previous_link = &state->links[index];
        previous_link->next = next;
    }
    else
    {
        ItemCreationCategoryRecord* category = &state->item_types[type_index];
        category->allocation_list_head = next;
    }

    if (next > 0)
    {
        s32 index = next - 1;
        LibInventoryAllocationLinks* next_link = &state->links[index];
        next_link->previous = previous;
    }

    func_0040D050(state, item_type);
    return 1;
}

/**
 * @brief Allocate a new item of a type, link it into its item type's list and update the counts.
 * @param state Game state.
 * @param item_type One-based item type ID.
 * @param modification_number Factor-change count passed to lib_allocation_initialize.
 * @param creator_id Creator recorded as the item type's first creator when it has none.
 * @param factors Eight factor codes, or null for catalog defaults.
 * @param new_item Mark the item as new in inventory lists.
 * @return One-based allocation ID, or zero for an invalid item type, a full pool or twenty items of the type.
 */
s16 func_0040CC70(LibGameState* state, u16 item_type, u8 modification_number, u8 creator_id, const u16* factors, bool new_item)
{
    bool valid = false;

    if (item_type > 0 && item_type <= ITEM_TYPE_COUNT)
    {
        valid = true;
    }

    if (!valid)
    {
        return 0;
    }

    u8 unsellable = D_001B64F0[item_type - 1].unsellable;
    s16 identifier = 0;
    s16 candidate;
    s32 count;

    if (unsellable)
    {
        candidate = 1;
        count = 100;
    }
    else
    {
        candidate = 101;
        count = 2900;
    }

    ItemCreationAllocationRecord* allocation = reinterpret_cast<ItemCreationAllocationRecord*>(&state->allocations[candidate - 1]);

    for (s32 i = 0; i < count; i++)
    {
        if (!allocation->allocated)
        {
            identifier = candidate;
            break;
        }

        allocation++;
        candidate++;
    }

    if (identifier == 0)
    {
        return 0;
    }

    ItemCreationCategoryRecord* record = &state->item_types[item_type - 1];

    if ((u8)(record->inventory_count + record->equipped_count) >= 20)
    {
        return 0;
    }

    record->inventory_count++;
    s32 head = record->allocation_list_head;
    s32 index = identifier - 1;
    LibInventoryAllocationLinks* link = &state->links[index];
    record->allocation_list_head = identifier;
    link->previous = 0;
    link->next = head;

    if (head != 0)
    {
        s32 head_index = (s16)head - 1;
        LibInventoryAllocationLinks* head_link = &state->links[head_index];
        head_link->previous = identifier;
    }

    if (new_item)
    {
        record->flags |= 0x1;
    }

    if (!D_001B64F0[record->catalog_index].unlimited_stock && !has_inventor(record))
    {
        record->flags |= 0x2;
    }

    if (record->first_creator_id == 0)
    {
        record->first_creator_id = creator_id;
    }

    ItemCreationAllocationRecord* created = reinterpret_cast<ItemCreationAllocationRecord*>(&state->allocations[index]);
    lib_allocation_initialize(created, item_type, modification_number, factors, new_item, false);

    if (created->battle_usable)
    {
        record->flags |= 0x20;
        record->battle_usable_count++;
    }

    raise_factor_counts(created);

    if (unsellable)
    {
        state->unk11722++;
    }
    else
    {
        state->unk11724++;
    }

    return identifier;
}

/**
 * @brief Collect a category's allocations that have no equipped owner.
 * @param state Resident allocation records, category links and category entries.
 * @param records Output array receiving unequipped allocation pointers.
 * @param category One-based category ID from one through seven hundred fifty.
 * @return Number of allocations collected, or zero for an invalid or empty category.
 */
s32 lib_collect_unequipped_allocations(const void* state, ItemCreationAllocationRecord** records, u16 category)
{
    return collect_unequipped(state, records, category);
}

/**
 * @brief Recount an item type's inventory, equipped and battle-usable items and update its flags.
 * @param state Game state.
 * @param item_type One-based item type ID.
 */
void func_0040D050(LibGameState* state, u16 item_type)
{
    s32 inventory_count = 0;
    s32 equipped_count = 0;
    s32 battle_usable_count = 0;
    bool has_new = false;
    bool has_battle_usable;
    ItemCreationCategoryRecord* record = &state->item_types[item_type - 1];
    has_battle_usable = false;
    s32 identifier = record->allocation_list_head;

    while (identifier != 0)
    {
        ItemCreationAllocationRecord* allocation;
        s32 index = (s16)identifier - 1;
        allocation = reinterpret_cast<ItemCreationAllocationRecord*>(&state->allocations[index]);
        u8 equipped_owner = state->allocations[index].equipped_owner;

        if (equipped_owner == 0)
        {
            inventory_count++;

            if (allocation->new_item)
            {
                has_new = true;
            }

            if (allocation->battle_usable)
            {
                battle_usable_count++;
                has_battle_usable = true;
            }
        }
        else
        {
            equipped_count++;
        }

        identifier = state->links[index].next;
    }

    record->inventory_count = inventory_count;
    record->equipped_count = equipped_count;
    record->battle_usable_count = battle_usable_count;

    if (has_new)
    {
        record->flags |= 0x1;
    }
    else
    {
        record->flags &= ~0x1;
    }

    if (has_battle_usable)
    {
        record->flags |= 0x20;
    }
    else
    {
        record->flags &= ~0x20;
    }

    if (!D_001B64F0[record->catalog_index].unlimited_stock && !has_inventor(record) && inventory_count > 0)
    {
        record->flags |= 0x2;
    }
    else
    {
        record->flags &= ~0x2;
    }
}

/**
 * @brief Lower the stored count of each of an allocation's factors by one.
 * @param object Unused.
 * @param record Allocation record whose factors are counted.
 */
void func_0040D1E0(void* object, const ItemCreationAllocationRecord* record)
{
    lower_factor_counts(record);
}

/**
 * @brief Raise the stored count of each of an allocation's factors by one.
 * @param object Unused.
 * @param record Allocation record whose factors are counted.
 */
void func_0040D260(void* object, const ItemCreationAllocationRecord* record)
{
    raise_factor_counts(record);
}

/**
 * @brief Calculate an allocation record's checksum from its six halfwords and stored shift.
 * @param record Allocation record.
 * @return Calculated checksum.
 */
static inline u16 allocation_halfword_checksum(ItemCreationAllocationRecord* record)
{
    return (0x83CF << record->checksum_shift)
         ^ ((((u16*)record)[4] + (record->definition_factors.halves[0] + ((u16*)record)[2])) ^ (((u16*)record)[1] + (((u16*)record)[3] + ((u16*)record)[5])));
}

/**
 * @brief Store an allocation's catalog definition index after validating its checksum.
 * @param record Allocation record.
 * @param index Definition index.
 */
static inline void set_allocation_definition_index(ItemCreationAllocationRecord* record, u16 index)
{
    if (record->checksum == allocation_halfword_checksum(record))
    {
        record->definition_factors.bits.definition_index = index;
        record->checksum = allocation_halfword_checksum(record);
    }
}

/**
 * @brief Copy eight factor codes.
 * @param destination Destination codes.
 * @param source Source codes.
 */
static inline void copy_factor_codes(u16* destination, const u16* source)
{
    for (s32 i = 0; i < 8; i++)
    {
        *destination++ = *source++;
    }
}

/**
 * @brief Look up a factor's D_00504AA0 record.
 * @param factor One-based factor code.
 * @return Factor record.
 */
static inline const LibRecord504AA0* factor_record(u16 factor)
{
    return &D_00504AA0[factor - 1];
}

extern "C" void func_0040DD20(ItemCreationAllocationRecord* record, u32 slot, s32 factor);

/**
 * @brief Set up an allocation record for an item.
 * @param record Allocation record to configure.
 * @param item_code One-based item code.
 * @param modification_number Item type's factor-change count, or zero for an unmodified item.
 * @param factors Eight factor codes, or null for catalog defaults.
 * @param new_item Mark the item as new in inventory lists.
 * @param suppress_allocation_id Suppress the resident allocation identifier when the record checksum is valid.
 */
void lib_allocation_initialize(ItemCreationAllocationRecord* record, u16 item_code, u8 modification_number, const u16* factors, bool new_item,
                               bool suppress_allocation_id)
{
    u16 codes[8];
    bool battle_usable;
    s32 i;

    set_allocation_definition_index(record, item_code - 1);

    record->modification_number = modification_number;
    record->equipped_owner = 0;
    record->new_item = new_item;

    if (record->checksum == allocation_halfword_checksum(record))
    {
        record->factors_234.bits.suppress_allocation_id = suppress_allocation_id;
        record->checksum = allocation_halfword_checksum(record);
    }

    record->allocated = 1;

    if (factors == 0)
    {
        const ItemCreationCategoryDefinition* definition = &D_001B64F0[item_code - 1];
        codes[0] = definition->initial_factor;
        codes[1] = definition->factor1;
        codes[2] = definition->factor2;
        codes[3] = definition->factor3;
        codes[4] = definition->factor4;
        codes[5] = definition->factor5;
        codes[6] = definition->factor6;
        codes[7] = definition->final_factor;
    }
    else
    {
        copy_factor_codes(codes, factors);
    }

    battle_usable = false;

    for (i = 0; i < 8; i++)
    {
        s32 factor = codes[i];

        if (factor != 0)
        {
            const LibRecord504AA0* entry = factor_record(factor);

            if (entry->dropped)
            {
                factor = 0;
            }
            else if (entry->battle_usable)
            {
                battle_usable = true;
            }
        }

        func_0040DD20(record, i, factor);
    }

    record->battle_usable = battle_usable;
}

/**
 * @brief Add up the D_005055A0 values of an allocation's factors.
 * @param record Allocation record.
 * @return The total, at most 100; 100 when the factors add nothing and the allocation isn't equipped.
 */
s32 func_0040D680(const ItemCreationAllocationRecord* record)
{
    s32 total = 0;

    for (s32 i = 0; i < 8; i++)
    {
        u16 factor = func_0040D930(record, i);
        const LibFactorValue* entry = D_005055A0;
        u16 key = entry->factor;

        while (key > 0)
        {
            if (key == factor)
            {
                total += entry->value;
                break;
            }

            entry++;
            key = entry->factor;
        }
    }

    if (total > 100)
    {
        total = 100;
    }

    if (total == 0)
    {
        u8 equipped_owner = reinterpret_cast<const LibAllocationEquipmentView*>(record)->equipped_owner;

        if (equipped_owner == 0)
        {
            total = 100;
        }
    }

    return total;
}

/**
 * @brief Calculate an allocation's price: its catalog base price plus the price of each factor.
 * @param record Allocation record.
 * @return The price, at most 99999999.
 */
u32 func_0040D760(ItemCreationAllocationRecord* record)
{
    u32 price = D_001B64F0[record->definition_index()].base_price;

    for (s32 i = 0; i < 8; i++)
    {
        u16 factor = func_0040D930(record, i);

        if (factor)
        {
            price += D_00504AA0[factor - 1].price;
        }
    }

    if (price > 99999999)
    {
        price = 99999999;
    }

    return price;
}

/**
 * @brief Return a resident allocation ID unless a validated record suppresses it.
 * @param record Packed allocation record in the resident table.
 * @return One-based allocation ID, or zero when a valid record suppresses its ID.
 */
extern "C" s16 lib_allocation_get_identifier(const ItemCreationAllocationRecord* record)
{
    u32 suppress;
    s32 id;

    if (record->invalid())
    {
        suppress = 0;
    }
    else
    {
        suppress = record->factors_234.bits.suppress_allocation_id;
    }

    if (suppress)
    {
        id = 0;
    }
    else
    {
        id = (s16)(((u32)record - (u32)D_001B64F8) / sizeof(ItemCreationAllocationRecord) + 1);
    }

    return id;
}

/** One packed word of an allocation record seen as three 10-bit fields. */
typedef struct LibAllocationFactorWord
{
    u32 low : 10;
    u32 middle : 10;
    u32 high : 10;
    u32 unused : 2;
} LibAllocationFactorWord;

// TODO: Only matches with common subexpressions off; the factor reads otherwise reuse the checksum's loads.
#pragma push
#pragma opt_common_subs off
/**
 * @brief Read one of an allocation's eight factor codes after validating its checksum.
 * @param record Allocation record.
 * @param index Factor slot, 0 to 7.
 * @return Factor code, or zero when the checksum differs or the slot is out of range.
 */
extern "C" u16 func_0040D930(const ItemCreationAllocationRecord* record, u32 index)
{
    const LibAllocationFactorWord* words = reinterpret_cast<const LibAllocationFactorWord*>(record);

    switch (index)
    {
        case 0:
            return record->invalid() ? 0 : (u16)words[0].middle;
        case 1:
            return record->invalid() ? 0 : record->definition_factors.bits.factor1;
        case 2:
            return record->invalid() ? 0 : record->factors_234.bits.factor2;
        case 3:
            return record->invalid() ? 0 : (u16)words[1].middle;
        case 4:
            return record->invalid() ? 0 : record->factors_234.bits.factor4;
        case 5:
            return record->invalid() ? 0 : record->factors_567.bits.factor5;
        case 6:
            return record->invalid() ? 0 : (u16)words[2].middle;
        case 7:
            return record->invalid() ? 0 : record->factors_567.bits.factor7;
    }

    return 0;
}
#pragma pop

/**
 * @brief Store one of an allocation's eight factor codes after validating its checksum.
 * @param record Allocation record.
 * @param slot Factor slot, 0 to 7; other slots change nothing.
 * @param factor Factor code.
 */
extern "C" void func_0040DD20(ItemCreationAllocationRecord* record, u32 slot, s32 factor)
{
    LibAllocationFactorWord* words = reinterpret_cast<LibAllocationFactorWord*>(record);

    switch (slot)
    {
        case 0:
            if (record->checksum == allocation_halfword_checksum(record))
            {
                words[0].middle = factor;
                record->checksum = allocation_halfword_checksum(record);
            }

            break;
        case 1:
            if (record->checksum == allocation_halfword_checksum(record))
            {
                record->definition_factors.bits.factor1 = factor;
                record->checksum = allocation_halfword_checksum(record);
            }

            break;
        case 2:
            if (record->checksum == allocation_halfword_checksum(record))
            {
                record->factors_234.bits.factor2 = factor;
                record->checksum = allocation_halfword_checksum(record);
            }

            break;
        case 3:
            if (record->checksum == allocation_halfword_checksum(record))
            {
                words[1].middle = factor;
                record->checksum = allocation_halfword_checksum(record);
            }

            break;
        case 4:
            if (record->checksum == allocation_halfword_checksum(record))
            {
                record->factors_234.bits.factor4 = factor;
                record->checksum = allocation_halfword_checksum(record);
            }

            break;
        case 5:
            if (record->checksum == allocation_halfword_checksum(record))
            {
                record->factors_567.bits.factor5 = factor;
                record->checksum = allocation_halfword_checksum(record);
            }

            break;
        case 6:
            if (record->checksum == allocation_halfword_checksum(record))
            {
                words[2].middle = factor;
                record->checksum = allocation_halfword_checksum(record);
            }

            break;
        case 7:
            if (record->checksum == allocation_halfword_checksum(record))
            {
                record->factors_567.bits.factor7 = factor;
                record->checksum = allocation_halfword_checksum(record);
            }

            break;
    }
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

u32 func_00414130(const ItemCreationCategoryRecord* record);

// TODO: the compiler emits its out-of-line copies of inline destructors with whatever inline depth is set here at
// the end of the file. The list aggregate's copies (LibClass172320, LibClass1723F0) only match at depth one.
#pragma inline_depth(1)
