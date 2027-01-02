#include "include_asm.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/lib/dma_callbacks_inlines.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/item_allocation.h"
#include "main/resident_data.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "main/utility.h"
#include "main/input.h"
#include "overlays/lib/light_random.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "ee.h"
#include "sdk/main/libdma_0012B2C8.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013C948.h"

extern LibGameState* g_game_state;

/** Per-level rows of six learned codes, picked by a slot's row index. */
extern const u8* D_004EC22C[];

/**
 * @brief Build a party slot's record at its level and learn the codes of its row.
 *
 * Slots outside zero through two, or at a level outside one through ten, only
 * get the default record. Each learned code also takes the next battle skill
 * index entry. The battle strategy is reset and the first anti-attack aura chosen.
 * @param slot Party slot, from zero through two, or -1.
 * @param output Record lib_init_character fills.
 * @param equipment Character equipment record.
 */
void LibBattleSetup::func_003F45F0(s32 slot, LibResourceRecordC4* output, LibCharacterEquipment* equipment)
{
    LibBattleSetupData* data = buffer;
    s32 level;
    const u8* codes;
    s32 i;

    if (slot >= 0 && slot < 3)
    {
        level = data->unk678[slot];
    }
    else
    {
        level = -1;
    }

    if (level <= 0 || level > 10)
    {
        lib_init_character(reinterpret_cast<LibCharacterRecord*>(output), equipment, 0);
        return;
    }

    D_001B64A8 = 1;
    lib_init_character(reinterpret_cast<LibCharacterRecord*>(output), equipment, level);
    D_001B64A8 = 0;
    codes = D_004EC22C[level] + data->unk67B[slot] * 6;

    for (i = 0; i < 6; i++)
    {
        s32 code = codes[i];
        bool learned = false;

        if (code > 0 && code < 30)
        {
            s32 amount;

            if (code == 1)
            {
                if (level == 9)
                {
                    amount = 980;
                }
                else
                {
                    amount = 175;
                }
            }
            else
            {
                amount = 120;
            }

            lib_learn_new_symbology(equipment, level, code, amount);
            learned = true;
        }
        else if (code >= 30 && code < 155)
        {
            lib_learn_symbology(equipment, level, code, code == 0x92 ? 705 : 150);
            learned = true;
        }

        if (learned)
        {
            set_battle_skill_index(equipment, i, lib_find_battle_skill(level, code));
        }
    }

    equipment->battle_strategy = 0;
    equipment->character_resource_variant = data->unk675[slot];
    equipment->encoded_anti_attack_aura_mask = 1 ^ 0x77;
    set_tactical_skill_state(equipment, 4, 1);
}

/**
 * @brief Set how long a versus battle may take.
 * @param seconds Seconds from 0 to 999; anything else becomes 1000.
 */
void LibBattleSetup::set_time_limit(s32 seconds)
{
    if (!(-1 < seconds && seconds < 1000))
    {
        seconds = 1000;
    }

    buffer->time_limit = seconds;
}

/**
 * @brief Store a byte in one of three backing-buffer slots.
 * @param index Slot index.
 * @param value Byte value.
 */
void LibBattleSetup::func_003F4A10(s32 index, u8 value)
{
    if (index <= -1 || index >= 3)
    {
        return;
    }

    buffer->unk67B[index] = value;
}

/**
 * @brief Store a byte in one of three backing-buffer slots.
 * @param index Slot index.
 * @param value Byte value.
 */
void LibBattleSetup::func_003F4A50(s32 index, u8 value)
{
    if (index <= -1 || index >= 3)
    {
        return;
    }

    buffer->unk678[index] = value;
}

/**
 * @brief Store a byte in one of three backing-buffer slots.
 * @param index Slot index.
 * @param value Byte value.
 */
void LibBattleSetup::func_003F4A90(s32 index, u8 value)
{
    if (index <= -1 || index >= 3)
    {
        return;
    }

    buffer->unk675[index] = value;
}

/**
 * @brief Return whether the setup owns a file's buffer and has to free it.
 * @param index File.
 * @return Nonzero when it does, or zero for an invalid file.
 */
