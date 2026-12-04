#include "include_asm.h"
#include "overlays/lib/scratchpad_texture_cache.h"
#include "vu0.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/sprite_model.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/frame_capture.h"
#include "overlays/lib/light_glare.h"
#include "main/resident_data.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/vector_inlines.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/character_names.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/model_packet.h"
#include "overlays/lib/grid_bounds_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/widget_aggregate.h"
#include "overlays/lib/message_window.h"
#include "overlays/lib/item_allocation.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/lib/height_grid.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/model.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/scene_objects.h"
#include "main/object_list.h"

#define LIB_FLOAT_INFINITY (1.0f / 0.0f)

/** @brief Destroy the panel. */
inline LibClass1722E0::~LibClass1722E0()
{
}

/** @brief Release the widget storage and destroy its base. */
inline ItemCreationClass1746A0::~ItemCreationClass1746A0()
{
}

/** @brief Destroy the widget. */
inline LibClass175170::~LibClass175170()
{
}

/** @brief Release the widget storage and destroy its bases. */
inline ItemCreationClass175030::~ItemCreationClass175030()
{
}

/** @brief Release the widget storage and destroy its base. */
inline ItemCreationClass172600::~ItemCreationClass172600()
{
}

/** @brief Release the widget storage and destroy its base. */
inline ItemCreationClass172870::~ItemCreationClass172870()
{
}

// TODO: The cursor's destructor inlines LibCallbackTransform's (which text_0044ABE0 keeps out of line) but not
// LibClass172000's, so the base destructor is only inline in this unit and the inline depth is one here.
inline LibCallbackTransform::~LibCallbackTransform()
{
}

/**
 * @brief Report the model's list kind.
 * @return Seven.
 */
s32 LibObject1751A0::get_default_list_kind()
{
    return 7;
}

/**
 * @brief Resolve an offset; this model has none.
 * @param offset Offset to resolve.
 * @return Null.
 */
void* LibObject1751A0::resolve_offset(const u32* offset)
{
    return 0;
}

/**
 * @brief Return the image record while an image is set.
 * @return The record, or null.
 */
void* LibObject1751A0::get_data()
{
    if (image != 0)
    {
        return &record;
    }

    return 0;
}

/** Next phase handed out by LibObject1751A0::set_phase_period. */
extern "C" u8 D_001B6580;

/**
 * @brief Take the next phase of a shared counter that cycles through a period.
 * @param period Period length; zero leaves the counter alone.
 */
void LibObject1751A0::set_phase_period(u8 period)
{
    phase_period = period;
    phase = D_001B6580;

    if (period)
    {
        D_001B6580 = (D_001B6580 + 1) % period;
    }
}

/**
 * @brief Bind the renderer's first pass target (LATF image 1) as the model's texture and point the setup packet's
 *        TEX0 registers at it.
 */
void LibObject1751A0::func_004683E0()
{
    void* data = &record;

    if (record.resolved_data == 0)
    {
        data = func_00448A10(&static_cast<LibRenderResource&>(*this), LIB_TEXTURE_TAG_LATF, 1);
        record.resolved_data = reinterpret_cast<u32>(data);
    }

    if (data != 0)
    {
        g_texture_cache->find_texture(0, LIB_TEXTURE_TAG_LATF, 1, 0, 1, 0, 0);
    }

    LibImageSetupPacket* packet = reinterpret_cast<LibImageSetupPacket*>(reinterpret_cast<u32>(&setup) | EE_UNCACHED_ACCELERATED);
    u64 tex0 = (packet->texture_2_data & 0x0000001FFC000000ULL) | g_texture_cache->entries[g_texture_cache->slot_entries[0]].tex0 | (4ULL << 32);

    switch ((s32)((g_texture_cache->entries[g_texture_cache->slot_entries[0]].tex0 >> 20) & 0x3F))
    {
    case GS_PSMT4:
        packet->texture_2_data = tex0 | (g_texture_cache->cluts[g_texture_cache->clut_slot_entries[0]].tex0 | (u64)(u32)image->unk02 << 56);
        packet->texture_data = g_texture_cache->cluts[g_texture_cache->clut_slot_entries[0]].tex0 | 0x4000000621300000ULL;
        break;
    case GS_PSMT8:
        packet->texture_2_data = tex0 | g_texture_cache->cluts[g_texture_cache->clut_slot_entries[0]].tex0;
        packet->texture_data = g_texture_cache->cluts[g_texture_cache->clut_slot_entries[0]].tex0 | 0x4000000621300000ULL;
        break;
    default:
        packet->texture_data = tex0;
        packet->texture_2_data = tex0;
        break;
    }
}

/**
 * @brief Get the record a by-key image record refers to, looking it up by its two keys the first time.
 * @param object Model holding the record.
 * @return The record holding the image, or null when none is registered yet.
 */
static inline ResidentRenderDataRecord* lib_image_model_resolved_record(LibObject1751A0* object)
{
    ResidentRenderDataRecord* found = reinterpret_cast<ResidentRenderDataRecord*>(object->record.resolved_data);

    if (found == 0)
    {
        found = static_cast<ResidentRenderDataRecord*>(
            func_00448A10(&static_cast<LibRenderResource&>(*object), object->record.key08, object->record.key0c));
        object->record.resolved_data = reinterpret_cast<u32>(found);
        return found;
    }

    return found;
}

/**
 * @brief Load the image record's texture and palette into the texture cache if they are not there yet, then point
 *        the setup packet's TEX0 registers at slot 0's texture.
 */
