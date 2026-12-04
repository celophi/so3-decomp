#include "overlays/lib/texture_scroll_channel.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_00137290.h"
#include "main/heap.h"
#include "main/dma_queue.h"
#include "overlays/lib/semaphore.h"
#include "sdk/main/libdma_0012B2C8.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "sdk/main/libkernl_00121940.h"
#include "main/stream_thread.h"
#include "overlays/lib/image_capture.h"
#include "overlays/lib/palette_blend_channel.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/color_fade.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/scene_objects.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/matrix_vu0.h"
#include "vu0.h"
#include "overlays/lib/cull_vu0.h"
#include "overlays/lib/quaternion_vu0.h"
#include "overlays/lib/direction_vu0.h"
#include "overlays/lib/quaternion_inlines.h"
#include "ee.h"
#include "overlays/lib/scratchpad_texture_cache.h"
#include "clamp.h"
#include "main/resident_data.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "include_asm.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/render_channel.h"
#include "overlays/lib/model.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/palette_blend_vu0.h"
#include "overlays/lib/display_manager_inlines.h"

#define TEXTURE_TRANSFER_GIF_TAG 0x1000000000008004ULL
#define LIB_TEXTURE_TAG_MLPS 0x4D6C5073
#define LIB_TEXTURE_PRIORITY_MAX 10
#define LIB_TEXTURE_PRIORITY_MIN -10
#define LIB_TEXTURE_PRIORITY_KEEP -5
#define LIB_SCREEN_TEXT_FONT_SLOT 31
#define LIB_SCREEN_TEXT_FONT_KEY 11
#define LIB_SCREEN_TEXT_FONT_TAG 2
#define LIB_SCREEN_TEXT_FONT_PRIORITY 0x34BC0
#define LIB_SCREEN_TEXT_CELL_SIZE 16.01f
#define LIB_SCREEN_TEXT_FONT_TEX0 0x620000000ULL
#define LIB_SCREEN_TEXT_PRIM 0x356

/** Packet that sets up the GS for drawing screen text: TEX0_2, ALPHA_2, PRIM and RGBAQ in A+D form. */
struct LibScreenTextPacket
{
    GsGifTag tag;
    u64 tex0;
    u64 tex0_address;
    u64 alpha;
    u64 alpha_address;
    u64 prim;
    u64 prim_address;
    u32 rgba;
    float q;
    u64 rgbaq_address;
};

#define LIB_FRAME_PACKET_REGISTER_COUNT 11

/** Packet that resets the context-2 drawing state Lib relies on. */
struct LibFramePacket
{
    GsGifTag tag;
    GsRegisterValue registers[LIB_FRAME_PACKET_REGISTER_COUNT];
};

/** Lib's frame packet, 64 quadwords. TODO: init builds a LibPacketBuffer here, but I can only match this as a plain packet. */
extern "C" ResidentPacket D_0050CD60;

enum
{
    IMAGE_SEQUENCE_MAGIC = 0x41534946,
    IMAGE_SEQUENCE_LOOP = 0,
    IMAGE_SEQUENCE_PING_PONG = 1,
    IMAGE_SEQUENCE_CLAMP = 2
};

enum
{
    TEXTURE_TRANSFER_VIF_UNPACK = 0x6C060060,
    TEXTURE_TRANSFER_VIF_FLUSH = 0x11000000,
    TEXTURE_TRANSFER_QUADWORDS = 8,
    DMA_TAG_REFERENCE = 0x30000000,
    GS_TRANSFER_LOCAL_TO_LOCAL = 2
};

/** Offset and duration for one image in a FISA sequence. */
struct LibImageSequenceEntry
{
    u32 data_offset;
    u32 duration;
};

/** Fixed prefix followed by entry_count image-sequence entries. */
struct LibImageSequenceHeader
{
    u16 entry_count;
    u16 playback_mode;
    u32 duration;
};

extern "C" LibRenderDataRecord* func_00448910(u32 first_key, u32 second_key);
void lib_normalize_vector3(float* value);

// TODO: The renderer's destructor inlines this member's destructor, so it's inline here; its out-of-line copy still
// comes from the vtable.
/** @brief Destroy the list. */
inline LibClass178B30::~LibClass178B30()
{
}

// TODO: The target unrolls the recursion eight calls deep and calls the node count getter's out-of-line copy (kept
// in text_0046AE20) at the last level, so the getter is inline in this unit and auto inlining runs at depth eight.
#pragma push
#pragma auto_inline on
#pragma inline_depth(8)

/**
 * @brief Return how many nodes the list holds.
 * @return Node count.
 */
inline u32 LibListReceiver::get_node_count() const
{
    return node_count;
}
#pragma pop

/** @brief Destroy the list receiver and its sentinel. */
inline LibListReceiver::~LibListReceiver()
{
}

/**
 * @brief Set the default colours and cell size for the display's scale, put the cursor at a screen position and
 *        start the text packet with the font's drawing state.
 * @param x Left margin in screen pixels.
 * @param y Top line in screen pixels.
 */
void LibScreenText::begin(u16 x, u16 y)
{
    float scale_x;
    float scale_y;
    LibCameraContext* display;
    s32 top;
    s32 margin;
    LibScreenTextPacket* setup;
    u32 rgba;
    u64 tex0;

    if (packet == 0)
    {
        return;
    }

    color = 0x80FFFFFF;
    shadow_color = 0x80101010;
    g_display->get_area_scale(&scale_x, &scale_y);
    cell_width = (u8)(s32)(LIB_SCREEN_TEXT_CELL_SIZE * scale_x);
    cell_height = (u8)(s32)(0.5f * (LIB_SCREEN_TEXT_CELL_SIZE * scale_y));
    display = g_display;
    top = GS_COORDINATE_CENTRE - display->display_area.height / 2;
    margin = GS_COORDINATE_CENTRE - display->display_area.width / 2;
    left = cursor_x = (x + margin) << 4;
    cursor_y = (y + top) << 4;
    resident_packet_rewind(packet);
    setup = (LibScreenTextPacket*)resident_packet_reserve(packet, 0);

    if (setup == 0)
    {
        return;
    }

    setup->tag.tag = GIF_TAG_NREG(1) | 4;
    setup->tag.registers = 0;
    setup->tag.fields.register0 = GIF_REGISTER_AD;
    tex0 = (u64)g_vram_allocator->unk04[LIB_SCREEN_TEXT_FONT_SLOT] | LIB_SCREEN_TEXT_FONT_TEX0;
    setup->tex0 = tex0 | func_004DC800(g_vram_allocator, LIB_SCREEN_TEXT_FONT_SLOT, 0, 1);
    setup->tex0_address = GS_REGISTER_TEX0_2;
    setup->alpha = GS_ALPHA_NORMAL;
    setup->alpha_address = GS_REGISTER_ALPHA_2;
    setup->prim = LIB_SCREEN_TEXT_PRIM;
    setup->prim_address = GS_REGISTER_PRIM;
    rgba = color;
    setup->rgba = (rgba & 0xFF) | ((rgba >> 8) & 0xFF) << 8 | ((rgba >> 16) & 0xFF) << 16 | (rgba & 0xFF000000);
    setup->q = 1.0f;
    setup->rgbaq_address = GS_REGISTER_RGBAQ;
    resident_packet_align_cursor(packet, (u8*)(setup + 1));
}