s32 LibBattleSetup::file_buffer_owned(s32 index)
{
    if (index >= 0)
    {
        if (index < FILE_COUNT)
        {
            return buffer->entries[index].owns_buffer;
        }
    }

    return 0;
}

/**
 * @brief Get the memory that holds one of the battle's files.
 * @param index File.
 * @return Address of the file's data, or zero when it isn't loaded or the file is invalid.
 */
u32 LibBattleSetup::get_file_buffer(s32 index)
{
    if (index >= 0)
    {
        if (index < FILE_COUNT)
        {
            return buffer->entries[index].buffer;
        }
    }

    return 0;
}

/**
 * @brief Get the file key of one of the battle's files.
 * @param index File.
 * @return The key, or -1 when the battle has no such file or the file is invalid.
 */
s32 LibBattleSetup::get_file_key(s32 index)
{
    if (index >= 0)
    {
        if (index < FILE_COUNT)
        {
            return buffer->entries[index].file_key;
        }
    }

    return -1;
}

/**
 * @brief Set the battle's music.
 * @param track Music track, or -1 for BATTLE_DEFAULT_MUSIC.
 */
void LibBattleSetup::set_music(s32 track)
{
    if ((s16)track == -1)
    {
        track = BATTLE_DEFAULT_MUSIC;
    }

    buffer->music = track;
}

/**
 * @brief Set the memory that holds one of the battle's files.
 * @param index File or PreparedFile place; others are ignored.
 * @param file_buffer Address of the file's data, or zero when it isn't loaded.
 * @param owns_buffer Nonzero when the buffer goes with the file and has to be freed.
 */
void LibBattleSetup::set_file_buffer(s32 index, u32 file_buffer, s32 owns_buffer)
{
    if (index >= 0)
    {
        if (index < FILE_COUNT)
        {
            LibBattleFile* entry = &buffer->entries[index];
            entry->buffer = file_buffer;
            entry->owns_buffer = owns_buffer;
        }
    }
}

extern const u8 D_004EC0D0[0x1A];

/** @brief Move the files from their PreparedFile places to their File places. */
void LibBattleSetup::sort_files()
{
    LibBattleFile sorted[0x1A];

    LibBattleFile* out = sorted;

    for (s32 i = 0; i < 0x1A; i++, out++)
    {
        LibBattleFile* entry = &buffer->entries[D_004EC0D0[i]];
        out->buffer = entry->buffer;
        out->owns_buffer = entry->owns_buffer;
        out->file_key = entry->file_key;
    }

    memcpy(buffer, sorted, sizeof(sorted));
}

/** @brief Copy the buffer's three records into resident entries 2 and 3. */
void LibBattleSetup::func_003F4DE0()
{
    ResidentEntryTable* table = resident_get_entry_table(resident_get_system());
    u8* first = reinterpret_cast<u8*>(resident_find_entry(table, RESIDENT_ENTRY_CHARACTER_RECORDS));
    u8* second = reinterpret_cast<u8*>(resident_find_entry(table, RESIDENT_ENTRY_CHARACTER_EQUIPMENT));

    for (s32 i = 0; i < 3; i++)
    {
        memcpy(first, buffer->unk0E0[i], 0xC4);
        memcpy(second, buffer->unk32C[i], 0x114);
        first += 0xC4;
        second += 0x114;
    }
}

/** The party members' record pointers func_003F9860 fills: three character records, then their equipment. */
struct LibPartyRecords
{
    /**
     * @brief Set up the party of a battle tutorial.
     * @param mode Tutorial id.
     * @param first_name Name for character 1.
     * @param second_name Name for character 2.
     */
    void func_003F64A0(s32 mode, char* first_name, char* second_name);

    LibCharacterRecord* records[3];
    LibCharacterEquipment* equipment[3];
};

extern const u16 D_00143BFE[];
extern const s16 D_004EBFB0[];
extern const u8 D_004EC0C0[];
extern const s16 D_004EBEB0[];
extern const s16 D_004EBFD0[];
extern const s16 D_004EC010[];
extern const s16 D_004EBFEC[];

/** Battle music override: an ID and kind pair and the track it picks. */
struct LibBattleTrackRow
{
    u16 id;
    u8 kind;
    u8 track;
};

