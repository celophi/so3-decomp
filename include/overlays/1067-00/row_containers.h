#ifndef SO3_OVERLAYS_1067_00_ROW_CONTAINERS_H
#define SO3_OVERLAYS_1067_00_ROW_CONTAINERS_H

#include "types.h"
#include "overlays/lib/model_base.h"
#include "overlays/1067-00/object_lists.h"

class FieldImageUploadBatch;
class LibContainer;
class LibWidgetAggregate;
struct LibImageFormat;

// The older Field build (1070-00) batches half as many images.
#ifdef SO3_FIELD_1070
#define FIELD_IMAGE_BATCH_SIZE 16
#else
#define FIELD_IMAGE_BATCH_SIZE 32
#endif

/** One image of an upload batch: its file, its hook, and the TEX0 words of its texture and palette once loaded. */
typedef struct FieldImageBatchEntry
{
    /** @brief Start empty. */
    FieldImageBatchEntry()
    {
        image_buffer = 0;
        hook = 0;
    }

    u64 tex0;
    u64 clut_tex0;
    void* image_buffer;
    void* hook;
} FieldImageBatchEntry;

/** Start of an image file in a batch entry's buffer: a 16-byte block, then the image header. */
typedef struct FieldImageFile
{
    u8 unk00[0x10];
    LibImageHeader header;
} FieldImageFile;

/**
 * @brief Fill the visible rows with the entries from a scroll row on; the base has no rows.
 * @param aggregate Aggregate; unused.
 * @param index First entry row shown; unused.
 */
void aggregate_refresh_rows(LibWidgetAggregate* aggregate, s32 index);

/**
 * @brief Lay the rows out from a scroll offset; the base has no rows.
 * @param aggregate Aggregate; unused.
 * @param value Scroll offset of the first row; unused.
 */
void aggregate_arrange_rows(LibWidgetAggregate* aggregate, float value);

/**
 * @brief Report the width the selection markers take when they have none of their own.
 * @param aggregate Aggregate; unused.
 * @return Zero in the base.
 */
float aggregate_get_selected_width(LibWidgetAggregate* aggregate);

/**
 * @brief Run the default container state hook; the base does nothing.
 * @param container Container; unused.
 */
void container_update_state(LibContainer* container);

/** Optional hook of a batch entry; build_packet calls it once the entry's uploads are in the batch. */
class FieldImageBatchHook
{
public:
    virtual ~FieldImageBatchHook();

    /**
     * @brief Add to the batch after the entry's uploads.
     * @param batch Batch being built.
     */
    virtual void build(FieldImageUploadBatch* batch);
};

/** Uploads the textures and palettes of up to 32 image files in one DMA batch and reports where they went. */
class FieldImageUploadBatch : public LibSecondPassTransform, public FieldCallback
{
public:
    /** @brief Start with an empty table at the screen depth, stamping the textures it loads. */
    inline FieldImageUploadBatch();

    /** @brief Release the textures of the loaded images. */
    virtual ~FieldImageUploadBatch();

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
     * @brief Read back an image's texture layout once the batch has been drawn.
     * @param index Image slot.
     * @param output Receives the texture layout.
     * @return One when the batch has been drawn, otherwise zero.
     */
    s32 unpack_entry(s32 index, LibImageFormat* output);

    /**
     * @brief Add an image file to the first empty slot.
     * @param image_buffer Image file buffer.
     * @param hook Optional FieldImageBatchHook called after the image's uploads, or null.
     * @return Slot index, or -1 when the table is full.
     */
    s32 store_in_empty_slot(void* image_buffer, void* hook);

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
    FieldImageBatchEntry entries[FIELD_IMAGE_BATCH_SIZE];
    u32 packet_addresses[2 * FIELD_IMAGE_BATCH_SIZE];
    s32 packet_count;
    u8 drawn : 1;
    u8 stamp_textures_1 : 1;
    u8 stamp_textures_2 : 1;
    u8 unk14ac_3_7 : 5;
    u8 unk14ad[3];
};

#endif