/**
 * @brief Load and decode the font unless one is attached, upload it to its VRAM slot and restart the text at the
 *        top-left corner.
 */
void LibScreenText::load_font()
{
    u8* data;

    if (font_image == 0)
    {
        data = new (0) u8[resident_get_resource_size(g_resource_archive, LIB_SCREEN_TEXT_FONT_KEY)];
        resident_queue_resource_request(g_resource_queue, LIB_SCREEN_TEXT_FONT_KEY, data, LIB_SCREEN_TEXT_FONT_TAG, LIB_SCREEN_TEXT_FONT_PRIORITY, 0, 0, 0, 1);

        while (resident_find_resource_request(g_resource_queue, LIB_SCREEN_TEXT_FONT_KEY, (u32)data, LIB_SCREEN_TEXT_FONT_TAG, 0xFFFFFFFF, 0))
        {
        }

        font_image = resident_allocate_decode_buffer(g_resident_resource_decoder, (ResidentResourceHeader*)data, 0, 0);
        resident_decode_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)data, font_image, 0);
        operator delete(data);
        FlushCache(0);
        shared_font = 0;
    }

    func_004D8D20(font_image, LIB_SCREEN_TEXT_FONT_SLOT);
    begin(0, 0);
}

/** @brief Blend each selected palette entry between its start and end color by the blend weight, on VU0. */
void LibPaletteBlendChannel::update()
{
    if (target != 0)
    {
        LibImageHeader* image = target;
        float weights[4] __attribute__((aligned(16)));
        LibImagePalette* palette = reinterpret_cast<LibImagePalette*>(reinterpret_cast<u8*>(image) + image->palette_offset);
        weights[0] = blend;
        u32* colors = reinterpret_cast<u32*>(reinterpret_cast<u32>(palette->colors) | EE_UNCACHED_ACCELERATED);
        weights[1] = 1.0f - blend;
        vu0_load_vf3(weights);

        for (s32 i = 0; i < entry_count; i++)
        {
            u32* slot = &colors[palette_indices[i]];
            const LibVector4* start = &start_colors[i];
            const LibVector4* end = &end_colors[i];
            *slot = vu0_blend_color(start, end);
        }
    }
}

/**
 * @brief Bind the selected image from the source resource.
 *
 * A nonempty record list with no matching selector reports success and keeps
 * the previous target. Failed lookups also leave that target unchanged.
 * @param model Model the channel belongs to; unused.
 * @return False for a missing resource, empty record list or unsupported matching storage kind; true otherwise.
 */
bool LibPaletteBlendChannel::load_resource(LibModel* model)
{
    if (resource == 0)
    {
        return false;
    }

    u8* payload = lib_resource_payload(resource);
    u32 first = reinterpret_cast<LibResourcePayloadHeader*>(payload)->data_offset;

    if (first)
    {
        for (LibRenderDataRecord* record = reinterpret_cast<LibRenderDataRecord*>(payload + first); ; )
        {
            s16 kind = record->storage_kind;

            if (record->index == unk38)
            {
                if (kind == RENDER_DATA_INLINE || kind == RENDER_DATA_RESOLVED)
                {
                    if (record->data)
                    {
                        target = static_cast<LibImageHeader*>(record->data);
                    }
                    else
                    {
                        target = reinterpret_cast<LibImageHeader*>(reinterpret_cast<u8*>(record) + sizeof(LibRenderDataRecord) + sizeof(LibResourceChunkHeader));
                    }

                    break;
                }
                else
                {
                    return false;
                }
            }

            if (record->next_offset == 0)
            {
                break;
            }

            record = reinterpret_cast<LibRenderDataRecord*>(payload + record->next_offset);
        }
    }
    else
    {
        return false;
    }

    return true;
}

/** @brief Flush the data cache and initialize an empty palette blend. */
LibPaletteBlendChannel::LibPaletteBlendChannel()
{
    FlushCache(0);
    start_colors = 0;
    end_colors = 0;
    palette_indices = 0;
    entry_count = 0;
    blend = 0;
    target = 0;
    unk40 = 2;
}

/**
 * @brief Select the image for the stored frame position.
 *
 * The sequence duration must be nonzero and covered by its frame durations.
 */
void LibImageSequenceChannel::update()
{
    s32 remaining;
    s32 cycle;
    s32 index;
    const LibImageSequenceEntry* frame_info;
    u32 duration;
    LibRenderDataRecord* record;
    const LibImageSequenceHeader* header;

    record = target;

    if (record)
    {
        header = sequence;
        duration = header->duration;
        remaining = frame % duration;
        cycle = frame / duration;

        if (frame < 0)
        {
            cycle--;
        }

        if (cycle != 0)
        {
            switch (header->playback_mode)
            {
                case IMAGE_SEQUENCE_PING_PONG:
                    if (cycle & 1)
                    {
                        remaining = duration - remaining - 1;
                    }

                    break;
                case IMAGE_SEQUENCE_CLAMP:
                    if (cycle > 0)
                    {
                        remaining = duration - 1;
                    }

                    if (cycle < 0)
                    {
                        remaining = 0;
                    }

                    break;
            }
        }

        index = 0;
        frame_info = reinterpret_cast<const LibImageSequenceEntry*>(header + 1);

        for (; index < header->entry_count; index++)
        {
            remaining -= frame_info[index].duration;

            if (remaining < 0)
            {
                break;
            }
        }

        record->data = entries[index];
    }
}

