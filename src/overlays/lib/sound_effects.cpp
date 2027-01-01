#include "include_asm.h"
#include "vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "clamp.h"
#include "overlays/lib/blend_transform.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene_objects.h"
#include "main/resident_data.h"
#include "overlays/lib/sound_effects.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/ui_object.h"
#include "overlays/lib/image_animation.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/emission.h"
#include "overlays/lib/particle_grid.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/emission_vu0.h"
#include "overlays/lib/light_vu0.h"
#include "overlays/lib/memory_card.h"
#include "overlays/lib/image_capture.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/occluder_vu0.h"
#include "overlays/lib/ripple_vu0.h"
#include "overlays/lib/light_random.h"
#include "sdk/main/libkernl_00121940.h"
#include "ee.h"
#include "sdk/main/libmc_0012BB10.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "main/sound_set.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_0013C6D0.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "main/utility.h"
#include "main/resource_queue.h"

/** @brief Leave the element uninitialized. */
inline LibVectorEntry::LibVectorEntry()
{
}

/** Sound bank set Lib plays its sounds through. */
extern ResidentSoundBankSet* g_sound_banks;

/** Per sound bank slot: the last voice line asked to hold back the next sound of some events. */
extern u8 D_001B6528[RESIDENT_SOUND_BANK_SLOT_COUNT];

/** Sound number tables for func_0042EB50, four numbers each; entries 1 to 10 are used. */
extern s16* D_004ED0EC[];

/** Sound number tables for func_0042F160, two numbers each; entries 1 to 10 are used. */
extern s16* D_004ECCDC[];

/** Sound number tables for func_0042F0D0, four numbers each; entries 1 to 10 are used. */
extern s16* D_004ECD0C[];

/** Sound number tables for func_0042EBE0, two sets of six numbers; entries 1 to 10 are used. */
extern s16* D_004ED0BC[];

/** Sound number tables for func_0042EF30, three bands of ten numbers; entries 1 to 10 are used. */
extern s16* D_004ECFBC[];

/** Sound number tables for lib_pick_start_voice, four groups of three numbers; entries 1 to 10 are used. */
extern s16 (*D_004ECB3C[])[3];

/** Sound number tables for func_0042F250, three numbers for each of three levels; entries 1 to 10 are used. */
extern s16* D_004ECCAC[];

/**
 * @brief Play one of four sounds from a table at random, following an emitter.
 * @param emitter Object the sound follows.
 * @param table Table index, 1 to 10.
 * @return Slot identifier of the sound, or 0 for a bad index.
 */
s32 func_0042EB50(LibTransform* emitter, s32 table)
{
    s16* numbers;

    if (table <= 0 || table > 10)
    {
        return 0;
    }

    numbers = D_004ED0EC[table];
    return resident_sound_bank_set_play_voice(g_sound_banks, numbers[resident_random_below(4)], emitter, 0, 0x7F, 0);
}

/**
 * @brief Play a voice line from one of two sets by level.
 * @param emitter Object the sound follows.
 * @param numbers Sound number table.
 * @param first Index of the first number to pick from; one of it and the next is picked at random.
 * @return Slot identifier of the sound.
 */
static inline s32 lib_play_level_voice(LibTransform* emitter, const s16* numbers, s32 first)
{
    return resident_sound_bank_set_play_voice(g_sound_banks, numbers[first + resident_random_below(2)], emitter, 0, 0x7F, 0);
}

/**
 * @brief Sometimes play a voice line chosen by a value from the system settings grid: never below 10, more often and
 *        at a higher level (one per 8 above 10, up to 4) as it grows; some entries use the second set.
 * @param emitter Object the sound follows.
 * @param table Table index and grid column, 1 to 10.
 * @param entry Grid row, 1 to 10.
 * @return Slot identifier of the sound, or 0 when nothing plays.
 */