void LibObject1751A0::bind_texture()
{
    ResidentRenderDataRecord* current = &record;
    s16 kind = record.storage_kind;

    if (kind == 1)
    {
        current = lib_image_model_resolved_record(this);

        if (current != 0)
        {
            kind = current->storage_kind;
        }
    }
    else if (kind == 4)
    {
        current->storage_kind = 0;
        kind = 0;
        current->data = reinterpret_cast<u8*>(current) + reinterpret_cast<u32>(current->data);
        current->resolved_data = reinterpret_cast<u32>(current->data);
    }

    if ((kind == 0 || kind == 5) && current != 0)
    {
        LibImageHeader* image;

        if (current->data != 0)
        {
            image = reinterpret_cast<LibImageHeader*>(current->data);
        }
        else
        {
            image = reinterpret_cast<LibImageHeader*>(reinterpret_cast<u8*>(current) + 0x40);
        }

        LibImageInfo* info = reinterpret_cast<LibImageInfo*>(reinterpret_cast<u8*>(image) + image->image_offset);

        if (g_texture_cache->func_004A6D20(image, 0, reinterpret_cast<LibTextureUser*>(current)))
        {
            u32 address = func_004A7100(g_texture_cache, reinterpret_cast<LibTextureRequest*>(info), *reinterpret_cast<u32*>(image->name),
                                        image->id, 0, image->flags, reinterpret_cast<LibTextureUser*>(current));

            if (address == 1)
            {
                g_texture_cache->release_unstamped();
                address = func_004A7100(g_texture_cache, reinterpret_cast<LibTextureRequest*>(info), *reinterpret_cast<u32*>(image->name),
                                        image->id, 0, image->flags, reinterpret_cast<LibTextureUser*>(current));

                if (address == 1)
                {
                    address = 0;
                }
            }

            u64 bitbltbuf = *reinterpret_cast<u64*>(reinterpret_cast<u8*>(image) + info->pixel_offset + 0x20);
            record.unk10[0] = (bitbltbuf & ~(0x3FFFULL << 32)) | (((u64)address >> 6) << 32);
            unkae3 |= 1;
        }

        if (image->unk02)
        {
            u8* palette = reinterpret_cast<u8*>(image) + image->palette_offset;
            u32 clut = g_texture_cache->func_004A6EA0(image, 0, 0);

            if (clut != 0)
            {
                record.unk10[1] = (*reinterpret_cast<u64*>(palette + 0x20) & ~(0x3FFFULL << 32)) | (((u64)clut >> 6) << 32);
                unkae3 |= 4;
            }
        }
    }

    LibImageSetupPacket* packet = reinterpret_cast<LibImageSetupPacket*>(reinterpret_cast<u32>(&setup) | EE_UNCACHED_ACCELERATED);
    u64 tex0 = (packet->texture_2_data & 0x0000001FFC000000ULL) | g_texture_cache->entries[g_texture_cache->slot_entries[0]].tex0 | (4ULL << 32);

    switch ((s32)((g_texture_cache->entries[g_texture_cache->slot_entries[0]].tex0 >> 20) & 0x3F))
    {
    case GS_PSMT4:
        packet->texture_2_data = tex0 | (g_texture_cache->cluts[g_texture_cache->clut_slot_entries[0]].tex0 | (u64)(u32)this->image->unk02 << 56);
        packet->texture_data = g_texture_cache->cluts[g_texture_cache->clut_slot_entries[0]].tex0 | 0x4000000621300000ULL;
        break;
    case GS_PSMT8:
        packet->texture_2_data = tex0 | g_texture_cache->cluts[g_texture_cache->clut_slot_entries[0]].tex0;
        packet->texture_data = g_texture_cache->cluts[g_texture_cache->clut_slot_entries[0]].tex0 | 0x4000000621300000ULL;
        break;
    default:
        packet->texture_data = tex0;
        packet->texture_2_data = tex0;
        break;
    }
}

/**
 * @brief Claim the next free cell of the referenced grid, searching on from next_cell, and place it.
 * @param position Position to give the cell.
 * @param cell Receives the cell.
 * @param value Receives the grid's value for the cell, when not null.
 * @return The cell index, or -1 when there is no grid or every cell is taken.
 */
s32 LibObject1751A0::claim_cell(const LibVector4* position, LibClass174228** cell, s32* value)
{
    if (reference == 0)
    {
        return -1;
    }

    s32 count = reference->func_slot34();
    LibGridBitset* used = reference->func_slot30();
    LibClass174228* claimed;

    for (s32 i = 0; i < count; i++)
    {
        s32 index = next_cell;
        // TODO: bits holds the word array before the word; a pointer local of its own swaps two registers.
        u64 bits = (u64)used->bits;
        u64* word = (u64*)bits + ((u32)index >> 6);
        bits = *word;
        u32 bit = index & 0x3F;

        if (!((bits >> bit) & 1))
        {
            *word = bits | ((u64)1 << bit);
            reference->func_slot38();
            claimed = reference->func_slot1c(next_cell);

            if (value)
            {
                *value = reference->func_slot20(next_cell);
            }

            *cell = claimed;
            claimed->unk10.packed = *(const unsigned __int128*)position;

            if (++next_cell >= count)
            {
                next_cell = 0;
            }

            unkada[0] = 1;
            unkada[1] = 1;
            return index;
        }

        if (++next_cell >= count)
        {
            next_cell = 0;
        }
    }

    return -1;
}

/**
 * @brief Make a copy of this model that stays linked to it.
 * @return The copy, or null.
 */
LibTransformOwner* LibObject1751A0::clone()
{
    LibObject1751A0* copy = new (0) LibObject1751A0;

    if (copy == 0)
    {
        return 0;
    }

    copy->copy_image_state(this);
    add_clone(copy);
    lib_object_set_list_kind(this, LIB_LIST_KIND_LATE_MODEL);
    return copy;
}

/**
 * @brief Copy another model's image state.
 * @param model Model to copy.
 */
void LibObject1751A0::copy_image_state(LibObject1751A0* model)
{
    unkaa4 = model->unkaa4;
    unkadf = model->unkadf;
    unkabc = model->unkabc;
    unkac0 = model->unkac0;
    unkae0 = model->unkae0;
    image = model->image;
    unkae6 = model->unkae6;
    unkac4 = model->unkac4;
    copied = 1;
    source = model;

    if (image)
    {
        record.data = model->record.data;
        record.storage_kind = model->record.storage_kind;
        record.resolved_data = 0;
        record.next_offset = 0;
        reset_texture_uploads();
        setup = model->setup;
    }

    hold_reference(model->reference);
    diagonal = model->diagonal;
    unkade = model->unkade;
    unkadd = model->unkadd;
    kind = model->kind;
    unkae2 = model->unkae2;
    LibColorModel::copy_color_state(model);

    if (unka90[0] == 0)
    {
        allocate_packets();
    }

    unk59d_0 = 1;
}

/**
 * @brief Turn fogging on or off in the model's packet.
 * @param enabled Nonzero for fog.
 */
void LibObject1751A0::set_fog_enabled(u8 enabled)
{
    if (packet != 0 && fog_enabled != enabled)
    {
        unk59d_0 = 1;
        LibImagePacket* uncached = reinterpret_cast<LibImagePacket*>(reinterpret_cast<u32>(packet) | UNCACHED_SEGMENT);

        if (enabled)
        {
            uncached->primitive_tag_words[1] |= GIF_TAG_HIGH_PRIM_FGE;
        }
        else
        {
            uncached->primitive_tag_words[1] &= ~GIF_TAG_HIGH_PRIM_FGE;
        }

        fog_enabled = enabled;
    }
}

/**
 * @brief Set the primitive the model draws, its blend mode and the packet values that go with them.
 * @param primitive Primitive kind, 0 to 6.
 * @param value Value stored in the packet and at unkade.
 * @param blend Blend mode; nonzero also turns alpha blending on in the primitive.
 * @param unk54 Value stored in the packet at 0x54.
 */