/**
 * @brief Bind a resource record and build its image-pointer table.
 *
 * Offsets are relative to the first image chunk in the chain.
 * Rebinding does not release an older entry table.
 * @param record Resource record containing inline or resolved image chunks.
 * @param use_inline True to select inline chunks even when a data pointer is set.
 * @return True when a sequence is found and its pointer table is allocated.
 */
bool LibImageSequenceChannel::bind_record(LibRenderDataRecord* record, bool use_inline)
{
    target = record;

    if (target)
    {
        LibResourceChunkHeader* chunk;
        u8* base;

        if (target->data == 0 || use_inline)
        {
            chunk = reinterpret_cast<LibResourceChunkHeader*>(target + 1);
            base = reinterpret_cast<u8*>(chunk);
        }
        else
        {
            chunk = reinterpret_cast<LibResourceChunkHeader*>(static_cast<u8*>(target->data) - sizeof(LibResourceChunkHeader));
            base = reinterpret_cast<u8*>(chunk);
        }

        for (;;)
        {
            if (chunk->magic == IMAGE_SEQUENCE_MAGIC)
            {
                break;
            }

            chunk = lib_next_chunk(chunk);

            if (chunk == 0)
            {
                return false;
            }
        }

        sequence = reinterpret_cast<LibImageSequenceHeader*>(chunk + 1);
        entries = new(0) void*[sequence->entry_count];

        if (entries == 0)
        {
            return false;
        }

        const LibImageSequenceEntry* entry = reinterpret_cast<const LibImageSequenceEntry*>(sequence + 1);

        for (s32 index = 0; index < sequence->entry_count; index++, entry++)
        {
            entries[index] = base + entry->data_offset;
        }
    }
    else
    {
        return false;
    }

    return true;
}

/**
 * @brief Bind the selected record from the source resource.
 * @return True when no record is bound or binding succeeds; false for a missing resource or failed binding.
 */
bool LibImageSequenceChannel::load_resource()
{
    if (resource == 0)
    {
        return false;
    }

    u8* payload = lib_resource_payload(resource);
    target = 0;
    u32 first = reinterpret_cast<LibResourcePayloadHeader*>(payload)->data_offset;

    if (first)
    {
        for (LibRenderDataRecord* record = reinterpret_cast<LibRenderDataRecord*>(payload + first); ;)
        {
            s16 kind = record->storage_kind;

            if (record->index == unk38)
            {
                if (kind == RENDER_DATA_OFFSET)
                {
                    record->data = reinterpret_cast<u8*>(record) + record->data_offset;
                    record->resolved_data = record->data;
                    record->storage_kind = RENDER_DATA_RESOLVED;
                    return bind_record(record, false);
                }

                if (kind == RENDER_DATA_RESOLVED)
                {
                    record->data = record->resolved_data;
                    return bind_record(record, false);
                }

                if (kind == RENDER_DATA_INLINE)
                {
                    return bind_record(record, true);
                }

                if (kind == RENDER_DATA_SHARED)
                {
                    LibRenderDataRecord* shared = func_00448910(record->key08, record->key0c);

                    if (shared)
                    {
                        return bind_record(shared, true);
                    }
                }
            }

            if (record->next_offset == 0)
            {
                break;
            }

            record = reinterpret_cast<LibRenderDataRecord*>(payload + record->next_offset);
        }
    }

    return true;
}

/** @brief Release the image-pointer table and destroy the channel base. */
LibImageSequenceChannel::~LibImageSequenceChannel()
{
    delete[] entries;
}

/** @brief Initialize an empty image-sequence channel. */
LibImageSequenceChannel::LibImageSequenceChannel()
{
    resource = 0;
    entries = 0;
    sequence = 0;
    frame = 0;
    unk40 = 1;
    target = 0;
}

/**
 * @brief Append DMA references for the active texture transfers.
 * @param packet Packet cursor with room for up to four DMA tags.
 * @return Packet cursor after the appended tags.
 */
void* LibTextureScrollChannel::append_packets(void* packet)
{
    DmaSourceTag* cursor = static_cast<DmaSourceTag*>(packet);

    for (s32 i = 0; i < TRANSFER_COUNT; i++)
    {
        if (transfer_enabled[i])
        {
            cursor->control = (static_cast<u64>(reinterpret_cast<u32>(&transfers[i])) << 32) | (DMA_TAG_REFERENCE | TEXTURE_TRANSFER_QUADWORDS);
            cursor++;
        }
    }

    return cursor;
}

/**
 * @brief Work out the scroll offsets (in mode 2 from the reflection of the camera direction off the owner's up axis)
 * and fill the texture transfers that copy the scrolled source into the destination, split at the wrap point.
 * @param owner Transform that owns the channel.
 * @param program_address VU program address for the transfers' MSCALF.
 */
