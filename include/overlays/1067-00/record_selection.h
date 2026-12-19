#ifndef SO3_OVERLAYS_1067_00_RECORD_SELECTION_H
#define SO3_OVERLAYS_1067_00_RECORD_SELECTION_H

#include "types.h"

struct FieldRecordSelection;

/** Partial view of a 0xC4-byte LibCharacterRecord. */
typedef struct FieldRecord
{
    s16 character_id;
    s16 stat_limit_type;
    u8 pad[0xC0];
} FieldRecord;

/**
 * @brief Advance an inactive selection to the next positive slot, wrapping at either end.
 * @param selection Selection whose current slot and active flag are updated.
 * @param forward Nonzero to search forward, or zero to search backward.
 */
void advance_selection(FieldRecordSelection* selection, s32 forward);

/**
 * @brief Take the menu's character and equipment records, fill a slot with each party character's id, and start on
 * the menu's selected slot.
 * @param selection Selection to fill.
 * @return Zero when either record table is missing; otherwise one.
 */
s32 select_nonzero_entries(FieldRecordSelection* selection);

/**
 * @brief Find the character record with a character id.
 * @param selection Selection with the character records to search.
 * @param value Character id to find.
 * @return Record index, or -1 if no record matches.
 */
s32 find_record_by_byte(FieldRecordSelection* selection, s8 value);

/**
 * Party character selection over the menu's character records: eight slots holding the character id of each party
 * member (zero for none), the slot moved to and whether a move is pending.
 */
struct FieldRecordSelection
{
    FieldRecord* records;
    void* equipment;
    s8 slots[8];
    s8 count;
    s8 current;
    u8 active;

    /** @brief Clear the selection links, slots, and active state. */
    FieldRecordSelection();

    virtual ~FieldRecordSelection();
};

#endif
