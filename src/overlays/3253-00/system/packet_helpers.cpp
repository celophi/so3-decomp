#include "overlays/3253-00/system/packet_helpers.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"

void func_004F3CB0(void* object0, u32 value1, u32 value2, void* object3, u32 value4, void* object5);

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
 * @param palette_format Pixel format of the palette.
 * @param palette_address Address for the palette, or zero.
 * @param image_address Address for the image, or zero.
 * @param palette_x X position of the palette.
 * @param palette_y Y position of the palette.
 * @param image_x X position of the image.
 * @param image_y Y position of the image.
 * @param palette_buffer_width Buffer width of the palette in pixels, or zero for the one in the file.
 * @param image_buffer_width Buffer width of the image in pixels, or zero for the one in the file.
 */
void upload_battle_texture(s32 texture, s32 allocation, s16 palette_format, s32 palette_address, s32 image_address, s16 palette_x, s32 palette_y, s16 image_x,
                           s16 image_y, s32 palette_buffer_width, s32 image_buffer_width)
{
    s32 state3;
    s32 state2;
    Battle1F2A80Object* target8 = (Battle1F2A80Object*)(texture + 0x10);

    if (image_address != 0)
    {
        Battle1F2A80Object2* target2 = (Battle1F2A80Object2*)func_00100E70(0x70, 56, D_3DFB00);
        func_0013DAA0(0);
        Battle1F2A80Object3* target6 = (Battle1F2A80Object3*)((s32)target8 + target8->unk14);

        if (image_buffer_width <= 0)
        {
            state3 = (target6->unk20 >> 0x30) & 0x3F;
        }
        else
        {
            state3 = image_buffer_width / 0x40;
        }

        u64 value40 = target6->unk40;
        func_00125CA8(target2, (s16)image_address, (s16)state3, target8->unk18, image_x, image_y, (s16)(value40 & 0xFFF), (s16)((value40 >> 0x20) & 0xFFF));
        BattleTextureUpload* target5 = 0;
        target2->unk60 = (s32)target6->unk80;

        if (palette_address == 0)
        {
            BattleTextureUpload* target3 = new (81, D_3DFB00) BattleTextureUpload((void*)allocation);

            target5 = target3;
        }

        func_0013DAA0(0);
        func_004F3CB0(D_1B6608, 1, 1, target2, 0, target5);
    }

    Battle1F2A80Object5* target7 = (Battle1F2A80Object5*)((s32)target8 + target8->unk0c);

    if (palette_address != 0)
    {
        Battle1F2A80Object6* target = (Battle1F2A80Object6*)func_00100E70(0x70, 89, D_3DFB00);
        func_0013DAA0(0);
        Battle1F2A80Object7* target9 = (Battle1F2A80Object7*)((s32)target8 + target7->unk08);

        if (palette_buffer_width <= 0)
        {
            state2 = (target9->unk20 >> 0x30) & 0x3F;
        }
        else
        {
            state2 = palette_buffer_width / 0x40;
        }

        func_00125CA8(target, (s16)palette_address, (s16)state2, palette_format, palette_x, (s16)palette_y, target7->unk00, target7->unk02);
        target->unk60 = (s32)target9->unk80;
        BattleTextureUpload* target4 = new (113, D_3DFB00) BattleTextureUpload((void*)allocation);

        func_0013DAA0(0);
        func_004F3CB0(D_1B6608, 1, 1, target, 0, target4);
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
