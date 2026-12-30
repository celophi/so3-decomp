#ifndef SO3_OVERLAYS_LIB_MODEL_ENTRIES_H
#define SO3_OVERLAYS_LIB_MODEL_ENTRIES_H

#include "types.h"
#include "vu0.h"
#include "main/main.h"
#include "main/dma_queue.h"
#include "gs.h"
#include "ee.h"
#include "main/microcode_loader.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/vector.h"

class ItemCreationClass174C40;
class LibWaterGrid;

typedef ItemCreationClass174C40 LibClass174C40;

/**
 * @brief Select the indexed resource and initialize its drawing position.
 * @param object Resource widget.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param index Resource index.
 * @return Initialization status.
 */
s32 lib_indexed_resource_init(ItemCreationClass174C40* object, float x, float y, s32 index);

/** DMA queues of channels 8 and 9 (scratchpad transfers). */
extern ResidentDmaQueue* D_001B6604;

/** LibShortBitTableHeader with a colour after the records offset; the words start at 0x10. */
struct LibColorBitTableHeader
{
    s16 bit_count;
    s16 unk02;
    s32 records_offset;
    float color[4];
    u32 unk18[2];
    u32 words[1];
};

/** LibColorBitTableHeader whose colour holds texture offsets, a scale and a mapping mode. */
struct LibOffsetBitTableHeader
{
    s16 bit_count;
    s16 unk02;
    s32 records_offset;
    float offset[2];
    float scale;
    s32 mapping;
    u32 unk18[2];
    u32 words[1];
};

/** Record in a resource entry's record list; each starts with its size at 0x8. */
struct LibEntryRecord
{
    u32 unk00[2];
    s32 size;
};

/**
 * @brief Return the record at the cursor and move past it, when the entry is complete or has bit `index`.
 * @param entry Resource entry.
 * @param cursor Entry's record cursor.
 * @param index Bit index.
 * @param size Receives the record's size.
 * @return Record, or null.
 */
static inline u8* lib_entry_read_record(LibModelEntry* entry, u8*& cursor, u32 index, u32* size)
{
    if (entry->unk19 || ((entry->bits.words[index / 32] >> (index % 32)) & 1))
    {
        *size = reinterpret_cast<LibEntryRecord*>(cursor)->size;
        u8* record = cursor;
        cursor += reinterpret_cast<LibEntryRecord*>(cursor)->size;
        return record;
    }

    return 0;
}

/** Bit table at the start of a resource entry's data: one bit per record, then the records at records_offset. */
struct LibBitTableHeader
{
    u32 bit_count;
    s32 unk04;
    s32 records_offset;
    u32 unk0c;
    u32 words[1];
};

/** LibBitTableHeader with a halfword bit count and the records offset in the second word. */
struct LibShortBitTableHeader
{
    s16 bit_count;
    s16 unk02;
    s32 records_offset;
    u32 unk08;
    u32 unk0c;
    u32 words[1];
};

/** LibClass174C90 subclass with vtable D_00174C70 in main data. */
class LibClass174C70 : public LibClass174C90
{
public:
    LibClass174C70();

    virtual ~LibClass174C70();

    /**
     * @brief Fill the record's texture coordinates from the environment map on VU0.
     * @param output Output whose coordinates change.
     * @param index Bit index, which picks the record of vertex indices.
     */
    virtual void func_slot10(LibEntryOutput* output, s32 index);

    /**
     * @brief Return the entry's type code.
     * @return 43.
     */
    virtual s32 func_slot14();

    /**
     * @brief Use a resource's bit table and the records after it, without owning them.
     * @param value Resource data.
     */
    virtual void set_borrowed_data(void* value);

    /**
     * @brief Return the record at the cursor and move past it, when the entry is complete or has bit `index`.
     * @param index Bit index.
     * @param size Receives the record's size.
     * @return Record, or null.
     */
    virtual u8* read_record(u32 index, u32* size);

    /**
     * @brief Note whether every bit is set and rewind the records. With a camera, rebuild the rotation from the
     *        root's matrix and move the camera's position into the root's space.
     * @param root Model transform.
     * @return One.
     */
    virtual s32 func_slot1C(LibTransform* root);

    LibBitTableHeader* table;
    u8* records;
    u8* cursor;
    u8 unk3c[4];
    FieldVec4B camera_position;
    LibMatrix44Value rotation;
};

