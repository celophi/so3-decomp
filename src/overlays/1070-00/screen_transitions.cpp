#include "include_asm.h"
#include "overlays/1070-00/debug_build.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/grid_emitter.h"
#include "main/resident_data.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/follow_camera.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "vu0.h"
#include "overlays/1067-00/script_windows.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/camera_context.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/moving_widget_inlines.h"
#include "overlays/lib/widget_aggregate_inlines.h"
#include "overlays/lib/message_window_inlines.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/marker_widget_inlines.h"
#include "overlays/lib/selection_box_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "overlays/lib/string_label_inlines.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/message_window.h"
#include "overlays/1067-00/event_shapes.h"
#include "overlays/lib/save_data.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "angle.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/screen_transitions.h"
#include "ee.h"
#include "overlays/lib/image_capture.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transitions.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/color_fade.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/script_party_commands.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/status_damage.h"
#include "main/utility.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/code_widgets.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/character.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/model.h"
#include "main/sound.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "overlays/lib/depth_of_field.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/script_inventor_commands.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/lib/sound_effects.h"
#include "overlays/lib/system_settings.h"
#include "overlays/1067-00/field_script.h"
#include "overlays/1067-00/paired_actors.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/movie_player.h"
#include "types.h"

/** One 64-pixel strip of a screen capture, allocated from the field heap; vtable 0x152560. */
class FieldScreenStrip : public LibImageCapture
{
public:
    /** @brief Set the capture's type. */
    FieldScreenStrip()
    {
        type_id = 0x400D;
    }