void LibTextureScrollChannel::prepare_packets(LibTransform* owner, u32 program_address)
{
    if (mode == 2)
    {
        LibVector4 normal;
        LibVector4 view;
        LibVector4 reflection;
        const LibMatrix44Value* matrix = owner->get_transform_matrix();
        normal.x = matrix->m[0][1];
        normal.y = -matrix->m[1][1];
        normal.z = matrix->m[2][1];
        lib_normalize_vector3(&normal.x);

        LibTransform* camera = static_cast<LibTransform*>(g_display_manager->current_display);

        if (camera != 0)
        {
            view.x = camera->transform.m[0][3];
            view.y = camera->transform.m[1][3];
            view.z = camera->transform.m[2][3];
            view.w = 1.0f;
        }

        view.x -= matrix->m[0][3];
        view.y -= matrix->m[1][3];
        view.z -= matrix->m[2][3];
        lib_normalize_vector3(&view.x);
        float scale_dot = 2.0f * (normal.x * view.x + normal.y * view.y + normal.z * view.z);
        reflection.x = scale_dot * normal.x - view.x;
        reflection.y = scale_dot * normal.y - view.y;
        reflection.z = scale_dot * normal.z - view.z;
        float u = 0.5f - 0.1591554433f * func_00142148(ee_abs(reflection.z), reflection.x);
        float v = 0.5f - 0.1591554433f * func_00142148(reflection.y, reflection.z);
        x_offset = scale * (u * (s32)(unk14 - unk0c));
        y_offset = scale * (v * (s32)(unk18 - unk10));
    }

    // TODO: The const view is the only way I found to stop the x wrap reusing the left load.
    const LibRenderChannel* rect = this;
    s64 left = (s32)rect->unk0c;
    s64 top = (s32)rect->unk10;

    if (x_offset < 0)
    {
        s32 range = unk14 - unk0c;
        s32 count = -x_offset / range + 1;
        x_offset += count * range;
    }

    if (y_offset < 0)
    {
        s32 range = unk18 - unk10;
        s32 count = -y_offset / range + 1;
        y_offset += count * range;
    }

    s64 x = x_offset % (s32)unk14;
    s64 y = y_offset % (s32)unk18;
    s64 destination_x = (s32)unk1c;
    s64 destination_y = (s32)unk20;
    LibTextureTransferPacket* packets = reinterpret_cast<LibTextureTransferPacket*>(reinterpret_cast<u32>(transfers) | EE_UNCACHED_ACCELERATED);

    if (mode == 1)
    {
        s64 width = (s32)unk14;
        s64 height = (s32)unk18;
        transfer_enabled[0] = 1;
        packets[0].position = (left + x) | (top + y) << 16 | (u64)destination_x << 32 | (u64)destination_y << 48;
        packets[0].region_size = width | height << 32;

        for (s32 i = 1; i < TRANSFER_COUNT; i++)
        {
            transfer_enabled[i] = 0;
        }
    }
    else
    {
        s64 source_x = left + x;
        s64 source_y = top + y;
        s64 width = (s32)unk14 - x;
        s64 height = (s32)unk18 - y;
        // TODO: The flags only match as ternaries; !(w == 0 || h == 0) and the other spellings compile differently.
        transfer_enabled[0] = (width == 0 || height == 0) ? false : true;
        packets[0].position = source_x | source_y << 16 | (u64)destination_x << 32 | (u64)destination_y << 48;
        packets[0].region_size = width | height << 32;
        transfer_enabled[1] = (x == 0 || y == 0) ? false : true;
        packets[1].position = left | top << 16 | (u64)(destination_x + width) << 32 | (u64)(destination_y + height) << 48;
        packets[1].region_size = x | y << 32;
        transfer_enabled[2] = (width == 0 || y == 0) ? false : true;
        packets[2].position = source_x | top << 16 | (u64)destination_x << 32 | (u64)(destination_y + height) << 48;
        packets[2].region_size = width | y << 32;
        transfer_enabled[3] = (x == 0 || height == 0) ? false : true;
        packets[3].position = left | source_y << 16 | (u64)(destination_x + width) << 32 | (u64)destination_y << 48;
        packets[3].region_size = x | height << 32;
    }

    for (s32 i = 0; i < TRANSFER_COUNT; i++)
    {
        if (transfer_enabled[i])
        {
            u64 source_base = source_tex0 & 0x3FFF;
            u64 source_width = (source_tex0 >> 14) & 0x3F;
            u64 source_format = (source_tex0 >> 20) & 0x3F;
            u64 destination_base = destination_tex0 & 0x3FFF;
            u64 destination_width = (destination_tex0 >> 14) & 0x3F;
            u64 destination_format = (destination_tex0 >> 20) & 0x3F;
            packets[i].buffer = source_base | source_width << 16 | source_format << 24 | destination_base << 32 |
                destination_width << 48 | destination_format << 56;
            packets[i].vif_call = program_address | 0x15000000;
        }
    }
}

/** @brief Initialize four inactive texture-transfer templates. */
LibTextureScrollChannel::LibTextureScrollChannel()
{
    y_offset = 0;
    x_offset = 0;
    FlushCache(0);
    unk40 = 0;
    LibTextureTransferPacket* packet = reinterpret_cast<LibTextureTransferPacket*>(reinterpret_cast<u32>(transfers) | 0x30000000);

    for (s32 i = 0; i < TRANSFER_COUNT; i++, packet++)
    {
        memset_guess(packet, 0, sizeof(LibTextureTransferPacket));
        packet->vif_unpack[0] = 0;
        packet->vif_unpack[1] = 0;
        packet->vif_unpack[2] = 0;
        packet->vif_unpack[3] = TEXTURE_TRANSFER_VIF_UNPACK;
        packet->gif_tag = TEXTURE_TRANSFER_GIF_TAG;
        packet->gif_registers = GIF_REGISTER_AD;
        packet->buffer_register = GS_REGISTER_BITBLTBUF;
        packet->position_register = GS_REGISTER_TRXPOS;
        packet->size_register = GS_REGISTER_TRXREG;
        packet->direction = GS_TRANSFER_LOCAL_TO_LOCAL;
        packet->direction_register = GS_REGISTER_TRXDIR;
        packet->texture_flush_register = GS_REGISTER_TEXFLUSH;
        packet->unk74 = 0;
        packet->unk78 = 0;
        packet->vif_flush = TEXTURE_TRANSFER_VIF_FLUSH;
        transfer_enabled[i] = 0;
    }
}

/**
 * @brief Report the stored sequence's image count.
 * @return Image count, or zero when no sequence header is stored.
 */
s32 LibImageSequenceChannel::get_entry_count()
{
    if (sequence)
    {
        return sequence->entry_count;
    }

    return 0;
}

/**
 * @brief Read an indexed image pointer.
 * @param index Caller-validated image index.
 * @return Image pointer at index.
 */
void* LibImageSequenceChannel::get_entry(s32 index)
{
    return entries[index];
}

/** @brief Destroy the channel and its intrusive-link base. */
LibTextureScrollChannel::~LibTextureScrollChannel()
{
}

/**
 * @brief Compare two strings for equality up to a signed character limit.
 * @param first First string.
 * @param second Second string.
 * @param count Maximum characters to compare; nonpositive limits compare none.
 * @return Zero when the compared characters match, otherwise one.
 */
extern "C" s32 lib_compare_bounded_strings(const char* first, const char* second, s32 count)
{
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (first[index] != second[index])
        {
            return 1;
        }

        if (first[index] == 0)
        {
            return 0;
        }
    }

    return 0;
}