s32 func_0042EBE0(LibTransform* emitter, s32 table, s32 entry)
{
    if (table <= 0 || table > 10)
    {
        return 0;
    }

    if (entry <= 0 || entry > 10)
    {
        return 0;
    }

    if (!resident_poll_resource_queue(g_resource_queue))
    {
        return 0;
    }

    LibSystemSettings* settings =
        reinterpret_cast<LibSystemSettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_SYSTEM_SETTINGS));
    s32 value = lib_get_relationship(settings, entry, table);

    if (value < 10)
    {
        return 0;
    }

    if (resident_rand() > (u32)(value * 90))
    {
        return 0;
    }

    s32 level = (value - 10) / 8;

    if (level > 4)
    {
        level = 4;
    }

    s16* numbers = D_004ED0BC[table];

    switch (table)
    {
    case 1:
        if (entry == 5)
        {
            return lib_play_level_voice(emitter, numbers, level + 6);
        }

        return lib_play_level_voice(emitter, numbers, level);
    case 2:
        if (entry != 1 && entry != 8 && entry != 7)
        {
            return lib_play_level_voice(emitter, numbers, level + 6);
        }

        return lib_play_level_voice(emitter, numbers, level);
    case 4:
        if (entry == 2 || entry == 3 || entry == 5 || entry == 8)
        {
            return lib_play_level_voice(emitter, numbers, level + 6);
        }

        return lib_play_level_voice(emitter, numbers, level);
    default:
        return lib_play_level_voice(emitter, numbers, level);
    }
}

/**
 * @brief Sometimes play a voice line chosen by a value from the system settings grid: never below 10, more often and
 *        from a higher band as the value grows (bands from 30 and 45).
 * @param emitter Object the sound follows.
 * @param table Table index and grid column, 1 to 10.
 * @param entry Number in the band and grid row, 1 to 10.
 * @return Slot identifier of the sound, or 0 when nothing plays.
 */
s32 func_0042EF30(LibTransform* emitter, s32 table, s32 entry)
{
    if (table <= 0 || table > 10)
    {
        return 0;
    }

    if (entry <= 0 || entry > 10)
    {
        return 0;
    }

    if (!resident_poll_resource_queue(g_resource_queue))
    {
        return 0;
    }

    LibSystemSettings* settings =
        reinterpret_cast<LibSystemSettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_SYSTEM_SETTINGS));
    s32 value = lib_get_relationship(settings, entry, table);

    if (value < 10)
    {
        return 0;
    }

    if (resident_rand() > (u32)(value * 80))
    {
        return 0;
    }

    s16* numbers = D_004ECFBC[table];

    if (value < 30)
    {
        return resident_sound_bank_set_play_voice(g_sound_banks, numbers[entry - 1], emitter, 0, 0x7F, 0);
    }

    if (value < 45)
    {
        return resident_sound_bank_set_play_voice(g_sound_banks, numbers[entry + 9], emitter, 0, 0x7F, 0);
    }

    return resident_sound_bank_set_play_voice(g_sound_banks, numbers[entry + 19], emitter, 0, 0x7F, 0);
}

/**
 * @brief Play one of four sounds from a second set of tables at random, following an emitter.
 * @param emitter Object the sound follows.
 * @param table Table index, 1 to 10.
 * @return Slot identifier of the sound, or 0 for a bad index.
 */
s32 func_0042F0D0(LibTransform* emitter, s32 table)
{
    s16* numbers;

    if (table <= 0 || table > 10)
    {
        return 0;
    }

    numbers = D_004ECD0C[table];
    return resident_sound_bank_set_play_voice(g_sound_banks, numbers[resident_random_below(4)], emitter, 0, 0x7F, 0);
}

/**
 * @brief Play one of two sounds from a table, the first most of the time, following an emitter.
 * @param emitter Object the sound follows.
 * @param table Table index, 1 to 10.
 * @return Slot identifier of the sound, or 0 for a bad index.
 */
s32 func_0042F160(LibTransform* emitter, s32 table)
{
    s16* numbers;

    if (table <= 0 || table > 10)
    {
        return 0;
    }

    numbers = D_004ECCDC[table];

    if (resident_rand() < 24000)
    {
        return resident_sound_bank_set_play_voice(g_sound_banks, numbers[0], emitter, 0, 0x7F, 0);
    }

    return resident_sound_bank_set_play_voice(g_sound_banks, numbers[1], emitter, 0, 0x7F, 0);
}