extern LibBattleTrackRow D_004EB980[];

// TODO: The track column is read through its own symbol; one table read as `.track` folds the +3 into the load.
extern u8 D_004EB983[];

/**
 * @brief Store the battle's settings, set up a preset party and list the files that the battle needs.
 * @param id Battle ID.
 * @param formation Enemy formation.
 * @param area Battle area; 0x32 sometimes becomes 0x34.
 * @param outfits OutfitFlag bits.
 */
void LibBattleSetup::prepare(s32 id, s32 formation, s32 area, u8 outfits)
{
    s32 skill_kind;
    s32 skill_value;
    s32 skill_index;
    s32 skill_remainder;
    u8 party[0x20];
    char names[2][0x40];
    s32 used[6];
    LibBattleSetupData* data = buffer;
    bool preset = (data->setup_flags & BATTLE_SETUP_VERSUS) != 0;

    if (area == 0x32 && (resident_next_random_word() & 0xFFFF) < 0x4C2C)
    {
        area = 0x34;
    }

    if (preset)
    {
        area = data->versus_stage;
    }

    u8 clear = 0;
    data->has_fayt_story_outfit = clear;
    data->has_sophia_story_outfit = clear;
    data->has_fayt_holiday_outfit = clear;
    data->has_fayt_simulator_outfit = clear;
    data->battle_id = id;
    data->formation = formation;
    data->area = area;
    data->unk670 = outfits;

    if (data->tutorial_id >= 0 || preset)
    {
        ResidentEntryTable* table = resident_get_entry_table(resident_get_system());
        LibCharacterRecord* records = reinterpret_cast<LibCharacterRecord*>(resident_find_entry(table, RESIDENT_ENTRY_CHARACTER_RECORDS));
        LibCharacterEquipment* equipment = reinterpret_cast<LibCharacterEquipment*>(resident_find_entry(table, RESIDENT_ENTRY_CHARACTER_EQUIPMENT));

        if (preset)
        {
            s32 members = data->player_count + data->other_player_count;

            for (s32 i = 0; i < 3; i++)
            {
                memcpy(data->unk0E0[i], records, 0xC4);
                memcpy(data->unk32C[i], equipment, 0x114);

                if (i < members)
                {
                    func_003F45F0(i, reinterpret_cast<LibResourceRecordC4*>(records), equipment);
                }
                else
                {
                    func_003F45F0(-1, reinterpret_cast<LibResourceRecordC4*>(records), equipment);
                }

                records++;
                equipment++;
            }
        }
        else
        {
            for (s32 i = 0; i < 8; i++)
            {
                if (i < 3)
                {
                    memcpy(data->unk0E0[i], records, 0xC4);
                    memcpy(data->unk32C[i], equipment, 0x114);
                    func_003F9860(party, i, (s32)records, (s32)equipment);
                }

                if (records->character_id == 1)
                {
                    strcpy(names[0], equipment->character_name);
                }
                else if (records->character_id == 2)
                {
                    strcpy(names[1], equipment->character_name);
                }

                records++;
                equipment++;
            }

            reinterpret_cast<LibPartyRecords*>(party)->func_003F64A0(data->tutorial_id, names[0], names[1]);
        }
    }

    LibBattleFile* entry = data->entries;
    data->entries[PREPARED_COMMON].file_key = 0xD7F;

    if (area >= 0x38)
    {
        area = 0x37;
    }
    else if (area < 0)
    {
        area = 0;
    }

    data->entries[PREPARED_STAGE].file_key = area + 0xD85;

    if (data->keeps_music || (data->setup_flags & BATTLE_SETUP_KEEP_FIELD_MUSIC))
    {
        data->entries[PREPARED_MUSIC].file_key = -1;
    }
    else
    {
        data->entries[PREPARED_MUSIC].file_key = D_00143BFE[data->music * 2];
    }

    entry += PREPARED_FIRST_MEMBER;
    ResidentEntryTable* table = resident_get_entry_table(resident_get_system());
    LibCharacterRecord* records = reinterpret_cast<LibCharacterRecord*>(resident_find_entry(table, RESIDENT_ENTRY_CHARACTER_RECORDS));
    LibCharacterEquipment* equipment = reinterpret_cast<LibCharacterEquipment*>(resident_find_entry(table, RESIDENT_ENTRY_CHARACTER_EQUIPMENT));
    u32 options = outfits;
    u32 fayt_holiday = options & (OUTFIT_FAYT_HOLIDAY | OUTFIT_FAYT_HOLIDAY_UNUSED);
    u32 fayt_simulator = options & OUTFIT_FAYT_SIMULATOR;
    u32 sophia_simulator = options & OUTFIT_SOPHIA_SIMULATOR;
    u32 sophia_holiday = options & OUTFIT_SOPHIA_HOLIDAY;

    for (s32 slot = 0; slot < 3; slot++)
    {
        s32 i;
        s32 character = records->character_id;

        if (character > 0)
        {
            entry->file_key = D_004EBFB0[character - 1];
            s16 item_id = equipment_item_id(equipment, 0);
            LibGameState* state = reinterpret_cast<LibGameState*>(g_game_state);
            bool valid = false;

            if (item_id > 0 && item_id <= LIB_ALLOCATION_COUNT)
            {
                valid = true;
            }

            ItemCreationAllocationRecord* record =
                valid ? reinterpret_cast<ItemCreationAllocationRecord*>(&state->allocations[item_id - 1]) : 0;
            s32 count = D_004EC0C0[character - 1];
            s32 weapon = 0;

            if (record != 0)
            {
                u16 index = record->definition_index();
                weapon = (u16)g_item_catalog[index].weapon_variant;

                if (!(weapon < count) || weapon <= -1)
                {
                    weapon = 0;
                }
            }

            if (options != 0)
            {
                if (character == 1)
                {
                    if (fayt_holiday)
                    {
                        if (weapon == 10)
                        {
                            entry->file_key = 0xF2C;
                        }
                        else
                        {
                            entry->file_key = 0xF2A;
                        }

                        data->has_fayt_holiday_outfit = 1;
                        data->has_fayt_story_outfit = 1;
                    }
                    else if (fayt_simulator || data->tutorial_id >= 0)
                    {
                        entry->file_key = 0xF2B;
                        data->has_fayt_story_outfit = 1;
                        data->has_fayt_simulator_outfit = 1;
                    }
                }
                else if (character == 2)
                {
                    if (sophia_simulator || data->tutorial_id >= 0)
                    {
                        entry->file_key = 0xF63;
                        data->has_sophia_story_outfit = 1;
                    }
                    else if (sophia_holiday)
                    {
                        entry->file_key = 0xF64;
                        data->has_sophia_story_outfit = 1;
                    }
                }
            }
            else
            {
                s32 variant = equipment->character_resource_variant;

                if (preset)
                {
                    bool changed = false;

                    if (variant <= -1)
                    {
                        variant = 0;
                        changed = true;
                    }
                    else if (character == 1 || character == 2)
                    {
                        if (variant >= 6)
                        {
                            variant = 5;
                            changed = true;
                        }
                    }
                    else if (variant >= 4)
                    {
                        changed = true;
                        variant = 3;
                    }

                    if (changed)
                    {
                        equipment->character_resource_variant = variant;
                    }
                }
                else if (variant <= -1 || variant >= 4)
                {
                    equipment->character_resource_variant = 0;
                    variant = 0;
                }

                s32 voice = entry->file_key + (weapon + variant * count);

                if (preset)
                {
                    if (character == 1)
                    {
                        if (variant == 4)
                        {
                            voice = 0xF2A;
                            data->has_fayt_holiday_outfit = 1;
                            data->has_fayt_story_outfit = 1;
                        }
                        else if (variant >= 5)
                        {
                            voice = 0xF2B;
                            data->has_fayt_story_outfit = 1;
                            data->has_fayt_simulator_outfit = 1;
                        }
                    }
                    else if (character == 2)
                    {
                        if (variant == 4)
                        {
                            voice = 0xF64;
                            data->has_sophia_story_outfit = 1;
                        }
                        else if (variant >= 5)
                        {
                            voice = 0xF63;
                            data->has_sophia_story_outfit = 1;
                        }
                    }
                }

                entry->file_key = voice;
            }

            entry++;

            for (s32 i = 0; i < 6; i++)
            {
                used[i] = -1;
            }

            for (i = 0; i < 6; i++)
            {
                bool found = false;
                s32 skill = battle_skill_index(equipment, i) - 1;

                if (skill >= 0)
                {
                    s32 result = lib_resolve_detail_entry(equipment, character, skill, &skill_kind, &skill_value, &skill_index,
                                               &skill_remainder);

                    if (result == 1 && skill_kind >= 30 && skill_kind <= 128)
                    {
                        entry->file_key = D_004EBEB0[skill_kind - 1];
                        found = true;
                    }
                    else if (result != 0 && skill_kind > 0 && skill_kind < 30)
                    {
                        if (character == 2)
                        {
                            found = true;
                            entry->file_key = D_004EBFD0[skill_kind - 1];
                        }
                        else if (character == 9)
                        {
                            found = true;
                            entry->file_key = D_004EC010[skill_kind - 1];
                        }
                    }
                }

                if (!found)
                {
                    entry->file_key = -1;
                }
                else
                {
                    s32 j;

                    for (j = 0; j < 6; j++)
                    {
                        if (entry->file_key == used[j])
                        {
                            entry->file_key = -1;
                            break;
                        }
                    }

                    if (j >= 6)
                    {
                        used[i] = entry->file_key;
                    }
                }

                entry++;
            }
        }
        else
        {
            for (s32 i = 0; i < 7; i++, entry++)
            {
                entry->file_key = -1;
            }
        }

        records++;
        equipment++;
    }

    if (id > 0x16C)
    {
        id = 0x16C;
    }
    else if (id < 0)
    {
        id = 0;
    }

    if (!(data->setup_flags & BATTLE_SETUP_VERSUS))
    {
        entry->file_key = id + 0xDBD;
        entry++;
    }
    else
    {
        entry->file_key = -1;
        entry++;
    }

    entry->file_key = -1;
    data->sound_bank_voice_id = 0;

    if (!(data->setup_flags & BATTLE_SETUP_VERSUS))
    {
        for (u32 i = 0; i < 0x14A; i++)
        {
            if (id == D_004EB980[i].id && formation == D_004EB980[i].kind)
            {
                u8* track = &D_004EB983[i * sizeof(LibBattleTrackRow)];
                entry->file_key = D_004EBFEC[*track];
                data->sound_bank_voice_id = *track;
                break;
            }
        }
    }
}