#define LIB_VRAM_CLEAR_SIZE 256

/** @brief Fill all of VRAM with zeros, one 256x256 32-bit upload at a time. */
void lib_clear_vram(void)
{
    GsLoadImage image;
    u8* zeros;
    s32 pass;

    resident_sync_gs_path(resident_system_get_input(resident_get_system()), 0, 0);
    zeros = new (0) u8[LIB_VRAM_CLEAR_SIZE * LIB_VRAM_CLEAR_SIZE * sizeof(u32)];

    if (zeros == 0)
    {
        return;
    }

    memset_guess(zeros, 0, LIB_VRAM_CLEAR_SIZE * LIB_VRAM_CLEAR_SIZE * sizeof(u32));

    for (pass = 0; pass < GS_VRAM_WORDS / (LIB_VRAM_CLEAR_SIZE * LIB_VRAM_CLEAR_SIZE); pass++)
    {
        sceGsSetDefLoadImage(&image, pass * (LIB_VRAM_CLEAR_SIZE * LIB_VRAM_CLEAR_SIZE) / GS_VRAM_BLOCK_WORDS,
                             LIB_VRAM_CLEAR_SIZE / GS_BUFFER_WIDTH_PIXELS, GS_PSMCT32, 0, 0, LIB_VRAM_CLEAR_SIZE, LIB_VRAM_CLEAR_SIZE);
        FlushCache(0);
        sceGsExecLoadImage(&image, zeros);
        resident_sync_gs_path(resident_system_get_input(resident_get_system()), 0, 0);
    }

    operator delete(zeros);
}

/**
 * @brief Set the area and depth that new colour fades use.
 * @param rect Area in screen pixels.
 * @param depth Depth the fades draw at.
 */
extern "C" void lib_set_color_fade_area(const LibScreenRect* rect, s32 depth)
{
    D_0050CD40 = *rect;
    D_001B6694 = depth;
}

/** @brief Rebuild Lib's frame packet, which resets the context-2 drawing state, and send it. */
void lib_begin_frame_packet(void)
{
    LibFramePacket* packet;

    resident_packet_rewind(&D_0050CD60);
    packet = (LibFramePacket*)resident_packet_reserve(&D_0050CD60, 0);
    packet->tag.tag = GIF_TAG_NREG(1) | GIF_TAG_EOP | LIB_FRAME_PACKET_REGISTER_COUNT;
    packet->tag.registers = 0;
    packet->tag.fields.register0 = GIF_REGISTER_AD;
    packet->registers[0].data = 1;
    packet->registers[0].address = GS_REGISTER_TEXFLUSH;
    packet->registers[1].data = 4;
    packet->registers[1].address = GS_REGISTER_TEXCLUT;
    packet->registers[2].data = 0x61;
    packet->registers[2].address = GS_REGISTER_TEX1_2;
    packet->registers[3].data = GS_ALPHA_NORMAL;
    packet->registers[3].address = GS_REGISTER_ALPHA_2;
    packet->registers[4].data = 0x5000D;
    packet->registers[4].address = GS_REGISTER_TEST_2;
    packet->registers[5].data = 0;
    packet->registers[5].address = GS_REGISTER_FBA_2;
    packet->registers[6].data = 0;
    packet->registers[6].address = GS_REGISTER_PABE;
    packet->registers[7].data = 1;
    packet->registers[7].address = GS_REGISTER_PRMODECONT;
    packet->registers[8].data = 0x8000008080ULL;
    packet->registers[8].address = GS_REGISTER_TEXA;
    packet->registers[9].data = 0xFFFFFFF0ULL;
    packet->registers[9].address = GS_REGISTER_CLAMP_1;
    packet->registers[10].data = 0xFFFFFFF0ULL;
    packet->registers[10].address = GS_REGISTER_CLAMP_2;
    packet++;
    resident_packet_align_cursor(&D_0050CD60, (u8*)packet);
    resident_packet_submit(&D_0050CD60, 0);
}

/** Packet that loads a 16 by 16 CT32 image into VRAM, with the pixels it reads. */
struct LibImageUpload16
{
    GsLoadImage image;
    const void* colors;
};

/** "Vram exhaused\n" */
extern "C" const char D_00507270[];

/**
 * @brief Reserve VRAM for a 16 by 16 CT32 image and queue its upload.
 * @param colors Pixels to upload.
 * @param slot VRAM slot to reuse, or -1 for a new one.
 * @return The slot, or -1 when the packet can't be allocated.
 */
extern "C" s16 func_004D8C20(const void* colors, s32 slot)
{
    LibImageUpload16* upload = new (0) LibImageUpload16;

    if (upload == 0)
    {
        return -1;
    }

    s32 index = func_004DC970(g_vram_allocator, 0, 0x100, slot);

    if (index == -1)
    {
        printf(D_00507270);
    }

    sceGsSetDefLoadImage(&upload->image, (g_vram_allocator->allocations[index] >> 5) & 0x3FFF, 1, 0, 0, 0, 16, 16);
    upload->colors = colors;
    FlushCache(0);
    func_004DC4F0(g_packet_queue, 1, 1, upload, 0, 0);
    return index;
}

/**
 * @brief Reserve VRAM for an image and its palette and queue their uploads.
 * @param image Image chunk.
 * @param slot VRAM slot to reuse, or -1 for a new one.
 * @return The image's slot in the low half and the palette's in the high half, or -1 when a packet can't be
 *         allocated.
 */