/**
 * @brief Play sound data following an emitter, when the sound bank set is up.
 * @param emitter Object the sound follows.
 * @param buffer Sound data to play.
 * @param owns_buffer Nonzero to free the buffer when the sound ends.
 * @return Slot identifier of the sound, or 0 without a sound bank set.
 */
s32 func_0042F210(LibTransform* emitter, u8* buffer, s32 owns_buffer)
{
    if (g_sound_banks == 0)
    {
        return 0;
    }

    return resident_sound_bank_set_play_data(g_sound_banks, buffer, emitter, 0, 0x7F, 0, owns_buffer);
}

/**
 * @brief Test whether exactly one of the sound bank set's banks is loaded.
 * @return Nonzero when exactly one is.
 */
static inline u8 lib_one_sound_bank_loaded()
{
    ResidentSoundBankSet* set = g_sound_banks;
    s32 loaded = 0;

    for (s32 i = 0; i < RESIDENT_SOUND_BANK_SLOT_COUNT; i++)
    {
        if (set->banks[i])
        {
            loaded++;
        }
    }

    if (loaded == 1)
    {
        return 1;
    }

    return 0;
}

/**
 * @brief Pick a sound number from a table by level: each of six conditions adds a half level, up to level two.
 * @param table Table index, 1 to 10.
 * @param amount Adds a half level from 7200 and another from 28800.
 * @param value Adds a half level above limit, and another above four times limit.
 * @param limit See value.
 * @param count Adds a half level above zero and another from four.
 * @return Sound number, or 0 for a bad index.
 */
s32 func_0042F250(s32 table, s32 amount, s32 value, s32 limit, s32 count)
{
    if (table <= 0 || table > 10)
    {
        return 0;
    }

    s32 level = 0;

    if (amount >= 7200)
    {
        level++;
    }

    if (amount >= 28800)
    {
        level++;
    }

    if (limit < value)
    {
        level++;
    }

    if (limit * 4 < value)
    {
        level++;
    }

    if (count > 0)
    {
        level++;
    }

    if (count > 3)
    {
        level++;
    }

    level = clamp_high(level >> 1, 2);
    s16* numbers = D_004ECCAC[table];

    if (table == 1 && level == 1)
    {
        if (lib_one_sound_bank_loaded())
        {
            s32 pick = resident_random_below(3);

            if (pick == 0)
            {
                return 0x13CC;
            }

            return numbers[3 + pick];
        }
    }

    return numbers[level * 3 + resident_random_below(3)];
}

/**
 * @brief Play sound data following an emitter, when the sound bank set is up.
 * @param emitter Object the sound follows.
 * @param buffer Sound data to play.
 * @param owns_buffer Nonzero to free the buffer when the sound ends.
 * @return Slot identifier of the sound, or 0 without a sound bank set.
 */
s32 func_0042F3E0(LibTransform* emitter, u8* buffer, s32 owns_buffer)
{
    if (g_sound_banks == 0)
    {
        return 0;
    }

    return resident_sound_bank_set_play_data(g_sound_banks, buffer, emitter, 0, 0x7F, 0, owns_buffer);
}

/**
 * @brief Pick a sound number from a group: the first, or one of the other two at random.
 * @param group Group of three sound numbers.
 * @param random Nonzero to pick one of the other two at random.
 * @return Sound number.
 */
static inline s32 lib_pick_voice_file(const s16* group, s32 random)
{
    if (random == 0)
    {
        return group[0];
    }

    const s16* alternatives = &group[1];

    return alternatives[resident_random_below(2)];
}

/**
 * @brief Pick the voice file of the line that a party member says at the start of a battle.
 * @param character_id Character, 1 to 10.
 * @param party_level Average level of the party.
 * @param enemy_level Average level of the enemies; more than ten levels apart from the party has lines of its own.
 * @param speaker Zero for the first to speak, whose line is fixed; others get one of two at random.
 * @param has_special_start Nonzero for a battle that starts with an advantage or a disadvantage.
 * @return Resource number of the file, or 0 for a character without lines.
 */
