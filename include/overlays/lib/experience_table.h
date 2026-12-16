#ifndef SO3_OVERLAYS_LIB_EXPERIENCE_TABLE_H
#define SO3_OVERLAYS_LIB_EXPERIENCE_TABLE_H

#include "types.h"
#include "overlays/lib/character.h"

/** Experience totals per level, stored at a protected offset. */
class LibExperienceTable
{
public:
    /** @brief Build the totals at a random offset, with a slot that zeroes their sum. */
    LibExperienceTable();

    s32 totals[0x13F];
    u32 encoded_offset;
    u8 unk500[8];
};

/**
 * @brief Return the experience still needed to reach a level.
 * @param table Experience table.
 * @param level Target level.
 * @param record Character record.
 * @param total Optional destination for the level's experience total.
 * @return Remaining experience, zero below level two, or 999999999 from level 256.
 */
extern "C" s32 func_004028C0(LibExperienceTable* table, s32 level, LibCharacterRecord* record, s32* total);

#endif