s32 func_004D8D20(u8* image, s32 slot)
{
    s16 palette_index;
    LibImageHeader* header;
    LibImageInfo* info;

    header = reinterpret_cast<LibImageHeader*>(image + 0x10);
    palette_index = 0;
    info = reinterpret_cast<LibImageInfo*>(reinterpret_cast<u8*>(header) + header->image_offset);

    if (header->unk02 != 0)
    {
        LibImageUpload16* upload = new (0) LibImageUpload16;

        if (upload == 0)
        {
            return -1;
        }

        LibImagePalette* palette = reinterpret_cast<LibImagePalette*>(reinterpret_cast<u8*>(header) + header->palette_offset);
        palette_index = func_004DC970(g_vram_allocator, header->palette_format, header->palette_size / 4, slot);

        if (palette_index == -1)
        {
            printf(D_00507270);
        }

        sceGsSetDefLoadImage(&upload->image, (g_vram_allocator->allocations[palette_index] >> 5) & 0x3FFF,
                             (palette->bitbltbuf >> 48) & 0x3F, header->palette_format, 0, 0, palette->trxreg & 0xFFF,
                             (palette->trxreg >> 32) & 0xFFF);
        upload->colors = palette->colors;
        FlushCache(0);
        func_004DC4F0(g_packet_queue, 1, 1, upload, 0, 0);
    }

    s32 width = info->width;
    s32 height = info->height;
    s32 format = info->texture_code;
    s32 area_width;
    s32 area_height;
    s32 area_format;

    if (header->flags & LIB_IMAGE_SWIZZLED)
    {
        switch (format)
        {
        case 0x14:
            area_width = width << 1;
            area_height = height << 2;
            break;
        case 0x13:
            area_width = width << 1;
            area_height = height << 1;
            break;
        case 2:
        case 0xA:
            area_width = width;
            area_height = height << 1;
            break;
        default:
            area_width = width;
            area_height = height;
            break;
        }

        area_format = format;
        format = 0;
    }
    else
    {
        area_width = width;
        area_height = height;
        area_format = format;
    }

    u8* pixels = reinterpret_cast<u8*>(header) + info->pixel_offset;
    s16 index = func_004DCB30(g_vram_allocator, area_format, area_width, area_height, slot);

    if (index == -1)
    {
        printf(D_00507270);
    }

    LibImageUpload16* upload = new (0) LibImageUpload16;

    if (upload == 0)
    {
        return -1;
    }

    sceGsSetDefLoadImage(&upload->image, g_vram_allocator->unk04[index] & 0x3FFF, width >> 6, format, 0, 0, width,
                         height);
    upload->colors = pixels + 0x80;
    FlushCache(0);
    func_004DC4F0(g_packet_queue, 1, 1, upload, 0, 0);
    return index | palette_index << 16;
}

/**
 * @brief Stop the channel 8 queue and start a 0x291-quadword transfer from the scratchpad.
 * @param address Main memory address.
 * @param scratchpad Scratchpad address.
 */
extern "C" void func_004D9030(void* address, void* scratchpad)
{
    ResidentDmaQueue* queue = D_001B6604;
    queue->current = 0;
    DisableDmac(queue->channel);
    *D8_MADR = (u32)address;
    *D8_SADR = (u32)scratchpad;
    *D8_QWC = 0x291;
    *D_STAT = D_STAT_CIS8;
    *D_PCR = D_PCR_CPC8;
    *D8_CHCR = DMA_CHCR_START | DMA_CHCR_DIR_FROM_MEMORY;
}

/**
 * @brief Stop the channel 9 queue and start a 0x291-quadword transfer to the scratchpad.
 * @param address Main memory address.
 * @param scratchpad Scratchpad address.
 */
extern "C" void func_004D90B0(void* address, void* scratchpad)
{
    ResidentDmaQueue* queue = D_001B6608;
    queue->current = 0;
    DisableDmac(queue->channel);
    *D9_MADR = (u32)address;
    *D9_SADR = (u32)scratchpad;
    *D9_QWC = 0x291;
    *D_STAT = D_STAT_CIS9;
    *D_PCR = D_PCR_CPC9;
    *D9_CHCR = DMA_CHCR_START | DMA_CHCR_DIR_FROM_MEMORY;
}

/**
 * @brief Check whether no lookup has stamped a block since the stamps were cleared.
 * @param block Block to check.
 * @return Whether the block has no stamp.
 */
static inline bool lib_texture_block_expired(const LibTextureBlock* block)
{
    if (block->stamp)
    {
        return false;
    }

    return true;
}

/** @brief Release every block no lookup has stamped since the stamps were cleared; with none stamped, empty the cache. */
void LibTextureCache::release_unstamped()
{
    LibTextureBlock* list = blocks;
    bool stamped = false;
    u32 index;

    for (index = list[0].next_block; index != 0; index = list[index].next_block)
    {
        if (lib_texture_block_expired(&list[index]))
        {
            continue;
        }

        stamped = true;
        break;
    }

    if (stamped)
    {
        for (index = list[0].next_block; index != 0;)
        {
            u32 next_block = list[index].next_block;

            if (list[index].stamp == 0)
            {
                release_block(index);
            }

            index = next_block;
        }
    }
    else
    {
        reset();
    }
}

/**
 * @brief Detach the user from every cached copy of a texture.
 * @param tag Texture tag.
 * @param id Texture ID.
 */
void LibTextureCache::detach_user(u32 tag, u32 id)
{
    for (u32 index = next[0]; index != 0; index = next[index])
    {
        if (blocks[index].id == id && entries[index].tag == tag)
        {
            entries[index].user = 0;
        }
    }
}

/**
 * @brief Release the most recently used cached copy of a texture.
 * @param tag Texture tag.
 * @param id Texture ID.
 */
void LibTextureCache::release_texture(u32 tag, u32 id)
{
    for (u32 index = next[0]; index != 0; index = next[index])
    {
        if (blocks[index].id == id && entries[index].tag == tag)
        {
            release_block(index);
            return;
        }
    }
}

/**
 * @brief Clear the stamp of every block holding a texture ID, and the cache's own stamp.
 * @param id Texture ID.
 */
void LibTextureCache::expire_texture(u32 id)
{
    stamp = 0;

    for (u32 index = blocks[0].next_block; index != 0; index = blocks[index].next_block)
    {
        if (blocks[index].id == id)
        {
            blocks[index].stamp = 0;
        }
    }
}

/**
 * @brief Build the CLUT half of TEX0 for the CLUT a slot last found.
 * @param slot Slot whose CLUT to use.
 * @param entry CLUT entry offset (CSA).
 * @param load_mode 0 to always load the CLUT, 1 to load it and keep CBP 0, 2 not to load it; anything else loads it
 *        and keeps CBP 1.
 * @return CBP, CPSM, CSA and CLD in TEX0's layout.
 */