void LibObject1751A0::set_primitive(s32 primitive, u8 value, s32 blend, float unk54)
{
    kind = primitive;

    if (unka90[0] == 0)
    {
        allocate_packets();
    }

    if (unka90[0] != 0 && packet != 0)
    {
        LibImagePacket* uncached = reinterpret_cast<LibImagePacket*>(reinterpret_cast<u32>(packet) | EE_UNCACHED_ACCELERATED);
        uncached->unpack = VIF_UNPACK(VIF_UNPACK_V4_32, 0xE, 0x60);
        uncached->unk54 = unk54;
        uncached->unk24 = value;
        unkade = value;

        if (image)
        {
            for (s32 i = 0; i < image->flag_count; i++)
            {
                if (image->flags[i])
                {
                    unkae2 = 1;
                    break;
                }
            }
        }
        else
        {
            unkae2 = blend;
        }

        uncached->alpha = D_004ED320[blend];
        uncached->alpha_address = GS_REGISTER_ALPHA_1;

        if (blend)
        {
            uncached->unk2c = 1;
        }

        uncached->gif_tag = 4 | GIF_TAG_EOP | GIF_TAG_NREG(1);
        uncached->gif_registers = LIB_DRAW_AD_REGISTERS;

        switch (primitive)
        {
        case 0:
            uncached->primitive_tag = GIF_TAG_EOP | GIF_TAG_PRE | GIF_TAG_PRIM((u32)(blend ? GS_PRIM_ABE : 0)) | GIF_TAG_NREG(2);
            uncached->primitive_registers = 0x41;
            break;
        case 1:
            uncached->primitive_tag = GIF_TAG_EOP | GIF_TAG_PRE | GIF_TAG_PRIM((u32)(blend ? GS_PRIM_ABE : 0) | 0xA) | GIF_TAG_NREG(2);
            uncached->primitive_registers = 0x41;
            break;
        case 2:
            uncached->primitive_tag = GIF_TAG_EOP | GIF_TAG_PRE | GIF_TAG_PRIM((u32)(blend ? GS_PRIM_ABE : 0) | 0xC) | GIF_TAG_NREG(2);
            uncached->primitive_registers = 0x41;
            break;
        case 3:
            uncached->primitive_tag = GIF_TAG_EOP | GIF_TAG_PRE | GIF_TAG_PRIM(0x54) | GIF_TAG_NREG(3);
            uncached->primitive_registers = 0x412;
            break;
        case 4:
            uncached->primitive_tag = GIF_TAG_EOP | GIF_TAG_PRE | GIF_TAG_PRIM(0x5C) | GIF_TAG_NREG(3);
            uncached->primitive_registers = 0x412;
            break;
        case 5:
            uncached->primitive_tag = GIF_TAG_EOP | GIF_TAG_PRE | GIF_TAG_PRIM((u32)(blend ? GS_PRIM_ABE : 0) | 0x14) | GIF_TAG_NREG(3);
            uncached->primitive_registers = 0x412;
            break;
        case 6:
            uncached->primitive_tag = GIF_TAG_EOP | GIF_TAG_PRE | GIF_TAG_PRIM(0x54) | GIF_TAG_NREG(3);
            uncached->primitive_registers = 0x412;
            break;
        }

        if (fog_enabled)
        {
            uncached->primitive_tag_words[1] |= GIF_TAG_HIGH_PRIM_FGE;
        }

        unk59d_0 = 1;
    }
}

/**
 * @brief Write the image model's DMA chain into the free buffer: the kind's microprogram, the texture and palette
 *        uploads bind_texture marked dirty and the setup packet, then the cell packet calls when the cell count
 *        changed.
 */
