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
#include "overlays/lib/blur.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/frame_capture.h"
#include "overlays/lib/glow.h"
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
#include "overlays/lib/occluder_inlines.h"
#include "overlays/lib/counted_list_inlines.h"

#define LIB_TEXTURE_TAG_MLPS 0x4D6C5073
void lib_finish_packet(LibTransformOwner* object);

/**
 * @brief Start the object's DMA chain on channel 1 (VIF1).
 * @param channel DMA channel; unused.
 */
void LibClass178B70::submit_dma(u32 channel)
{
    dma_pending = 1;
    *D1_QWC = 0;
    *D1_TADR = reinterpret_cast<u32>(chain);
    *D_STAT = D_STAT_CIS1;
    *D1_CHCR = DMA_CHCR_START | DMA_CHCR_MODE_CHAIN | DMA_CHCR_DIR_FROM_MEMORY;
}

/**
 * @brief Finish the object's packet.
 * @param channel DMA channel; unused.
 */
void LibClass178B70::complete_dma(u32 channel)
{
    lib_finish_packet(this);
}

/** @brief Queue this object's DMA submission on the VIF1 queue. */
void LibClass178B70::render()
{
    resident_dma_queue_push(g_vif1_dma_queue, this);
}

/**
 * @brief Expire the layer's texture, refresh four of the display's draw register values in the renderer's
 *        per-layer packet, then chain that packet with a texture flush.
 * @param matrix View matrix; unused.
 * @param context Packet building context; unused.
 */
void LibClass178B70::build_packet(const void* matrix, void* context)
{
    u8 index = layer;
    LibRenderer* renderer = static_cast<LibRenderer*>(g_renderer);

    g_texture_cache->expire_texture(index + 0x100);
    u64* packet = reinterpret_cast<u64*>(reinterpret_cast<u32>(&renderer->draw_envs[1][index - 1]) | EE_UNCACHED_ACCELERATED);
    packet[4] = renderer->display->func_004DBCA0(0);
    packet[6] = renderer->display->func_004DBCA0(1);
    packet[8] = renderer->display->func_004DBCA0(2);
    packet[10] = renderer->display->func_004DBCA0(3);
    owner = static_cast<LibRenderer*>(g_renderer);
    u64* tags = reinterpret_cast<u64*>(reinterpret_cast<u32>(chain) | EE_UNCACHED_ACCELERATED);
    tags[0] = DMA_TAG(6, DMA_TAG_ID_REF, &static_cast<LibRenderer*>(owner)->draw_envs[1][layer - 1]);
    tags[2] = DMA_TAG(3, DMA_TAG_ID_CNT, 0);
    *reinterpret_cast<unsigned __int128*>(&tags[4]) = 0;
    reinterpret_cast<u32*>(tags)[11] = VIF_DIRECTHL(2);
    tags[6] = GIF_TAG_NREG(1) | GIF_TAG_EOP | 1;
    tags[7] = GIF_REGISTER_AD;
    tags[8] = 0;
    tags[9] = GS_REGISTER_TEXFLUSH;
    tags[10] = DMA_TAG_ID_END;
    packet_built = 1;
}

/** @brief Set the object's type ID after the base constructors. */
LibClass178B70::LibClass178B70()
{
    build_pass = 0;
    type_id = 0xB01;
}

/**
 * @brief Start the object's DMA chain on channel 1 (VIF1).
 * @param channel DMA channel; unused.
 */
void LibClass178C00::submit_dma(u32 channel)
{
    dma_pending = 1;
    *D1_QWC = 0;
    *D1_TADR = reinterpret_cast<u32>(chain);
    *D_STAT = D_STAT_CIS1;
    *D1_CHCR = DMA_CHCR_START | DMA_CHCR_MODE_CHAIN | DMA_CHCR_DIR_FROM_MEMORY;
}

/**
 * @brief Finish the object's packet.
 * @param channel DMA channel; unused.
 */
void LibClass178C00::complete_dma(u32 channel)
{
    lib_finish_packet(this);
}

/** @brief Queue this object's DMA submission on the VIF1 queue. */
void LibClass178C00::render()
{
    resident_dma_queue_push(g_vif1_dma_queue, this);
}

/**
 * @brief Build the layer's packets, then point the chain at the renderer's per-layer packet (6 quadwords) and its
 *        16-quadword block.
 * @param matrix View matrix; unused.
 * @param context Packet building context; unused.
 */
void LibClass178C00::build_packet(const void* matrix, void* context)
{
    static_cast<LibRenderer*>(g_renderer)->func_004D0B10(layer);
    owner = static_cast<LibRenderer*>(g_renderer);
    u64* tags = reinterpret_cast<u64*>(reinterpret_cast<u32>(chain) | EE_UNCACHED_ACCELERATED);
    tags[0] = DMA_TAG(6, DMA_TAG_ID_REF, &static_cast<LibRenderer*>(owner)->draw_envs[0][layer - 1]);
    tags[2] = DMA_TAG(0x10, 0, &static_cast<LibRenderer*>(owner)->sprite_packets[layer - 1]);
    packet_built = 1;
}

/** @brief Set the object's type ID after the base constructors. */
LibClass178C00::LibClass178C00()
{
    build_pass = 0;
    type_id = 0xB00;
}

/**
 * @brief Set up one of the renderer's extra layers as a square render target, with its MLPS image header and info
 *        block built in place.
 * @param layer Layer number, from 1.
 * @param size Width and height in pixels, a power of two.
 * @param manager Display manager the layer draws with.
 */
void LibRenderer::func_004D08D0(s32 layer, s32 size, LibDisplayManager* manager)
{
    layers[layer - 1].size = size;
    layers[layer - 1].display_manager = manager;
    layers[layer - 1].unk08 = 0;
    layers[layer - 1].unk0c = 0;
    layers[layer - 1].unk0e = 0x40;
    layers[layer - 1].tag = LIB_TEXTURE_TAG_MLPS;
    layers[layer - 1].index = layer;
    layers[layer - 1].image = &layers[layer - 1].header;
    *reinterpret_cast<u32*>(layers[layer - 1].header.name) = LIB_TEXTURE_TAG_MLPS;
    layers[layer - 1].header.id = layer;
    layers[layer - 1].header.unk02 = 0;
    layers[layer - 1].header.image_offset = reinterpret_cast<u8*>(&layers[layer - 1].info) - reinterpret_cast<u8*>(&layers[layer - 1].header);
    layers[layer - 1].info.data_size = size * size * 2;
    layers[layer - 1].info.width = size;
    layers[layer - 1].info.height = size;

    s32 bits = 0;

    while (size != 0)
    {
        size >>= 1;
        bits++;
    }

    layers[layer - 1].info.width_log2 = bits - 1;
    layers[layer - 1].info.height_log2 = bits - 1;
}

