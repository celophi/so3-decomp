#include "overlays/3253-00/system/packet_helpers.h"
#include "overlays/3253-00/system/debug_memory.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/lib/camera_context.h"

/**
 * @brief Free a block and print where that was done.
 * @param block Address of the block.
 * @param file Source file name, or null when it isn't known.
 * @param line Source line of the call.
 */
void free_debug_block(s32 block, const char* file, s32 line)
{
    printf(g_gcc_free_addr_x_format, block);

    if (file)
    {
        printf(g_src_format, file, line);
    }
    else
    {
        printf(g_newline_text);
    }

    free((void*)block);
}

/** @brief Search for the largest block the heap can give, and free every block it tries. */
void probe_largest_free_block()
{
    s32 heap_start = (s32)D_51E080 + ((s32)D_10000 + 0x1000);
    s32 size = 0x2000000 - (heap_start + 0x1000);
    s32 step = size >> 1;

    while (step > 2)
    {
        s32 block = malloc_guess(size);

        if (block != 0)
        {
            free((void*)block);
            size += step;
        }
        else
        {
            size -= step;
            step >>= 1;
        }
    }
}

/**
 * @brief Allocate a block and free it again.
 * @param size Size in bytes.
 */
void probe_block(s32 size)
{
    s32 block = (s32)memalign(0x40, size);

    if (block != 0)
    {
        free((void*)block);
    }
}

/**
 * @brief Set up a GIF tag for four textured vertices, each with its own color.
 * @param tag Tag.
 */
void init_shaded_sprite_tag(GsGifTag* tag)
{
    *(s64*)&tag->tag = (s64)0xE4000000 << 32 | 1;
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_PRIM;
    tag->fields.register1 = GIF_REGISTER_RGBAQ;
    tag->fields.register2 = GIF_REGISTER_ST;
    tag->fields.register3 = GIF_REGISTER_XYZ2;
    tag->fields.register4 = GIF_REGISTER_RGBAQ;
    tag->fields.register5 = GIF_REGISTER_ST;
    tag->fields.register6 = GIF_REGISTER_XYZ2;
    tag->fields.register7 = GIF_REGISTER_RGBAQ;
    tag->fields.register8 = GIF_REGISTER_ST;
    tag->fields.register9 = GIF_REGISTER_XYZ2;
    tag->fields.register10 = GIF_REGISTER_RGBAQ;
    tag->fields.register11 = GIF_REGISTER_ST;
    tag->fields.register12 = GIF_REGISTER_XYZ2;
    tag->fields.register13 = GIF_REGISTER_NOP;
}

/**
 * @brief Set up a GIF tag for a textured sprite: one color and two vertices.
 * @param tag Tag.
 */
void init_sprite_tag(GsGifTag* tag)
{
    tag->tag = 0x6400000000000001;
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_PRIM;
    tag->fields.register1 = GIF_REGISTER_RGBAQ;
    tag->fields.register2 = GIF_REGISTER_ST;
    tag->fields.register3 = GIF_REGISTER_XYZ2;
    tag->fields.register4 = GIF_REGISTER_ST;
    tag->fields.register5 = GIF_REGISTER_XYZ2;
}

/**
 * @brief Set up a GIF tag for a quad with a color for each corner.
 * @param tag Tag.
 */
void init_shaded_quad_tag(GsGifTag* tag)
{
    *(s64*)&tag->tag = (s64)0xA4000000 << 32 | 1;
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_PRIM;
    tag->fields.register1 = GIF_REGISTER_RGBAQ;
    tag->fields.register2 = GIF_REGISTER_XYZ2;
    tag->fields.register3 = GIF_REGISTER_RGBAQ;
    tag->fields.register4 = GIF_REGISTER_XYZ2;
    tag->fields.register5 = GIF_REGISTER_RGBAQ;
    tag->fields.register6 = GIF_REGISTER_XYZ2;
    tag->fields.register7 = GIF_REGISTER_RGBAQ;
    tag->fields.register8 = GIF_REGISTER_XYZ2;
    tag->fields.register9 = GIF_REGISTER_NOP;
}

/**
 * @brief Set up a GIF tag for a quad of one color.
 * @param tag Tag.
 */
void init_flat_quad_tag(GsGifTag* tag)
{
    tag->tag = 0x6400000000000001;
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_PRIM;
    tag->fields.register1 = GIF_REGISTER_RGBAQ;
    tag->fields.register2 = GIF_REGISTER_XYZ2;
    tag->fields.register3 = GIF_REGISTER_XYZ2;
    tag->fields.register4 = GIF_REGISTER_XYZ2;
    tag->fields.register5 = GIF_REGISTER_XYZ2;
}

/**
 * @brief Set up a GIF tag for three vertices of one color.
 * @param tag Tag.
 */
void init_flat_triangle_tag(GsGifTag* tag)
{
    tag->tag = 0x6400000000000001;
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_PRIM;
    tag->fields.register1 = GIF_REGISTER_RGBAQ;
    tag->fields.register2 = GIF_REGISTER_XYZ2;
    tag->fields.register3 = GIF_REGISTER_XYZ2;
    tag->fields.register4 = GIF_REGISTER_XYZ2;
    tag->fields.register5 = GIF_REGISTER_NOP;
}