void LibObject1751A0::build_dma_chain()
{
    s32 index;

    if (copied)
    {
        index = (u8)!source->unkadd;
    }
    else
    {
        index = (u8)!unkadd;
    }

    u64* cursor = reinterpret_cast<u64*>((reinterpret_cast<u32>(unka8c) + 0x40) | EE_UNCACHED_ACCELERATED);
    u64* tail = reinterpret_cast<u64*>((reinterpret_cast<u32>(unka84[index]) + 0x40) | EE_UNCACHED_ACCELERATED);
    chain_address = reinterpret_cast<u32>(&chains[index]);
    s32 program;
    u32 first_call;
    u32 next_call;

    // TODO: Every case recomputes both microprogram addresses, like LibModel::func_slotF0; maybe they came from a macro.
    switch (kind)
    {
    case 0:
        program = 3;
        first_call = reinterpret_cast<u32>(D_6E0) >> 3;
        next_call = reinterpret_cast<u32>(D_818) >> 3;
        break;
    case 1:
        program = 4;
        first_call = reinterpret_cast<u32>(D_6E0) >> 3;
        next_call = reinterpret_cast<u32>(D_818) >> 3;
        break;
    case 2:
        program = 5;
        first_call = reinterpret_cast<u32>(D_6E0) >> 3;
        next_call = reinterpret_cast<u32>(D_818) >> 3;
        break;
    case 3:
        program = 6;
        first_call = reinterpret_cast<u32>(D_6E0) >> 3;
        next_call = reinterpret_cast<u32>(D_818) >> 3;
        break;
    case 4:
        program = 7;
        first_call = reinterpret_cast<u32>(D_6E0) >> 3;
        next_call = reinterpret_cast<u32>(D_818) >> 3;
        break;
    case 5:
        program = 8;
        first_call = reinterpret_cast<u32>(D_6E0) >> 3;
        next_call = reinterpret_cast<u32>(D_818) >> 3;
        break;
    case 6:
        program = 9;
        first_call = reinterpret_cast<u32>(D_6E0) >> 3;
        next_call = reinterpret_cast<u32>(D_818) >> 3;
        break;
    }

    if (g_microcode_loader->select_program(program))
    {
        *cursor = g_microcode_loader->get_program_tag(program);
        cursor += 2;
    }

    cursor[0] = DMA_TAG(1, DMA_TAG_ID_CNT, 0);
    *(unsigned __int128*)(cursor + 2) = 0;
    reinterpret_cast<u32*>(cursor)[7] = 0x06008000;
    cursor += 4;

    if (image)
    {
        ResidentRenderDataRecord* own = &record;
        s16 storage = own->storage_kind;
        LibImageHeader* header;
        s32 uploaded = 0;
        ResidentRenderDataRecord* current = own;

        if (storage == 1)
        {
            current = reinterpret_cast<ResidentRenderDataRecord*>(own->resolved_data);

            if (current != 0)
            {
                storage = 0;
            }
        }

        if (storage == 0 || storage == 5)
        {
            if (current->data != 0)
            {
                header = reinterpret_cast<LibImageHeader*>(current->data);
            }
            else
            {
                header = reinterpret_cast<LibImageHeader*>(reinterpret_cast<u8*>(current) + 0x40);
            }

            if (unkae3 & 1)
            {
                unkae3 &= ~1;
                LibImageInfo* info = reinterpret_cast<LibImageInfo*>(reinterpret_cast<u8*>(header) + header->image_offset);
                LibTextureUpload* upload = reinterpret_cast<LibTextureUpload*>(reinterpret_cast<u32>(&texture_uploads[1]) | EE_UNCACHED_ACCELERATED);
                LibTextureUpload* packet = reinterpret_cast<LibTextureUpload*>(reinterpret_cast<u8*>(header) + info->pixel_offset);

                if (!(unkae3 & 2))
                {
                    unsigned __int128 bitbltbuf;
                    unsigned __int128 trxreg;
                    unsigned __int128 image_tag;
                    u64 unk68;

                    bitbltbuf = *(unsigned __int128*)&packet->bitbltbuf;
                    trxreg = *(unsigned __int128*)&packet->trxreg;
                    unk68 = *(u64*)&packet->unk64[4];
                    image_tag = *(unsigned __int128*)&packet->unk64[0xC];
                    *(unsigned __int128*)&upload->bitbltbuf = bitbltbuf;
                    *(unsigned __int128*)&upload->trxreg = trxreg;
                    *(u64*)&upload->unk64[4] = unk68;
                    *(unsigned __int128*)&upload->unk64[0xC] = image_tag;
                    unkae3 |= 2;
                }

                upload->bitbltbuf.data = own->unk10[0];
                s32 quadwords = (s32)(info->data_size + 15) / 16;
                cursor[0] = DMA_TAG(8, DMA_TAG_ID_REF, &texture_uploads[1]);
                cursor[2] = DMA_TAG(quadwords, DMA_TAG_ID_REF, reinterpret_cast<u8*>(packet) + sizeof(LibTextureUpload));
                cursor += 4;
                uploaded = 1;
            }

            if (unkae3 & 4)
            {
                unkae3 &= ~4;
                LibTextureUpload* upload = reinterpret_cast<LibTextureUpload*>(reinterpret_cast<u32>(&texture_uploads[2]) | EE_UNCACHED_ACCELERATED);
                LibTextureUpload* packet = reinterpret_cast<LibTextureUpload*>(reinterpret_cast<u8*>(header) + header->palette_offset);

                if (!(unkae3 & 8))
                {
                    unsigned __int128 bitbltbuf;
                    unsigned __int128 trxreg;
                    unsigned __int128 image_tag;
                    u64 unk68;

                    bitbltbuf = *(unsigned __int128*)&packet->bitbltbuf;
                    trxreg = *(unsigned __int128*)&packet->trxreg;
                    unk68 = *(u64*)&packet->unk64[4];
                    image_tag = *(unsigned __int128*)&packet->unk64[0xC];
                    *(unsigned __int128*)&upload->bitbltbuf = bitbltbuf;
                    *(unsigned __int128*)&upload->trxreg = trxreg;
                    *(u64*)&upload->unk64[4] = unk68;
                    *(unsigned __int128*)&upload->unk64[0xC] = image_tag;
                    unkae3 |= 8;
                }

                upload->bitbltbuf.data = own->unk10[1];
                s32 quadwords = (header->palette_size + 15) / 16;
                cursor[0] = DMA_TAG(8, DMA_TAG_ID_REF, &texture_uploads[2]);
                cursor[2] = DMA_TAG(quadwords, DMA_TAG_ID_REF, reinterpret_cast<u8*>(packet) + sizeof(LibTextureUpload));
                cursor += 4;
                uploaded = 1;
            }
        }

        if (uploaded)
        {
            cursor[0] = DMA_TAG(3, DMA_TAG_ID_CNT, 0);
            *(unsigned __int128*)(cursor + 2) = 0;
            reinterpret_cast<u32*>(cursor)[7] = VIF_DIRECTHL(2);
            cursor[4] = GIF_TAG_NREG(1) | GIF_TAG_EOP | 1;
            cursor[5] = GIF_REGISTER_AD;
            cursor[6] = 0;
            cursor[7] = GS_REGISTER_TEXFLUSH;
            cursor += 8;
        }

        cursor[0] = DMA_TAG(0xA, DMA_TAG_ID_REF, &setup);
        s32 quadwords = (u32)(image->flag_count * (image->unk00 * 80)) / 16 + 1;
        cursor[2] = DMA_TAG(quadwords, DMA_TAG_ID_REF, image->unkb0);
        cursor += 4;
    }
    else if (kind == 5)
    {
        cursor[0] = DMA_TAG(0xA, DMA_TAG_ID_REF, &setup);
        cursor += 2;
    }

    *cursor = DMA_TAG_ID_RET;
    tail[0] = DMA_TAG(3, DMA_TAG_ID_CNT, 0);
    *(unsigned __int128*)(tail + 2) = 0;
    reinterpret_cast<u32*>(tail)[7] = VIF_DIRECTHL(2);
    tail[4] = GIF_TAG_NREG(1) | GIF_TAG_EOP | 1;
    tail[5] = GIF_REGISTER_AD;

    if (kind == 5)
    {
        tail[6] = 0xFFFFFFFF5ULL;
        tail[7] = GS_REGISTER_CLAMP_1;
        tail += 8;
    }
    else
    {
        tail[6] = 0xFFFFFFFF0ULL;
        tail[7] = GS_REGISTER_CLAMP_1;
        tail += 8;
    }

    if (copied)
    {
        if (unka98[index] != source->unkaac)
        {
            unka98[index] = source->unkaac;
            tail[0] = DMA_TAG(0x31, DMA_TAG_ID_REF, &draw_packet);
            tail[2] = DMA_TAG(0xF, DMA_TAG_ID_REF, source->packet);
            tail += 4;
            u8* cell = source->unka90[index] + 0x20;
            s32 count = source->unkab0[index];

            for (s32 i = 0; i < count; i++)
            {
                s32 quadwords = *reinterpret_cast<s32*>((reinterpret_cast<u32>(cell) | UNCACHED_SEGMENT) + 0x14);
                tail[0] = DMA_TAG(quadwords, DMA_TAG_ID_REF, cell);
                tail[2] = DMA_TAG(1, DMA_TAG_ID_CNT, 0);

                if (i == 0)
                {
                    *(unsigned __int128*)(tail + 4) = 0;
                    reinterpret_cast<u32*>(tail)[11] = VIF_MSCALF(first_call);
                }
                else
                {
                    *(unsigned __int128*)(tail + 4) = 0;
                    reinterpret_cast<u32*>(tail)[11] = VIF_MSCAL(next_call);
                }

                cell += quadwords * 16;
                tail += 6;
            }

            tail[0] = DMA_TAG(1, DMA_TAG_ID_REF, reinterpret_cast<u8*>(g_microcode_loader) + 0x20);
            tail[2] = DMA_TAG(1, DMA_TAG_ID_CNT, 0);
            *(unsigned __int128*)(tail + 4) = 0;
            reinterpret_cast<u32*>(tail)[11] = 0x06000000;
            tail[6] = DMA_TAG_ID_RET;
        }
    }
    else if (unka98[index] != unkaac)
    {
        unka98[index] = unkaac;
        tail[0] = DMA_TAG(0x31, DMA_TAG_ID_REF, &draw_packet);
        tail[2] = DMA_TAG(0xF, DMA_TAG_ID_REF, packet);
        tail += 4;
        u8* cell = unka90[index] + 0x20;
        s32 count = unkab0[index];

        for (s32 i = 0; i < count; i++)
        {
            s32 quadwords = *reinterpret_cast<s32*>((reinterpret_cast<u32>(cell) | UNCACHED_SEGMENT) + 0x14);
            tail[0] = DMA_TAG(quadwords, DMA_TAG_ID_REF, cell);
            tail[2] = DMA_TAG(1, DMA_TAG_ID_CNT, 0);

            if (i == 0)
            {
                *(unsigned __int128*)(tail + 4) = 0;
                reinterpret_cast<u32*>(tail)[11] = VIF_MSCALF(first_call);
            }
            else
            {
                *(unsigned __int128*)(tail + 4) = 0;
                reinterpret_cast<u32*>(tail)[11] = VIF_MSCAL(next_call);
            }

            cell += quadwords * 16;
            tail += 6;
        }

        tail[0] = DMA_TAG(1, DMA_TAG_ID_CNT, 0);
        tail[2] = 0;
        reinterpret_cast<u32*>(tail)[6] = VIF_FLUSH;
        reinterpret_cast<u32*>(tail)[7] = 0x06000000;
        tail[4] = DMA_TAG_ID_RET;
    }
}

