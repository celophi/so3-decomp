#ifndef SO3_OVERLAYS_LIB_ITEM_ALLOCATION_H
#define SO3_OVERLAYS_LIB_ITEM_ALLOCATION_H

#include "types.h"
#include "main/utility.h"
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

/** Packed sixteen-byte item allocation record. */
struct ItemCreationAllocationRecord
{
    union
    {
        u16 halves[2];
        struct
        {
            u16 definition_index : 10;
            u16 factor0_low_bits : 6;
            u16 factor0_high_bits : 4;
            u16 factor1 : 10;
            u16 unk03_high : 2;
        } bits;
    } definition_factors;
    union
    {
        u16 halves[2];
        struct
        {
            u16 factor2 : 10;
            u16 factor3_low_bits : 6;
            u16 factor3_high_bits : 4;
            u16 factor4 : 10;
            u16 suppress_allocation_id : 1;
            u16 unk07_high : 1;
        } bits;
    } factors_234;
    union
    {
        u16 halves[2];
        struct
        {
            u16 factor5 : 10;
            u16 factor6_low_bits : 6;
            u16 factor6_high_bits : 4;
            u16 factor7 : 10;
            u16 unk0b_high : 2;
        } bits;
    } factors_567;
    u16 modification_number : 7;
    u16 equipped_owner : 4;
    u16 checksum_shift : 2;
    u16 battle_usable : 1;
    u16 allocated : 1;
    u16 new_item : 1;
    u16 checksum;

    /**
     * @brief Calculate the checksum of the six halfwords for a given shift.
     * @param shift Two-bit shift applied to the checksum key.
     * @return Calculated checksum.
     */
    u16 calculate_checksum(u32 shift) const
    {
        return (0x83CF << shift) ^ ((factors_567.halves[0] + (definition_factors.halves[0] + factors_234.halves[0])) ^
                                  (definition_factors.halves[1] + (factors_234.halves[1] + factors_567.halves[1])));
    }

    /**
     * @brief Calculate the checksum of the six halfwords with the stored shift.
     * @return Calculated checksum.
     */
    u16 calculate_checksum() const
    {
        return (0x83CF << checksum_shift) ^ ((factors_567.halves[0] + (definition_factors.halves[0] + factors_234.halves[0])) ^
                                           (definition_factors.halves[1] + (factors_234.halves[1] + factors_567.halves[1])));
    }

    /**
     * @brief Clear the record, choose its checksum shift and store the checksum.
     * @param key Fixed shift to use instead of a random one, or null.
     */
    void reset(const u8* key)
    {
        *(unsigned __int128*)this = 0;
        checksum_shift = resident_next_random_word() & 3;

        if (key != 0)
        {
            checksum_shift = *key;
        }

        checksum = calculate_checksum(checksum_shift);
    }

    /**
     * @brief Test whether the stored checksum differs from the record contents.
     * @return True when the checksum differs.
     */
    bool invalid() const
    {
        return checksum != calculate_checksum();
    }

    /**
     * @brief Read the catalog definition index from a valid allocation.
     * @return Definition index, or zero when the checksum differs.
     */
    u16 definition_index()
    {
        if (invalid())
        {
            return 0;
        }

        return definition_factors.bits.definition_index;
    }
};

/**
 * @brief Test whether an allocation record is in use.
 * @param record Allocation record.
 * @return Its allocated flag.
 */
static inline bool allocation_in_use(const ItemCreationAllocationRecord* record)
{
    return record->allocated;
}

#endif