/**
 * @brief Pick a new 16-byte aligned place for the buffer inside the object at random, clear it and set its defaults.
 * @param object Object to reset.
 */
static inline void reset_buffer(LibBattleSetup* object)
{
    object->buffer = reinterpret_cast<LibBattleSetupData*>(object->unk00 + ((TIMER0_COUNT + resident_next_random_word()) & 0xF) * 16);
    memset(object->buffer, 0, sizeof(LibBattleSetupData));
    LibBattleFile* entry = object->buffer->entries;

    for (s32 i = 0; i < 0x1A; i++, entry++)
    {
        entry->file_key = -1;
    }

    object->buffer->music = BATTLE_DEFAULT_MUSIC;
    object->buffer->tutorial_id = -1;
    object->buffer->time_limit = 0x5A;
}

/** @brief Pick a new aligned buffer and reset it as the constructor does. */
void LibBattleSetup::reset()
{
    reset_buffer(this);
}

/** @brief Initialize the buffer and its entry table. */
LibBattleSetup::LibBattleSetup()
{
    reset_buffer(this);
}

// TODO: reset() inlines the three setters and the constructor inlines reset(), so I think the unit was built with
// auto-inlining; this scoped pragma stands in for it until the flags are settled.
#pragma push
#pragma auto_inline on