/** @brief Set up the packet's fixed words: its tags and the register each write goes to. */
LibSpritePacket::LibSpritePacket()
{
    dma_tag[0] = 0;
    dma_tag[1] = 0;
    vif_flush = 0x11000000;
    vif_direct = 0x5100000F;
    gif_tag = 14 | GIF_TAG_EOP | GIF_TAG_NREG(1);
    gif_registers = 0;
    gif_register_fields.register0 = GIF_REGISTER_AD;
    fba.data = 0;
    fba.address = GS_REGISTER_FBA_1;
    test.address = GS_REGISTER_TEST_1;
    prim.address = GS_REGISTER_PRIM;
    rgbaq.address = GS_REGISTER_RGBAQ;

    for (s32 i = 0; i < 8; i++)
    {
        xyz[i].address = GS_REGISTER_XYZ2;
    }

    restore_test.address = GS_REGISTER_TEST_1;
    scissor.address = GS_REGISTER_SCISSOR_1;
    test.data = 0x30000;
    prim.data = GS_PRIM_SPRITE;
    FlushCache(0);
}

/**
 * @brief Give a layer its colour and depth blocks in the texture cache and point the layer's draw environment and
 *        clear sprites at them.
 * @param layer Layer number, from 1.
 * @return 1 when both blocks were found, 0 when the cache had no room.
 */
s32 LibRenderer::func_004D0B10(u32 layer)
{
    s32 size = this->layers[layer - 1].size;
    s32 bits;

    for (bits = 0; (size >> bits) != 0; bits++)
    {
    }

    LibImageInfo request;
    request.data_size = size * size * 2;
    request.width_log2 = bits - 1;
    request.height_log2 = bits - 1;
    request.width = size;
    request.height = size;
    request.psm = 2;
    g_texture_cache->stamp = 2;
    u8 released = 0;
    u32 address = g_texture_cache->find_texture(&request, LIB_TEXTURE_TAG_MLPS, layer, 0x40, 0, 1, 0);

    if (address == 1)
    {
        released = 1;
        g_texture_cache->release_unstamped();
        address = g_texture_cache->find_texture(&request, LIB_TEXTURE_TAG_MLPS, layer, 0x40, 0, 1, 0);

        if (address < 2)
        {
            return 0;
        }
    }

    u32 depth_id = layer + 0x100;
    u32 depth = g_texture_cache->find_texture(&request, LIB_TEXTURE_TAG_MLPS, depth_id, 0x41, 0, 1, 0);

    if (depth == 1)
    {
        if (released)
        {
            return 0;
        }

        g_texture_cache->expire_texture(depth_id);
        g_texture_cache->release_unstamped();
        address = g_texture_cache->find_texture(&request, LIB_TEXTURE_TAG_MLPS, layer, 0x40, 0, 1, 0);

        if (address < 2)
        {
            return 0;
        }

        depth = g_texture_cache->find_texture(&request, LIB_TEXTURE_TAG_MLPS, depth_id, 0x41, 0, 1, 0);

        if (depth < 2)
        {
            return 0;
        }
    }

    g_texture_cache->stamp = 0;
    LibDrawEnvPacket* environment =
        reinterpret_cast<LibDrawEnvPacket*>(reinterpret_cast<u32>(&draw_envs[0][layer - 1]) | EE_UNCACHED_ACCELERATED);
    environment->frame.data = (u32)((address >> 11) | ((size / 64) << 16) | 0x2000000);
    s32 half = size >> 1;
    environment->zbuf.data = (u32)((depth >> 11) | 0x32000000);
    environment->xyoffset.data = ((2048 - half) << 4) | ((u64)(2048 - (s64)half) << 36);
    environment->scissor.data = ((size - 1) << 16) | ((u64)((s64)size - 1) << 48);
    LibSpritePacket* sprites =
        reinterpret_cast<LibSpritePacket*>(reinterpret_cast<u32>(&sprite_packets[layer - 1]) | UNCACHED_SEGMENT);
    sprites->scissor.data = (s64)(((size - 2) << 16) | 1) | ((u64)1 << 32) | ((u64)((s64)size - 2) << 48);
    sprites->rgbaq.data = 0;
    s32 bottom = (half + 2048) << 4;
    s32 x = 2048 - half;
    s32 top = x << 4;
    s32 i = 0;
    s32 quarter = size / 4;
    s32 x_coordinate = x << 4;
    GsRegisterValue* first;
    GsRegisterValue* second;
    // TODO: The empty strips loop, the const width copy and the guarded divisions only make the compiler
    // recompute size / 4 inside the loop as the original does; I haven't found a plainer source for them.
    s32 strips;

    for (strips = 0; strips < 4; strips++)
    {
    }

    s32 step = quarter << 4;
    const s32 width = size;

    for (; i < 4; i++)
    {
        switch (i)
        {
        case 0:
            first = &sprites->xyz[0];
            second = &sprites->xyz[1];
            break;
        case 1:
            first = &sprites->xyz[2];
            second = &sprites->xyz[3];
            break;
        case 2:
            first = &sprites->xyz[4];
            second = &sprites->xyz[5];
            break;
        default:
            first = &sprites->xyz[6];
            second = &sprites->xyz[7];
            break;
        }

        first->data = (s64)x_coordinate | ((s64)top << 16);
        s32 right = (x + (strips != 0 ? width / strips : 0)) << 4;
        second->data = (s64)right | ((s64)bottom << 16);
        x_coordinate += step;
        x += strips != 0 ? width / strips : 0;
    }

    sprites->restore_test.data = this->display->func_004DBCA0(4);
    LibCamera* camera = static_cast<LibCamera*>(this->layers[layer - 1].display_manager->current_display);

    if (camera != 0)
    {
        u32 zbuf = *reinterpret_cast<u32*>(&environment->zbuf.data);
        LibCameraVuPacket* packet =
            reinterpret_cast<LibCameraVuPacket*>(reinterpret_cast<u32>(&camera->vu_packet) | EE_UNCACHED_ACCELERATED);
        packet->zbuf = zbuf;
        packet->masked_zbuf = zbuf;
    }

    return 1;
}

/**
 * @brief Bring the renderer in line with the active layer mask: (re)allocate or free the per-layer buffers when the
 *        mask changed, give every object that asked for layers a clone in each active one, and reset each active
 *        layer's camera to its square screen.
 */
