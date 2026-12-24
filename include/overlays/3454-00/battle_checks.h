#ifndef SO3_OVERLAYS_3454_00_BATTLE_CHECKS_H
#define SO3_OVERLAYS_3454_00_BATTLE_CHECKS_H

#include "types.h"
#include "overlays/lib/character_record.h"

/**
 * @brief Check whether two pointers name the same object.
 * @param a First object.
 * @param b Second object.
 * @return Whether they are equal.
 */
static inline bool is_same_object(const void* a, const void* b)
{
    return a == b;
}

/**
 * @brief Check whether two pointers name different objects.
 * @param a First object.
 * @param b Second object.
 * @return Whether they differ.
 */
static inline bool is_other_object(const void* a, const void* b)
{
    return !(a == b);
}

/**
 * @brief Check whether a mask has bits that a set of flags lacks.
 * @param mask Bits to look for.
 * @param flags Flags already set.
 * @return Whether some bit of the mask is missing from the flags.
 */
static inline bool has_missing_bits(u8 mask, u8 flags)
{
    u8 merged = mask | flags;
    u8 missing = merged ^ flags;

    if (missing)
    {
        return true;
    }

    return false;
}

/**
 * @brief Decode a character's status flags after validating the flags/experience checksum.
 * @param record Character record.
 * @return Status flags; down and 0x4 for an invalid checksum.
 */
static inline s32 character_flags(const LibCharacterRecord* record)
{
    if (record->flags_experience_checksum != flags_experience_checksum(record))
    {
        return CHARACTER_STATUS_DOWN | CHARACTER_STATUS_04;
    }

    return record->encoded_flags ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Turn a byte that counts sixteenths into a float.
 * @param value Number of sixteenths.
 * @return The value divided by 16.
 */
static inline float from_sixteenths(u8 value)
{
    return 0.0625f * value;
}

#endif