/** LibClass174C90 subclass with vtable D_00174CB0 in main data. */
class LibClass174CB0 : public LibClass174C90
{
public:
    LibClass174CB0();

    virtual ~LibClass174CB0();

    /**
     * @brief Fill the record's texture coordinates from the environment map on VU0, with the table's parameter in
     *        vf29.
     * @param output Output whose coordinates change.
     * @param index Bit index, which picks the record of vertex indices.
     */
    virtual void func_slot10(LibEntryOutput* output, s32 index);

    /**
     * @brief Return the entry's type code.
     * @return 43.
     */
    virtual s32 func_slot14();

    /**
     * @brief Use a resource's bit table and the records after it, without owning them.
     * @param value Resource data.
     */
    virtual void set_borrowed_data(void* value);

    /**
     * @brief Return the record at the cursor and move past it, when the entry is complete or has bit `index`.
     * @param index Bit index.
     * @param size Receives the record's size.
     * @return Record, or null.
     */
    virtual u8* read_record(u32 index, u32* size);

    /**
     * @brief Note whether every bit is set and rewind the records. With a camera, rebuild the rotation from the
     *        root's matrix and move the camera's position into the root's space.
     * @param root Model transform.
     * @return One.
     */
    virtual s32 func_slot1C(LibTransform* root);

    LibShortBitTableHeader* table;
    u8* records;
    u8* cursor;
    u8 unk3c[4];
    FieldVec4B camera_position;
    LibMatrix44Value rotation;
};

/** Slides the texture coordinates of some of a model's vertices by an offset; vtable D_00174D10 in main data. */
class LibUvOffsetEntry : public LibClass174C90
{
public:
    /** @brief Start as an entry of kind 5 with blend mode 0. */
    LibUvOffsetEntry();

    virtual ~LibUvOffsetEntry();

    /**
     * @brief Scroll the record's texture coordinates by the offsets on VU0.
     * @param output Output whose coordinates change.
     * @param index Bit index, which picks the record of coordinate indices.
     */
    virtual void func_slot10(LibEntryOutput* output, s32 index);

    /**
     * @brief Return the entry's type code.
     * @return 40.
     */
    virtual s32 func_slot14();

    /**
     * @brief Use a resource's bit table, records and two offsets without owning them.
     * @param value Resource data.
     */
    virtual void set_borrowed_data(void* value);

    /**
     * @brief Return the record at the cursor and move past it, when the entry is complete or has bit `index`.
     * @param index Bit index.
     * @param size Receives the record's size.
     * @return Record, or null.
     */
    virtual u8* read_record(u32 index, u32* size);

    /**
     * @brief Note whether every bit is set; in mapping mode 2 scroll the offsets by the camera's reflection off the
     *        model, otherwise count the blend mode down. Rewind the records.
     * @param root Model transform; unused.
     * @return Zero on the step the countdown ends, otherwise one.
     */
    virtual s32 func_slot1C(LibTransform* root);

    /**
     * @brief Pick the blend mode: offsets other than zero mark the owning list the first time; zero offsets use
     *        mode 2 once the list was marked.
     */
    void update_blend_mode()
    {
        if (offset.x != 0.0f || offset.y != 0.0f)
        {
            if (blend_mode == 0)
            {
                if (unk18 != 1 && list != 0)
                {
                    list->payloads_dirty = 1;
                }

                unk18 = 1;
                blend_mode = 0;
            }
        }
        else if (unk18)
        {
            blend_mode = 2;
        }
    }

    /**
     * @brief Set the offset and refresh the blend mode.
     * @param value Offset in x and y.
     */
    void set_offset(const FieldVec4A& value)
    {
        offset = value;
        update_blend_mode();
    }

    /**
     * @brief Set the first offset and refresh the blend mode.
     * @param value Offset.
     */
    void set_offset_u(float value)
    {
        offset.x = value;
        update_blend_mode();
    }

    /**
     * @brief Set the second offset and refresh the blend mode.
     * @param value Offset.
     */
    void set_offset_v(float value)
    {
        offset.y = value;
        update_blend_mode();
    }

    LibOffsetBitTableHeader* table;
    u8* records;
    u8* cursor;
    FieldVec4B offset;
    s32 blend_mode;
    u8 unk54[0xC];
};

