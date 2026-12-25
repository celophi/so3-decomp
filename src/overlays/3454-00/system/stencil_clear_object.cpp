#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"

u32 func_0011F760(ResidentPacket* packet);

/**
 * @brief Start the transfer of the packet on VIF1.
 * @param channel DMA channel; unused.
 */
void BattleStencilClear::submit_dma(u32 channel)
{
    dma_pending = 1;
    *(volatile u32*)0x10009020 = packet_size;
    *(volatile u32*)0x10009010 = packet_address;
    *(volatile u32*)0x1000E010 = 2;
    *(volatile u32*)0x10009000 = 0x101;
}

/**
 * @brief Finish the transfer.
 * @param channel DMA channel; unused.
 */
void BattleStencilClear::complete_dma(u32 channel)
{
    func_4D00B0(this);
}

/** @brief Queue the packet on the VIF1 DMA queue. */
void BattleStencilClear::render()
{
    resident_dma_queue_push(g_vif1_dma_queue, this);
}

struct Battle1F8560Area
{
    u8 unk00[0xC];
    s16 width;
    s16 height;
};

struct Battle1F8560Display
{
    u8 unk00[0x3C60];
    Battle1F8560Area area;
};

s32 func_0011F640(ResidentPacket* packet);

/**
 * @brief Build the packet that resets the alpha of the frame buffer in columns 64 pixels wide. It is built again only
 * when the frame register changes.
 * @param matrix Object matrix; unused.
 * @param context Caller context; unused.
 */
// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
void BattleStencilClear::build_packet(const void* matrix, void* context)
{
    s64 frame = func_004DBCA0(display, 0) | (s64)0xFFFFFF << 32;

    if (this->frame != frame)
    {
        this->frame = frame;
        resident_packet_rewind(packet);
        u64* cursor = (u64*)resident_packet_reserve(packet, 0);
        *cursor++ = 0;
        u32* vif = (u32*)cursor;
        *vif = 0x06008000;
        *cursor++ = 0;
        u32* direct = vif + 1;
        owner = (LibUpdateList*)g_renderer;
        Battle1F8560Area* area = &display->area;
        *cursor++ = GIF_TAG_NREG(1) | 6;
        *cursor = 0;
        reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
        cursor++;
        *cursor++ = frame;
        *cursor++ = GS_REGISTER_FRAME_1;
        *cursor++ = 0x32000000 | (s64)1 << 32;
        *cursor++ = GS_REGISTER_ZBUF_1;
        *cursor++ = 0x30000;
        *cursor++ = GS_REGISTER_TEST_1;
        *cursor++ = 6;
        *cursor++ = GS_REGISTER_PRIM;
        *cursor++ = 0;
        *cursor++ = GS_REGISTER_FBA_1;
        *cursor++ = 0x8000ULL << 16;
        *cursor++ = GS_REGISTER_RGBAQ;
        s32 columns = area->width / 64;
        s32 left = (0x800 - area->width / 2) * 16;
        s32 top = (0x800 - area->height / 2) * 16;
        *cursor++ = (s64)columns | GIF_TAG_NREG(2) | GIF_TAG_FLG_REGLIST;
        *cursor = 0;
        GsGifTag* tag = reinterpret_cast<GsGifTag*>(cursor - 1);
        tag->fields.register0 = GIF_REGISTER_XYZ2;
        tag->fields.register1 = GIF_REGISTER_XYZ2;
        cursor++;

        for (s32 i = 0; i < columns; i++)
        {
            *cursor++ = (s64)top << 16 | (s64)(left + i * 1024) | (s64)0xFFFFFF << 32;
            *cursor++ = (s64)(top + area->height * 16) << 16 | (s64)(left + (i + 1) * 1024) | (s64)0xFFFFFF << 32;
        }

        *cursor++ = GIF_TAG_NREG(1) | 0x8003;
        *cursor = 0;
        reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
        cursor++;
        *cursor++ = func_004DBCA0(display, 0);
        *cursor++ = GS_REGISTER_FRAME_1;
        *cursor++ = func_004DBCA0(display, 1);
        *cursor++ = GS_REGISTER_ZBUF_1;
        *cursor++ = func_004DBCA0(display, 4);
        *cursor++ = GS_REGISTER_TEST_1;
        resident_packet_align_cursor(packet, (u8*)cursor);
        packet_size = func_0011F640((ResidentPacket*)packet);
        *direct = (packet_size - 2) | 0x51000000;
        packet_address = func_0011F760(packet);
    }

    packet_built = 1;
}
#pragma pop

#pragma push
#pragma inline_depth(7)
/** @brief Delete the packet buffer, then destroy the object. */
BattleStencilClear::~BattleStencilClear()
{
    delete packet;
}
#pragma pop

/** @brief Free the packet storage unless it is borrowed. */
LibPacketBuffer::~LibPacketBuffer()
{
    if (!unk14)
    {
        delete unk04;
    }
}

/** @brief Create an empty packet. */
BattleStencilClear::BattleStencilClear()
{
    build_pass = 0;
    type_id = 0x4028;
    draw_flags = 0x400;
    packet = new (0) LibPacketBuffer(0x40);
    FlushCache(0);
    frame = 0;
}

struct Battle1F8E00Object
{
    s32 unk00;
    u8 unk04[0x88];
    s32 unk8c;
};

/**
 * @brief Take the object's layers out of the active ones and destroy its transform.
 * @param self Object, or null.
 * @param should_delete Free the storage when positive.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* destroy_transform_owner(Battle1F8E00Object* self, s16 should_delete)
{
    s32 kept_layers;

    if (self != 0)
    {
        self->unk00 = (s32)D_178A90;
        s32 owned_layers = self->unk8c;
        s32 previous_layers = g_active_layer_mask;
        kept_layers = ~owned_layers;
        self->unk8c = owned_layers & kept_layers;
        g_active_layer_mask &= kept_layers;

        if (previous_layers != g_active_layer_mask)
        {
            g_layer_mask_changed = 1;
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_15BCE0;

            if (self != 0)
            {
                self->unk00 = (s32)D_15BCB0;

                if (self != 0)
                {
                    self->unk00 = (s32)D_15BE60;
                    lib_object_detach_owner(self);

                    if (self != 0)
                    {
                        self->unk00 = (s32)D_15BE50;

                        if (self != 0)
                        {
                            self->unk00 = (s32)D_15BE40;
                        }
                    }
                }
            }
        }

        if (should_delete > 0)
        {
            operator delete(self);
        }
    }

    return self;
}