s32 lib_pick_start_voice(s32 character_id, s32 party_level, s32 enemy_level, s32 speaker, s32 has_special_start)
{
    if (character_id <= 0 || character_id > 10)
    {
        return 0;
    }

    s16 (*groups)[3] = D_004ECB3C[character_id];

    if (has_special_start)
    {
        return lib_pick_voice_file(groups[3], speaker);
    }

    if (enemy_level + 10 < party_level)
    {
        return lib_pick_voice_file(groups[0], speaker);
    }

    if (party_level + 10 < enemy_level)
    {
        return lib_pick_voice_file(groups[2], speaker);
    }

    return lib_pick_voice_file(groups[1], speaker);
}

/**
 * @brief Play a sound bank slot's sound for an event, or now and then one of the slot character's voice lines for it.
 *
 * Each slot remembers whether its last voice line asked to hold back the next sound of some events.
 * @param emitter Object the sound follows.
 * @param slot Sound bank slot.
 * @param event Event the sound is for.
 * @param voice Nonzero to allow a voice line instead of the slot's sound.
 * @return Slot identifier of the sound, or 0 when nothing plays.
 */
s32 func_0042F550(LibTransform* emitter, s32 slot, s32 event, s32 voice)
{
    if (g_sound_banks == 0)
    {
        return 0;
    }

    if (g_sound_banks->loading != 0)
    {
        return 0;
    }

    if (voice == 0 || !resident_poll_resource_queue(g_resource_queue) || resident_rand() < 30000)
    {
        u8* held = &D_001B6528[slot];

        if (*held)
        {
            *held = 0;

            switch (g_sound_banks->banks[slot])
            {
            case 1:
                switch (event)
                {
                case 0xB:
                case 0xD:
                case 0x10:
                case 0x12:
                case 0x15:
                case 0x17:
                case 0x19:
                case 0x1B:
                case 0x1D:
                    return 0;
                }

                break;
            case 5:
                switch (event)
                {
                case 0x13:
                case 0x15:
                    return 0;
                }

                break;
            }
        }

        *held = 0;
        return resident_sound_bank_set_play(g_sound_banks, slot, event, emitter, 0, 0x7F, 0);
    }

    switch (g_sound_banks->banks[slot])
    {
    case 1:
        switch (event)
        {
        case 0xA:
            D_001B6528[slot] = 1;
            return resident_sound_play_voice(g_sound, 0x1357, emitter, 0, 0x7F, 0);
        case 0xC:
            D_001B6528[slot] = 1;
            return resident_sound_play_voice(g_sound, 0x1358, emitter, 0, 0x7F, 0);
        case 0xE:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1359, emitter, 0, 0x7F, 0);
        case 0xF:
            D_001B6528[slot] = 1;
            return resident_sound_play_voice(g_sound, 0x135A, emitter, 0, 0x7F, 0);
        case 0x11:
            D_001B6528[slot] = 1;
            return resident_sound_play_voice(g_sound, 0x135B, emitter, 0, 0x7F, 0);
        case 0x13:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x135C, emitter, 0, 0x7F, 0);
        case 0x14:
            D_001B6528[slot] = 1;
            return resident_sound_play_voice(g_sound, 0x135D, emitter, 0, 0x7F, 0);
        case 0x16:
            D_001B6528[slot] = 1;
            return resident_sound_play_voice(g_sound, 0x135E, emitter, 0, 0x7F, 0);
        case 0x18:
            D_001B6528[slot] = 1;
            return resident_sound_play_voice(g_sound, 0x135F, emitter, 0, 0x7F, 0);
        case 0x1A:
            D_001B6528[slot] = 1;
            return resident_sound_play_voice(g_sound, 0x1360, emitter, 0, 0x7F, 0);
        case 0x1C:
            D_001B6528[slot] = 1;
            return resident_sound_play_voice(g_sound, 0x1361, emitter, 0, 0x7F, 0);
        case 0xB:
        case 0xD:
        case 0x10:
        case 0x12:
        case 0x15:
        case 0x17:
        case 0x19:
        case 0x1B:
        case 0x1D:
            D_001B6528[slot] = 0;
            return 0;
        }

        break;
    case 3:
        switch (event)
        {
        case 0xA:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1362, emitter, 0, 0x7F, 0);
        case 0xB:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1363, emitter, 0, 0x7F, 0);
        case 0xC:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1364, emitter, 0, 0x7F, 0);
        case 0xD:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1365, emitter, 0, 0x7F, 0);
        case 0xE:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1366, emitter, 0, 0x7F, 0);
        case 0xF:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1367, emitter, 0, 0x7F, 0);
        case 0x10:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1368, emitter, 0, 0x7F, 0);
        case 0x11:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1369, emitter, 0, 0x7F, 0);
        case 0x12:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x136A, emitter, 0, 0x7F, 0);
        case 0x13:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x136B, emitter, 0, 0x7F, 0);
        case 0x14:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x136C, emitter, 0, 0x7F, 0);
        }

        break;
    case 4:
        switch (event)
        {
        case 0xA:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x136D, emitter, 0, 0x7F, 0);
        case 0xB:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x136E, emitter, 0, 0x7F, 0);
        case 0xC:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x136F, emitter, 0, 0x7F, 0);
        case 0xD:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1370, emitter, 0, 0x7F, 0);
        case 0xE:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1371, emitter, 0, 0x7F, 0);
        case 0xF:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1372, emitter, 0, 0x7F, 0);
        case 0x10:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1373, emitter, 0, 0x7F, 0);
        case 0x11:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1374, emitter, 0, 0x7F, 0);
        case 0x12:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1375, emitter, 0, 0x7F, 0);
        case 0x13:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1376, emitter, 0, 0x7F, 0);
        case 0x14:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1377, emitter, 0, 0x7F, 0);
        }

        break;
    case 5:
        switch (event)
        {
        case 0xA:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1378, emitter, 0, 0x7F, 0);
        case 0xB:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1379, emitter, 0, 0x7F, 0);
        case 0xC:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x137A, emitter, 0, 0x7F, 0);
        case 0xD:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x137B, emitter, 0, 0x7F, 0);
        case 0xE:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x137C, emitter, 0, 0x7F, 0);
        case 0xF:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x137D, emitter, 0, 0x7F, 0);
        case 0x10:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x137E, emitter, 0, 0x7F, 0);
        case 0x11:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x137F, emitter, 0, 0x7F, 0);
        case 0x12:
            D_001B6528[slot] = 1;
            return resident_sound_play_voice(g_sound, 0x1380, emitter, 0, 0x7F, 0);
        case 0x14:
            D_001B6528[slot] = 1;
            return resident_sound_play_voice(g_sound, 0x1381, emitter, 0, 0x7F, 0);
        case 0x16:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1382, emitter, 0, 0x7F, 0);
        case 0x13:
        case 0x15:
            D_001B6528[slot] = 0;
            return 0;
        }

        break;
    case 6:
        switch (event)
        {
        case 0xA:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1383, emitter, 0, 0x7F, 0);
        case 0xB:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1384, emitter, 0, 0x7F, 0);
        case 0xC:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1385, emitter, 0, 0x7F, 0);
        case 0xD:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1386, emitter, 0, 0x7F, 0);
        case 0xE:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1387, emitter, 0, 0x7F, 0);
        case 0xF:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1388, emitter, 0, 0x7F, 0);
        case 0x10:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1389, emitter, 0, 0x7F, 0);
        case 0x11:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x138A, emitter, 0, 0x7F, 0);
        case 0x12:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x138B, emitter, 0, 0x7F, 0);
        case 0x13:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x138C, emitter, 0, 0x7F, 0);
        case 0x14:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x138D, emitter, 0, 0x7F, 0);
        }

        break;
    case 7:
        switch (event)
        {
        case 0xA:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x138E, emitter, 0, 0x7F, 0);
        case 0xB:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x138F, emitter, 0, 0x7F, 0);
        case 0xC:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1390, emitter, 0, 0x7F, 0);
        case 0xD:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1391, emitter, 0, 0x7F, 0);
        case 0xE:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1392, emitter, 0, 0x7F, 0);
        case 0xF:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1393, emitter, 0, 0x7F, 0);
        case 0x10:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1394, emitter, 0, 0x7F, 0);
        case 0x11:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1395, emitter, 0, 0x7F, 0);
        case 0x12:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1396, emitter, 0, 0x7F, 0);
        case 0x13:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1397, emitter, 0, 0x7F, 0);
        case 0x14:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1398, emitter, 0, 0x7F, 0);
        }

        break;
    case 8:
        switch (event)
        {
        case 0xA:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x1399, emitter, 0, 0x7F, 0);
        case 0xB:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x139A, emitter, 0, 0x7F, 0);
        case 0xC:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x139B, emitter, 0, 0x7F, 0);
        case 0xD:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x139C, emitter, 0, 0x7F, 0);
        case 0xE:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x139D, emitter, 0, 0x7F, 0);
        case 0xF:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x139E, emitter, 0, 0x7F, 0);
        case 0x10:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x139F, emitter, 0, 0x7F, 0);
        case 0x11:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x13A0, emitter, 0, 0x7F, 0);
        case 0x12:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x13A1, emitter, 0, 0x7F, 0);
        case 0x13:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x13A2, emitter, 0, 0x7F, 0);
        case 0x14:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x13A3, emitter, 0, 0x7F, 0);
        }

        break;
    case 9:
        switch (event)
        {
        case 0xA:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x13A4, emitter, 0, 0x7F, 0);
        case 0xB:
            D_001B6528[slot] = 1;
            return resident_sound_play_voice(g_sound, 0x13A5, emitter, 0, 0x7F, 0);
        case 0xD:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x13A6, emitter, 0, 0x7F, 0);
        case 0xE:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x13A7, emitter, 0, 0x7F, 0);
        case 0xF:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x13A8, emitter, 0, 0x7F, 0);
        default:
            break;
        }

        break;
    case 10:
        switch (event)
        {
        case 0xA:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x13A9, emitter, 0, 0x7F, 0);
        case 0xB:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x13AA, emitter, 0, 0x7F, 0);
        case 0xC:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x13AB, emitter, 0, 0x7F, 0);
        case 0xD:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x13AC, emitter, 0, 0x7F, 0);
        case 0xE:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x13AD, emitter, 0, 0x7F, 0);
        case 0xF:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x13AE, emitter, 0, 0x7F, 0);
        case 0x10:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x13AF, emitter, 0, 0x7F, 0);
        case 0x11:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x13B0, emitter, 0, 0x7F, 0);
        case 0x12:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x13B1, emitter, 0, 0x7F, 0);
        case 0x13:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x13B2, emitter, 0, 0x7F, 0);
        case 0x14:
            D_001B6528[slot] = 0;
            return resident_sound_play_voice(g_sound, 0x13B3, emitter, 0, 0x7F, 0);
        }

        break;
    }

    return 0;
}