u64 LibTextureCache::get_clut_tex0(s16 slot, s16 entry, s32 load_mode)
{
    u64 csa = GS_TEX0_CSA((u32)(entry & 0x1F));
    u64 cld;

    switch (load_mode)
    {
    case 0:
        cld = GS_TEX0_CLD(1);
        break;
    case 1:
        cld = GS_TEX0_CLD(2);
        break;
    case 2:
        cld = 0;
        break;
    default:
        cld = GS_TEX0_CLD(4);
        break;
    }

    return cld | (cluts[clut_slot_entries[slot]].tex0 | csa);
}

/**
 * @brief Look up a cached texture, loading it on a miss.
 * @param request Texture to load on a miss, or null to only look.
 * @param tag Request tag.
 * @param id Texture ID.
 * @param slot Slot whose last hit is recorded.
 * @param unk5 Passed to the loader on a miss.
 * @param want_address Nonzero to return the texture's VRAM address.
 * @param user Object whose priority a hit on a user-owned texture lowers.
 * @return VRAM word address of the texture, or 0.
 */
u32 LibTextureCache::find_texture(LibTextureRequest* request, u32 tag, s32 id, s32 slot, u16 unk5, s32 want_address, LibTextureUser* user)
{
    u32 index;

    for (index = next[0]; index != 0; index = next[index])
    {
        if (blocks[index].id == id && entries[index].tag == tag)
        {
            blocks[index].stamp = stamp;

            if (entries[index].user == 0)
            {
                if (next[0] != index)
                {
                    move_to_front(index);
                }

                slot_entries[slot] = index;

                // TODO: hits only test the flag's low byte and the miss path tests all of it; I'm not sure why yet.
                if (!(u8)want_address)
                {
                    return 0;
                }

                return (entries[index].tex0 & 0x3FFF) * GS_VRAM_BLOCK_WORDS;
            }
            else
            {
                s32 priority = entries[index].user->priority;

                if (next[0] != index && priority >= LIB_TEXTURE_PRIORITY_KEEP)
                {
                    move_to_front(index);
                }

                slot_entries[slot] = index;

                if (!(u8)want_address)
                {
                    priority++;
                    priority = clamp_high(priority, LIB_TEXTURE_PRIORITY_MAX);
                    entries[index].user->priority = priority;
                    return 0;
                }

                priority -= 2;
                priority = clamp_low(priority, LIB_TEXTURE_PRIORITY_MIN);
                user->priority = priority;
                return (entries[index].tex0 & 0x3FFF) * GS_VRAM_BLOCK_WORDS;
            }
        }
    }

    if ((tag == LIB_TEXTURE_TAG_MLPS && !want_address) || request == 0)
    {
        return 0;
    }

    return func_004A7100(this, request, tag, id, slot, unk5, user);
}

/**
 * @brief Release every loaded block that overlaps the last part of the texture area.
 * @param size Size of the part, counted back from the end of the area.
 */
void LibTextureCache::release_area_end(u32 size)
{
    u32 index = blocks[0].next_block;
    u32 start;
    u32 end = texture_address + texture_size;
    start = end - size;

    for (; index != 0; index = blocks[index].next_block)
    {
        if (blocks[index].state == 1)
        {
            u32 first = blocks[index].address;
            u32 last = first + blocks[index].size;

            if ((first >= start && first < end) || (last >= start && last < end) || (start >= first && last > end))
            {
                release_block(index);
            }
        }
    }
}

/** @brief Empty the cache: one free block over the whole texture area, no textures and no CLUTs. */
void LibTextureCache::reset()
{
    for (s32 index = 0; index < LIB_TEXTURE_CACHE_ENTRY_COUNT; index++)
    {
        blocks[index].state = LIB_TEXTURE_BLOCK_UNUSED;
        slot_entries[index] = 0;
    }

    s32 count = clut_count;

    for (s32 index = 0; index < count; index++)
    {
        clut_used[index] = 0;
        cluts[index].id = 0;
        clut_slot_entries[index] = 0;
    }

    blocks[1].address = texture_address;
    blocks[1].size = texture_size;
    blocks[1].previous_block = 0;
    blocks[1].next_block = 0;
    blocks[1].state = LIB_TEXTURE_BLOCK_FREE;
    blocks[0].address = 0;
    blocks[0].size = 0;
    blocks[0].stamp = 0;
    blocks[0].previous_block = 1;
    blocks[0].next_block = 1;
    blocks[0].state = LIB_TEXTURE_BLOCK_HEAD;
    blocks[0].id = 0;
    unk04 = 2;
    next[0] = 0;
    previous[0] = 0;
    next_clut = 0;
    unk220c = 0;
    stamp = 0;
}

#define LIB_TEXTURE_CACHE_MIN_CLUTS 8
#define LIB_TEXTURE_CACHE_TEXTURE_ALIGNMENT 0x800
#define LIB_TEXTURE_CACHE_CLUT_BYTES 0x100
#define LIB_VRAM_NEW_SLOT -1

/** "Too many clut size.\n" */
extern "C" const char lib_texture_cache_clut_error[];

/** "Cannot allocate vram cache.\n" */
extern "C" const char lib_texture_cache_vram_error[];

/**
 * @brief Allocate an aligned area from the texture side of the VRAM allocator.
 * @param vram Allocator.
 * @param size Size in bytes.
 * @param alignment Alignment in bytes.
 * @param slot Slot to reuse, or LIB_VRAM_NEW_SLOT.
 * @return Slot of the area, or -1 when VRAM is full.
 */
extern "C" s16 func_004DCA70(LibVramAllocator* vram, u32 size, u32 alignment, s16 slot);

/**
 * @brief Allocate the texture and CLUT areas in VRAM and reset the cache.
 * @param size Size of the texture area in bytes.
 * @param count Number of CLUTs to hold; rounded up to a power of two, at least 8. At most 64.
 */
