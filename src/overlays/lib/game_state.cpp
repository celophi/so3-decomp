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
#include "overlays/lib/widget_aggregate_inlines.h"
#include "overlays/lib/label_widgets_inlines.h"
#include "overlays/lib/indicators_inlines.h"
#include "overlays/lib/moving_widget_inlines.h"
#include "overlays/lib/marker_inlines.h"
#include "main/system.h"
#include "main/input.h"

#define LIB_GAME_DATA_RESOURCE 10
#define LIB_ENTRY_VALUE_TABLE 0x76505730
#define LIB_VALUE_TABLE_COUNT 51

extern LibGameState* g_game_state;

/** Starting facilities and line count of one workshop. */
typedef struct LibWorkshopDefaults
{
    u16 facility_mask;
    u8 line_count;
    u8 unk03;
} LibWorkshopDefaults;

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
extern const u16 D_00501D30[LIB_VALUE_TABLE_COUNT];

/** Fol paid by pay_ranking_rewards, indexed by an inventor's rank plus an offset for how few inventors are ranked. */
extern const u16 g_inventor_ranking_rewards[];

/** Factor values, ended by a zero factor. */
extern const LibFactorValue D_005055A0[];

/** LibShopDeliveryTimer::shop_mask for each catalog category. */
extern const u16 g_category_shop_masks[];

/** Shop IDs of the dynamic shops; lib_find_dynamic_shop maps a shop ID to its one-based dynamic shop number. */
extern const u8 g_dynamic_shop_ids[LIB_DYNAMIC_SHOP_COUNT];

/** Starting invention points of each inventor met in the world; all zero in the shipped data. */
extern const u16 g_inventor_starting_points[];

/** Starting values of the workshops. */
extern const LibWorkshopDefaults g_workshop_defaults[];

/**
 * @brief Start a shop delivery timer.
 * @param timer Free timer.
 * @param item_type One-based item type ID.
 * @param mask Dynamic shops that get the item type when the timer finishes.
 */
static inline void start_timer(LibShopDeliveryTimer* timer, u16 item_type, u16 mask)
{
    timer->item_type = item_type;
    timer->shop_mask = mask;
    timer->elapsed = 0;
}

/**
 * @brief Finish a shop delivery timer: add its item type to the dynamic shops it names, flag the item type, count the
 * delivery and free the timer.
 * @param state Game state.
 * @param timer Running timer.
 */