void LibRenderer::func_004D0F80()
{
    if (g_layer_mask_changed)
    {
        g_layer_mask_changed = 0;

        if (g_active_layer_mask)
        {
            if (!unk43d4)
            {
                unk43d4 = new (0) u8[0x2000];

                if (!unk43d4)
                {
                    return;
                }
            }

            u32 bit = 1;

            for (s32 i = 0; i < LIB_DRAW_LAYER_COUNT; i++)
            {
                if (g_active_layer_mask & bit)
                {
                    if (!unk43d8[i])
                    {
                        unk43d8[i] = new (0) u8[0x2000];

                        if (!unk43d8[i])
                        {
                            return;
                        }
                    }
                }
                else
                {
                    delete[] unk43d8[i];
                    unk43d8[i] = 0;
                }

                bit <<= 1;
            }
        }
        else if (unk43d4)
        {
            delete[] unk43d4;
            unk43d4 = 0;

            for (s32 i = 0; i < LIB_DRAW_LAYER_COUNT; i++)
            {
                delete[] unk43d8[i];
                unk43d8[i] = 0;
            }
        }
    }

    if (!g_active_layer_mask)
    {
        return;
    }

    LibListSentinel* node = &sentinel;

    for (;;)
    {
        node = node->next;

        if (&sentinel == node)
        {
            break;
        }

        LibTransformOwner* object = static_cast<LibTransformOwner*>(node);
        u32 pending = object->unk88;

        if (!pending)
        {
            continue;
        }

        s32 layer = 1;
        u32 bit = layer;

        while (pending)
        {
            if ((g_active_layer_mask & bit) && (pending & 1))
            {
                LibTransformOwner* copy = object->clone();

                if (copy)
                {
                    copy->layer = layer;
                    object->unk88 &= ~bit;
                    copy->unk88 = 0;
                    u32 mask = ~copy->unk8c;
                    u32 previous = g_active_layer_mask;
                    g_active_layer_mask &= mask;
                    copy->unk8c = 0;

                    if (previous != g_active_layer_mask)
                    {
                        g_layer_mask_changed = 1;
                    }

                    if (layers[layer - 1].display_manager)
                    {
                        copy->display_manager = layers[layer - 1].display_manager;
                    }

                    append_node(copy, LibUpdateList::DEFAULT_NODE_KIND);
                }
            }

            pending >>= 1;
            bit <<= 1;
            layer++;
        }
    }

    u32 active = g_active_layer_mask;

    if (!active)
    {
        return;
    }

    s32 index = 1;

    do
    {
        if (active & 1)
        {
            LibDisplayManager* manager = layers[index - 1].display_manager;

            if (manager)
            {
                LibCamera* camera = static_cast<LibCamera*>(manager->current_display);

                if (camera)
                {
                    s32 half = layers[index - 1].size / 2;
                    camera->screen_min.x = 2048 - half;
                    camera->screen_min.y = 2048 - half;
                    camera->screen_min.z = 20.0f;
                    camera->screen_min.w = 1.0f;
                    camera->screen_max.x = 2048 + half;
                    camera->screen_max.y = 2048 + half;
                    camera->screen_max.z = 40000.0f;
                    camera->screen_max.w = 1.0f;
                    camera->far_plane_z = 20;
                    camera->near_plane_z = 0xFA00;
                    camera->near_from_projection = 0;
                    camera->pixel_aspect = 1.0f;
                    camera->update_projection();
                    manager->prepare_camera();
                }
            }
        }

        active >>= 1;
        index++;
    } while (active);
}

/** @brief Run the renderer's per-frame passes, then its light steps. */
void LibFramePassList::update()
{
    renderer->func_004D0F80();
    renderer->update_lights();
}

/** @brief Update the listed nodes, then make the next hit test start from the first node. */
void LibRenderer::func_slot3C()
{
    update_nodes();
    g_hit_test_restart = 0;
}

/**
 * @brief Run the renderer's light steps and hand the spot lights to the light list.
 * @param renderer Renderer.
 */
void lib_renderer_update_lights(LibRenderer* renderer)
{
    renderer->update_lights();
}

/**
 * @brief Sort a range of draw objects by depth, deepest first: an explicit-stack quicksort down to runs of ten,
 *        then one insertion pass.
 * @param items Objects to sort.
 * @param first First index.
 * @param last One past the last index.
 */
void LibRenderer::func_004D1360(LibTransformOwner** items, s32 first, s32 last)
{
    s32 low_stack[32];
    s32 high_stack[32];
    s32 i;
    s32 j;
    s32 low;
    s32 high;
    s32 depth;

    if (first == last)
    {
        return;
    }

    low = first;
    high = last - 1;
    depth = 0;

    for (;;)
    {
        if (high - low < 10)
        {
            if (depth == 0)
            {
                break;
            }

            depth--;
            low = low_stack[depth];
            high = high_stack[depth];
        }

        float pivot = items[(low + high) / 2]->depth;
        i = low;
        j = high;

        for (;;)
        {
            while (items[i]->depth > pivot)
            {
                i++;
            }

            while (items[j]->depth < pivot)
            {
                j--;
            }

            if (i >= j)
            {
                break;
            }

            LibTransformOwner* swap = items[i];
            items[i] = items[j];
            items[j] = swap;
            i++;
            j--;
        }

        if (i - low > high - j)
        {
            if (i - low > 10)
            {
                low_stack[depth] = low;
                high_stack[depth] = i - 1;
                depth++;
            }

            low = j + 1;
        }
        else
        {
            if (high - j > 10)
            {
                low_stack[depth] = j + 1;
                high_stack[depth] = high;
                depth++;
            }

            high = i - 1;
        }
    }

    for (s32 k = first + 1; k < last; k++)
    {
        LibTransformOwner* item = items[k];
        float key = item->depth;

        for (j = k - 1; j >= first && items[j]->depth < key; j--)
        {
            items[j + 1] = items[j];
        }

        items[j + 1] = item;
    }
}

/**
 * @brief Sort a renderer's objects for one layer into a draw list: bucket them by draw bucket, sort four buckets by
 *        depth, then lay the buckets and the renderer's own passes out in drawing order.
 * @param list Receives the objects.
 * @param layer Layer to collect; zero for the main list.
 * @return Number of objects written.
 */