    /**
     * @brief Allocate storage from the field heap.
     * @param size Size in bytes.
     * @return Storage.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    virtual ~FieldScreenStrip();

    u8 unk210[0x10];
};

extern const char g_fld_fader_cpp_name[];

/** @brief Destroy the packet. */
inline FieldColorTransition::~FieldColorTransition()
{
    delete packet;
    packet = 0;
}

/** @brief Free the buffer and release the transition's texture. */
FieldTextureTransition::~FieldTextureTransition()
{
    ::operator delete(buffer);
    buffer = 0;
    g_texture_cache->release_texture(0x4A6F686E, 0x40);
}

/**
 * @brief Return the list kind the transition is added to.
 * @return Always 3.
 */
s32 FieldColorTransition::get_default_list_kind()
{
    return 3;
}

/** @brief Use the transition's own draw bucket. */
void FieldColorTransition::set_default_draw_bucket()
{
    draw_bucket = draw_bucket_default;
}

/** @brief Allocate the transition's packet from the field context's heap. */
void FieldTextureTransition::allocate_packet()
{
    void* heap = resident_exchange_allocation_heap(g_field_context_ref->context->field_heap);
    packet = new (616, g_fld_fader_cpp_name) LibPacketBuffer(0x100);
    resident_exchange_allocation_heap(heap);

    if (!packet)
    {
        debug_report_error(620, g_fld_fader_cpp_name, 0xA03C, 0, 0, 0, 0);
        return;
    }
}

/**
 * @brief Finish the transition's packet.
 * @param arg Unused.
 */
void FieldTextureTransition::on_notify(void* arg)
{
    lib_finish_packet(this);
}

/** @brief Clear the field object's link to this transition. */
void FieldTextureTransition::unlink()
{
    FieldDisplayScript* script = g_field_context_ref->context->script;

    if (this == script->texture_transition)
    {
        script->texture_transition = 0;
    }
}

/** @brief Mark the transition drawn and queue its packet chunks, with the completion callback on the last one. */
void FieldTextureTransition::render()
{
    FieldTransitionChunk* chunk = chunks;
    u32* extra = extra_packets;

    dma_pending = 1;

    for (s32 i = 0; i < chunk_count; i++)
    {
        if (i < extra_count)
        {
            if (!g_packet_queue->enqueue(LIB_PACKET_SEND_CHAIN, 0, reinterpret_cast<const void*>(*extra), 0, 0))
            {
                debug_record_missing_number(g_field_context_ref->context->debug_state, 100, 0, reinterpret_cast<void*>(i));
            }

            extra++;
        }

        if (!g_packet_queue->enqueue(LIB_PACKET_SEND, 0, reinterpret_cast<const void*>(chunk->address & 0x0FFFFFFF), chunk->size, 0))
        {
            debug_record_missing_number(g_field_context_ref->context->debug_state, 100, 1, reinterpret_cast<void*>(i));
        }

        chunk++;
    }

    if (!g_packet_queue->enqueue(LIB_PACKET_SEND, 0, reinterpret_cast<const void*>(chunk->address & 0x0FFFFFFF), chunk->size, static_cast<FieldCallback*>(this)))
    {
        debug_record_missing_number(g_field_context_ref->context->debug_state, 100, 2, 0);
    }
}

/**
 * @brief Blend the colour for the time so far and advance the transition; once it is over, restart a two-way
 * transition or destroy a finished one.
 */
void FieldColorTransition::update()
{
    if (g_field_context_ref->context->state_flags.battle_starting)
    {
        destroy();
        return;
    }

    color = 0;

    if (duration == 0.0)
    {
        color = end_color;
    }
    else
    {
        for (s32 shift = 0; shift < 32; shift += 8)
        {
            s32 from = (start_color >> shift) & 0xFF;
            s32 to = (end_color >> shift) & 0xFF;
            color |= (s32)(from + elapsed * (to - from) / duration) << shift;
        }
    }

    if (elapsed < duration)
    {
        float step = fixed_step ? 1.0f : g_frame_ticks;

        if (start_delay > 0.0f)
        {
            start_delay -= step;
        }
        else
        {
            elapsed += step;
        }
    }
    else if ((mode == TRANSITION_STRIP || mode == TRANSITION_FAN) && !done)
    {
        done = 1;
        elapsed = 0.0f;
        color = start_color;
    }
    else if ((end_color & 0xFF000000) != 0x80000000)
    {
        destroy();
        return;
    }
}

/** Screen strip in the transition's buffer: its texture request, its upload packet and its pixels. */
struct FieldCaptureStrip
{
    u16 width;
    u16 height;
    s32 size;
    u8 unk08[0x18];
    u64 bitbltbuf;
    u8 unk28[0x58];
    u8 pixels[0x10];
};

#pragma push
#pragma inline_depth(6)
/**
 * @brief Draw the captured screen strips once the capture has been sent: upload each strip's pixels through the DMA
 *        chain and draw it as a sprite, then add the state packet and close the last chunk.
 * @param matrix View matrix; unused.
 * @param context Packet building context; unused.
 */
void FieldTextureTransition::build_packet(const void* matrix, void* context)
{
    packet_built = 0;
    dma_pending = 0;

    if (!packet)
    {
        return;
    }

    if (capture_state < 2 || !(capture_frame + 1 < g_field_context_ref->context->update_count) || !buffer)
    {
        return;
    }

    chunk_count = 0;
    extra_count = 0;
    // TODO: only the byte-offset address keeps this separate from the other uses of chain, as the game has it.
    chain_cursor = reinterpret_cast<u64*>(reinterpret_cast<u32>(reinterpret_cast<u8*>(this) + 0x140) | UNCACHED_SEGMENT);
    resident_packet_rewind(packet);
    chunks[chunk_count].address = reinterpret_cast<u32>(resident_packet_reserve(packet, 0));
    packet->unk15 = 1;
    resident_packet_set_alpha_2(packet, g_normal_blend_alpha[0]);
    u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 5));

    if (!cursor)
    {
        return;
    }

    cursor[0] = GIF_TAG_NREG(1) | GIF_TAG_EOP | 5;
    reinterpret_cast<GsGifTag*>(cursor)->fields.register0 = GIF_REGISTER_AD;
    cursor[2] = 1;
    cursor[3] = 0x15;
    cursor[4] = 0x356;
    cursor[5] = GS_REGISTER_PRIM;
    cursor[6] = color;
    cursor[7] = GS_REGISTER_RGBAQ;
    cursor[8] = 0x30000;
    cursor[9] = GS_REGISTER_TEST_2;
    cursor[10] = g_display->get_depth_buffer(0) | (1ULL << 32);
    cursor[11] = GS_REGISTER_ZBUF_2;
    resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor + 12));
    u32 texture = g_texture_cache->find_texture(
        reinterpret_cast<LibImageInfo*>((reinterpret_cast<u32>(buffer) + 0x7F) & ~0x7F), 0x4A6F686E, 0x40, 0xFF,
        0, 1, 0);

    if (texture < 2)
    {
        g_texture_cache->release_unstamped();
        texture = g_texture_cache->find_texture(
            reinterpret_cast<LibImageInfo*>((reinterpret_cast<u32>(buffer) + 0x7F) & ~0x7F), 0x4A6F686E, 0x40,
            0xFF, 0, 1, 0);

    }

    if (texture > 1)
    {
        texture_address = texture;
    }
    else
    {
        debug_report_error(504, g_fld_fader_cpp_name, 0xA129, texture, 0, 0, 0);
        return;
    }

    float scale_x;
    float scale_y;
    g_display->get_area_scale(&scale_x, &scale_y);
    FieldCaptureStrip* strip =
        reinterpret_cast<FieldCaptureStrip*>((reinterpret_cast<u32>(buffer) + 0x7F) & ~0x7F);
    s32 i;
    s32 left = 0x800 - g_display->display_area.width / 2;
    s32 top = 0x800 - g_display->display_area.height / 2;

    for (i = 0; i < strip_count; i++)
    {
        if ((((reinterpret_cast<u32>(chain_cursor) & 0x0FFFFFFF) - reinterpret_cast<u32>(chain)) >> 4) < 0x7E)
        {
            u32 upload = reinterpret_cast<u32>(lib_ring_push_packet(
                g_texture_upload_ring, reinterpret_cast<const LibRingPacket*>(strip),
                ((s64)strip->bitbltbuf & ~(0x3FFFLL << 32)) | ((s64)((u64)texture_address >> 6) << 32)));
            s32 blocks = (strip->size + 15) / 16;
            *chain_cursor = DMA_TAG(7, DMA_TAG_ID_REF, upload + 0x10);
            chain_cursor += 2;
            *chain_cursor = DMA_TAG(blocks, DMA_TAG_ID_REF, strip->pixels);
            chain_cursor += 2;
            *chain_cursor = DMA_TAG(0, DMA_TAG_ID_END, 0);
            chain_cursor += 2;
            extra_packets[extra_count] = reinterpret_cast<u32>(chain_cursor - 6) & 0x0FFFFFFF;
            extra_count++;
        }

        resident_packet_add_register(packet, GS_REGISTER_TEXFLUSH, 0);
        resident_packet_set_tex0_2(packet, g_texture_cache->entries[g_texture_cache->slot_entries[0xFF]].tex0);
        cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 4));

        if (!cursor)
        {
            return;
        }

        reinterpret_cast<GsGifTag*>(cursor)->tag = GIF_TAG_NREG(4) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
        reinterpret_cast<GsGifTag*>(cursor)->registers = 0;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register0 = GIF_REGISTER_UV;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register1 = GIF_REGISTER_XYZ2;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register2 = GIF_REGISTER_UV;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register3 = GIF_REGISTER_XYZ2;
        cursor[2] = 0x80008;
        cursor[3] = ((u64)g_screen_overlay_depth << 32) | (((s64)(top * 16) << 16) | ((left + i * 0x40) * 16));
        cursor[4] = (s32)((strip->width * 16 + 8) | ((strip->height * 16 - 8) << 16));
        cursor[5] = ((u64)g_screen_overlay_depth << 32) | (((left + (i + 1) * 0x40) * 16) | ((s64)((strip->height + top) * 16 - 8) << 16));
        cursor[6] = 0x8000;
        cursor[7] = 0;
        resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor + 8));
        // TODO: the two spellings of the end address keep it out of a common subexpression, as the game has it.
        u32 size = (reinterpret_cast<u32>(cursor + 8) - chunks[chunk_count].address) >> 4;
        chunks[chunk_count++].size = size;
        chunks[chunk_count].address = reinterpret_cast<u32>(cursor) + 0x40;
        strip = reinterpret_cast<FieldCaptureStrip*>(reinterpret_cast<u8*>(strip) + (strip_size & ~0xF));
    }

    add_drawing_state();
    cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 0));
    cursor[0] = GIF_TAG_EOP;
    cursor[1] = 0;
    resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor + 2));
    // TODO: the no-op cast makes the compiler load the start address before computing the end, as the game does.
    chunks[chunk_count].size = (reinterpret_cast<u32>(cursor + 2) - static_cast<u32>(chunks[chunk_count].address)) >> 4;
    packet_built = 1;
}
#pragma pop