/**
 * @brief Play sound 9 of a sound bank slot following an emitter, unless banks are still loading.
 * @param emitter Object the sound follows.
 * @param slot Sound bank slot.
 * @return Slot identifier of the sound, or 0 without a sound bank set or while it loads.
 */
s32 func_00430AA0(LibTransform* emitter, s32 slot)
{
    if (g_sound_banks == 0)
    {
        return 0;
    }

    if (g_sound_banks->loading != 0)
    {
        return 0;
    }

    return resident_sound_bank_set_play(g_sound_banks, slot, 9, emitter, 0, 0x7F, 0);
}

/**
 * @brief Play a sound slot for a drop from one value to another, picked by how far it fell against a maximum.
 * @param emitter Object the sound follows.
 * @param bank Bank argument passed on to the sound bank set.
 * @param current Value after the drop.
 * @param previous Value before the drop; a rise plays nothing.
 * @param maximum Maximum the drop is measured against.
 * @return Slot identifier of the sound, or 0 when nothing plays.
 */
s32 func_00430B00(LibTransform* emitter, s32 bank, s32 current, s32 previous, s32 maximum)
{
    if (g_sound_banks == 0)
    {
        return 0;
    }

    if (g_sound_banks->loading != 0)
    {
        return 0;
    }

    s32 drop = previous - current;

    if (drop < 0)
    {
        return 0;
    }

    if ((previous >= maximum >> 2 && drop < maximum >> 2) || (previous >= maximum >> 3 && drop < maximum >> 3))
    {
        return resident_sound_bank_set_play(g_sound_banks, bank, 8, emitter, 0, 0x7F, 0);
    }

    if (current > maximum >> 4)
    {
        if (resident_rand() < 20000)
        {
            return resident_sound_bank_set_play(g_sound_banks, bank, 7, emitter, 0, 0x7F, 0);
        }

        return resident_sound_bank_set_play(g_sound_banks, bank, 6, emitter, 0, 0x7F, 0);
    }

    if (resident_rand() < 10000)
    {
        return resident_sound_bank_set_play(g_sound_banks, bank, 6, emitter, 0, 0x7F, 0);
    }

    return resident_sound_bank_set_play(g_sound_banks, bank, 5, emitter, 0, 0x7F, 0);
}