/**
 * @brief Read the checked word.
 * @return The word, or zero when its two copies disagree.
 */
u32 LibProtectedValues::get_checked_word()
{
    LibProtectedRecord* values = record();

    if (values->word == (values->check ^ (LIB_PROTECTED_WORD_KEY ^ LIB_PROTECTED_CHECK_KEY)))
    {
        return values->word ^ LIB_PROTECTED_WORD_KEY;
    }

    return 0;
}

/**
 * @brief Store the checked word and its check copy.
 * @param value Word to store.
 */
void LibProtectedValues::set_checked_word(u32 value)
{
    LibProtectedRecord* values = record();
    values->word = value ^ LIB_PROTECTED_WORD_KEY;
    values->check = value ^ LIB_PROTECTED_CHECK_KEY;
}

/**
 * @brief Read the small value.
 * @return The value, 0 to LIB_PROTECTED_SMALL_MAX.
 */
s32 LibProtectedValues::get_small_value()
{
    return (record()->small_value ^ LIB_PROTECTED_SMALL_KEY) - LIB_PROTECTED_SMALL_BIAS;
}

/**
 * @brief Store the small value, clamped to 0 to LIB_PROTECTED_SMALL_MAX.
 * @param value Value to store.
 */
void LibProtectedValues::set_small_value(s32 value)
{
    value += LIB_PROTECTED_SMALL_BIAS;

    if (value > LIB_PROTECTED_SMALL_BIAS + LIB_PROTECTED_SMALL_MAX)
    {
        value = LIB_PROTECTED_SMALL_BIAS + LIB_PROTECTED_SMALL_MAX;
    }
    else if (value < LIB_PROTECTED_SMALL_BIAS)
    {
        value = LIB_PROTECTED_SMALL_BIAS;
    }

    record()->small_value = value ^ LIB_PROTECTED_SMALL_KEY;
}