#pragma push
#pragma inline_depth(6)
/** @brief Capture the screen into the buffer in 64-pixel strips, then run the transition once they're stored. */
void FieldTextureTransition::update()
{
    switch (capture_state)
    {
    case 0:
        if (elapsed < 0.0f && buffer && (g_field_context_ref->context->render_count & 1))
        {
            float scale_x;
            float scale_y;
            g_display->get_area_scale(&scale_x, &scale_y);
            u8* texture = reinterpret_cast<u8*>((reinterpret_cast<u32>(buffer) + 0x7F & ~0x7F) | 0x20000000);
            u32 image_size = (strip_size - 0x80) >> 4;

            for (s32 i = 0; i < strip_count; i++)
            {
                LibImageInfo* request = reinterpret_cast<LibImageInfo*>(texture);
                u64* packet = reinterpret_cast<u64*>(texture);
                memset(texture, 0, 0x80);
                request->width = 0x40;
                request->height = (u32)(1.0f + 224.0f * scale_y);
                request->psm = 0;
                request->data_size = strip_size - 0x80;
                request->width_log2 = 6;
                request->height_log2 = 9;
                packet[2] = GIF_TAG_NREG(1) | 4;
                reinterpret_cast<GsGifTag*>(packet + 2)->fields.register0 = GIF_REGISTER_AD;
                packet[4] = 0x10000ULL << 32;
                packet[5] = GS_REGISTER_BITBLTBUF;
                packet[6] = 0;
                packet[7] = GS_REGISTER_TRXPOS;
                packet[8] = (u64)(448.0f * scale_y / 2.0f) << 32 | 0x40;
                packet[9] = GS_REGISTER_TRXREG;
                packet[10] = 0;
                packet[11] = GS_REGISTER_TRXDIR;
                packet[14] = (s64)(s32)image_size | (GIF_TAG_EOP | GIF_TAG_FLG_IMAGE | GIF_TAG_NREG(1));
                captures[i] = new FieldScreenStrip;

                if (captures[i])
                {
                    captures[i]->default_draw_bucket = capture_draw_bucket;
                    captures[i]->build_pass = 1;
                    lib_image_capture_store(captures[i], texture + 0x80, g_display->buffers[0].environment.context1.frame.base_pointer << 5, strip_count, 0,
                                            i * 0x40, 0, request->width, request->height);
                    static_cast<LibRenderer*>(g_renderer)->append_node(captures[i], -1);
                }

                texture += strip_size & ~0xF;
            }

            color = start_color;
            capture_state = 1;
            capture_frame = g_field_context_ref->context->update_count;
        }

        return;
    case 1:
        if (capture_frame + 1 >= g_field_context_ref->context->update_count)
        {
            return;
        }

        capture_state = 2;

        for (s32 i = 0; i < strip_count; i++)
        {
            if (captures[i])
            {
                captures[i]->destroy();
                captures[i] = 0;
            }
        }
    }

    FieldColorTransition::update();
}
#pragma pop