/** LibModelEntry subclass with vtable D_00174D30 in main data; only its destructors are known. */
class LibClass174D30 : public LibModelEntry
{
public:
    /** @brief Start unattached, with unk0e set to two. */
    LibClass174D30();

    virtual ~LibClass174D30()
    {
    }

    /**
     * @brief Return the entry's type code.
     * @return Six.
     */
    virtual s32 func_slot14();
};

/** LibClass174D30 subclass with vtable D_00174D50 in main data. */
class LibColorEntry : public LibClass174D30
{
public:
    /** @brief Start with a white colour. */
    LibColorEntry();

    virtual ~LibColorEntry();

    /**
     * @brief Tint the record's vertex colors by the entry's color on VU0.
     * @param output Output whose colors change.
     * @param index Bit index, which picks the record of color indices.
     */
    virtual void func_slot10(LibEntryOutput* output, s32 index);

    /**
     * @brief Return the entry's type code.
     * @return 36.
     */
    virtual s32 func_slot14();

    /**
     * @brief Use a resource's bit table, records and colour without owning them; a colour other than white
     *        marks the owning list.
     * @param value Resource data.
     */
    virtual void set_borrowed_data(void* value);

    /**
     * @brief Return the record at the cursor and move past it, when the entry is complete or has bit `index`.
     * @param index Bit index.
     * @param size Receives the record's size.
     * @return Record, or null.
     */
    virtual u8* read_record(u32 index, u32* size);

    /**
     * @brief Note whether every bit is set, count the blend mode down and rewind the records.
     * @param root Model transform; unused.
     * @return Zero on the step the countdown ends, otherwise one.
     */
    virtual s32 func_slot1C(LibTransform* root);

    /**
     * @brief Set the tint; a colour other than white marks the owning list.
     * @param value Colour.
     */
    void set_color(const FieldVec4A& value)
    {
        color = value;

        if (color.x != 1.0f || color.y != 1.0f || color.z != 1.0f || color.w != 1.0f)
        {
            if (unk18 != 1 && list)
            {
                list->payloads_dirty = true;
            }

            unk18 = 1;
            blend_mode = 0;
        }
        else
        {
            blend_mode = 2;
        }
    }

    LibColorBitTableHeader* table;
    u8* records;
    u8* cursor;
    u8 unk3c[4];
    FieldVec4B color;
    s32 blend_mode;
};

/** Resident resource widget with its two resource indices at CC and D0. */
class ItemCreationClass174C40 : public LibImageWidget
{
public:
    ItemCreationClass174C40()
    {
    }

    virtual ~ItemCreationClass174C40();

    /** @brief Refresh the indexed resource drawing state. */
    virtual void update_widget();

    s32 unkcc;
    s32 unkd0;

    /**
     * @brief Set both drawing scales.
     * @param x Horizontal scale.
     * @param y Vertical scale.
     */
    void set_scale(float x, float y)
    {
        animation.scale_y = y;
        animation.scale_x = x;
        needs_redraw = 1;
    }
};

/**
 * @brief Sample the water at a position: its height, velocity and normal, each interpolated bilinearly over the four
 *        cells around it.
 * @param entry Water grid.
 * @param position Position to sample.
 * @param velocity Receives the velocity, or zero off the grid.
 * @param normal Receives the normal; unchanged off the grid.
 * @return The height, or zero off the grid.
 */
float lib_water_grid_sample(LibWaterGrid* entry, const LibVector4* position, float* velocity, FieldVec4B* normal);

class LibDrawBuffer;

/**
 * @brief Copy out any pending vertices and finish the commands, unless they've run into the space kept for the block
 *        sizes and texture packets.
 * @param buffer Draw buffer.
 * @param mode Nonzero stores the setup packet's size at its offset 0x04 too.
 * @param distance Stored in the setup packet at 0x18.
 * @param flag Stored in the setup packet at 0x3F.
 */
void lib_draw_buffer_end(LibDrawBuffer* buffer, s32 mode, float distance, s32 flag);

/**
 * @brief Upload a resource's image blocks into VRAM rows, packing them left to right across 1024 pixels, and wait
 *        for the transfer.
 * @param source Resource with the block layout.
 * @param start First destination row.
 * @param count Number of blocks.
 * @return The data after the last uploaded block.
 */
u8* lib_upload_image_blocks(LibResourceHeader* source, s32 start, s32 count);

#endif