/**
 * @brief Play a sound slot by kind: kinds 0 and 1 pick one of two slots at random, any other kind slot 4.
 * @param emitter Object the sound follows.
 * @param bank Bank argument passed on to the sound bank set.
 * @param kind Sound kind.
 * @return Slot identifier of the sound, or 0 when nothing plays.
 */
s32 func_00430CA0(LibTransform* emitter, s32 bank, s32 kind)
{
    if (g_sound_banks == 0)
    {
        return 0;
    }

    if (g_sound_banks->loading != 0)
    {
        return 0;
    }

    switch (kind)
    {
    case 0:
        if (resident_rand() < 0x2000)
        {
            return resident_sound_bank_set_play(g_sound_banks, bank, 1, emitter, 0, 0x7F, 0);
        }

        return resident_sound_bank_set_play(g_sound_banks, bank, 0, emitter, 0, 0x7F, 0);
    case 1:
        if (resident_rand() < 0x2000)
        {
            return resident_sound_bank_set_play(g_sound_banks, bank, 3, emitter, 0, 0x7F, 0);
        }

        return resident_sound_bank_set_play(g_sound_banks, bank, 2, emitter, 0, 0x7F, 0);
    default:
        return resident_sound_bank_set_play(g_sound_banks, bank, 4, emitter, 0, 0x7F, 0);
    }
}