#pragma push
#pragma inline_depth(6)
/**
 * @brief Start the transition.
 * @param from_color Starting colour.
 * @param to_color Unused.
 * @param duration Time the transition runs for.
 * @param mode TRANSITION_* shape.
 * @param blend Unused.
 * @param angle Strip rotation, or the fan centre's horizontal offset.
 * @param offset_y The fan centre's vertical offset.
 * @return Nonzero when the transition started.
 */
s32 FieldTextureTransition::start(u32 from_color, u32 to_color, float duration, s8 mode, u32 blend, float angle, float offset_y)
{
    float scale_x;
    float scale_y;

    color = from_color;
    this->duration = duration;
    this->mode = mode;
    this->angle = angle;
    this->offset_y = offset_y;
    capture_state = 0;
    elapsed = 0.0f;
    elapsed = -1.0f;
    blend_mode = 0;
    start_color = 0x80808080;
    end_color = 0;
    g_display->get_area_scale(&scale_x, &scale_y);
    strip_size = ((s32)(224.0f * scale_y + 1.0f) * 256 + 0xFF) & ~0x7F;
    strip_count = (((u32)(640.0f * scale_x) + 0x3F) & ~0x3F) >> 6;
    buffer = lib_allocate_highest(strip_count * strip_size + 0x80, 0);

    if (buffer == 0)
    {
        debug_record_missing_number(g_field_context_ref->context->debug_state, 0x63, 0, 0);
        return 0;
    }

    start_delay = 4.0f;
    return 1;
}
#pragma pop