/**
 * @brief Read the large value.
 * @return The value, 0 to LIB_PROTECTED_LARGE_MAX.
 */
s32 LibProtectedValues::get_large_value()
{
    LibProtectedRecord* values = record();
    return (values->large_value ^ values->large_key) - LIB_PROTECTED_LARGE_BIAS;
}

/**
 * @brief Store the large value, clamped to 0 to LIB_PROTECTED_LARGE_MAX, under a fresh random key.
 * @param value Value to store.
 */
void LibProtectedValues::set_large_value(s32 value)
{
    value += LIB_PROTECTED_LARGE_BIAS;

    if (value > LIB_PROTECTED_LARGE_BIAS + LIB_PROTECTED_LARGE_MAX)
    {
        value = LIB_PROTECTED_LARGE_BIAS + LIB_PROTECTED_LARGE_MAX;
    }
    else if (value < LIB_PROTECTED_LARGE_BIAS)
    {
        value = LIB_PROTECTED_LARGE_BIAS;
    }

    LibProtectedRecord* values = record();
    // TODO: The key is a chained assignment, not a local, so reset() and the constructor get the game's registers
    // when they inline this.
    values->large_value =
        value ^ (values->large_key = (resident_next_random_word() & 0xFFFF) + LIB_PROTECTED_LARGE_KEY_BASE);
}

/** @brief Pick a new random offset into the storage and store zero in every value. */
void LibProtectedValues::reset()
{
    u32 seed = g_random_seed = 1664525L * g_random_seed + 1013904223L;
    key = ((resident_input_get_seconds(resident_system_get_input(resident_get_system())) +
            (seed + TIMER0_COUNT * resident_next_random_word())) &
           0xF) *
          8;
    key ^= LIB_PROTECTED_OFFSET_KEY;
    set_large_value(0);
    set_small_value(0);
    set_checked_word(0);
}

/** @brief Release both owned buffers. */
LibBufferOwner::~LibBufferOwner()
{
    ::operator delete(second);
    ::operator delete(first);
}

/** @brief Allocate the storage at a random size and offset and store zero in every value. */
LibProtectedValues::LibProtectedValues()
{
    s32 count;

    // TODO: count is read before it's set, so the decoy's size comes from whatever the register held. That's the
    // game's code.
    decoy = new (0) u8[(count + 0x24D + resident_next_random_word()) % 150];
    count = resident_random_below(80) + 1;

    for (s32 i = 0; i < count; i++)
    {
        lib_light_random();
    }

    storage = new (0) u8[resident_random_below(20) * 16 + 0xA8];
    reset();
}
#pragma pop