// TODO: The bounds starts and their two flags look like function-local statics and their guards; they are written
// out because the guards sit at fixed addresses in sbss.
/** Set once D_0050CB90 holds the bounds minimum start. */
extern "C" s8 D_001B6584;

/** Set once D_0050CBA0 holds the bounds maximum start. */
extern "C" s8 D_001B6588;

/** Bounds minimum start: positive infinity, with w = 1. */
extern "C" LibVector4 D_0050CB90;

/** Bounds maximum start: negative infinity, with w = 0.5 to halve the sum into the centre. */
extern "C" LibVector4 D_0050CBA0;

/**
 * @brief Flag a renderer pass ready to draw.
 * @param pass Pass to flag.
 */
static inline void lib_mark_pass_ready(LibRendererPass* pass)
{
    pass->unk9c = 1;
}

/**
 * @brief Advance the model while its grid is ready: run the phase and lifetime, then, on the model's own frames,
 *        refresh the transform, pick the detail level from the camera depth and, when the cells changed, stream the
 *        grid's packets through the scratchpad into the free buffer and refit the bounds.
 */
void LibObject1751A0::update()
{
    if (reference != 0 && reference->func_slotc0())
    {
        LibColorModel::update();

        if (kind == 5)
        {
            lib_mark_pass_ready(static_cast<LibRenderer*>(g_renderer)->unk4458);
        }

        if (g_frame_ticks == 0.0f)
        {
            return;
        }

        if (g_frame_seconds == 0.0f)
        {
            return;
        }

        unkac8 += g_frame_seconds;

        if (unkaac == 0)
        {
            *(unsigned __int128*)&bounding_sphere = 0;
            bounding_sphere.w = 1.0f;
            bounding_sphere.w = 10000.0f;
        }

        if (!(unkabc <= 0.0f))
        {
            if (unkadf && (draw_flags & 0x10) && phase_period)
            {
                phase = (phase + 1) % phase_period;

                if (phase)
                {
                    return;
                }
            }

            unkabc -= g_frame_seconds;
        }
        else
        {
            unkabc = 0.0f;

            if (unkadf && (draw_flags & 0x10))
            {
                return;
            }
        }

        if (copied)
        {
            return;
        }

        update_transform_matrix();
        mark_transpose_current(this);

        if (!D_001B6584)
        {
            D_0050CB90.x = LIB_FLOAT_INFINITY;
            D_0050CB90.y = LIB_FLOAT_INFINITY;
            D_0050CB90.z = LIB_FLOAT_INFINITY;
            D_0050CB90.w = 1.0f;
            D_001B6584 = 1;
        }

        if (!D_001B6588)
        {
            D_0050CBA0.x = -LIB_FLOAT_INFINITY;
            D_0050CBA0.y = -LIB_FLOAT_INFINITY;
            D_0050CBA0.z = -LIB_FLOAT_INFINITY;
            D_0050CBA0.w = 0.5f;
            D_001B6588 = 1;
        }

        if (reference->func_slot2c())
        {
            unkada[0] = 1;
            unkada[1] = 1;
        }

        s32 buffer = unkadd ? 1 : 0;
        s32 level = 0;

        if (unkae6)
        {
            FieldVec4B position;
            position.x = transform.m[0][3];
            position.y = transform.m[1][3];
            position.z = transform.m[2][3];
            position.w = 1.0f;

            LibCamera* camera;

            if (display_manager != 0)
            {
                camera = static_cast<LibCamera*>(display_manager->current_display);
            }
            else
            {
                camera = static_cast<LibCamera*>(g_display_manager->current_display);
            }

            if (camera != 0)
            {
                LibMatrix44Value view;
                LibVector4 local;

                ee_transpose_matrix(&view, &camera->view_matrix);
                vu0_apply_matrix_vector_first(&view, &position, &local);

                if (!(local.z <= 0.0f))
                {
                    s32 steps = local.z / unkac4;

                    if (steps > 0)
                    {
                        s32 limit = 2;
                        level = 2;

                        for (;;)
                        {
                            if (limit > steps)
                            {
                                break;
                            }

                            level <<= 1;

                            if (level >= 16)
                            {
                                break;
                            }

                            limit <<= 1;
                        }

                        level--;
                    }

                    if (unkacc != level)
                    {
                        unkada[0] = 1;
                        unkada[1] = 1;
                        unkacc = level;
                    }
                }
            }
        }

        if (!unkada[buffer])
        {
            unkadd ^= 1;
            return;
        }

        unkada[buffer] = 0;
        u8* destination = unka90[buffer] + 0x20;
        ResidentDmaQueue* queue = D_001B6604;
        queue->current = 0;
        DisableDmac(queue->channel);
        *D8_QWC = 0;
        s32 batches = 0;
        s32 stride = reference->func_slot38();
        s32 count = 0x30 / stride;

        switch (kind)
        {
        case 2:
        case 4:
            count /= 2;
            break;

        case 3:
        case 5:
        case 6:
            count = 0x12 / stride;
            break;
        }

        count *= stride;
        float seconds = g_frame_seconds;
        s32 steps = 1;
        u8 interpolate;

        if (stride > 1)
        {
            steps = g_frame_ticks;

            if (steps > 4)
            {
                steps = 4;
            }

            if (steps <= 0)
            {
                steps = 1;
            }

            if (!(g_frame_seconds <= 0.0f))
            {
                g_frame_seconds = 1.0f / 60.0f;
            }

            if (kind == 2 || kind == 4)
            {
                interpolate = true;
            }
            else
            {
                interpolate = false;
            }
        }
        else
        {
            interpolate = false;
        }

        s32 skip;
        u8* scratch;
        g_frame_seconds *= unkac0;
        u8 first = 0;

        if (kind >= 3)
        {
            first = 1;
        }

        unkaac = 0;

        for (s32 step = 0; step < steps; step++)
        {
            if (step == steps - 1)
            {
                reference->func_slot0c(this);
                vu0_load_bounds(&D_0050CB90, &D_0050CBA0);
                skip = 0;

                for (;;)
                {
                    scratch = (u8*)(((batches & 1) ? 0xA00 : 0) + EE_SCRATCHPAD);

                    if (first)
                    {
                        reference->func_slot10(count, scratch + 0x20, interpolate);
                    }

                    if (stride > 1)
                    {
                        reference->func_slot14(count, scratch + 0x20, interpolate);
                    }

                    s32 written = reference->func_slot18(count, scratch + 0x20);

                    if (written == 0)
                    {
                        break;
                    }

                    if (level != 0)
                    {
                        unsigned __int128* to = (unsigned __int128*)(scratch + 0x20);
                        unsigned __int128* from = to;
                        s32 kept = 0;

                        for (s32 i = 0; i < written; i += stride)
                        {
                            if (--skip < 0)
                            {
                                skip = level;
                                kept += stride;

                                if (to != from)
                                {
                                    for (s32 j = 0; j < stride; j++)
                                    {
                                        to[0] = from[0];
                                        to[1] = from[1];
                                        to[2] = from[2];
                                        from += 3;
                                        to += 3;
                                    }
                                }
                                else
                                {
                                    to += stride * 3;
                                    from += stride * 3;
                                }
                            }
                            else
                            {
                                from += stride * 3;
                            }
                        }

                        if (kept == 0)
                        {
                            continue;
                        }

                        written = kept;
                    }

                    u32* header = (u32*)scratch;
                    header[4] = written;
                    header[6] = stride;
                    u32 quadwords = (u32)(written * 0x30 + 0x2F) >> 4;
                    *(unsigned __int128*)header = 0;
                    header[3] = VIF_UNPACK(VIF_UNPACK_V4_32, quadwords - 1, 0x8000);
                    header[5] = quadwords;
                    ee_sync();

                    if (batches > 0)
                    {
                        while ((*D_STAT & D_STAT_CIS8) == 0)
                        {
                        }
                    }

                    *D8_MADR = (u32)destination;
                    *D8_SADR = (u32)scratch;
                    *D8_QWC = quadwords;
                    *D_STAT = D_STAT_CIS8;
                    destination += quadwords * 16;
                    batches++;
                    *D8_CHCR = DMA_CHCR_START | DMA_CHCR_DIR_FROM_MEMORY;
                    unkaac += written;
                }
            }
            else
            {
                reference->func_slot0c(this);
                scratch = (u8*)EE_SCRATCHPAD;

                do
                {
                    if (first)
                    {
                        reference->func_slot10(count, scratch + 0x20, interpolate);
                    }

                    if (stride > 1)
                    {
                        reference->func_slot14(count, scratch + 0x20, interpolate);
                    }
                } while (reference->func_slot18(count, scratch + 0x20) != 0);
            }
        }

        g_frame_seconds = seconds;
        unkab0[buffer] = batches;

        if (reference->unk04 && unkaac)
        {
            LibVector4 padding;
            padding.x = unkaa4 + reference->func_slot48();
            vu0_begin_bounds_sphere(&padding);
            vu0_store_bounds(&box_min);
            vu0_store_bounds_sphere(&bounding_sphere);
            bounding_sphere.w += diagonal;

            if (bounding_sphere.w < unkaa8)
            {
                bounding_sphere.w = unkaa8;
            }
        }

        if (batches > 0)
        {
            while ((*D_STAT & D_STAT_CIS8) == 0)
            {
            }
        }

        reference->func_slot28();
        unkadd ^= 1;
        EnableDmac(D_001B6604->channel);
    }
}

