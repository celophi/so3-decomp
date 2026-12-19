#include "include_asm.h"
#include "overlays/1067-00/record_selection.h"
#include "sdk/main/libc_guess_0013A4C0.h"

/** Partial menu state holding the party slot to start on. */
typedef struct FieldSourceContext
{
    u8 pad[0x62];
    u8 selected_slot;
} FieldSourceContext;

/** Partial menu runtime with the character and equipment records. */
typedef struct FieldRecordSource
{
    u8 pad[4];
    FieldRecord* records;
    void* equipment;
    u8 pad0c[4];
    FieldSourceContext* context;
} FieldRecordSource;

extern FieldRecordSource* D_001B643C;

/**
 * @brief Find the character record with a character id.
 * @param selection Selection with the character records to search.
 * @param value Character id to find.
 * @return Record index, or -1 if no record matches.
 */
s32 find_record_by_byte(FieldRecordSelection* selection, s8 value)
{
    s32 index;
    s32 result = -1;

    for (index = 0; index < 8; index++)
    {
        if (selection->records[(s16)index].character_id == value)
        {
            result = (s8)index;
            break;
        }
    }

    return result;
}

/**
 * @brief Move the current slot to the next filled one forward or backward, wrapping round, unless a move is already
 * active, then mark a move active.
 * @param selection Record selection.
 * @param forward Nonzero to move forward.
 */
void advance_selection(FieldRecordSelection* selection, s32 forward)
{
    s32 index;
    u8 found = 0;

    if (selection->active)
    {
        return;
    }

    if (forward)
    {
        for (index = selection->current + 1; index < 8; index++)
        {
            if (selection->slots[index] > 0)
            {
                selection->current = index;
                found = 1;
                break;
            }
        }

        if (found == 0)
        {
            for (index = 0; index < 8; index++)
            {
                if (selection->slots[index] > 0)
                {
                    selection->current = index;
                    break;
                }
            }
        }
    }
    else
    {
        for (index = selection->current - 1; index >= 0; index--)
        {
            if (selection->slots[index] > 0)
            {
                selection->current = index;
                found = 1;
                break;
            }
        }

        if (found == 0)
        {
            for (index = 7; index >= 0; index--)
            {
                if (selection->slots[index] > 0)
                {
                    selection->current = index;
                    break;
                }
            }
        }
    }

    selection->active = 1;
}

/**
 * @brief Take the menu's character and equipment records, fill a slot with each party character's id, and start on
 * the menu's selected slot.
 * @param selection Selection to fill.
 * @return Zero when either record table is missing; otherwise one.
 */
s32 select_nonzero_entries(FieldRecordSelection* selection)
{
    s32 index;
    selection->records = D_001B643C->records;
    selection->equipment = D_001B643C->equipment;

    if (selection->records == 0 || selection->equipment == 0)
    {
        return 0;
    }

    for (index = 0; index < 8; index++)
    {
        FieldRecord* record = &selection->records[index];
        s32 character_id = record->character_id;
        s16 limit_type = record->stat_limit_type;

        if (limit_type == 0 && character_id != 0)
        {
            selection->count++;
            selection->slots[index] = character_id;
        }
    }

    selection->current = D_001B643C->context->selected_slot;
    return 1;
}

/** @brief Destroy the record selection through its native virtual destructor. */
FieldRecordSelection::~FieldRecordSelection()
{
}

/** @brief Clear record links and slot bytes, then select no current slot. */
FieldRecordSelection::FieldRecordSelection()
{
    records = 0;
    equipment = 0;
    memset_guess(slots, 0, 8);
    count = 0;
    current = -1;
    active = 0;
}