static inline void finish_timer(LibGameState* state, LibShopDeliveryTimer* timer)
{
    u16 item_type = timer->item_type;
    u32 mask = timer->shop_mask;
    LibDynamicShop* shop = state->dynamic_shops;

    for (s32 i = 0; i < LIB_DYNAMIC_SHOP_COUNT; i++)
    {
        if (mask & 1)
        {
            s32 index = item_type - 1;
            shop->item_flags[index / 8] |= 1 << (index & 7);
            shop->item_count++;
        }

        shop++;
        mask >>= 1;
    }

    s32 type_index = item_type - 1;
    ItemCreationCategoryRecord* record = &state->item_types[type_index];
    record->flags |= 0x10;
    state->delivered_items++;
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
        value = clamp_biased(value, 99999999);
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
        s32 factor = lib_allocation_factor(record, i);

        if (factor)
        {
            counts->lib_factor_count_lower((u16)factor);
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
        s32 factor = lib_allocation_factor(record, i);

        if (factor)
        {
            counts->lib_factor_count_raise((u16)factor);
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
 * @brief Check whether a shop delivery timer has an item type.
 * @param timer Timer to check.
 * @return True when the timer is running.
 */
static inline bool timer_active(const LibShopDeliveryTimer* timer)
{
    if (timer->item_type)
    {
        return true;
    }

    return false;
}

extern LibProtectedStatEntry* D_001B64B8;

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

extern u8* D_001B64B0;
extern u8* D_001B64B4;
extern u8* D_001B64BC;
extern u8* D_001B64E0;
extern u16* D_001B64E4;
extern u8* D_001B64E8;

/**
 * @brief Load and decode the game table resource at a random 16-byte offset inside a fresh allocation, then point
 *        the table globals into it.
 */
void lib_load_game_tables(void)
{
    // TODO: The game reads both of these before setting them, so whatever the registers hold feeds the offset.
    u32 noise;
    u32 seed;
    u32 seconds = resident_input_get_seconds(resident_system_get_input(resident_get_system()));
    seed += seed + seconds;
    seed = noise + (TIMER0_COUNT + (seed + resident_next_random_word()));
    D_001B64AC = malloc(0x2442);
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
    free(data);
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
void lib_free_value_table(void)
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
u32 lib_create_value_table()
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
 * @brief Read the five-bit unk14 field of a g_factor_records factor record.
 * @param id One-based record ID, below 0x2C0.
 * @return The field, or zero for an invalid ID.
 */
s32 func_0040B2F0(s32 id)
{
    s32 value = 0;
    u16 index = id;

    if (index > 0 && index < 0x2C0)
    {
        value = g_factor_records[index - 1].unk14;
    }

    return value;
}

/**
 * @brief Get the shop ID of a dynamic shop.
 * @param shop One-based dynamic shop number, 1 to 11.
 * @return The shop ID, or zero for an invalid number.
 */
s32 lib_dynamic_shop_id(s32 shop)
{
    s32 shop_id = 0;

    if (shop > 0 && shop < LIB_DYNAMIC_SHOP_COUNT + 1)
    {
        shop_id = g_dynamic_shop_ids[shop - 1];
    }

    return shop_id;
}

/**
 * @brief Find a shop's dynamic shop number.
 * @param shop_id Shop ID to look for.
 * @return One-based dynamic shop number (the last match), or zero when the shop isn't a dynamic shop.
 */
s32 lib_find_dynamic_shop(s32 shop_id)
{
    s32 shop = 0;
    const u8* entry = g_dynamic_shop_ids;

    for (s32 i = 0; i < LIB_DYNAMIC_SHOP_COUNT; i++)
    {
        if (*entry == shop_id)
        {
            shop = i + 1;
        }

        entry++;
    }

    return shop;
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

    if (!resident_decode_resource_block(resident_system_get_decoder(resident_get_system()), reinterpret_cast<ResidentResourceHeader*>(data), g_item_catalog, 0))
    {
        return 0;
    }

    if (buffer != 0)
    {
        free(buffer);
        FlushCache(0);
    }

    LibGameState* state = g_game_state;
    memset(state, 0, sizeof(LibGameState));
    LibAllocationEquipmentView* allocation = state->allocations;

    for (s32 i = 0; i < LIB_ALLOCATION_COUNT; i++)
    {
        lib_allocation_clear(allocation);
        allocation++;
    }

    ItemCreationCategoryRecord* item_type = state->item_types;

    for (s32 i = 0; i < ITEM_TYPE_COUNT; i++)
    {
        lib_item_type_set_catalog_index(item_type, i);
        item_type++;
    }

    const u16* value = g_inventor_starting_points;
    LibInventorRecord* record = state->inventors;

    for (s32 i = 0; i < LIB_INVENTOR_COUNT; i++)
    {
        lib_inventor_set_id(record, i + 1);

        if (!lib_inventor_is_party_member(record))
        {
            lib_inventor_set_points(record, *value);
            lib_inventor_set_invents_alone(record, 1);
        }
        else if (i + 1 == LIB_FIRST_PARTY_INVENTOR)
        {
            lib_inventor_set_contract(record, LIB_INVENTOR_PARTY_MEMBER);
        }

        value++;
        record++;
    }

    const LibWorkshopDefaults* initial = g_workshop_defaults;
    LibWorkshopRecord* workshop = state->workshops;

    for (s32 i = 0; i < LIB_WORKSHOP_COUNT; i++)
    {
        lib_workshop_set_id(workshop, i + 1);
        lib_workshop_set_facilities(workshop, initial->facility_mask);
        lib_workshop_set_line_count(workshop, initial->line_count);
        initial++;
        workshop++;
    }

    state->invention_interval = 18000;
    state->invention_interval_range = 36000;
    state->payout_interval = 108000;
    state->delivery_time = 18000;
    FlushCache(0);
    return 1;
}

/**
 * @brief Set a workshop's number of development lines.
 * @param object Workshop record.
 * @param value Line count.
 */
void lib_workshop_set_line_count(void* object, u8 value)
{
    static_cast<LibWorkshopRecord*>(object)->line_count = value;
}

/**
 * @brief Set a workshop's facilities.
 * @param object Workshop record.
 * @param value Facility bits.
 */
void lib_workshop_set_facilities(void* object, u32 value)
{
    static_cast<LibWorkshopRecord*>(object)->facility_mask = value;
}

/**
 * @brief Set a workshop's ID.
 * @param object Workshop record.
 * @param value One-based workshop ID.
 */
void lib_workshop_set_id(void* object, u8 value)
{
    static_cast<LibWorkshopRecord*>(object)->id = value;
}

/**
 * @brief Set an inventor's contract status.
 * @param object Inventor record.
 * @param value LibInventorContract value.
 */
void lib_inventor_set_contract(void* object, u8 value)
{
    static_cast<LibInventorRecord*>(object)->contract_status = value;
}

/**
 * @brief Set whether an inventor invents on their own.
 * @param object Inventor record.
 * @param value Nonzero when the inventor invents on their own.
 */
void lib_inventor_set_invents_alone(void* object, u8 value)
{
    static_cast<LibInventorRecord*>(object)->invents_alone = value;
}

/**
 * @brief Set an inventor's invention points.
 * @param object Inventor record.
 * @param value Invention points.
 */
void lib_inventor_set_points(void* object, u32 value)
{
    static_cast<LibInventorRecord*>(object)->points = value;
}

/**
 * @brief Test whether an inventor is a party character.
 * @param object Inventor record.
 * @return One for a party character's inventor ID; otherwise zero.
 */
s32 lib_inventor_is_party_member(void* object)
{
    return (static_cast<LibInventorRecord*>(object)->id < LIB_FIRST_PARTY_INVENTOR) ^ 1;
}

/**
 * @brief Set an inventor's ID.
 * @param object Inventor record.
 * @param value One-based inventor ID.
 */
void lib_inventor_set_id(void* object, u8 value)
{
    static_cast<LibInventorRecord*>(object)->id = value;
}

/**
 * @brief Set an item type's catalog index.
 * @param object Item type record.
 * @param value Zero-based catalog index.
 */
void lib_item_type_set_catalog_index(void* object, u16 value)
{
    static_cast<ItemCreationCategoryRecord*>(object)->catalog_index = value;
}

/**
 * @brief Clear an allocation record, give it a random checksum shift and store its checksum.
 * @param record Allocation record.
 */
void lib_allocation_clear(void* record)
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
s32 lib_allocate_game_state()
{
    u8* buffer = new (0) u8[0x5E7C];

    if (buffer == 0)
    {
        return 0;
    }

    D_001B64EC = buffer;
    g_item_catalog = reinterpret_cast<ItemCreationCategoryDefinition*>((reinterpret_cast<u32>(buffer) + 0x7F) & ~0x7F);
    // The catalog's byte size is added as an element count, so this points far past the buffer.
    D_001B64F4 = g_item_catalog + sizeof(ItemCreationCategoryDefinition) * ITEM_TYPE_COUNT;
    g_game_state = new (0) LibGameState;
    return g_game_state != 0;
}

/**
 * @brief Finish the current invention round now: let the working inventors invent, rank the inventors and make the
 * next frame start a new round.
 */
void LibGameState::finish_invention_round()
{
    if (run_inventions())
    {
        state_changed = 1;
    }

    lib_rank_inventors(this);
    invention_countdown = 0;
    invention_round_done = 1;
}

/**
 * @brief Advance the game state by one frame: the invention round and ranking payout countdowns and every running
 * LibShopDeliveryTimer.
 * @return Nonzero when an invention or a finished timer changed the state this frame.
 */
u8 LibGameState::advance_time()
{
    state_changed = 0;

    if (--invention_countdown <= 0)
    {
        if (!invention_round_done)
        {
            if (run_inventions())
            {
                state_changed = 1;
            }

            lib_rank_inventors(this);
        }

        for (s32 i = 0; i < working_inventor_count; i++)
        {
            s32 index = working_inventors[i] - 1;
            inventors[index].work_state = LIB_INVENTOR_STANDBY;
        }

        start_invention_round();
        invention_countdown = invention_interval + resident_random_below(invention_interval_range);
        invention_round_done = 0;
    }

    if (--payout_countdown <= 0)
    {
        pay_ranking_rewards();
        payout_countdown = payout_interval;
    }

    LibShopDeliveryTimer* timer = timers;

    for (s32 i = 0; i < LIB_DELIVERY_TIMER_COUNT; i++)
    {
        if (timer_active(timer))
        {
            if (++timer->elapsed >= delivery_time)
            {
                finish_timer(this, timer);
                state_changed = 1;
            }
        }

        timer++;
    }

    return state_changed;
}

/**
 * @brief Let each inventor inventing on their own try to invent their item: on a talent roll a signed inventor's cost
 * comes out of the player's Fol, the item's creation difficulty is added to the inventor's points and the item is
 * either invented or has its shop stock raised.
 * @return One when an item was invented.
 */
u8 LibGameState::run_inventions()
{
    u8 created = 0;
    LibSystemSettings* settings =
        reinterpret_cast<LibSystemSettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), LIB_ENTRY_SYSTEM_SETTINGS));
    s32 fol = settings_fol(settings);

    for (s32 i = 0; i < working_inventor_count; i++)
    {
        u8 inventor = working_inventors[i];
        LibInventorRecord* record = &inventors[inventor - 1];

        if (record->work_state == LIB_INVENTOR_INVENTING_ALONE)
        {
            // TODO: paid is declared ahead of its assignment only for the game's spill slot and load order.
            u8 paid;
            const LibInventorProfile* entry = &g_inventor_profiles[inventor - 1];
            u16 item_type = record->item_type;
            paid = record->contract_status == LIB_INVENTOR_SIGNED;
            s32 talent = entry->talent;
            s32 bonus = entry->cost_percent;
            u32 price = lib_item_catalog_price(&this->item_types[item_type - 1]) / 10;
            s32 percent = bonus + (resident_random_below(11) + 0x5F);
            s32 cost = 0.5f + price * (float)percent / 100.0f;
            cost = cost > 0 ? cost : 1;
            u32 points = g_item_catalog[item_type - 1].creation_difficulty;
            bool success = (s32)resident_random_below(100) < talent + 45 - (s32)points;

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

                points += record->points;
                points = points < 100000000 ? points : 99999999;
                record->points = points;

                if (record_invention(item_type, inventor, paid, 1))
                {
                    start_shop_delivery(item_type);
                    created = 1;
                }
                else
                {
                    s32 range = 100 - g_item_catalog[item_type - 1].creation_difficulty;
                    s32 gain = (range / 20 + resident_random_below(range / 2)) / 6 + 1;
                    ItemCreationCategoryRecord* category = &this->item_types[item_type - 1];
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
 * @brief Start a new invention round: pick 11 to 15 random inventors who have been met, invent on their own and are on
 * standby, give each a random item type from their g_inventor_recipes row and list them in working_inventors.
 */
void LibGameState::start_invention_round()
{
    u8 candidates[LIB_FIRST_PARTY_INVENTOR - 1];
    u16 items[LIB_INVENTOR_RECIPE_COUNT];
    s32 count = 0;
    u8* candidate = candidates;
    LibInventorRecord* record = inventors;

    for (s32 i = 0; i < LIB_FIRST_PARTY_INVENTOR - 1; i++)
    {
        if (record->contract_status && record->invents_alone && !record->work_state)
        {
            *candidate++ = record->id;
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

        u8* slot = working_inventors;

        do
        {
            s32 pick = resident_random_below(count);
            u8* entry = &candidates[pick];
            u8 id = *entry;
            s32 index = id - 1;
            const u16* source = g_inventor_recipes[index];
            s32 item_count = 0;
            u16* item = items;

            for (s32 j = 0; j < LIB_INVENTOR_RECIPE_COUNT; j++)
            {
                u16 item_type = *source;

                if (item_type > 0 && !g_item_catalog[item_type - 1].unused)
                {
                    *item++ = item_type;
                    item_count++;
                }

                source++;
            }

            u16 chosen = items[resident_random_below(item_count)];
            LibInventorRecord* chosen_record = &inventors[index];
            chosen_record->work_state = LIB_INVENTOR_INVENTING_ALONE;
            chosen_record->item_type = chosen;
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

    working_inventor_count = picked;
}

/**
 * @brief Start a shop delivery timer for a newly invented item type, finishing the most recently started timer when
 * none is free.
 * @param item_type One-based item type ID.
 */
void LibGameState::start_shop_delivery(u16 item_type)
{
    LibShopDeliveryTimer* free_timer = 0;
    u32 newest = 0xFFFFFFFF;
    LibShopDeliveryTimer* newest_timer;
    LibShopDeliveryTimer* timer = timers;

    for (s32 i = 0; i < LIB_DELIVERY_TIMER_COUNT; i++)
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
        finish_timer(this, newest_timer);
        free_timer = newest_timer;
    }

    start_timer(free_timer, item_type, g_category_shop_masks[g_item_catalog[item_type - 1].category]);
}

/**
 * @brief Give an item type its inventor, set its flags and add a random amount to its shop stock.
 * @param item_type One-based item type ID.
 * @param inventor_id Inventor to record.
 * @param set_flag04 Nonzero to set flag 0x04 on the item type (a signed inventor invented it).
 * @param set_flag08 Nonzero to set flag 0x08 and count the item type in signed_inventions (flag 0x04 set) or
 *        unsigned_inventions.
 * @return One when the inventor was recorded; zero for an unlimited-stock item type or one that already has an inventor.
 */
s32 LibGameState::record_invention(u16 item_type, u8 inventor_id, u8 set_flag04, s32 set_flag08)
{
    ItemCreationCategoryRecord* record = &item_types[item_type - 1];

    if (g_item_catalog[record->catalog_index].unlimited_stock || has_inventor(record))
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
            signed_inventions++;
        }
        else
        {
            unsigned_inventions++;
        }
    }

    record->flags &= ~0x2;
    s32 range = 100 - g_item_catalog[item_type - 1].creation_difficulty;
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
 * @brief Pay the player the g_inventor_ranking_rewards ranking reward of each ranked inventor who is signed or in the party.
 */
void LibGameState::pay_ranking_rewards()
{
    s32 total = 0;
    s32 offset = 30 - ranked_inventor_count;

    if (offset < 0)
    {
        offset = 0;
    }

    u8* order = inventor_ranking;

    for (s32 i = 0; i < ranked_inventor_count; i++, order++)
    {
        s32 index = *order - 1;
        LibInventorRecord* record = &inventors[index];

        if (record->contract_status >= LIB_INVENTOR_SIGNED)
        {
            total += g_inventor_ranking_rewards[offset + (record->rank - 1)];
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

/** An inventor's ID and points while the inventors are ranked. */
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
 * @brief Rank the inventors who have been met by their invention points, highest first: list their IDs in
 * inventor_ranking, give each their place in rank (equal points share one) and count them in ranked_inventor_count.
 * @param state Game state.
 */
void lib_rank_inventors(LibGameState* state)
{
    LibGameStateRank ranks[LIB_INVENTOR_COUNT];
    LibInventorRecord* record = state->inventors;
    LibGameStateRank* rank = ranks;

    for (s32 i = 0; i < LIB_INVENTOR_COUNT; i++)
    {
        s32 id = 0;
        s32 value = -1;

        if (record->contract_status)
        {
            id = record->id;
            value = record->points;
        }

        rank->id = id;
        rank->value = value;
        record->rank = 0;
        rank++;
        record++;
    }

    for (s32 i = 0; i <= LIB_INVENTOR_COUNT - 2; i++)
    {
        for (s32 j = LIB_INVENTOR_COUNT - 1; j >= i + 1; j--)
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
    u8* order = state->inventor_ranking;

    for (s32 i = 0; i < LIB_INVENTOR_COUNT; i++)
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
            state->inventors[index].rank = place;
            count++;
        }

        entry++;
        order++;
    }

    state->ranked_inventor_count = count;
}

/**
 * @brief Record which character has an allocation equipped and update its item type's counts.
 * @param state Game state.
 * @param identifier One-based allocation ID.
 * @param owner One-based character number, or zero to unequip.
 * @return One when the allocation is in use; zero for an invalid ID or a free allocation.
 */
s32 lib_allocation_set_equipped_owner(LibGameState* state, s16 identifier, s32 owner)
{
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
    state->recount_item_type(record->definition_index() + 1);
    return 1;
}

/**
 * @brief Remove the first unequipped allocation of an item type through lib_remove_allocation.
 * @param item_type One-based item type ID.
 * @return lib_remove_allocation's result, or zero when the item type has no unequipped allocation.
 */
s32 LibGameState::remove_unequipped_item(u16 item_type)
{
    ItemCreationAllocationRecord* records[100];

    if (collect_unequipped(this, records, item_type) == 0)
    {
        return 0;
    }

    return lib_remove_allocation(this, lib_allocation_get_identifier(records[0]));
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
s32 lib_remove_allocation(void* object, s16 identifier)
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

    if (g_item_catalog[type_index].unsellable)
    {
        state->unsellable_count--;
    }
    else
    {
        state->sellable_count--;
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

    state->recount_item_type(item_type);
    return 1;
}

/**
 * @brief Allocate a new item of a type, link it into its item type's list and update the counts.
 * @param item_type One-based item type ID.
 * @param modification_number Factor-change count passed to lib_allocation_initialize.
 * @param creator_id Creator recorded as the item type's first creator when it has none.
 * @param factors Eight factor codes, or null for catalog defaults.
 * @param new_item Mark the item as new in inventory lists.
 * @return One-based allocation ID, or zero for an invalid item type, a full pool or twenty items of the type.
 */
s16 LibGameState::create_item(u16 item_type, u8 modification_number, u8 creator_id, const u16* factors, bool new_item)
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

    u8 unsellable = g_item_catalog[item_type - 1].unsellable;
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

    ItemCreationAllocationRecord* allocation = reinterpret_cast<ItemCreationAllocationRecord*>(&allocations[candidate - 1]);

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

    ItemCreationCategoryRecord* record = &item_types[item_type - 1];

    if ((u8)(record->inventory_count + record->equipped_count) >= 20)
    {
        return 0;
    }

    record->inventory_count++;
    s32 head = record->allocation_list_head;
    s32 index = identifier - 1;
    LibInventoryAllocationLinks* link = &links[index];
    record->allocation_list_head = identifier;
    link->previous = 0;
    link->next = head;

    if (head != 0)
    {
        s32 head_index = (s16)head - 1;
        LibInventoryAllocationLinks* head_link = &links[head_index];
        head_link->previous = identifier;
    }

    if (new_item)
    {
        record->flags |= 0x1;
    }

    if (!g_item_catalog[record->catalog_index].unlimited_stock && !has_inventor(record))
    {
        record->flags |= 0x2;
    }

    if (record->first_creator_id == 0)
    {
        record->first_creator_id = creator_id;
    }

    ItemCreationAllocationRecord* created = reinterpret_cast<ItemCreationAllocationRecord*>(&allocations[index]);
    lib_allocation_initialize(created, item_type, modification_number, factors, new_item, false);

    if (created->battle_usable)
    {
        record->flags |= 0x20;
        record->battle_usable_count++;
    }

    raise_factor_counts(created);

    if (unsellable)
    {
        unsellable_count++;
    }
    else
    {
        sellable_count++;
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
 * @param item_type One-based item type ID.
 */
void LibGameState::recount_item_type(u16 item_type)
{
    s32 inventory_count = 0;
    s32 equipped_count = 0;
    s32 battle_usable_count = 0;
    bool has_new = false;
    bool has_battle_usable;
    ItemCreationCategoryRecord* record = &item_types[item_type - 1];
    has_battle_usable = false;
    s32 identifier = record->allocation_list_head;

    while (identifier != 0)
    {
        ItemCreationAllocationRecord* allocation;
        s32 index = (s16)identifier - 1;
        allocation = reinterpret_cast<ItemCreationAllocationRecord*>(&allocations[index]);
        u8 equipped_owner = allocations[index].equipped_owner;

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

        identifier = links[index].next;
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

    if (!g_item_catalog[record->catalog_index].unlimited_stock && !has_inventor(record) && inventory_count > 0)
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
void lib_uncount_allocation_factors(void* object, const ItemCreationAllocationRecord* record)
{
    lower_factor_counts(record);
}

/**
 * @brief Raise the stored count of each of an allocation's factors by one.
 * @param object Unused.
 * @param record Allocation record whose factors are counted.
 */
void lib_count_allocation_factors(void* object, const ItemCreationAllocationRecord* record)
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
 * @brief Look up a factor's g_factor_records record.
 * @param factor One-based factor code.
 * @return Factor record.
 */
static inline const LibFactorRecord* factor_record(u16 factor)
{
    return &g_factor_records[factor - 1];
}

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
        const ItemCreationCategoryDefinition* definition = &g_item_catalog[item_code - 1];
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
            const LibFactorRecord* entry = factor_record(factor);

            if (entry->dropped)
            {
                factor = 0;
            }
            else if (entry->battle_usable)
            {
                battle_usable = true;
            }
        }

        record->func_0040DD20(i, factor);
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
        u16 factor = lib_allocation_factor(record, i);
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
u32 lib_allocation_price(ItemCreationAllocationRecord* record)
{
    u32 price = g_item_catalog[record->definition_index()].base_price;

    for (s32 i = 0; i < 8; i++)
    {
        u16 factor = lib_allocation_factor(record, i);

        if (factor)
        {
            price += g_factor_records[factor - 1].price;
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
s16 lib_allocation_get_identifier(const ItemCreationAllocationRecord* record)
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
        id = (s16)(((u32)record - (u32)g_game_state) / sizeof(ItemCreationAllocationRecord) + 1);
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
u16 lib_allocation_factor(const ItemCreationAllocationRecord* record, u32 index)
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
 * @param slot Factor slot, 0 to 7; other slots change nothing.
 * @param factor Factor code.
 */
void ItemCreationAllocationRecord::func_0040DD20(u32 slot, s32 factor)
{
    LibAllocationFactorWord* words = reinterpret_cast<LibAllocationFactorWord*>(this);

    switch (slot)
    {
        case 0:
            if (checksum == allocation_halfword_checksum(this))
            {
                words[0].middle = factor;
                checksum = allocation_halfword_checksum(this);
            }

            break;
        case 1:
            if (checksum == allocation_halfword_checksum(this))
            {
                definition_factors.bits.factor1 = factor;
                checksum = allocation_halfword_checksum(this);
            }

            break;
        case 2:
            if (checksum == allocation_halfword_checksum(this))
            {
                factors_234.bits.factor2 = factor;
                checksum = allocation_halfword_checksum(this);
            }

            break;
        case 3:
            if (checksum == allocation_halfword_checksum(this))
            {
                words[1].middle = factor;
                checksum = allocation_halfword_checksum(this);
            }

            break;
        case 4:
            if (checksum == allocation_halfword_checksum(this))
            {
                factors_234.bits.factor4 = factor;
                checksum = allocation_halfword_checksum(this);
            }

            break;
        case 5:
            if (checksum == allocation_halfword_checksum(this))
            {
                factors_567.bits.factor5 = factor;
                checksum = allocation_halfword_checksum(this);
            }

            break;
        case 6:
            if (checksum == allocation_halfword_checksum(this))
            {
                words[2].middle = factor;
                checksum = allocation_halfword_checksum(this);
            }

            break;
        case 7:
            if (checksum == allocation_halfword_checksum(this))
            {
                factors_567.bits.factor7 = factor;
                checksum = allocation_halfword_checksum(this);
            }

            break;
    }
}

u32 lib_item_catalog_price(const ItemCreationCategoryRecord* record);

// TODO: the compiler emits its out-of-line copies of inline destructors with whatever inline depth is set here at
// the end of the file. The list aggregate's copies (LibAggregateContainer, LibWidgetAggregate) only match at depth one.
#pragma inline_depth(1)