#pragma push
#pragma inline_depth(6)
/** @brief Clear the timers and mode, cover the whole screen and allocate the packet. */
inline void FieldColorTransition::reset()
{
    color = 0;
    elapsed = 0.0f;
    mode = 0;
    draw_bucket_default = 9;
    s32 half_width = g_display->display_area.width / 2;
    s32 half_height = g_display->display_area.height / 2;
    rect.y = 0;
    rect.x = 0;
    rect.width = half_width + half_width;
    rect.height = half_height + half_height;
    depth = g_screen_overlay_depth - 0x3F;
    allocate_packet();
}

/** @brief Reset as the base does, one step deeper, without a buffer. */
void FieldTextureTransition::reset()
{
    FieldColorTransition::reset();
    depth = g_screen_overlay_depth - 0x3E;
    buffer = 0;
    texture_address = 0;
}
#pragma pop

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma inline_depth(6)
/** @brief Clear the attached objects and the buffer. */
FieldTextureTransition::FieldTextureTransition()
{
    type_id = 0x400A;
    draw_bucket_default = 10;
    LibVector4 origin;
    origin.w = 1.0f;
    origin.x = 0.0f;
    origin.y = 0.0f;
    origin.z = g_screen_overlay_depth;
    set_translation_vector(&origin);
    capture_state = 0;
    buffer = 0;

    for (s32 i = 0; i < 16; i++)
    {
        captures[i] = 0;
    }

    capture_draw_bucket = 8;
    FlushCache(0);
}
#pragma pop

/**
 * @brief Report whether a screen transition is still running: strip and fan transitions run until their second
 * half is done, others until the elapsed time reaches the duration.
 * @param transition Screen transition.
 * @return One while running, zero otherwise.
 */
s32 is_transition_running(FieldColorTransition* transition)
{
    if ((transition->mode == TRANSITION_STRIP || transition->mode == TRANSITION_FAN) && transition->done == 0)
    {
        return 1;
    }

    if (transition->elapsed >= transition->duration)
    {
        return 0;
    }

    return 1;
}

/**
 * @brief Finish the transition's packet.
 * @param arg Unused.
 */
void FieldColorTransition::on_notify(void* arg)
{
    lib_finish_packet(this);
}

/** GIF A+D packet with the transition's texture, blend, test and depth buffer state. */
struct FieldTransitionStatePacket
{
    GsGifTag tag;
    GsRegisterValue registers[7];
};