s32 LibRenderer::func_004D1550(LibTransformOwner** list, s32 layer)
{
    s32 counts[11];

    for (s32 bucket = 0; bucket < 11; bucket++)
    {
        counts[bucket] = 0;
    }

    s32 total = 0;
    LibTransformOwner*** buckets = this->buckets;
    s32 count = visible_count;

    if (!unk40ce)
    {
        for (s32 i = 0; i < count; i++)
        {
            LibTransformOwner* object = reinterpret_cast<LibTransformOwner**>(unk7c)[i];

            if (object->layer != layer)
            {
                continue;
            }

            object->packet_built = 0;

            if (object->draw_flags & 0x59)
            {
                continue;
            }

            if (object->draw_bucket != 0)
            {
                buckets[object->draw_bucket][counts[object->draw_bucket]++] = object;
            }
            else
            {
                list[total++] = object;
            }
        }
    }
    else
    {
        for (s32 i = 0; i < count; i++)
        {
            LibTransformOwner* object = reinterpret_cast<LibTransformOwner**>(unk7c)[i];

            if (object->layer != layer)
            {
                continue;
            }

            object->packet_built = 0;

            if (object->draw_flags & 0x59)
            {
                continue;
            }

            if (object->draw_bucket != 0)
            {
                buckets[object->draw_bucket][counts[object->draw_bucket]++] = object;
            }
            else if (object->needs_clipping)
            {
                buckets[0][counts[0]] = object;
                counts[0]++;
            }
            else
            {
                list[total++] = object;
            }
        }
    }

    func_004D1360(this->buckets[2], 0, counts[2]);
    func_004D1360(this->buckets[3], 0, counts[3]);
    func_004D1360(this->buckets[5], 0, counts[5]);
    func_004D1360(this->buckets[7], 0, counts[7]);

    // TODO: The bucket loops are written `<= last` because that's what gives the target's `slti at` loop tests.
    if (this->unk40cc)
    {
        for (s32 bucket = 0; bucket <= 3; bucket++)
        {
            s32 size = counts[bucket];
            LibTransformOwner** source = this->buckets[bucket];

            for (s32 k = 0; k < size; k++)
            {
                list[k + total] = source[k];
            }

            total += size;
        }

        if (this->extra->enabled)
        {
            this->extra->packet_built = 0;
            list[total++] = this->extra;
        }

        if (this->unk40cd)
        {
            s32 size = counts[4];
            LibTransformOwner** source = this->buckets[4];

            for (s32 k = 0; k < size; k++)
            {
                list[k + total] = source[k];
            }

            total += size;

            if (layer == 0)
            {
                this->frame_capture->packet_built = 0;
                list[total++] = this->frame_capture;
            }

            for (s32 k = 0; k < counts[8]; k++)
            {
                list[k + total] = this->buckets[8][k];
            }

            total += counts[8];

            if (layer == 0)
            {
                this->unk445c->packet_built = 0;
                list[total++] = this->unk445c;
            }

            for (s32 bucket = 5; bucket <= 6; bucket++)
            {
                s32 size = counts[bucket];
                LibTransformOwner** source = this->buckets[bucket];

                for (s32 k = 0; k < size; k++)
                {
                    list[k + total] = source[k];
                }

                total += size;
            }
        }
        else
        {
            for (s32 bucket = 4; bucket <= 6; bucket++)
            {
                s32 size = counts[bucket];
                LibTransformOwner** source = this->buckets[bucket];

                for (s32 k = 0; k < size; k++)
                {
                    list[k + total] = source[k];
                }

                total += size;
            }
        }
    }
    else
    {
        if (this->unk40cd)
        {
            for (s32 bucket = 0; bucket <= 4; bucket++)
            {
                s32 size = counts[bucket];
                LibTransformOwner** source = this->buckets[bucket];

                for (s32 k = 0; k < size; k++)
                {
                    list[k + total] = source[k];
                }

                total += size;
            }

            if (layer == 0)
            {
                this->frame_capture->packet_built = 0;
                list[total++] = this->frame_capture;
            }

            for (s32 k = 0; k < counts[8]; k++)
            {
                list[k + total] = this->buckets[8][k];
            }

            total += counts[8];

            if (layer == 0)
            {
                this->unk445c->packet_built = 0;
                list[total++] = this->unk445c;
            }

            for (s32 bucket = 5; bucket <= 6; bucket++)
            {
                s32 size = counts[bucket];
                LibTransformOwner** source = this->buckets[bucket];

                for (s32 k = 0; k < size; k++)
                {
                    list[k + total] = source[k];
                }

                total += size;
            }
        }
        else
        {
            for (s32 bucket = 0; bucket <= 6; bucket++)
            {
                s32 size = counts[bucket];
                LibTransformOwner** source = this->buckets[bucket];

                for (s32 k = 0; k < size; k++)
                {
                    list[k + total] = source[k];
                }

                total += size;
            }
        }

        if (this->extra->enabled)
        {
            this->extra->packet_built = 0;
            list[total++] = this->extra;
        }
    }

    if (layer == 0)
    {
        if (this->blur_pass->enabled && !this->blur_pass->alpha_masked)
        {
            this->blur_pass->packet_built = 0;
            list[total++] = this->blur_pass;
        }

        if ((this->blur_pass->enabled && this->blur_pass->alpha_masked) ||
            (this->glow_pass->enabled && this->glow_pass->alpha_masked))
        {
            this->unk4460->packet_built = 0;
            list[total++] = this->unk4460;
        }
    }

    for (s32 k = 0; k < counts[7]; k++)
    {
        list[k + total] = this->buckets[7][k];
    }

    total += counts[7];

    if (layer == 0)
    {
        if (this->blur_pass->enabled && this->blur_pass->alpha_masked && counts[7] != 0)
        {
            this->blur_pass->packet_built = 0;
            list[total++] = this->blur_pass;
        }

        if (this->glow_pass->enabled)
        {
            this->glow_pass->packet_built = 0;
            list[total++] = this->glow_pass;
        }
    }

    if (!this->unk40cd)
    {
        if (layer == 0)
        {
            this->frame_capture->packet_built = 0;
            list[total++] = this->frame_capture;
        }

        for (s32 k = 0; k < counts[8]; k++)
        {
            list[k + total] = this->buckets[8][k];
        }

        total += counts[8];

        if (layer == 0)
        {
            this->unk445c->packet_built = 0;
            list[total++] = this->unk445c;
        }
    }

    for (s32 k = 0; k < counts[9]; k++)
    {
        list[k + total] = this->buckets[9][k];
    }

    total += counts[9];

    for (s32 k = 0; k < counts[10]; k++)
    {
        list[k + total] = this->buckets[10][k];
    }

    total += counts[10];

    // TODO: The game zeroes an empty count again before returning it; this keeps that.
    if (total == 0)
    {
        return 0;
    }

    return total;
}

/**
 * @brief Build this frame's draw list. With layered objects, the first object to name a layer in its mask gets that
 *        layer's start marker, the layer's own list and its end marker in front of it.
 */
void LibRenderer::func_004D2C70()
{
    if (g_active_layer_mask != 0 && unk43d4 != 0)
    {
        LibTransformOwner* firsts[LIB_DRAW_LAYER_COUNT];
        s32 lasts[LIB_DRAW_LAYER_COUNT];
        s32 layer_counts[LIB_DRAW_LAYER_COUNT];
        s32 count;

        for (s32 layer = 0; layer < LIB_DRAW_LAYER_COUNT; layer++)
        {
            firsts[layer] = 0;
        }

        count = func_004D1550(reinterpret_cast<LibTransformOwner**>(unk43d4), 0);

        for (s32 i = 0; i < count; i++)
        {
            LibTransformOwner* entry = reinterpret_cast<LibTransformOwner**>(unk43d4)[i];
            entry->unk69 &= 0xE0;
            u32 mask = entry->unk8c;

            if (mask != 0)
            {
                for (s32 layer = 0; mask != 0; mask >>= 1, layer++)
                {
                    if (mask & 1)
                    {
                        if (firsts[layer] == 0)
                        {
                            firsts[layer] = entry;
                            entry->unk69 |= 4;
                        }

                        lasts[layer] = i;
                    }
                }
            }
        }

        for (s32 layer = 0; layer < LIB_DRAW_LAYER_COUNT; layer++)
        {
            layer_counts[layer] = 0;

            if (firsts[layer] == 0)
            {
                continue;
            }

            reinterpret_cast<LibTransformOwner**>(unk43d4)[lasts[layer]]->unk69 |= 8;

            if (unk43d8[layer] == 0)
            {
                continue;
            }

            layer_counts[layer] = func_004D1550(reinterpret_cast<LibTransformOwner**>(unk43d8[layer]), layer + 1);

            if (layer_counts[layer] == 0)
            {
                continue;
            }

            for (s32 k = 0; k < layer_counts[layer]; k++)
            {
                reinterpret_cast<LibTransformOwner**>(unk43d8[layer])[k]->unk69 &= 0xE0;
            }
        }

        s32 total = 0;

        for (s32 i = 0; i < count; i++)
        {
            LibTransformOwner* object = reinterpret_cast<LibTransformOwner**>(unk43d4)[i];

            if (object->unk69 & 4)
            {
                u32 mask = object->unk8c;

                for (s32 layer = 0; mask != 0; mask >>= 1, layer++)
                {
                    if (mask & 1)
                    {
                        // TODO: Byte offsets into the buffer give the target's base-first address adds; indexing a
                        // LibTransformOwner** puts the index first.
                        s32 layer_count = layer_counts[layer];
                        *reinterpret_cast<LibTransformOwner**>(&buffers[buffer_index][total++ * 4]) = &unk5770[layer];
                        unk5770[layer].packet_built = 0;

                        for (s32 k = 0; k < layer_count; k++)
                        {
                            *reinterpret_cast<LibTransformOwner**>(&buffers[buffer_index][total++ * 4]) =
                                reinterpret_cast<LibTransformOwner**>(unk43d8[layer])[k];
                        }

                        *reinterpret_cast<LibTransformOwner**>(&buffers[buffer_index][total++ * 4]) = &unk8770[layer];
                        unk8770[layer].packet_built = 0;
                    }
                }
            }

            *reinterpret_cast<LibTransformOwner**>(&buffers[buffer_index][total++ * 4]) = object;
        }

        list_counts[buffer_index] = total;
    }
    else
    {
        list_counts[buffer_index] = func_004D1550(reinterpret_cast<LibTransformOwner**>(buffers[buffer_index]), 0);
    }
}

