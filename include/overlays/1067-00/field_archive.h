#ifndef SO3_OVERLAYS_1067_00_FIELD_ARCHIVE_H
#define SO3_OVERLAYS_1067_00_FIELD_ARCHIVE_H

#include "types.h"
#include "main/decode_stream.h"
#include "overlays/1067-00/object_lists.h"

/** One 16-byte block record in a loaded resource archive. */
struct FieldArchiveEntry
{
    u32 kind;
    u32 key;
    u32 size;
    u32 offset;
};

/** Resource archive header; entry_count block records start at 0x10. */
struct FieldArchive
{
    u8 unk00[4];
    s32 entry_count;
    u8 unk08[8];
    FieldArchiveEntry entries[1];

    /**
     * @brief Find the data of a block.
     * @param index Block to find.
     * @return The packed block.
     */
    ResidentResourceHeader* block(s32 index)
    {
        return (ResidentResourceHeader*)((u8*)this + entries[index].offset);
    }
};

/**
 * Loader of one archive block, listed in FieldArchiveList, with vtable D_150DF0 in main data; a streamed block is
 * decoded a part per update.
 */
class FieldArchiveLoader : public FieldListObject
{
public:
    /** @brief Clear the buffers and flags and tag the loader as a 'CHAR' block. */
    FieldArchiveLoader()
    {
        allocation = 0;
        buffer = 0;
        kind = 'CHAR';
        persistent = false;
        started = false;
        ready = false;
        decoded = false;
        handed_over = false;
        ref_count = 0;
        key = -1;
        unk48 = 0;
    }

    /** @brief Release the loaded allocation unless it was handed over, and free the part buffer. */
    virtual ~FieldArchiveLoader();

    /** @brief Detach the loader and queue it for release. */
    virtual void release();

    /** @brief Decode the next part of the stream once it is started and ready, until it is decoded. */
    virtual void update();

    /**
     * @brief Find the loader's block data.
     * @return The part buffer when the block is streamed, otherwise the finished allocation.
     */
    void* data()
    {
        return started ? buffer : allocation;
    }

    void* allocation;
    void* buffer;
    u32 kind;
    u32 resource_key;
    ResidentDecodeStream stream;
    s32 ref_count;
    s32 key;
    u8 unk48;
    u8 persistent : 1;
    u8 started : 1;
    u8 ready : 1;
    u8 decoded : 1;
    u8 handed_over : 1;
    u8 unk49_5_7 : 3;
};

#endif