/** Half the camera's screen width, for the occluder upload. */
extern float D_001B652C;

/** Half the camera's screen height, for the occluder upload. */
extern float D_001B6530;

/** Camera near depth, for the occluder upload. */
extern float D_001B6534;

/** Camera far depth, for the occluder upload. */
extern float D_001B6538;

/**
 * @brief Collect up to 128 occluders, upload the ones in view to VU0 (nine qwords each from qword 8) and note the
 *        nearest one's depth.
 * @param camera Camera to test against.
 * @param matrix Depth-scaled view matrix.
 * @return Number of occluders uploaded.
 */
s32 LibOccluderList::func_00430E00(LibCamera* camera, const LibMatrix44Value* matrix)
{
    s32 count = 0;
    LibOccluder** nodes = this->nodes;
    LibListSentinel* node = &sentinel;

    for (;;)
    {
        node = node->next;

        if (at_list_end(&sentinel, node))
        {
            break;
        }

        nodes[count++] = reinterpret_cast<LibOccluder*>(node);

        if (count >= 128)
        {
            return 0;
        }

        static_cast<LibTransformOwner*>(static_cast<LibListObject*>(node))->update_transform_matrix();
    }

    if (count == 0)
    {
        return 0;
    }

    LibVector4 position;
    position.x = camera->transform.m[0][3];
    position.y = camera->transform.m[1][3];
    position.z = camera->transform.m[2][3];
    position.w = 1.0f;
    float nearest = 1e30f;
    vu0_load_vf24_vf27(matrix);
    count = 0;
    float near;
    float far;
    float half_width = 0.5f * (camera->screen_max.x - camera->screen_min.x);
    float half_height = 0.5f * (camera->screen_max.y - camera->screen_min.y);
    far = camera->screen_max.z;
    near = camera->screen_min.z;
    D_001B6534 = near;
    D_001B6538 = far;
    D_001B652C = half_width;
    D_001B6530 = half_height;
    s32 slot = 8;
    s32 total = node_count;

    for (s32 i = 0; i < total; i++)
    {
        LibOccluder* occluder = nodes[i];

        if (occluder->upload_if_visible(&position, slot) && !(occluder->depth < camera->screen_min.z))
        {
            slot += 9;
            nodes[count++] = occluder;

            if (occluder->depth < nearest)
            {
                nearest = occluder->depth;
            }
        }

        if (count >= 26)
        {
            break;
        }
    }

    if (count == 0)
    {
        return 0;
    }

    nearest_depth = nearest;
    return count;
}