/**
 * @brief Last light step: drop every listed model that sits behind one of the renderer's occluders, then free the
 *        sphere buffer func_004D3780 filled.
 */
void LibRenderer::func_004D3290()
{
    if (this->sphere_buffer == 0)
    {
        return;
    }

    LibCamera* camera = static_cast<LibCamera*>(manager->current_display);
    u32 listed_occluders = this->occluders.node_count;

    if (listed_occluders == 0 || camera == 0)
    {
        delete this->sphere_buffer;
        this->sphere_buffer = 0;
        return;
    }

    s32 occluder_count = this->occluders.func_00430E00(camera, &unk4360);

    if (occluder_count != 0)
    {
        s32 sphere_index = 0;
        // TODO: count is declared before kept for the target's register order.
        s32 count;
        s32 kept = 0;
        float nearest = this->occluders.nearest_depth;
        count = this->visible_count;

        for (s32 i = 0; i < count; i++)
        {
            LibModel** visible = reinterpret_cast<LibModel**>(this->unk7c);
            LibModel* model = visible[i];
            visible[kept++] = model;
            u16 flags = model->draw_flags;

            if (flags & 0x459)
            {
                continue;
            }

            if (model->display_manager != 0 || model->depth < nearest)
            {
                sphere_index++;
                continue;
            }

            vu0_load_vf1(reinterpret_cast<LibVector4*>(this->sphere_buffer) + sphere_index++);
            vu0_first_occluder();
            LibOccluder* first = this->occluders.nodes[0];
            float depth = model->depth;

            for (s32 j = 0; j < occluder_count; j++)
            {
                if (depth < first->depth)
                {
                    vu0_skip_occluder();
                    continue;
                }

                vu0_start_microprogram_d58();
                // TODO: Never read; the game still loads it here.
                LibOccluder* next = this->occluders.nodes[j + 1];

                if (vu0_read_vi2() == 0)
                {
                    if (flags & 0x2000)
                    {
                        model->update_render_channels();
                    }

                    model->draw_flags |= LIB_DRAW_CULLED;
                    kept--;
                    break;
                }
            }
        }

        this->visible_count = kept;
    }

    delete this->sphere_buffer;
    this->sphere_buffer = 0;
}

/**
 * @brief Second light step: drop every listed model whose oriented box misses the camera's view volume, along with its
 *        sphere in the sphere buffer.
 */
void LibRenderer::func_004D3480()
{
    if (!box_cull_enabled)
    {
        return;
    }

    LibCamera* camera = static_cast<LibCamera*>(manager->current_display);
    s32 count = this->visible_count;

    if (camera == 0)
    {
        return;
    }

    LibProjectionVolume volume;
    camera->build_projection_volume(&volume);
    s32 kept = 0;
    LibCullBox box;
    LibMatrix44Value matrix;
    LibVector4 center;
    s32 spheres = this->visible_count;

    for (s32 i = 0; i < count; i++)
    {
        LibModel** visible = reinterpret_cast<LibModel**>(unk7c);
        LibModel* model = visible[i];
        visible[kept++] = model;
        u16 flags = model->draw_flags;

        if (flags & 0x459)
        {
            continue;
        }

        if (model->display_manager != 0)
        {
            continue;
        }

        if (!model->needs_clipping)
        {
            continue;
        }

        if (!model->get_box_cull_center(&box))
        {
            continue;
        }

        // TODO: As in lib_renderer_cull_objects, the named operands give the target's register order.
        const LibMatrix44Value* right = model->get_transform_matrix();
        LibMatrix44Value* product = &matrix;
        const LibMatrix44Value* left = &camera->view_matrix;
        vu0_multiply_matrix(product, left, right);
        ee_transpose_matrix(&matrix, &matrix);
        const LibVector4* local_center = &box.center;
        const LibMatrix44Value* rotation = &matrix;
        vu0_apply_matrix(rotation, local_center, &center);
        copy_vector(&box.center, &center);
        copy_vector(&box.axes[0], matrix_row(&matrix, 0));
        copy_vector(&box.axes[1], matrix_row(&matrix, 1));
        copy_vector(&box.axes[2], matrix_row(&matrix, 2));

        if (volume.func_004CAB20(&box) != 0)
        {
            continue;
        }

        if (flags & 0x2000)
        {
            model->update_render_channels();
        }

        if (this->sphere_buffer != 0)
        {
            spheres--;

            for (s32 k = kept - 1; k < spheres; k++)
            {
                // TODO: Reading the buffer pointer once per operand is what gives the target's registers.
                copy_vector(&reinterpret_cast<LibVector4*>(this->sphere_buffer)[k],
                            &reinterpret_cast<LibVector4*>(this->sphere_buffer)[k + 1]);
            }
        }

        model->draw_flags |= LIB_DRAW_CULLED;
        kept--;
    }

    this->visible_count = kept;
}

extern s8 D_001B65D4;
extern float D_00507250[4];

/**
 * @brief Load a camera's view-projection and depth-scaled view matrices for the sphere test.
 * @param camera Camera whose matrices are loaded.
 * @param scaled_view Depth-scaled, transposed view matrix.
 */
static inline void lib_load_cull_camera(LibCamera* camera, const LibMatrix44Value* scaled_view)
{
    camera->upload_clip_geometry();
    vu0_start_microprogram_1f0_vf5_vf8(&camera->view_matrix);
    vu0_copy_vf1_vf4_to_vf20_vf23();
    vu0_load_vf24_vf27(scaled_view);
}

/**
 * @brief Read whether a camera has fog.
 * @param camera Camera.
 * @return The camera's fog flag.
 */
static inline u8 lib_camera_fog_on(const LibCamera* camera)
{
    return camera->fog_enabled;
}

extern s8 D_001B65D8;
extern float D_00507260[4];

/**
 * @brief First light step: test every model in the renderer against its display's camera, fade the ones flagged to
 *        fade with distance, and list the visible ones with their depths.
 */