LibTextureCache::LibTextureCache(s32 size, s32 count)
{
    if (count > LIB_TEXTURE_CACHE_MAX_CLUTS)
    {
        printf(lib_texture_cache_clut_error);
        throw;
    }

    s32 capacity = 1;

    if (count > 1)
    {
        do
        {
            capacity <<= 1;
        } while (capacity < count);
    }

    if (capacity < LIB_TEXTURE_CACHE_MIN_CLUTS)
    {
        capacity = LIB_TEXTURE_CACHE_MIN_CLUTS;
    }

    texture_slot = func_004DCA70(g_vram_allocator, size, LIB_TEXTURE_CACHE_TEXTURE_ALIGNMENT, LIB_VRAM_NEW_SLOT);
    clut_slot = func_004DC8B0(g_vram_allocator, capacity * LIB_TEXTURE_CACHE_CLUT_BYTES, LIB_VRAM_NEW_SLOT);
    texture_address = (g_vram_allocator->unk04[texture_slot] & 0x3FFF) << 6;
    clut_address = ((g_vram_allocator->allocations[texture_slot] >> 5) & 0x3FFF) << 6;
    texture_size = size;
    clut_count = capacity;
    reset();

    if (!is_allocated())
    {
        printf(lib_texture_cache_vram_error);
        throw;
    }
}

LibTextureCache::LibTextureCache()
{
}

extern "C" void func_004D99B0(LibBusyObject* object)
{
    while (object->busy)
    {
    }
}

/** Global VIF0 tag chains for the low channel numbers. */
extern "C" u32 D_001B62A0[2];

/**
 * @brief Mark the transfer done.
 * @param dma_channel DMA channel; unused.
 */
void LibVif0Channel::complete_dma(u32 dma_channel)
{
    busy = 0;
}

/**
 * @brief Start the channel's VIF0 tag chain.
 * @param dma_channel DMA channel; unused.
 */
void LibVif0Channel::submit_dma(u32 dma_channel)
{
    if (channel >= 0x80)
    {
        *D0_QWC = 0;
        *D0_TADR = tags[channel - 0x80];
        *D_STAT = D_STAT_CIS0;
        *D0_CHCR = DMA_CHCR_START | DMA_CHCR_TAG_TRANSFER | DMA_CHCR_MODE_CHAIN | DMA_CHCR_DIR_FROM_MEMORY;
    }
    else
    {
        *D0_QWC = 0;
        *D0_TADR = D_001B62A0[channel];
        *D_STAT = D_STAT_CIS0;
        *D0_CHCR = DMA_CHCR_START | DMA_CHCR_TAG_TRANSFER | DMA_CHCR_MODE_CHAIN | DMA_CHCR_DIR_FROM_MEMORY;
    }
}

/**
 * @brief Queue the object for DMA after marking it busy and storing its channel.
 * @param object Transfer object implementing the DMA callbacks.
 * @param channel DMA channel selector stored at offset 0x51.
 * @return Queue insertion result.
 */
extern "C" s32 func_004D9A80(LibBusyObject* object, u8 channel)
{
    object->busy = 1;
    object->channel = channel;
    // The queue invokes the submission callbacks through the object's vtable.
    return resident_dma_queue_push(D_001B660C, reinterpret_cast<DmaSubmission*>(object));
}

/**
 * @brief Queue the object again when its DMA channel changes.
 * @param object Transfer object implementing the DMA callbacks.
 * @param channel Requested DMA channel.
 */
extern "C" void func_004D9AB0(LibBusyObject* object, u8 channel)
{
    if (object->channel == channel)
    {
        return;
    }

    object->busy = 1;
    object->channel = channel;
    resident_dma_queue_push(D_001B660C, reinterpret_cast<DmaSubmission*>(object));
}

/** @brief Start idle with no channel and seed VU0's random register. */
LibVif0Channel::LibVif0Channel()
{
    channel = 0xFF;
    busy = 0;
    unk54 = 0;
    vu0_random_seed(resident_next_random_word());
}

/**
 * @brief Nothing to do once the upload finishes.
 * @param channel DMA channel; unused.
 */
void LibMicrocodeLoader::complete_dma(u32 channel)
{
}

/**
 * @brief Send the resident microcode upload chain on VIF1.
 * @param channel DMA channel; unused.
 */
void LibMicrocodeLoader::submit_dma(u32 channel)
{
    *D1_QWC = 0;
    *D1_TADR = reinterpret_cast<u32>(lib_vu1_upload_chain);
    *D_STAT = D_STAT_CIS1;
    *D1_CHCR = DMA_CHCR_START | DMA_CHCR_TAG_TRANSFER | DMA_CHCR_MODE_CHAIN | DMA_CHCR_DIR_FROM_MEMORY;
}

/** DMA tags that upload each VU1 microprogram, in program order. */
struct LibProgramTagTable
{
    const u64* tags[LIB_VU1_PROGRAM_COUNT];
};

extern "C" const LibProgramTagTable D_004ED3B0;

/**
 * @brief Return the DMA tag that uploads a microprogram.
 * @param program Program index.
 * @return DMA REF tag.
 */
u64 LibMicrocodeLoader::get_program_tag(s32 program)
{
    LibProgramTagTable table = D_004ED3B0;
    return *table.tags[program];
}

/**
 * @brief Switch to a microprogram.
 * @param program Program index.
 * @return The program's data when it has to be uploaded, or null when it's already loaded.
 */
const void* LibMicrocodeLoader::select_program(s32 program)
{
    if (current_program == program)
    {
        return 0;
    }

    current_program = program;
    return lib_vu1_programs[program];
}

/** @brief Forget the loaded program and queue the resident microcode upload. */
void LibMicrocodeLoader::start_upload()
{
    unk04 = 0;
    current_program = LIB_VU1_PROGRAM_NONE;
    resident_dma_queue_push(g_vif1_dma_queue, this);
}

/** @brief Start with no program and an empty upload packet. */
LibMicrocodeLoader::LibMicrocodeLoader()
{
    for (s32 i = 0; i < 3; i++)
    {
        unk14[i] = 0;
        unk20[i] = 0;
    }

    flush = VIF_FLUSH;
    unk06 = 0;
    FlushCache(0);
}

/** @brief Destroy the printer: free the font image unless it is shared, and the packet. */
LibScreenText::~LibScreenText()
{
    if (!shared_font)
    {
        delete font_image;
    }

    delete packet;
}
u8 func_004DC4F0(LibPacketQueue* queue, u32 operation, u32 flags, const void* packet, u32 value, void* completion);
u64 func_004DC800(LibVramAllocator* vram, s16 slot, s16 entry, s32 mode);
extern "C" s16 func_004DCA70(LibVramAllocator* vram, u32 size, u32 alignment, s16 slot);
