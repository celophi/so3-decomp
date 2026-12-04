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

extern "C" ResidentObject1B64F8* D_001B64F8;

/** Per-level rows of six learned codes, picked by a slot's row index. */
extern "C" const u8* D_004EC22C[];

/**
 * @brief Build a party slot's record at its level and learn the codes of its row.
 *
 * Slots outside zero through two, or at a level outside one through ten, only
 * get the default record. Each learned code also takes the next battle skill
 * index entry. The battle strategy is reset and the first anti-attack aura chosen.
 * @param slot Party slot, from zero through two, or -1.
 * @param output Record func_004076D0 fills.
 * @param equipment Character equipment record.
 */
void LibClass3F5B80::func_003F45F0(s32 slot, LibResourceRecordC4* output, LibCharacterEquipment* equipment)
{
    LibClass3F5B80Buffer* data = buffer;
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
        func_004076D0(reinterpret_cast<LibCharacterRecord*>(output), equipment, 0);
        return;
    }

    D_001B64A8 = 1;
    func_004076D0(reinterpret_cast<LibCharacterRecord*>(output), equipment, level);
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

            func_0040A370(equipment, level, code, amount);
            learned = true;
        }
        else if (code >= 30 && code < 155)
        {
            func_0040A5C0(equipment, level, code, code == 0x92 ? 705 : 150);
            learned = true;
        }

        if (learned)
        {
            set_battle_skill_index(equipment, i, func_0040AE00(level, code));
        }
    }

    equipment->battle_strategy = 0;
    equipment->character_resource_variant = data->unk675[slot];
    equipment->encoded_anti_attack_aura_mask = 1 ^ 0x77;
    set_tactical_skill_state(equipment, 4, 1);
}

/**
 * @brief Store the halfword at 0x66C, using 1000 for values outside 0 to 999.
 * @param value Value to store.
 */
void LibClass3F5B80::func_003F49E0(s32 value)
{
    if (!(-1 < value && value < 1000))
    {
        value = 1000;
    }

    buffer->unk66C = value;
}

/**
 * @brief Store a byte in one of three backing-buffer slots.
 * @param index Slot index.
 * @param value Byte value.
 */
void LibClass3F5B80::func_003F4A10(s32 index, u8 value)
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
void LibClass3F5B80::func_003F4A50(s32 index, u8 value)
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
void LibClass3F5B80::func_003F4A90(s32 index, u8 value)
{
    if (index <= -1 || index >= 3)
    {
        return;
    }

    buffer->unk675[index] = value;
}

/**
 * @brief Read an entry's state byte when the index is in range.
 * @param index Entry index.
 * @return The state byte, or zero when the index is invalid.
 */
u8 LibClass3F5B80::func_003F4AD0(s32 index)
{
    if (index >= 0)
    {
        if (index < 0x1A)
        {
            return buffer->entries[index].unk04;
        }
    }

    return 0;
}

/**
 * @brief Read an entry's first word when the index is in range.
 * @param index Entry index.
 * @return The word, or zero when the index is invalid.
 */
u32 LibClass3F5B80::func_003F4B10(s32 index)
{
    if (index >= 0)
    {
        if (index < 0x1A)
        {
            return buffer->entries[index].unk00;
        }
    }

    return 0;
}

/**
 * @brief Return an entry's signed 16-bit value when the index is in range.
 * @param index Entry index.
 * @return The entry value, or -1 when the index is invalid.
 */
s32 LibClass3F5B80::func_003F4B50(s32 index)
{
    if (index >= 0)
    {
        if (index < 0x1A)
        {
            return buffer->entries[index].unk06;
        }
    }

    return -1;
}

/**
 * @brief Store a halfword value in the backing buffer, mapping -1 to 0x37.
 * @param value Value to store.
 */
void LibClass3F5B80::func_003F4B90(s32 value)
{
    if ((s16)value == -1)
    {
        value = 0x37;
    }

    buffer->unk668 = value;
}

/**
 * @brief Store two values in an entry when the index is in range.
 * @param index Entry index.
 * @param value Word value.
 * @param state Byte value.
 */
void LibClass3F5B80::func_003F4BC0(s32 index, u32 value, u8 state)
{
    if (index >= 0)
    {
        if (index < 0x1A)
        {
            LibClass3F5B80Entry* entry = &buffer->entries[index];
            entry->unk00 = value;
            entry->unk04 = state;
        }
    }
}