/**
 * @brief Send the model's packet chain on VIF1.
 * @param channel DMA channel; unused.
 */
void LibObject1751A0::submit_dma(u32 channel)
{
    dma_pending = 1;
    *D1_QWC = 0;
    *D1_TADR = chain_address;
    *D_STAT = D_STAT_CIS1;
    *D1_CHCR = DMA_CHCR_START | DMA_CHCR_MODE_CHAIN | DMA_CHCR_DIR_FROM_MEMORY;
}

/**
 * @brief Finish the model's packet.
 * @param channel DMA channel; unused.
 */
void LibObject1751A0::complete_dma(u32 channel)
{
    lib_finish_packet(this);
}

/** @brief Queue the model's DMA submission. */
void LibObject1751A0::render()
{
    resident_dma_queue_push(g_vif1_dma_queue, this);
}

/**
 * @brief Refresh the draw packet from the model's state while its grid has cells to draw: transform, lighting,
 *        colour, TEST register, fog and blend flags and the texture, then build the cell packets.
 * @param matrix Camera the model is drawn with.
 * @param context Light list, or null for none.
 */
void LibObject1751A0::build_packet(const void* matrix, void* context)
{
    if (reference != 0 && reference->func_slotc0())
    {
        if (copied)
        {
            if (source->unkaac == 0)
            {
                return;
            }
        }
        else
        {
            if (unka90[0] == 0)
            {
                return;
            }

            if (unkaac == 0)
            {
                return;
            }
        }

        LibLightList* lights = static_cast<LibLightList*>(context);
        LibModelPacketHeader* packet = (LibModelPacketHeader*)((u32)&draw_packet | EE_UNCACHED_ACCELERATED);
        const unsigned __int128* from = reinterpret_cast<const unsigned __int128*>(get_transform_matrix());
        unsigned __int128* to = packet->transform;
        LibVector4 color;

        *to++ = *from++;
        *to++ = *from++;
        *to++ = *from++;
        *to++ = *from++;

        if (lights != 0)
        {
            vu0_multiply_xyzw_right_first(&color, &combined_color_factor, &lights->unk340);

            if (unkade || lights->has_local_lights)
            {
                FieldVec4B position;
                position.x = transform.m[0][3];
                position.y = transform.m[1][3];
                position.z = transform.m[2][3];
                position.w = 1.0f;

                if (unkade)
                {
                    LibVector4 ambient;

                    func_004E8510(lights, &color, &position, light_mask, 0);

                    const unsigned __int128* rows = reinterpret_cast<const unsigned __int128*>(&lights->unk90);
                    packet->light_matrix[0] = rows[0];
                    packet->light_matrix[1] = rows[1];
                    packet->light_matrix[2] = rows[2];
                    packet->light_matrix[3] = rows[3];
                    vu0_multiply_xyzw_vf1(&ambient, &lights->unk310, &color);
                    packet->ambient = *reinterpret_cast<unsigned __int128*>(&ambient);
                    ee_transpose_matrix_input_first(&packet->light_transposed, &lights->unk1d0);
                }

                if (lights->has_local_lights)
                {
                    func_004E7AA0(lights, &bounding_sphere, &color, &position, light_mask, 0);

                    s32 any = 0;

                    if (lights->unk37c)
                    {
                        packet->unkf4 = 1;
                        const unsigned __int128* rows = reinterpret_cast<const unsigned __int128*>(lights->unk210);
                        packet->unk150[0] = rows[0];
                        packet->unk150[1] = rows[1];
                        packet->unk150[2] = rows[2];
                        ee_transpose_matrix_input_first(&packet->unk180, &lights->unk240);
                        const unsigned __int128* vector = reinterpret_cast<const unsigned __int128*>(&lights->unk280);
                        *reinterpret_cast<FieldVec4B*>(&packet->unk1c0) = *reinterpret_cast<const FieldVec4B*>(vector);
                        any = 1;
                    }
                    else
                    {
                        packet->unkf4 = 0;
                    }

                    s32 count = lights->unk37d;

                    if (count)
                    {
                        packet->unkf8 = count;
                        packet->unk1d0[0] = lights->unk2b0[0];
                        packet->unk1d0[2] = lights->unk290[0];
                        packet->unk1d0[4] = lights->unk2d0[0];
                        packet->unk1d0[6] = lights->unk2f0[0];

                        if (count == 2)
                        {
                            packet->unk1d0[1] = lights->unk2b0[1];
                            packet->unk1d0[3] = lights->unk290[1];
                            packet->unk1d0[5] = lights->unk2d0[1];
                            packet->unk1d0[7] = lights->unk2f0[1];
                        }

                        any = 1;
                    }
                    else
                    {
                        packet->unkf8 = 0;
                    }

                    if (any)
                    {
                        packet->light_mode = 2;
                    }
                    else
                    {
                        packet->light_mode = 1;
                    }
                    }
                    else
                    {
                        packet->light_mode = 1;
                    }
            }
            else
            {
                packet->light_mode = 0;
            }
        }
        else
        {
            packet->light_mode = 0;
        }

        if (D_001B6550 && !unk59d_1 && !(color.w <= 0.993f))
        {
            color.w = 0.993f;
        }

        *reinterpret_cast<FieldVec4B*>(&packet->color) = *reinterpret_cast<FieldVec4B*>(&color);

        if (unk59d_0)
        {
            unk59d_0 = 0;
            packet->unk120 = unk59d_1;
            packet->test = lib_model_test_register(this, static_cast<const LibCamera*>(matrix));

            if (kind == 3 || kind == 5 || kind == 6)
            {
                packet->unk250 = 0x110;
                packet->unk254 = 0x1F8;
            }
            else
            {
                packet->unk250 = 0x1A0;
                packet->unk254 = 0x240;
            }
        }

        packet->unk10c = (u8)(fog_enabled ? (unk67 ? true : false) : false);

        if (color.x == 1.0f && color.y == 1.0f && color.z == 1.0f && color.w == 1.0f)
        {
            packet->white = 1;
        }
        else
        {
            packet->white = 0;
        }

        if (image)
        {
            bind_texture();

            if (image->flags[0] || image->flags[1] || image->flags[2] || image->flags[3])
            {
                packet->unk104 = 1;
            }
            else
            {
                packet->unk104 = 0;
            }
        }
        else
        {
            if (kind == 5)
            {
                func_004683E0();

                const LibVector4* scale = D_00508210;
                const LibVector4* offset = D_00508220;
                LibVector4 value;
                *(unsigned __int128*)&value = *(const unsigned __int128*)scale;
                value.x *= unka70[0];
                value.y *= unka70[1];
                packet->unk270 = *(unsigned __int128*)&value;
                *(unsigned __int128*)&value = *(const unsigned __int128*)offset;
                value.x += unka70[2];
                value.y += unka70[3];
                packet->unk280 = *(unsigned __int128*)&value;
            }

            packet->unk104 = (u8)(blend_mode ? true : false);
        }

        build_dma_chain();
        ee_sync();
        unk63 = 1;
    }
}

