#include "include_asm.h"
#include "overlays/1067-00/text_002F3310.h"
#include "main/dma_queue.h"


extern "C" void* D_001B6610;

FieldClass15BA10::~FieldClass15BA10()
{
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F3310", update__16FieldClass15BA10Fv);

void FieldClass15BA10::func_001DD7B0()
{
    if (unk14 != 0)
    {
        lib_object_detach_owner(unk14);
        unk14->func_001DD7B0();
        unk14 = 0;
    }

    delete this;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F3310", func_002F3760);

/** Partial FieldListObject subclass with vtable D_15BA30 in main data. */
class FieldClass15BA30 : public FieldListObject
{
public:
    /** @brief Destroy the object. */
    virtual ~FieldClass15BA30();

    /**
     * @brief Report this object's default list kind.
     * @return Always 9.
     */
    virtual s32 get_default_list_kind();

    virtual void update();
};

FieldClass15BA30::~FieldClass15BA30()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 9.
 */
s32 FieldClass15BA30::get_default_list_kind()
{
    return 9;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F3310", update__16FieldClass15BA30Fv);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F3310", func_002F3B00);

void FieldClass15BA50::func_001DD7B0()
{
    lib_object_detach_owner(this);

    if (unk18 != 0)
    {
        lib_object_detach_owner(this);
        unk18->func_001DD7B0();
    }

    unk18 = 0;
    delete this;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F3310", func_002F3C00);

FieldClass15BA50::~FieldClass15BA50()
{
    if (unk18 != 0)
    {
        unk18->func_001DD7B0();
    }
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F3310", func_002F4310);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F3310", func_002F4520);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F3310", func_002F4730);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F3310", func_002F4E40);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F3310", func_002F52D0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F3310", func_002F61A0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F3310", func_002F6C70);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F3310", func_002F70D0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F3310", func_002F7CD0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F3310", func_002F8590);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F3310", func_002F87B0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F3310", func_002F8E80);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F3310", func_002F9130);

/** @brief Draw in bucket 2. */
void FieldClass15BA90::set_default_draw_bucket()
{
    draw_bucket = 2;
}

/**
 * @brief Send the packet to channel 1 (VIF1) in normal mode.
 * @param channel DMA channel; unused.
 */
void FieldClass15BA90::submit_dma(u32 channel)
{
    dma_pending = 1;
    *D1_QWC = quadwords;
    *D1_MADR = resident_packet_get_address(packet);
    *D_STAT = D_STAT_CIS1;
    *D1_CHCR = DMA_CHCR_START | DMA_CHCR_DIR_FROM_MEMORY;
}

/**
 * @brief Finish the object's packet.
 * @param channel DMA channel; unused.
 */
void FieldClass15BA90::complete_dma(u32 channel)
{
    lib_finish_packet(this);
}

/** @brief Queue the object's DMA submission. */
void FieldClass15BA90::render()
{
    resident_dma_queue_push(reinterpret_cast<ResidentDmaQueue*>(D_001B6610), this);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F3310", build_packet__16FieldClass15BA90FPCvPv);

/** @brief Destroy the transform once the panel has let go of it. */
void FieldClass15BA90::update()
{
    if (panel == 0)
    {
        destroy();
    }
}

/**
 * @brief Attach the panel and allocate the transform's packet.
 * @param object Transform to set up.
 * @param panel Owning panel.
 * @return 1 when the packet was allocated, else 0.
 */
extern "C" s32 func_002F99F0(FieldClass15BA90* object, LibPanel* panel)
{
    object->panel = panel;
    object->packet = new (0) FieldClass1525F0(0x100);

    if (object->packet == 0)
    {
        return 0;
    }

    return 1;
}

// TODO: The target inlines all six Lib base destructors, one more level than the default depth allows.
#pragma push
#pragma inline_depth(6)

/** @brief Free the packet buffer. */
FieldClass15BA90::~FieldClass15BA90()
{
    if (packet != 0)
    {
        delete packet;
        packet = 0;
    }
}

#pragma pop

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F3310", __ct__16FieldClass15BA90Fv);