/**
 * @brief Set up the preset battle party: clear all three members, rebuild characters 1 and 2 with their names and
 *        battle strategy, give character 1 two codes and four battle skills, and give both fixed hit points, MP,
 *        fury and base stats. Mode 3 also sets character 1's aura mask and a tactical skill, and character 2's first
 *        two symbology masteries.
 * @param mode Tutorial id.
 * @param first_name Name for character 1.
 * @param second_name Name for character 2.
 */
void LibPartyRecords::func_003F64A0(s32 mode, char* first_name, char* second_name)
{
    for (s32 i = 0; i < 3; i++)
    {
        lib_init_character(records[i], equipment[i], 0);
    }

    LibCharacterRecord* first = records[0];
    LibCharacterRecord* second = records[1];
    LibCharacterEquipment* first_equipment = equipment[0];
    LibCharacterEquipment* second_equipment = equipment[1];
    lib_init_character(first, first_equipment, 1);
    lib_init_character(second, second_equipment, 2);
    copy_character_name(first_equipment->character_name, first_name);
    copy_character_name(second_equipment->character_name, second_name);
    first_equipment->battle_strategy = 5;
    second_equipment->battle_strategy = 5;
    lib_learn_symbology(first_equipment, 1, 0x1F, 8);
    lib_learn_symbology(first_equipment, 1, 0x23, 8);
    set_battle_skill_index(first_equipment, 0, lib_find_battle_skill(1, 0x1F));
    set_battle_skill_index(first_equipment, 1, lib_find_battle_skill(1, 0x1F));
    set_battle_skill_index(first_equipment, 2, lib_find_battle_skill(1, 0x23));
    set_battle_skill_index(first_equipment, 3, lib_find_battle_skill(1, 0x23));

    if (mode == 3)
    {
        store_aura_mask(first_equipment, 3);
        set_tactical_skill_state(first_equipment, 4, 1);
        store_symbology_mastery(second_equipment, 0, 1);
        store_symbology_mastery(second_equipment, 1, 1);
    }

    raise_base_hp(first, 0xB45);
    raise_base_hp(first, character_base_hp(first) + 0x64F);
    raise_max_hp(first, 0xB45);
    raise_max_hp(first, character_max_hp(first) + 0x64F);
    lower_hp(first, 0xB45);
    lower_hp(first, character_hp(first) + 0x64F);
    raise_base_mp(first, 0x3A0);
    raise_base_mp(first, character_base_mp(first) + 0x16);
    raise_max_mp(first, 0x3A0);
    raise_max_mp(first, character_max_mp(first) + 0x16);
    lower_mp(first, 0x3A0);
    lower_mp(first, character_mp(first) + 0x16);
    store_character_unk28(first, 100.0f);
    store_character_max_fury(first, 100.0f);
    set_character_fury(first, 100.0f);
    raise_base_attack(first, 50);
    raise_base_defense(first, 10);
    raise_base_agility(first, 20);
    raise_base_hit(first, 20);
    set_character_intelligence(first, 20);
    store_base_knockback_power(first, 64);
    store_base_knockback_resistance(first, 40);
    store_character_flags(first, 0);
    raise_base_hp(second, 0x501);
    raise_base_hp(second, character_base_hp(second) + 0x207);
    raise_max_hp(second, 0x501);
    raise_max_hp(second, character_max_hp(second) + 0x207);
    lower_hp(second, 0x501);
    lower_hp(second, character_hp(second) + 0x207);
    raise_base_mp(second, 0x67);
    raise_base_mp(second, character_base_mp(second) + 0x449);
    raise_max_mp(second, 0x67);
    raise_max_mp(second, character_max_mp(second) + 0x449);
    lower_mp(second, 0x67);
    lower_mp(second, character_mp(second) + 0x449);
    store_character_unk28(second, 100.0f);
    store_character_max_fury(second, 100.0f);
    set_character_fury(second, 100.0f);
    raise_base_attack(second, 40);
    raise_base_defense(second, 40);
    raise_base_agility(second, 20);
    raise_base_hit(second, 20);
    set_character_intelligence(second, 20);
    store_base_knockback_power(second, 64);
    store_base_knockback_resistance(second, 40);
    store_character_flags(second, 0);
}