/**
 * @brief Give the centre and half extent of the image's bounding box.
 * @param output Receives the box (LibCullBox).
 * @return Nonzero when the shared object is ready and the box was written.
 */
s32 LibObject1751A0::get_box_cull_center(void* output)
{
    LibVector4 extent;

    if (!reference->unk04)
    {
        return 0;
    }

    LibCullBox* box = static_cast<LibCullBox*>(output);
    extent.x = 0.5f * (box_max.x - box_min.x);
    extent.y = 0.5f * (box_max.y - box_min.y);
    extent.z = 0.5f * (box_max.z - box_min.z);
    extent.w = 1.0f;
    copy_vector(&box->half_extents, &extent);
    extent.x += box_min.x;
    extent.y += box_min.y;
    extent.z += box_min.z;
    copy_vector(&box->center, &extent);
    return 1;
}

/**
 * @brief Transform the bounding sphere's centre into world space; the radius stays.
 * @return Bounding sphere in world space.
 */
const LibVector4* LibObject1751A0::get_bounding_sphere()
{
    LibVector4 center;
    copy_vector(&center, &bounding_sphere);
    center.w = 1.0f;
    vu0_dot_matrix_rows(&transform, &center, &world_bounding_sphere);
    world_bounding_sphere.w = bounding_sphere.w;
    return &world_bounding_sphere;
}

/** @brief Pick the draw bucket from the blend and image state. */
void LibObject1751A0::set_default_draw_bucket()
{
    draw_bucket = blend_mode ? 2 : 0;

    if (draw_flags & 0x1000)
    {
        draw_bucket = 7;
    }
    else if (kind == 5)
    {
        draw_bucket = 8;
    }
    else if (unkae2)
    {
        switch (unkae0)
        {
        case 0:
            draw_bucket = 1;
            break;
        case 1:
            draw_bucket = 5;
            break;
        case 2:
            draw_bucket = 2;
            break;
        case 3:
            draw_bucket = 3;
            break;
        }
    }
}

/** @brief Clear the image and reset the texture state. */
void LibObject1751A0::clear_image()
{
    record.data = 0;
    image = 0;
    record.storage_kind = 0;
    record.resolved_data = 0;
    reset_texture_uploads();
    memset_guess(&setup, 0, sizeof(setup));
    setup.unpack = VIF_UNPACK(VIF_UNPACK_V4_32, 9, 0x2E0);
    setup.unk10 = 1;
    setup.unk14 = 1;
    setup.unk18 = 1;
    setup.texture_tag = 2 | GIF_TAG_NREG(1);
    setup.texture_registers = 0;
    setup.texture_register_fields.register0 = GIF_REGISTER_AD;
    setup.texture_address = GS_REGISTER_TEX0_1;
    setup.texture_2_address = GS_REGISTER_TEX0_1;
    setup.alpha_tag = 1 | GIF_TAG_NREG(1);
    setup.alpha_registers = 0;
    setup.alpha_register_fields.register0 = GIF_REGISTER_AD;
    setup.alpha_address = GS_REGISTER_ALPHA_1;
    FlushCache(0);

    if (reference)
    {
        reference->func_slot54(1);
    }

    record.next_offset = 0;
}

/** @brief Destroy the list receiver and its sentinel. */
inline LibListReceiver::~LibListReceiver()
{
}