void LibRenderer::func_004D3780()
{
    float far_factor;
    float near_factor;

    if (light_list != 0)
    {
        light_list->func_004E9290();
    }

    LibCamera* camera = static_cast<LibCamera*>(manager->current_display);

    if (camera == 0)
    {
        return;
    }

    float distance = camera->projection_distance;
    camera->upload_clip_geometry();
    this->unk4360.set_identity();
    this->unk4360.m[0][0] = distance;
    this->unk4360.m[1][1] = distance;
    vu0_multiply_matrix(&this->unk4360, &this->unk4360, &camera->view_matrix);
    ee_transpose_matrix(&this->unk4360, &this->unk4360);
    vu0_load_vf24_vf27(&this->unk4360);

    bool fogged = lib_camera_fog_on(camera) ? true : false;
    float cull_depth = camera->near_fog_distance + camera->near_fog_fraction * (camera->far_fog_distance - camera->near_fog_distance);

    if (fogged)
    {
        camera->get_fog_factors(&far_factor, &near_factor);

        if (near_factor < 255.0f)
        {
            cull_depth = -1e20f;
        }
    }

    LibCamera* current = 0;
    vu0_start_microprogram_1f0_vf5_vf8(&camera->view_matrix);
    vu0_copy_vf1_vf4_to_vf20_vf23();

    // TODO: Same function-local static as in lib_renderer_cull_objects.
    if (!D_001B65D8)
    {
        D_00507260[0] = 0.0f;
        D_00507260[1] = 0.0f;
        D_00507260[2] = 1.0f;
        D_00507260[3] = 1.0f;
        D_001B65D8 = 1;
    }

    LibMatrix44Value scaled_view;
    FieldVec4A position(0.0f, 0.0f, 0.0f, 1.0f);
    FieldVec4A fog;
    FieldVec4A screen;
    FieldVec4A view_depth;
    u8 loaded = 0;
    bool keep_spheres = false;
    unsigned __int128* spheres;

    if (this->occluders.node_count != 0 && (this->unk40d2 == 1 || this->unk40d2 == 0))
    {
        keep_spheres = true;
        this->sphere_buffer = new (0) u8[0x8000];
        spheres = reinterpret_cast<unsigned __int128*>(this->sphere_buffer);
    }

    s32 count = 0;
    LibListSentinel* node = &this->sentinel;

    for (;;)
    {
        node = node->next;

        if (at_list_end(&this->sentinel, node))
        {
            break;
        }

        LibModel* model = static_cast<LibModel*>(node);
        u16 flags = model->draw_flags;

        if (flags & 0x49)
        {
            if (flags & 0x2000)
            {
                model->update_render_channels();
            }

            continue;
        }

        if (flags & 0x400)
        {
            if (!model->matrix_ready)
            {
                model->update_transform_matrix();
            }

            model->set_default_draw_bucket();
            *reinterpret_cast<unsigned __int128*>(&model->unk70) = *reinterpret_cast<unsigned __int128*>(&model->translation);
            model->depth = model->translation.z;
            model->draw_flags &= 0xFFEF;
            model->needs_clipping = 1;
            reinterpret_cast<LibModel**>(this->unk7c)[count++] = model;
            continue;
        }

        model->draw_flags = flags | 0x10;

        if (!model->matrix_ready)
        {
            model->update_transform_matrix();
        }

        if (model->display_manager != 0)
        {
            LibCamera* own = static_cast<LibCamera*>(model->display_manager->current_display);

            if (own == 0)
            {
                if (flags & 0x2000)
                {
                    model->update_render_channels();
                }

                continue;
            }

            if (own != current)
            {
                current = own;
                own->update_projection();
                float own_distance = own->projection_distance;
                scaled_view.set_identity();
                scaled_view.m[0][0] = own_distance;
                scaled_view.m[1][1] = own_distance;
                // TODO: As in lib_renderer_cull_objects, the named operands give the target's register order.
                LibMatrix44Value* product = &scaled_view;
                const LibMatrix44Value* left = &scaled_view;
                const LibMatrix44Value* right = &own->view_matrix;
                vu0_multiply_matrix(product, left, right);
                ee_transpose_matrix(&scaled_view, &scaled_view);
                loaded = 0;
            }

            if (!loaded)
            {
                lib_load_cull_camera(own, &scaled_view);
                loaded = 1;
            }
        }
        else if (loaded)
        {
            lib_load_cull_camera(camera, &this->unk4360);
            loaded = 0;
        }

        if (flags & 0x2)
        {
            const LibMatrix44Value* matrix;

            if (flags & 0x4000)
            {
                if (model->parent_transform != 0)
                {
                    matrix = model->parent_transform->get_transform_matrix();
                }
                else
                {
                    matrix = model->get_transform_matrix();
                }
            }
            else
            {
                matrix = model->get_transform_matrix();
            }

            vu0_start_microprogram_1f0_vf5_vf8(matrix);
            position.x = matrix_row(matrix, 0)->w;
            position.y = matrix_row(matrix, 1)->w;
            position.z = matrix_row(matrix, 2)->w;
            vu0_load_position_vf5(&position);
            vu0_start_microprogram_d0_vf8(D_00507260);
            float fade_distance = this->fade_distance;
            float fade_scale = 1.0f / fade_distance;
            vu0_wait_microprogram();
            vu0_read_vf6(&view_depth);

            if (!(view_depth.x <= 0.0f))
            {
                if (flags & 0x2000)
                {
                    model->update_render_channels();
                }

                continue;
            }

            if (flags & 0x800)
            {
                float depth = -view_depth.x;

                if (depth < fade_distance)
                {
                    float alpha = depth * fade_scale;

                    if (!(alpha <= 1.0f))
                    {
                        model->set_fade_alpha(1.0f, 2.0f);
                    }
                    else
                    {
                        model->set_fade_alpha(alpha, 2.0f);
                    }
                }
                else
                {
                    model->set_fade_alpha(1.0f, 2.0f);
                }
            }
        }

        const LibVector4* sphere = model->get_bounding_sphere();
        vu0_start_microprogram_b60_vf5(sphere);
        model->draw_bucket = 0;
        model->needs_clipping = 0;
        model->set_default_draw_bucket();
        // TODO: Never read; the game still loads it here.
        LibListSentinel* next = node->next;
        s32 outside = vu0_read_vi2();
        s32 inside = vu0_read_vi3();
        vu0_read_vf6(&model->unk70);

        if (outside != 0)
        {
            if (flags & 0x2000)
            {
                model->update_render_channels();
            }

            continue;
        }

        vu0_store_vf8(&screen);
        model->depth = screen.z;

        if (inside != 0)
        {
            model->needs_clipping = 1;

            if (keep_spheres)
            {
                *spheres++ = *reinterpret_cast<const unsigned __int128*>(sphere);
            }

            model->draw_flags &= 0xFFEF;
        }
        else
        {
            vu0_start_microprogram_c88();

            if (keep_spheres)
            {
                *spheres++ = *reinterpret_cast<const unsigned __int128*>(sphere);
            }

            model->draw_flags &= 0xFFEF;
            outside = vu0_read_vi2();
            model->needs_clipping = outside;
        }

        reinterpret_cast<LibModel**>(this->unk7c)[count++] = model;

        if (fogged)
        {
            vu0_store_vf9(&fog);

            if (cull_depth <= fog.z)
            {
                model->in_fog = 1;
            }
            else
            {
                model->in_fog = 0;
            }
        }
        else
        {
            model->in_fog = 0;
        }
    }

    this->visible_count = count;
}

/**
 * @brief Test each object's bounding sphere against its display's camera and mark the visible ones for drawing.
 * @param object Renderer whose display manager gives the default camera.
 * @param count Number of objects.
 * @param entries Objects to test.
 */