extern "C" const u8 D_004EC0D0[0x1A];

/** @brief Put the 26 entries in the order of the table at D_004EC0D0. */
void LibClass3F5B80::func_003F4BF0()
{
    LibClass3F5B80Entry sorted[0x1A];

    LibClass3F5B80Entry* out = sorted;

    for (s32 i = 0; i < 0x1A; i++, out++)
    {
        LibClass3F5B80Entry* entry = &buffer->entries[D_004EC0D0[i]];
        out->unk00 = entry->unk00;
        out->unk04 = entry->unk04;
        out->unk06 = entry->unk06;
    }

    memcpy_guess(buffer, sorted, sizeof(sorted));
}

/** @brief Copy the buffer's three records into resident entries 2 and 3. */
void LibClass3F5B80::func_003F4DE0()
{
    ResidentEntryTable* table = resident_get_entry_table(resident_get_system());
    u8* first = reinterpret_cast<u8*>(resident_find_entry(table, 2));
    u8* second = reinterpret_cast<u8*>(resident_find_entry(table, 3));

    for (s32 i = 0; i < 3; i++)
    {
        memcpy_guess(first, buffer->unk0E0[i], 0xC4);
        memcpy_guess(second, buffer->unk32C[i], 0x114);
        first += 0xC4;
        second += 0x114;
    }
}

/** The party members' record pointers func_003F9860 fills: three character records, then their equipment. */
struct LibPartyRecords
{
    LibCharacterRecord* records[3];
    LibCharacterEquipment* equipment[3];
};

/**
 * @brief Set up the preset battle party.
 * @param party The three members' record pointers.
 * @param mode Battle buffer halfword 0x66A.
 * @param first_name Name for character 1.
 * @param second_name Name for character 2.
 */
extern "C" void func_003F64A0(LibPartyRecords* party, s32 mode, char* first_name, char* second_name);

extern "C" const u16 D_00143BFE[];
extern "C" const s16 D_004EBFB0[];
extern "C" const u8 D_004EC0C0[];
extern "C" const s16 D_004EBEB0[];
extern "C" const s16 D_004EBFD0[];
extern "C" const s16 D_004EC010[];
extern "C" const s16 D_004EBFEC[];

/** Battle music override: an ID and kind pair and the track it picks. */
struct LibBattleTrackRow
{
    u16 id;
    u8 kind;
    u8 track;
};

extern "C" LibBattleTrackRow D_004EB980[];

// TODO: The track column is read through its own symbol; one table read as `.track` folds the +3 into the load.
extern "C" u8 D_004EB983[];

/**
 * @brief Set the battle up: store the settings, copy (or, for a preset battle, rebuild) the three party records,
 *        then fill the entry list: two fixed tracks, the area's track, each member's voice and six battle skill
 *        sounds, the battle ID's track and an override from D_004EB980.
 * @param id Battle ID.
 * @param kind Battle kind.
 * @param area Area; 0x32 sometimes becomes 0x34.
 * @param flags Option bits.
 */