extern "C" LibImageRegistry* g_image_registry;

/**
 * @brief Point the model at one image of a resource's FISP chunk.
 * @param resource First chunk of the resource.
 * @param index Image index in the FISP chunk; past the count, nothing changes.
 */
void LibObject1751A0::set_image(LibResourceChunkHeader* resource, u32 index)
{
    record.data = reinterpret_cast<u8*>(resource + 1);
    LibResourceChunkHeader* chunk = resource;

    do
    {
        if (chunk->magic == LIB_IMAGE_SET_CHUNK_MAGIC)
        {
            goto found;
        }

        chunk = lib_next_chunk(chunk);
    } while (chunk != 0);

    return;

found:
    LibImageSet* set = reinterpret_cast<LibImageSet*>(chunk + 1);

    if (set->count < index)
    {
        return;
    }

    u32* offsets = set->offsets;
    image = reinterpret_cast<LibImageEntry*>(reinterpret_cast<u8*>(set) + offsets[index]);
    record.storage_kind = 0;
    record.resolved_data = 0;
    setup = image->setup;

    reset_texture_uploads();

    FlushCache(0);

    if (reference)
    {
        reference->func_slot50(image, image->pixels);
    }

    record.next_offset = 0;
    float width = static_cast<u32>(image->width);
    float height = static_cast<u32>(image->height);
    height *= height;
    width *= width;
    width += height;
    diagonal = ee_sqrt(width);
    registered = 1;
    func_004D02E0(g_image_registry, this);
}

/** @brief Size and allocate the packet buffers for the grid, and point the DMA chains at them. */
void LibObject1751A0::allocate_packets()
{
    if (reference != 0 && reference->func_slotc0())
    {
        s32 unit = reference->func_slot38();
        s32 batch = 0x30 / unit;

        switch (kind)
        {
        case 2:
        case 4:
            batch /= 2;
            break;
        case 3:
        case 5:
        case 6:
            batch = 0x12 / unit;
            break;
        }

        batch *= unit;
        delete packet;
        packet = 0;
        delete unka84[0];
        unka84[0] = 0;
        delete unka90[0];
        unka90[0] = 0;
        delete unka8c;
        unka8c = 0;
        s32 batches = (batch + unit * reference->func_slot34() - 1) / batch;
        s32 size = batches * 4 + 0x18;
        unka84[0] = new (0) u8[size * 32];
        unka84[1] = unka84[0] + size * 16;
        unka8c = new (0) u8[0x400];
        s32 qwords = (batches * 0x20u + batch * (batches * 0x30u)) / 16 + 0x12;

        if (!copied)
        {
            packet = new (0) LibImagePacket;
            unka90[0] = new (0) u8[qwords * 32];
            unka90[1] = unka90[0] + qwords * 16;
        }

        if (unka84[0] == 0 || (!copied && unka90[0] == 0) || unka8c == 0 || (!copied && packet == 0))
        {
            delete packet;
            delete unka84[0];
            delete unka90[0];
            delete unka8c;
            packet = 0;
            unka84[0] = 0;
            unka90[0] = 0;
            unka8c = 0;
            return;
        }

        if (packet)
        {
            memset_guess(packet, 0, sizeof(LibImagePacket));
        }

        chains[0].tags[0][0] = DMA_TAG(0, DMA_TAG_ID_CALL, unka8c + 0x40);
        chains[1].tags[0][0] = DMA_TAG(0, DMA_TAG_ID_CALL, unka8c + 0x40);
        chains[0].tags[1][0] = DMA_TAG(0, DMA_TAG_ID_CALL, unka84[0] + 0x40);
        chains[1].tags[1][0] = DMA_TAG(0, DMA_TAG_ID_CALL, unka84[1] + 0x40);
        chains[0].tags[2][0] = DMA_TAG_ID_END;
        chains[1].tags[2][0] = DMA_TAG_ID_END;
        FlushCache(0);
        unkadd = 0;
        next_cell = 0;
    }
}

/**
 * @brief Release the counted reference the object holds and clear it.
 * @param object Object holding the reference.
 */
void func_0046B3F0(LibObject1751A0* object)
{
    object->release_reference();
}

/**
 * @brief Hold a reference to a shared object and add to its reference count.
 * @param holder Object that keeps the reference.
 * @param reference Shared object to hold.
 */
void func_0046B480(LibObject1751A0* holder, LibGridBase* reference)
{
    holder->hold_reference(reference);
}

/** Registry of the image resources in use. */

/** @brief Let go of the shared object, unregister the image and free the buffers. */
LibObject1751A0::~LibObject1751A0()
{
    release_reference();

    if (registered)
    {
        func_004D0260(g_image_registry, this);
    }

    delete packet;
    delete unka84[0];
    delete unka90[0];
    delete unka8c;
}

/** @brief Start without an image, with an open bounding box and two texture upload records. */
LibObject1751A0::LibObject1751A0()
{
    set_type_id(0x400);
    clear_vector(&bounding_sphere);
    bounding_sphere.w = 1.0f;
    bounding_sphere.w = 10000.0f;
    set_vector(&box_min, -10000.0f, -10000.0f, -10000.0f, 0.0f);
    set_vector(&box_max, 10000.0f, 10000.0f, 10000.0f, 0.0f);
    diagonal = 1.0f;
    unkaa4 = 10.0f;
    unka98[0] = -1;
    unka98[1] = -1;
    unkae6 = 0;
    holds_reference = 0;
    reference = 0;
    unka84[0] = 0;
    unka84[1] = 0;
    unka90[0] = 0;
    unka90[1] = 0;
    packet = 0;
    unka8c = 0;
    unkade = 0;
    unkada[0] = 1;
    unkada[1] = 1;
    next_cell = 0;
    unkadf = 0;
    unkabc = 0.0f;
    unkac0 = 1.0f;
    unkae0 = 0;
    image = 0;
    unkae4 = 0;
    registered = 0;
    unkacc = 0;
    user_count = 0;
    phase = 0;
    phase_period = 0;
    unkaa8 = 10.0f;

    s32 i = 0;
    LibVector4* row = draw_packet.unk20.rows;

    do
    {
        set_vector(&row[i], 1e-10f, 1e-10f, 1e-10f, 1e-10f);
    } while (++i < 4);

    unkae3 = 0;
    unkac8 = 0;
    unkaac = 0;
    copied = 0;
    source = 0;
    FlushCache(0);
}

/** @brief Set the vector to (0, 0, 0, 1). */
inline void LibClass173490Entry::set_identity()
{
    *(unsigned __int128*)this = 0;
    w = 1.0f;
}

/**
 * @brief Set the light's transform type ID.
 * @param type Type ID.
 */
inline void LibLight::set_light_type(u32 type)
{
    type_id = type;
}

/**
 * @brief Set all four components to one value.
 * @param value Value for every component.
 */
inline LibClass173490Entry::LibClass173490Entry(float value)
{
    x = value;
    y = value;
    z = value;
    w = value;
}
