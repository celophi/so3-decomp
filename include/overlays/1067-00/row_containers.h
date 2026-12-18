#ifndef SO3_OVERLAYS_1067_00_ROW_CONTAINERS_H
#define SO3_OVERLAYS_1067_00_ROW_CONTAINERS_H

#include "types.h"
#include "overlays/lib/model_base.h"
#include "overlays/1067-00/object_lists.h"

class FieldClass15B300;
class FieldClass15B670;
class FieldClass15B770;
class FieldScalarTransition2D6AF0;

/** Packed source fields in a 0x18-byte table entry, with the image file they came from. */
typedef struct FieldPackedEntry2D79D0
{
    /** @brief Start empty. */
    FieldPackedEntry2D79D0()
    {
        image_buffer = 0;
        unk14 = 0;
    }

    u64 unk00;
    u64 unk08;
    void* image_buffer;
    void* unk14;
} FieldPackedEntry2D79D0;

/** Unpacked eight-byte record written by func_002D79D0. */
typedef struct FieldPackedValues2D79D0
{
    u16 unk00;
    u16 unk02;
    u8 unk04;
    u8 unk05;
    u8 unk06;
    u8 unk07;
} FieldPackedValues2D79D0;

/** Start of an image file in a batch entry's buffer: a 16-byte block, then the image header. */
typedef struct FieldImageFile15B770
{
    u8 unk00[0x10];
    LibImageHeader header;
} FieldImageFile15B770;

/**
 * @brief Return the default float value.
 * @param object Receiver to query.
 * @return Always zero.
 */
float func_002D8000(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002D7FE0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002D7FF0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002D8010(void* object);

/** Optional hook of a batch entry; build_packet calls it once the entry's uploads are in the batch. */
class FieldBatchHook15B770
{
public:
    virtual ~FieldBatchHook15B770();

    /**
     * @brief Add to the batch after the entry's uploads.
     * @param batch Batch being built.
     */
    virtual void build(FieldClass15B770* batch);
};

/** Packet batch that hands its prepared packets to the packet queue, with its completion callback at 0x90. */
class FieldClass15B770 : public LibClass172000, public FieldCallback
{
public:
    /** @brief Start with an empty table at the screen depth, stamping the textures it loads. */
    inline FieldClass15B770();

    /** @brief Release the textures of the loaded images. */
    virtual ~FieldClass15B770();

    /**
     * @brief Report this object's default list kind.
     * @return Always 5.
     */
    virtual s32 get_default_list_kind();

    /** @brief Queue the prepared packets, with the completion callback on the last one. */
    virtual void render();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Mark the batch drawn and finish its packet.
     * @param argument Unused.
     */
    virtual void on_notify(void* argument);

    /**
     * @brief Unpack one table entry once the batch has been drawn.
     * @param index Entry index to read.
     * @param output Eight-byte destination for the unpacked fields.
     * @return One when data is available, otherwise zero.
     */
    s32 unpack_entry(s32 index, FieldPackedValues2D79D0* output);

    /**
     * @brief Store two pointers in the first empty slot.
     * @param first First pointer to store.
     * @param second Second pointer to store.
     * @return Slot index, or -1 when the table is full.
     */
    s32 store_in_empty_slot(void* first, void* second);

    /**
     * @brief Release the texture of the entry's image and empty the entry.
     * @param index Entry index; negative values are ignored.
     */
    inline void release_entry(s32 index);

    /**
     * @brief Upload an image block through the packet ring and add its DMA chain to the batch.
     * @param source Transfer packet in front of the data.
     * @param address VRAM address for the data.
     * @param size Data size in bytes.
     */
    inline void add_upload(const LibImagePalette* source, u32 address, s32 size);

    u8 unk94[0xC];
    u8 packet_buffer[0x1000];
    u64* packet_cursor;
    u8 unk10a4[4];
    FieldPackedEntry2D79D0 entries[32];
    u32 packet_addresses[64];
    s32 packet_count;
    u8 drawn : 1;
    u8 unk14ac_1 : 1;
    u8 unk14ac_2 : 1;
    u8 unk14ac_3_7 : 5;
    u8 unk14ad[3];
};

#endif