/**
 * @brief Add the drawing state packet to the transition's packet: TEXFLUSH, TEXCLUT, TEX1_2, ALPHA_2, TEST_2, TEXA
 * and the display's depth buffer as ZBUF_2.
 */
void FieldColorTransition::add_drawing_state()
{
    FieldTransitionStatePacket* state =
        reinterpret_cast<FieldTransitionStatePacket*>(resident_packet_reserve(packet, 8));

    if (state == 0)
    {
        return;
    }

    state->tag.tag = GIF_TAG_NREG(1) | GIF_TAG_EOP | 7;
    state->tag.registers = 0;
    state->tag.fields.register0 = GIF_REGISTER_AD;
    state->registers[0].data = 1;
    state->registers[0].address = GS_REGISTER_TEXFLUSH;
    state->registers[1].data = 4;
    state->registers[1].address = GS_REGISTER_TEXCLUT;
    state->registers[2].data = 0x61;
    state->registers[2].address = GS_REGISTER_TEX1_2;
    state->registers[3].data = 0x44;
    state->registers[3].address = GS_REGISTER_ALPHA_2;
    state->registers[4].data = 0x5000D;
    state->registers[4].address = GS_REGISTER_TEST_2;
    state->registers[5].data = 0x8000008080ULL;
    state->registers[5].address = GS_REGISTER_TEXA;
    state->registers[6].data = g_display->get_depth_buffer(0);
    state->registers[6].address = GS_REGISTER_ZBUF_2;
    resident_packet_align_cursor(packet, reinterpret_cast<u8*>(state + 1));
}

/** @brief Mark the transition drawn and submit its packet. */
void FieldColorTransition::render()
{
    dma_pending = 1;
    resident_packet_submit(packet, static_cast<FieldCallback*>(this));
}

/**
 * @brief Get the ALPHA_2 table entry for the start flag's blend mode.
 * @param mode Blend mode.
 * @return Table entry, or the mode itself when it has no entry of its own.
 */
static inline s8 blend_mode_index(s8 mode)
{
    switch (mode)
    {
    case 0:
        return 2;
    case 1:
        return 7;
    case 2:
        return 1;
    }

    return mode;
}

#pragma push
#pragma inline_depth(6)
/**
 * @brief Build the transition's packet: a full-screen rectangle (mode 0), a strip over the corner points (mode 1) or
 * a fan out of the centre (mode 2), blended by the start flag's ALPHA_2 mode.
 * @param matrix Unused transform.
 * @param context Draw context.
 */