/**
 * @brief Set up a GIF tag for one colored vertex.
 * @param tag Tag.
 */
void init_point_tag(GsGifTag* tag)
{
    tag->tag = 0x4400000000000001;
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_PRIM;
    tag->fields.register1 = GIF_REGISTER_RGBAQ;
    tag->fields.register2 = GIF_REGISTER_XYZ2;
    tag->fields.register3 = GIF_REGISTER_NOP;
}

struct Battle1F2A80Object
{
    u8 unk00[0xC];
    s32 unk0c;
    u8 unk10[0x4];
    s32 unk14;
    s16 unk18;
};

struct Battle1F2A80Object2
{
    u8 unk00[0x60];
    s32 unk60;
};

struct Battle1F2A80Object3
{
    u8 unk00[0x20];
    u64 unk20;
    u8 unk28[0x18];
    u64 unk40;
    u8 unk48[0x38];
    u8 unk80[1];
};

struct Battle1F2A80Object5
{
    s16 unk00;
    s16 unk02;
    u8 unk04[0x4];
    s32 unk08;
};

struct Battle1F2A80Object6
{
    u8 unk00[0x60];
    s32 unk60;
};

struct Battle1F2A80Object7
{
    u8 unk00[0x20];
    u64 unk20;
    u8 unk28[0x58];
    u8 unk80[1];
};

/** Frees a texture upload once its transfer has finished, with vtable D_157690 in main data. */
class BattleTextureUpload : public LibDmaCallbacks
{
public:
    /**
     * @brief Remember the allocation.
     * @param allocation Allocation to free.
     */
    BattleTextureUpload(void* allocation) : allocation(allocation)
    {
    }

    /**
     * @brief Queue the allocation and this object for release.
     * @param value Notification value; unused.
     */
    virtual void on_packet_complete(u32 value);

    void* allocation;
};

/**
 * @brief Upload the image and the palette of a texture, each only when it has a destination. The block is freed after
 * the last transfer.
 * @param texture Texture file.
 * @param allocation Block to free afterwards.
 * @param image_format Pixel format of the image.
 * @param image_address Address for the image, or zero.
 * @param palette_address Address for the palette, or zero.
 */
void upload_battle_texture(s32 texture, s32 allocation, s32 image_format, s32 image_address, s32 palette_address)
{
    Battle1F2A80Object* header = (Battle1F2A80Object*)(texture + 0x10);

    if (palette_address != 0)
    {
        Battle1F2A80Object2* packet = (Battle1F2A80Object2*)operator new(0x70, 56, g_custom_func_cpp_name);
        FlushCache(0);

        if (packet == 0)
        {
            debug_report_error(62, g_custom_func_cpp_name, 0x186AE, texture, 0, 0, 0);
            debug_show_errors(g_display);
        }

        Battle1F2A80Object3* palette = (Battle1F2A80Object3*)((s32)header + header->unk14);
        u64 size = palette->unk40;
        sceGsSetDefLoadImage((GsLoadImage*)packet, (s16)palette_address, (s16)((palette->unk20 >> 0x30) & 0x3F), header->unk18, 0, 0, (s16)(size & 0xFFF), (s16)((size >> 0x20) & 0xFFF));
        packet->unk60 = (s32)palette->unk80;
        BattleTextureUpload* callback = 0;

        if (image_address == 0)
        {
            callback = new (81, g_custom_func_cpp_name) BattleTextureUpload((void*)allocation);
        }

        FlushCache(0);
        g_packet_queue->enqueue(1, 1, packet, 0, callback);
    }

    Battle1F2A80Object5* image_header = (Battle1F2A80Object5*)((s32)header + header->unk0c);

    if (image_address != 0)
    {
        Battle1F2A80Object6* packet = (Battle1F2A80Object6*)operator new(0x70, 89, g_custom_func_cpp_name);
        FlushCache(0);

        if (packet == 0)
        {
            debug_report_error(95, g_custom_func_cpp_name, 0x186AE, texture, 0, 0, 0);
            debug_show_errors(g_display);
        }

        Battle1F2A80Object7* image = (Battle1F2A80Object7*)((s32)header + image_header->unk08);
        sceGsSetDefLoadImage((GsLoadImage*)packet, (s16)image_address, (s16)((image->unk20 >> 0x30) & 0x3F), image_format, 0, 0, image_header->unk00, image_header->unk02);
        packet->unk60 = (s32)image->unk80;
        BattleTextureUpload* callback = new (113, g_custom_func_cpp_name) BattleTextureUpload((void*)allocation);
        FlushCache(0);
        g_packet_queue->enqueue(1, 1, packet, 0, callback);
    }
}

/**
 * @brief Free the uploaded data and this callback once the transfer is done.
 * @param value Notification value; unused.
 */
void BattleTextureUpload::on_packet_complete(u32 value)
{
    resident_queue_allocation_release(g_resident_release_queues, allocation);
    resident_queue_allocation_release(g_resident_release_queues, this);
}