void lib_renderer_cull_objects(void* object, s32 count, void** entries)
{
    LibRenderer* renderer = static_cast<LibRenderer*>(object);
    LibCamera* camera = static_cast<LibCamera*>(renderer->manager->current_display);
    float far_factor;
    float near_factor;

    if (camera == 0)
    {
        return;
    }

    camera->update_projection();
    float distance = camera->projection_distance;
    camera->upload_clip_geometry();
    renderer->unk4360.set_identity();
    renderer->unk4360.m[0][0] = distance;
    renderer->unk4360.m[1][1] = distance;
    vu0_multiply_matrix(&renderer->unk4360, &renderer->unk4360, &camera->view_matrix);
    ee_transpose_matrix(&renderer->unk4360, &renderer->unk4360);
    vu0_load_vf24_vf27(&renderer->unk4360);

    bool fogged = lib_camera_fog_on(camera) ? true : false;
    // TODO: Never read here. func_004D3780 works out the same depth and uses it, so I think this was copied.
    float cull_depth = camera->near_fog_distance + camera->near_fog_fraction * (camera->far_fog_distance - camera->near_fog_distance);

    if (fogged)
    {
        camera->get_fog_factors(&far_factor, &near_factor);

        if (near_factor < 255.0f)
        {
            cull_depth = -1e20f;
        }
    }

    LibCamera* current = 0;
    vu0_start_microprogram_1f0_vf5_vf8(&camera->view_matrix);
    vu0_copy_vf1_vf4_to_vf20_vf23();

    // TODO: I think this is a function-local static vector and its guard byte. It sits in a rodata piece the
    // unit doesn't own yet, so it's written by hand through externs.
    if (!D_001B65D4)
    {
        D_00507250[0] = 0.0f;
        D_00507250[1] = 0.0f;
        D_00507250[2] = 1.0f;
        D_00507250[3] = 1.0f;
        D_001B65D4 = 1;
    }

    LibMatrix44Value scaled_view;
    // TODO: Never read, but the game still builds it on the stack.
    FieldVec4A origin(0.0f, 0.0f, 0.0f, 1.0f);
    u8 loaded = 0;

    for (s32 i = 0; i < count; i++)
    {
        LibTransformOwner* entry = static_cast<LibTransformOwner*>(entries[i]);
        u16 flags = entry->draw_flags;

        if (flags & 0x49)
        {
            continue;
        }

        if (flags & 0x400)
        {
            entry->draw_flags = flags & 0xFFEF;
            continue;
        }

        entry->draw_flags = flags | 0x10;

        if (!entry->matrix_ready)
        {
            entry->update_transform_matrix();
        }

        if (entry->display_manager != 0)
        {
            LibCamera* own = static_cast<LibCamera*>(entry->display_manager->current_display);

            if (own != current)
            {
                current = own;
                own->update_projection();
                float own_distance = own->projection_distance;
                scaled_view.set_identity();
                scaled_view.m[0][0] = own_distance;
                scaled_view.m[1][1] = own_distance;
                // TODO: Naming the operands is the only way I've found to get the target's register order.
                LibMatrix44Value* product = &scaled_view;
                const LibMatrix44Value* left = &scaled_view;
                const LibMatrix44Value* right = &own->view_matrix;
                vu0_multiply_matrix(product, left, right);
                ee_transpose_matrix(&scaled_view, &scaled_view);
                loaded = 0;
            }

            if (!loaded)
            {
                lib_load_cull_camera(own, &scaled_view);
                loaded = 1;
            }
        }
        else if (loaded)
        {
            lib_load_cull_camera(camera, &renderer->unk4360);
            loaded = 0;
        }

        vu0_start_microprogram_b60_vf5(entry->get_bounding_sphere());
        entry->draw_bucket = 0;
        entry->needs_clipping = 0;

        if (vu0_read_vi2() == 0)
        {
            entry->draw_flags &= ~LIB_DRAW_CULLED;
        }
    }
}

/**
 * @brief Test or wait for the renderer's packets in flight.
 * @param poll Nonzero to only test; zero to wait until none is in flight.
 * @return Whether a packet is in flight (when polling).
 */
bool LibRenderer::func_004D44D0(s32 poll)
{
    if (poll)
    {
        return main_packet_busy || bucket_packet_busy || unk40ca;
    }

    TIMER0_COUNT;

    // TODO: The DMA handlers clear these flags; the wait only re-reads them through volatile accesses.
    while (*(volatile u8*)&main_packet_busy || *(volatile u8*)&bucket_packet_busy || *(volatile u8*)&unk40ca)
    {
    }

    unk40c4 = 0;
    current_count = 0;
    return 0;
}

/**
 * @brief With interrupts off, flag the renderer's display once its main packet is done.
 * @param renderer Renderer.
 */
static inline void lib_flag_display_idle(LibRenderer* renderer)
{
    LibInterruptLock interrupts;

    if (!renderer->main_packet_busy && renderer->display != 0)
    {
        renderer->display->unk3E6A = 1;
    }
}

/**
 * @brief Kick the packet queue if a main packet is waiting, then render every object in the current list that is a
 *        bucket packet with work; with none, flag the display once the main packet is done.
 */
void LibRenderer::func_004D4560()
{
    {
        LibInterruptLock interrupts;

        if (main_packet != 0)
        {
            g_packet_queue->set_enabled(0);
        }
    }

    s32 count = current_count;
    bool idle = true;

    for (s32 i = 0; i < count; i++)
    {
        LibTransformOwner* object = reinterpret_cast<LibTransformOwner**>(cursor)[i];

        if (object->build_pass == 1 && object->packet_built != 0)
        {
            bucket_packet = object;
            bucket_packet_busy = 1;
            idle = false;
            object->render();
            unk40b0 = i + 1;
        }
    }

    if (idle)
    {
        lib_flag_display_idle(this);
    }
}

/**
 * @brief Build the frame's packets: copy the texture cache to the scratchpad, build every object's packet in two
 *        passes (on VU0 while the microcode upload runs, then on the CPU with camera switches), start the objects that
 *        render their own main packet, and copy the cache back.
 */