void FieldColorTransition::build_packet(const void* matrix, void* context)
{
    LibScreenBounds bounds;
    u32 inner;
    u32 outer;

    packet_built = 0;
    dma_pending = 0;

    if (!packet)
    {
        return;
    }

    if (g_field_context_ref->context->debug_state->options_locked == 1)
    {
        return;
    }

    resident_packet_rewind(packet);
    LibPacketBuffer* buffer = packet;
    buffer->unk15 = 1;
    add_drawing_state();
    LibDisplay* display = g_display;
    bounds.left = 0x800 - display->display_area.width / 2;
    bounds.top = 0x800 - display->display_area.height / 2;
    bounds.right = display->display_area.width / 2 + 0x800;
    bounds.bottom = display->display_area.height / 2 + 0x800;
    rect.y = 0;
    rect.x = 0;
    rect.width = bounds.right - bounds.left;
    rect.height = bounds.bottom - bounds.top;
    s8 blend = blend_mode_index(blend_mode);
    resident_packet_set_alpha_2(packet, g_blend_mode_alphas[blend]);

    if (mode == TRANSITION_STRIP || mode == TRANSITION_FAN)
    {
        if (!done)
        {
            inner = color;
            outer = start_color;
        }
        else
        {
            inner = end_color;
            outer = color;
        }
    }

    u32 z = depth + index;

    switch (mode)
    {
    case TRANSITION_FULL_SCREEN:
    {
        u32 fill = color;
        resident_packet_add_rectangle(packet, rect.x, rect.y, rect.width, rect.height, z, fill);
        break;
    }
    case TRANSITION_STRIP:
    {
        u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 6));

        if (!cursor)
        {
            return;
        }

        *reinterpret_cast<s64*>(cursor) = static_cast<s64>(GIF_TAG_NREG(10) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1);
        cursor++;
        cursor[0] = 0;
        GsGifTag* tag = reinterpret_cast<GsGifTag*>(cursor - 1);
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
        cursor++;
        *cursor = 0x24C;
        cursor++;
        *reinterpret_cast<u32*>(cursor) = inner;
        cursor++;
        *cursor = (u64)z << 32 | ((s64)((corners[0].x + 0x800) << 4) | (s64)((corners[0].y + 0x800) << 4) << 16);
        cursor++;
        *reinterpret_cast<u32*>(cursor) = outer;
        cursor++;
        *cursor = (u64)z << 32 | ((s64)((corners[1].x + 0x800) << 4) | (s64)((corners[1].y + 0x800) << 4) << 16);
        cursor++;
        *reinterpret_cast<u32*>(cursor) = inner;
        cursor++;
        *cursor = (u64)z << 32 | ((s64)((corners[3].x + 0x800) << 4) | (s64)((corners[3].y + 0x800) << 4) << 16);
        cursor++;
        *reinterpret_cast<u32*>(cursor) = outer;
        cursor++;
        *cursor = (u64)z << 32 | ((s64)((corners[2].x + 0x800) << 4) | (s64)((corners[2].y + 0x800) << 4) << 16);
        cursor++;
        resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));
        break;
    }
    case TRANSITION_FAN:
    {
        u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 0x16));

        if (!cursor)
        {
            return;
        }

        float step_angle = 0.0f;
        float spread_x = ee_abs(angle);
        float spread_y = ee_abs(offset_y);

        for (s32 i = 0; i < 18; i++)
        {
            switch (i)
            {
            case 0:
            {
                cursor[0] = GIF_TAG_NREG(6) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
                cursor++;
                cursor[0] = 0;
                GsGifTag* tag = reinterpret_cast<GsGifTag*>(cursor - 1);
                tag->fields.register0 = GIF_REGISTER_PRIM;
                tag->fields.register1 = GIF_REGISTER_RGBAQ;
                tag->fields.register2 = GIF_REGISTER_XYZ2;
                tag->fields.register3 = GIF_REGISTER_RGBAQ;
                tag->fields.register4 = GIF_REGISTER_XYZ2;
                tag->fields.register5 = GIF_REGISTER_NOP;
                cursor++;
                *cursor = 0x24D;
                cursor++;
                *reinterpret_cast<u32*>(cursor) = inner;
                cursor++;
                *cursor = (u64)z << 32 | ((s64)(((s32)angle + 0x800) << 4) | (s64)(((s32)offset_y + 0x800) << 4) << 16);
                cursor++;
                continue;
            }
            case 2:
            {
                cursor++;
                cursor[0] = GIF_TAG_NREG(2) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 8;
                cursor++;
                cursor[0] = 0;
                GsGifTag* tag = reinterpret_cast<GsGifTag*>(cursor - 1);
                tag->fields.register0 = GIF_REGISTER_RGBAQ;
                tag->fields.register1 = GIF_REGISTER_XYZ2;
                cursor++;
                break;
            }
            case 10:
            {
                cursor[0] = GIF_TAG_NREG(2) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 8;
                cursor++;
                cursor[0] = 0;
                GsGifTag* tag = reinterpret_cast<GsGifTag*>(cursor - 1);
                tag->fields.register0 = GIF_REGISTER_RGBAQ;
                tag->fields.register1 = GIF_REGISTER_XYZ2;
                cursor++;
                break;
            }
            }

            *reinterpret_cast<u32*>(cursor) = outer;
            cursor++;
            *cursor = (u64)z << 32 | ((s64)(s32)(16.0f * (angle + ((s32)((0.9375f * rect.width + spread_x) * lib_cosine(step_angle)) + 0x800))) |
                                      (s64)(s32)(16.0f * (offset_y + ((s32)((0.9375f * rect.height + spread_y) * -lib_sine(step_angle)) + 0x800))) << 16);
            step_angle += 0.3926991f;
            cursor++;
        }

        resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));
        break;
    }
    default:
        break;
    }

    packet_built = 1;
}
#pragma pop