void LibClass3F5B80::func_003F4EB0(s32 id, s32 kind, s32 area, u8 flags)
{
    s32 skill_kind;
    s32 skill_value;
    s32 skill_index;
    s32 skill_remainder;
    u8 party[0x20];
    char names[2][0x40];
    s32 used[6];
    LibClass3F5B80Buffer* data = buffer;
    bool preset = (data->unk0DC & 0x80) != 0;

    if (area == 0x32 && (resident_next_random_word() & 0xFFFF) < 0x4C2C)
    {
        area = 0x34;
    }

    if (preset)
    {
        area = data->unk674;
    }

    u8 clear = 0;
    data->unk673_2 = clear;
    data->unk673_3 = clear;
    data->unk673_4 = clear;
    data->unk673_0 = clear;
    data->unk0D0 = id;
    data->unk0D4 = kind;
    data->unk0D8 = area;
    data->unk670 = flags;

    if (data->unk66A >= 0 || preset)
    {
        ResidentEntryTable* table = resident_get_entry_table(resident_get_system());
        LibCharacterRecord* records = reinterpret_cast<LibCharacterRecord*>(resident_find_entry(table, 2));
        LibCharacterEquipment* equipment = reinterpret_cast<LibCharacterEquipment*>(resident_find_entry(table, 3));

        if (preset)
        {
            s32 members = data->unk671 + data->unk672;

            for (s32 i = 0; i < 3; i++)
            {
                memcpy_guess(data->unk0E0[i], records, 0xC4);
                memcpy_guess(data->unk32C[i], equipment, 0x114);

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
                    memcpy_guess(data->unk0E0[i], records, 0xC4);
                    memcpy_guess(data->unk32C[i], equipment, 0x114);
                    func_003F9860(party, i, (s32)records, (s32)equipment);
                }

                if (records->character_id == 1)
                {
                    strcpy_guess(names[0], equipment->character_name);
                }
                else if (records->character_id == 2)
                {
                    strcpy_guess(names[1], equipment->character_name);
                }

                records++;
                equipment++;
            }

            func_003F64A0(reinterpret_cast<LibPartyRecords*>(party), data->unk66A, names[0], names[1]);
        }
    }

    LibClass3F5B80Entry* entry = data->entries;
    data->entries[0].unk06 = 0xD7F;

    if (area >= 0x38)
    {
        area = 0x37;
    }
    else if (area < 0)
    {
        area = 0;
    }

    data->entries[1].unk06 = area + 0xD85;

    if (data->unk673_1 || (data->unk0DC & 2))
    {
        data->entries[2].unk06 = -1;
    }
    else
    {
        data->entries[2].unk06 = D_00143BFE[data->unk668 * 2];
    }

    entry += 3;
    ResidentEntryTable* table = resident_get_entry_table(resident_get_system());
    LibCharacterRecord* records = reinterpret_cast<LibCharacterRecord*>(resident_find_entry(table, 2));
    LibCharacterEquipment* equipment = reinterpret_cast<LibCharacterEquipment*>(resident_find_entry(table, 3));
    u32 options = flags;
    u32 special = options & 0x11;
    u32 option2 = options & 2;
    u32 option4 = options & 4;
    u32 option8 = options & 8;

    for (s32 slot = 0; slot < 3; slot++)
    {
        s32 i;
        s32 character = records->character_id;

        if (character > 0)
        {
            entry->unk06 = D_004EBFB0[character - 1];
            s16 item_id = equipment_item_id(equipment, 0);
            LibGameState* state = reinterpret_cast<LibGameState*>(D_001B64F8);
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
                weapon = (u16)D_001B64F0[index].weapon_variant;

                if (!(weapon < count) || weapon <= -1)
                {
                    weapon = 0;
                }
            }

            if (options != 0)
            {
                if (character == 1)
                {
                    if (special)
                    {
                        if (weapon == 10)
                        {
                            entry->unk06 = 0xF2C;
                        }
                        else
                        {
                            entry->unk06 = 0xF2A;
                        }

                        data->unk673_4 = 1;
                        data->unk673_2 = 1;
                    }
                    else if (option2 || data->unk66A >= 0)
                    {
                        entry->unk06 = 0xF2B;
                        data->unk673_2 = 1;
                        data->unk673_0 = 1;
                    }
                }
                else if (character == 2)
                {
                    if (option4 || data->unk66A >= 0)
                    {
                        entry->unk06 = 0xF63;
                        data->unk673_3 = 1;
                    }
                    else if (option8)
                    {
                        entry->unk06 = 0xF64;
                        data->unk673_3 = 1;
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

                s32 voice = entry->unk06 + (weapon + variant * count);

                if (preset)
                {
                    if (character == 1)
                    {
                        if (variant == 4)
                        {
                            voice = 0xF2A;
                            data->unk673_4 = 1;
                            data->unk673_2 = 1;
                        }
                        else if (variant >= 5)
                        {
                            voice = 0xF2B;
                            data->unk673_2 = 1;
                            data->unk673_0 = 1;
                        }
                    }
                    else if (character == 2)
                    {
                        if (variant == 4)
                        {
                            voice = 0xF64;
                            data->unk673_3 = 1;
                        }
                        else if (variant >= 5)
                        {
                            voice = 0xF63;
                            data->unk673_3 = 1;
                        }
                    }
                }

                entry->unk06 = voice;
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
                    s32 result = func_00408850(equipment, character, skill, &skill_kind, &skill_value, &skill_index,
                                               &skill_remainder);

                    if (result == 1 && skill_kind >= 30 && skill_kind <= 128)
                    {
                        entry->unk06 = D_004EBEB0[skill_kind - 1];
                        found = true;
                    }
                    else if (result != 0 && skill_kind > 0 && skill_kind < 30)
                    {
                        if (character == 2)
                        {
                            found = true;
                            entry->unk06 = D_004EBFD0[skill_kind - 1];
                        }
                        else if (character == 9)
                        {
                            found = true;
                            entry->unk06 = D_004EC010[skill_kind - 1];
                        }
                    }
                }

                if (!found)
                {
                    entry->unk06 = -1;
                }
                else
                {
                    s32 j;

                    for (j = 0; j < 6; j++)
                    {
                        if (entry->unk06 == used[j])
                        {
                            entry->unk06 = -1;
                            break;
                        }
                    }

                    if (j >= 6)
                    {
                        used[i] = entry->unk06;
                    }
                }

                entry++;
            }
        }
        else
        {
            for (s32 i = 0; i < 7; i++, entry++)
            {
                entry->unk06 = -1;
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

    if (!(data->unk0DC & 0x80))
    {
        entry->unk06 = id + 0xDBD;
        entry++;
    }
    else
    {
        entry->unk06 = -1;
        entry++;
    }

    entry->unk06 = -1;
    data->unk66F = 0;

    if (!(data->unk0DC & 0x80))
    {
        for (u32 i = 0; i < 0x14A; i++)
        {
            if (id == D_004EB980[i].id && kind == D_004EB980[i].kind)
            {
                u8* track = &D_004EB983[i * sizeof(LibBattleTrackRow)];
                entry->unk06 = D_004EBFEC[*track];
                data->unk66F = *track;
                break;
            }
        }
    }
}

/**
 * @brief Pick a new 16-byte aligned place for the buffer inside the object at random, clear it and set its defaults.
 * @param object Object to reset.
 */
static inline void reset_buffer(LibClass3F5B80* object)
{
    object->buffer = reinterpret_cast<LibClass3F5B80Buffer*>(object->unk00 + ((TIMER0_COUNT + resident_next_random_word()) & 0xF) * 16);
    memset_guess(object->buffer, 0, sizeof(LibClass3F5B80Buffer));
    LibClass3F5B80Entry* entry = object->buffer->entries;

    for (s32 i = 0; i < 0x1A; i++, entry++)
    {
        entry->unk06 = -1;
    }

    object->buffer->unk668 = 0x37;
    object->buffer->unk66A = -1;
    object->buffer->unk66C = 0x5A;
}

/** @brief Pick a new aligned buffer and reset it as the constructor does. */
void LibClass3F5B80::func_003F5AC0()
{
    reset_buffer(this);
}

/** @brief Initialize the buffer and its entry table. */
LibClass3F5B80::LibClass3F5B80()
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
    u32 seed = D_001B65B8 = 1664525L * D_001B65B8 + 1013904223L;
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
 * @param party The three members' record pointers.
 * @param mode Battle buffer halfword 0x66A.
 * @param first_name Name for character 1.
 * @param second_name Name for character 2.
 */
extern "C" void func_003F64A0(LibPartyRecords* party, s32 mode, char* first_name, char* second_name)
{
    for (s32 i = 0; i < 3; i++)
    {
        func_004076D0(party->records[i], party->equipment[i], 0);
    }

    LibCharacterRecord* first = party->records[0];
    LibCharacterRecord* second = party->records[1];
    LibCharacterEquipment* first_equipment = party->equipment[0];
    LibCharacterEquipment* second_equipment = party->equipment[1];
    func_004076D0(first, first_equipment, 1);
    func_004076D0(second, second_equipment, 2);
    copy_character_name(first_equipment->character_name, first_name);
    copy_character_name(second_equipment->character_name, second_name);
    first_equipment->battle_strategy = 5;
    second_equipment->battle_strategy = 5;
    func_0040A5C0(first_equipment, 1, 0x1F, 8);
    func_0040A5C0(first_equipment, 1, 0x23, 8);
    set_battle_skill_index(first_equipment, 0, func_0040AE00(1, 0x1F));
    set_battle_skill_index(first_equipment, 1, func_0040AE00(1, 0x1F));
    set_battle_skill_index(first_equipment, 2, func_0040AE00(1, 0x23));
    set_battle_skill_index(first_equipment, 3, func_0040AE00(1, 0x23));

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