void LibRenderer::func_004D4700()
{
    unk40d4 = g_texture_cache;
    g_texture_cache = new (EE_SCRATCHPAD) LibTextureCache;
    FlushCache(0);
    func_004D90B0(unk40d4, g_texture_cache);
    unk40cf = 1;
    s32 count = current_count;
    unk4090 = -1;
    u8 timed = 0;
    LibListObject* camera = manager->current_display;
    LibListObject* current = camera;

    {
        LibInterruptLock interrupts;
        unk40ca = 1;
    }

    for (s32 i = 0; i < count; i++)
    {
        reinterpret_cast<LibTransformOwner**>(cursor)[i]->packet_done = 0;
    }

    if (g_microcode_loader->unk06)
    {
        ee_wait_dma_condition();
        EnableDmac(D_001B6608->channel);

        for (s32 pass = 0; pass < 2; pass++)
        {
            for (s32 i = 0; i < count; i++)
            {
                if (!g_microcode_loader->unk06)
                {
                    break;
                }

                LibTransformOwner* object = reinterpret_cast<LibTransformOwner**>(cursor)[i];

                if (object->build_pass == pass && !object->packet_built)
                {
                    if (object->display_manager != 0)
                    {
                        object->build_packet(object->display_manager->current_display, light_list);
                    }
                    else
                    {
                        object->build_packet(current, light_list);
                    }

                    if (object->unk69 & 8)
                    {
                        g_texture_cache->expire_texture(object->layer);
                    }
                }
            }
        }

        LibMicrocodeLoader* loader = g_microcode_loader;

        while (*(volatile u8*)&loader->unk06)
        {
        }

        manager->submit_camera();
    }
    else
    {
        manager->submit_camera();
        ee_wait_dma_condition();
        EnableDmac(D_001B6608->channel);
    }

    lib_packet_queue_sync(g_packet_queue, 0);
    resident_sync_gs_path(g_input_system, 0, 0);

    for (s32 pass = 0; pass < 2; pass++)
    {
        for (s32 i = 0; i < count; i++)
        {
            LibTransformOwner* object = reinterpret_cast<LibTransformOwner**>(cursor)[i];

            if (object->build_pass != pass)
            {
                continue;
            }

            if (object->display_manager != 0)
            {
                LibListObject* display = object->display_manager->current_display;

                if (current != display)
                {
                    if (!object->display_manager->unk94)
                    {
                        object->display_manager->prepare_camera();
                    }

                    object->display_manager->submit_camera();
                }

                current = display;
            }
            else if (current != camera)
            {
                current = camera;

                if (!g_microcode_loader->unk06)
                {
                    manager->func_004DB0F0();
                    manager->submit_camera();
                }
            }

            if (!object->packet_built)
            {
                u8 flags = object->unk69;
                object->build_packet(current, light_list);

                if (flags & 8)
                {
                    g_texture_cache->expire_texture(object->layer);
                }
            }

            if (pass == 0 && object->packet_built)
            {
                if (!timed)
                {
                    timed = 1;
                    packet_start_time = TIMER0_COUNT;
                }

                main_packet = object;
                main_packet_busy = 1;
                object->render();
                unk408c = i + 1;
            }
        }
    }

    lib_restore_texture_cache(this);
}

/** @brief Start a frame: swap packet buffers and, with a list and a camera, build the frame's packets. */
void LibRenderer::begin_frame()
{
    g_vif0_channel->func_004D9A80(0);
    g_inverse_frame_ticks = 1.0f / g_frame_ticks;

    if (manager == 0)
    {
        lib_busy_object_wait(g_vif0_channel);
        return;
    }

    lib_busy_object_wait(g_vif0_channel);
    manager->prepare_camera();
    manager->apply_screen_step();
    unk40cb = 0;
    unk40a0 = 0;
    unk408c = 0;
    packet_ticks = 0;
    cursor = buffers[buffer_index];
    current_count = list_counts[buffer_index];
    buffer_index ^= 1;
    main_packet = 0;
    packet_start_time = 0;

    if (current_count != 0 && manager->current_display != 0)
    {
        D_001B65C8 = display->func_004DBCA0(0);
        unk40b0 = 0;
        func_004D4700();
        func_004D4560();
    }

    unk40ca = 0;
}

/** @brief Destroy the passes, buffers and member objects, then the list. */
LibRenderer::~LibRenderer()
{
    delete[] unk43d4;

    for (s32 i = 0; i < LIB_DRAW_LAYER_COUNT; i++)
    {
        delete[] unk43d8[i];
        cameras[i]->destroy();
    }

    frame_capture->destroy();
    unk445c->destroy();
    unk4460->destroy();
    blur_pass->destroy();
    glow_pass->destroy();
    extra->destroy();
    delete[] unk7c;
}

LibUpdateListObject::~LibUpdateListObject()
{
}

// TODO: These two inline the whole base chain down to LibLink, which the unit's default depth stops short of, but
// level=7 for the whole unit breaks lib_list_add_chain_kind_offsets. I don't know yet what the real setting was.
#pragma push
#pragma inline_depth(7)

LibClass178C00::~LibClass178C00()
{
}

LibClass178B70::~LibClass178B70()
{
}
#pragma pop

extern s16 D_004ED300[11];

/**
 * @brief Build the renderer's members, passes and per-layer cameras, then draw on a display.
 * @param target Display to draw on.
 */
LibRenderer::LibRenderer(LibDisplay* target)
{
    light_list = 0;
    manager = 0;
    bucket_packet_busy = 0;
    main_packet_busy = 0;
    unk40ca = 0;
    unk40b4 = 0;
    unk40c4 = 0;
    fade_distance = 0.25f;
    unk40ce = 1;
    unk40cc = 0;
    unk40cd = 0;
    sphere_buffer = 0;
    unk40d2 = 0;
    box_cull_enabled = 1;
    buffer_index = 0;
    list_counts[0] = 0;
    list_counts[1] = 0;
    visible_count = 0;
    unk7c = new (0) u8[0x2000];
    cursor = 0;
    u32 address = 0x70000000;

    for (s32 i = 0; i < 11; i++)
    {
        buckets[i] = reinterpret_cast<LibTransformOwner**>(address);
        address += D_004ED300[i] * 4;
    }

    frame_capture = new (0) LibFrameCapturePass(target);
    unk445c = reinterpret_cast<LibRendererPass*>(new (0) LibClass1747C0);
    unk4460 = reinterpret_cast<LibRendererPass*>(new (0) LibClass172750);
    blur_pass = reinterpret_cast<LibRendererPass*>(new (0) LibBlurPass);
    glow_pass = reinterpret_cast<LibRendererPass*>(new (0) LibGlowPass);
    extra = reinterpret_cast<LibRendererExtra*>(new (0) LibClass1727E0);
    unk43d4 = 0;

    for (s32 layer = 0; layer < LIB_DRAW_LAYER_COUNT; layer++)
    {
        cameras[layer] = new (0) LibCamera(target);
    }

    memset(layers, 0, sizeof(layers));

    for (s32 layer = 0; layer < LIB_DRAW_LAYER_COUNT; layer++)
    {
        unk43d8[layer] = 0;
        cameras[layer]->horizontal_fov = 0.7853982f;
        cameras[layer]->set_centre(2048.0f, 2048.0f);
        cameras[layer]->width_scale = 1.0f;
        cameras[layer]->centre_depth_scale = 1.0f;
        cameras[layer]->skip_state_packet = 1;
        unk8770[layer].layer = layer + 1;
        unk5770[layer].layer = layer + 1;
    }

    set_display(target);
    FlushCache(0);
}

/** @brief Forget the owning list, then destroy through the base. */
void LibClass178B70::destroy()
{
    owner = 0;
    LibTransformOwner::destroy();
}

/** @brief Forget the owning list, then destroy through the base. */
void LibClass178C00::destroy()
{
    owner = 0;
    LibTransformOwner::destroy();
}

LibFramePassList::~LibFramePassList()
{
}

/**
 * @brief Return the list kind.
 * @return Ten.
 */
s32 LibFramePassList::get_default_list_kind()
{
    return 10;
}

/** @brief Do nothing. */
void LibRenderer::func_slot38()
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

void lib_busy_object_wait(LibBusyObject* object);

s32 lib_packet_queue_sync(LibPacketQueue* queue, s32 flag);