/** @brief Clear this transition's slot in the field object's link table when it still holds the transition. */
void FieldColorTransition::unlink()
{
    FieldColorTransition** links = g_field_context_ref->context->script->effects.transitions;
    FieldColorTransition** link = &links[index];

    if (this == *link)
    {
        *link = 0;
    }
}

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma inline_depth(6)
/**
 * @brief Start the transition.
 * @param from_color Start colour.
 * @param to_color End colour; an alpha of 0x80 keeps the transition on screen once it is over.
 * @param duration Time the transition runs for.
 * @param mode TRANSITION_* shape.
 * @param blend Blend mode index (0 to 2 pick ALPHA_2 entries 2, 7 and 1).
 * @param angle Strip rotation, or the fan centre's horizontal offset.
 * @param offset_y The fan centre's vertical offset.
 * @return Always 1.
 */
s32 FieldColorTransition::start(u32 from_color, u32 to_color, float duration, s8 mode, u32 blend, float angle, float offset_y)
{
    color = from_color;
    this->duration = duration;
    this->mode = mode;
    this->angle = angle;
    this->offset_y = offset_y;
    done = 0;
    elapsed = 0.0f;
    depth = g_screen_overlay_depth - 0x3F;
    draw_bucket_default = 9;
    elapsed = 0.0f;
    blend_mode = blend;
    color = from_color;
    start_color = from_color;
    end_color = to_color;

    if (this->mode == TRANSITION_STRIP)
    {
        this->duration /= 2.0f;
        float corner_angle = 2.3561945f + this->angle;

        for (s32 i = 0; i < 4; i++)
        {
            corners[i].x = (s32)(1.5f * (0.75f * rect.width) * lib_cosine(corner_angle));
            corners[i].y = (s32)(1.5f * (0.75f * rect.height) * -lib_sine(corner_angle));
            corner_angle += 1.5707964f;
        }
    }

    start_delay = 5.0f;
    return 1;
}
#pragma pop

/** @brief Allocate the transition's packet from the field context's heap. */
void FieldColorTransition::allocate_packet()
{
    void* heap = resident_exchange_allocation_heap(g_field_context_ref->context->field_heap);
    packet = new (54, g_fld_fader_cpp_name) LibPacketBuffer(0x80);
    resident_exchange_allocation_heap(heap);

    if (!packet)
    {
        debug_report_error(58, g_fld_fader_cpp_name, 0xA03C, 0, 0, 0, 0);
        return;
    }
}

#pragma push
#pragma inline_depth(6)
/** @brief Clear the rectangle and corner points, reset the transition and place it at the screen depth. */
FieldColorTransition::FieldColorTransition()
{
    build_pass = 1;
    draw_flags = 0x400;
    type_id = 0x4004;
    start_delay = 0.0f;
    index = 0;
    reset();
    LibVector4 origin;
    origin.x = 0.0f;
    origin.w = 1.0f;
    origin.y = 0.0f;
    origin.z = g_screen_overlay_depth;
    set_translation_vector(&origin);
    fixed_step = 0;
    FlushCache(0);
}
#pragma pop

/** @brief Destroy the capture. */
FieldScreenStrip::~FieldScreenStrip()
{
}

/** @brief Use the capture's own draw bucket. */
void LibImageCapture::set_default_draw_bucket()
{
    draw_bucket = default_draw_bucket;
}