/**
 * @brief Work out the four corners of the rectangle from its half extents, in the xz plane at y zero.
 * @param object Rectangle; the corners' w is left alone.
 */
void lib_occluder_update_corners(LibOccluder* object)
{
    object->corners[0].x = -object->half_width;
    object->corners[0].y = 0.0f;
    object->corners[0].z = -object->half_depth;
    object->corners[1].x = object->half_width;
    object->corners[1].y = 0.0f;
    object->corners[1].z = -object->half_depth;
    object->corners[2].x = object->half_width;
    object->corners[2].y = 0.0f;
    object->corners[2].z = object->half_depth;
    object->corners[3].x = -object->half_width;
    object->corners[3].y = 0.0f;
    object->corners[3].z = object->half_depth;
}

/**
 * @brief Add a projected corner's outcode bits: 1/2 right/left of the half width, 4/8 below/above the half height,
 *        0x10/0x20 nearer/farther than the depth range.
 * @param point Projected corner.
 * @param code Outcode to add to.
 */
static inline void occluder_outcode(const LibVector4* point, s32& code)
{
    if (!(point->x <= D_001B652C))
    {
        code |= 1;
    }
    else if (point->x < -D_001B652C)
    {
        code |= 2;
    }

    if (!(point->y <= D_001B6530))
    {
        code |= 4;
    }
    else if (point->y < -D_001B6530)
    {
        code |= 8;
    }

    if (point->z < D_001B6534)
    {
        code |= 0x10;
    }
    else if (!(point->z <= D_001B6538))
    {
        code |= 0x20;
    }
}

/**
 * @brief Upload an occluder's corners and edge normals to VU0 and tell whether it can hide anything.
 * @param position Viewer position.
 * @param slot VU0 data slot (quadword) the corners and normals go to.
 * @return Zero when the occluder faces away (one-sided) or all four corners are off the same side of the view, else one.
 */
s32 LibOccluder::upload_if_visible(const LibVector4* position, s32 slot)
{
    LibVector4 points[5];
    vu0_occluder_load_matrix(reinterpret_cast<u8*>(this) + 0x90, slot);
    vu0_occluder_build_faces(corners, position);
    vu0_occluder_store_first_corners(points);
    vu0_occluder_store_last_corners(points);
    float depth = 1e30f;
    depth = ee_min(points[0].z, depth);
    depth = ee_min(points[1].z, depth);
    depth = ee_min(points[2].z, depth);
    vu0_occluder_normalize_fourth();
    depth = ee_min(points[3].z, depth);
    this->depth = depth;
    vu0_occluder_normalize_fifth();

    if (!(points[4].z <= 0.0f))
    {
        vu0_occluder_flip_normals();

        if (one_sided)
        {
            return 0;
        }
    }

    vu0_occluder_store_normals();
    s32 first = 0;
    s32 second = 0;
    s32 third = 0;
    s32 fourth = 0;
    vu0_occluder_project_first(points);
    occluder_outcode(points, first);

    if (first == 0)
    {
        return 1;
    }

    vu0_occluder_project_second(points);
    occluder_outcode(points, second);

    if (second == 0)
    {
        return 1;
    }

    vu0_occluder_project_third(points);
    occluder_outcode(points, third);

    if (third == 0)
    {
        return 1;
    }

    vu0_occluder_project_fourth(points);
    occluder_outcode(points, fourth);

    if (fourth == 0)
    {
        return 1;
    }

    if (first & second & third & fourth)
    {
        return 0;
    }

    return 1;
}
