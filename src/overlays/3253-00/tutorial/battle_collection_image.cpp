#include "overlays/3253-00/outside_functions.h"
#include "overlays/1070-00/debug_build.h"
#include "overlays/lib/image_capture.h"
#include "overlays/lib/model_base.h"
#include "overlays/lib/render_channels.h"

extern s32 D_3DEC00[];

s32 func_004DBC70(void* object0);

/** @brief After the delay, write the clock, the trophy's key and the captured picture in gray into the record. */
void BattleTrophyRecorder::update()
{
    if (delay != 0)
    {
        delay--;
        return;
    }

    ResidentClock clock;
    resident_archive_get_clock(g_resource_archive, &clock);

    if (clock.status == 0)
    {
        record->clock = clock;
    }
    else
    {
        clock.year = 3;
        clock.month = 2;
        clock.day = 0x1B;
        clock.hour = 0xC;
        clock.status = 0;
        clock.minute = 0;
        clock.second = 0;
        record->clock = clock;
    }

    LibSystemSettings* settings = (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_SYSTEM_SETTINGS);
    s32 key = settings->trophy_flags.trophy_key ^ 0x23DACE93;
    s32 entry = D_3DEC00[trophy] ^ 0x943FED16;
    record->trophy_key = entry ^ key;

    u8* out = record->shades;
    u16 bits = 0;
    s32 bit_count = 0;
    u16* pixels = (u16*)capture->pixels;

    for (s32 row = 0; row < 0x60; row++)
    {
        for (s32 column = 0; column < 0x40; column++)
        {
            u16 pixel = *pixels++;
            s32 red = pixel & 0x1F;
            s32 green = (pixel >> 5) & 0x1F;
            s32 blue = (pixel >> 10) & 0x1F;
            u16 level = (red * 3 + green * 6 + blue) / 10;
            u16 shifted = level << bit_count;
            bits |= shifted;

            bit_count += 5;

            if (bit_count >= 8)
            {
                *out++ = bits;
                bit_count -= 8;
                bits >>= 8;
            }
        }
    }

    if (bit_count != 0)
    {
        *out = bits;
    }

    lib_trophy_record_encode(record);
    lib_object_detach_owner(capture);
    capture->destroy();
    capture = 0;
    lib_object_detach_owner(this);
    destroy();
}

/** @brief Destroy the recorder. */
BattleTrophyRecorder::~BattleTrophyRecorder()
{
}

/**
 * @brief Set up the task; it starts one frame after the delay.
 * @param capture Object that captures the picture.
 * @param record Record to write.
 * @param trophy Number of the trophy.
 * @param delay Frames to wait.
 */
BattleTrophyRecorder::BattleTrophyRecorder(BattleScreenCapture* capture, BattleTrophyNotice* record, s32 trophy, s32 delay)
{
    this->capture = capture;
    this->record = record;
    this->delay = delay + 1;
    this->trophy = trophy;
}

/**
 * @brief Finish the packet.
 * @param argument Notification value; unused.
 */
void BattleScreenCapture::on_packet_complete(u32 argument)
{
    lib_finish_packet(this);
}

/** @brief Submit the packet that copies the screen. */
void BattleScreenCapture::render()
{
    dma_pending = 1;
    resident_packet_submit(packet, (LibDmaCallbacks*)this);
}

/**
 * @brief After the delay, build the packet that shrinks part of the screen to 64 by 96 pixels and store the result in memory.
 * @param matrix Matrix that projects the followed position to the screen.
 * @param context Drawing context; unused.
 */
void BattleScreenCapture::build_packet(const void* matrix, void* context)
{
    if (delay != 0)
    {
        delay--;
        return;
    }

    if (follows_position != 0)
    {
        FieldVec4A screen;
        lib_load_camera_screen_matrix((const LibCamera*)matrix);
        vu0_wait_microprogram();
        vu0_start_microprogram_vf5(&position);
        vu0_wait_microprogram();
        vu0_store_vf6(&screen);
        s32 width = this->width;
        s32 height = this->height;
        this->left = 16.0f * screen.x - 28672.0f - width / 2;
        this->top = 16.0f * screen.y - 29440.0f - height / 2;
        this->left = ee_movn(this->left, 0, this->left < 0);
        this->top = ee_movn(this->top, 0, this->top < 0);

        s32 max_width = 0x2000;
        s32 max_height = 0x1A00;

        if (this->left + width > max_width)
        {
            this->left = max_width - width;
        }

        if (this->left < 0)
        {
            height = height * max_width / width;
            width = max_width;
            this->left = 0;
        }

        if (this->top + height > max_height)
        {
            this->top = max_height - height;
        }

        if (this->top < 0)
        {
            width = width * max_height / height;
            height = max_height;
            this->top = 0;
        }

        right = width + this->left;
        bottom = height + this->top;
    }

    resident_packet_rewind(packet);
    u64* cursor = (u64*)resident_packet_reserve(packet, 0);
    *cursor++ = 0;
    *(u32*)cursor = 0x06008000;
    g_texture_cache->stamp = 1;
    cursor++;
    LibImageInfo request;
    LibDisplayArea* area = (LibDisplayArea*)&display->display_area;
    request.data_size = 0x3000;
    request.width = 0x40;
    request.height = 0x60;
    request.psm = 2;
    request.width_log2 = 6;
    request.height_log2 = 7;
    address = g_texture_cache->find_texture(&request, 0x42634069, 1, 0, 0, 1, 0);

    if (address == 0)
    {
        g_texture_cache->clear_stamps();
        packet_built = 0;
        return;
    }

    lib_image_capture_store(capture, pixels, address >> 6, 1, 2, 0, 0, 0x40, 0x60);
    g_texture_cache->clear_stamps();
    s32 left = (0x800 - area->width / 2) * 16;
    s32 top = (0x800 - area->height / 2) * 16;
    *cursor++ = GIF_TAG_NREG(1) | 0xC;
    *cursor = 0;
    reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
    cursor++;
    s64 depth = 0x32000000 | ((s64)1 << 32);
    *cursor++ = depth;
    *cursor++ = GS_REGISTER_ZBUF_1;
    s32 offset_x = 0;
    s32 offset_y = 0;
    *cursor++ = (s64)(((0x800 - (area->width >> 1)) << 4) + offset_x) | ((((s64)0x800 - (s64)(area->height >> 1)) << 4) + offset_y) << 32;
    *cursor++ = GS_REGISTER_XYOFFSET_1;
    *cursor++ = 0xFFFFFFFF5ULL;
    *cursor++ = GS_REGISTER_CLAMP_1;
    *cursor++ = 0;
    *cursor++ = GS_REGISTER_FBA_1;
    *cursor++ = 0;
    *cursor++ = GS_REGISTER_TEXFLUSH;
    *cursor++ = address >> 11 | 0x2010000;
    *cursor++ = GS_REGISTER_FRAME_1;
    *cursor++ = 0x3F0000 | (u64)0x7F0000 << 32;
    *cursor++ = GS_REGISTER_SCISSOR_1;
    *cursor++ = 0x44;
    *cursor++ = GS_REGISTER_ALPHA_1;
    *cursor++ = 0x30000;
    *cursor++ = GS_REGISTER_TEST_1;
    u32 base = (u32)(func_004DBC70(display) << 13) >> 8;
    *cursor++ = (s64)(s32)(area->pixel_format << 20 | (base | (area->width / 64) << 14) | 0x28000000) | (0x8000ULL << 16 | 6ULL << 32);
    *cursor++ = GS_REGISTER_TEX0_1;
    *cursor++ = 0x8080ULL << 16 | 0x8080;
    *cursor++ = GS_REGISTER_RGBAQ;
    *cursor++ = 0x116;
    *cursor++ = GS_REGISTER_PRIM;
    *cursor++ = 1 | GIF_TAG_NREG(4) | GIF_TAG_FLG_REGLIST;
    *cursor = 0;
    GsGifTag* tag = reinterpret_cast<GsGifTag*>(cursor - 1);
    tag->fields.register0 = GIF_REGISTER_UV;
    tag->fields.register1 = GIF_REGISTER_XYZ2;
    tag->fields.register2 = GIF_REGISTER_UV;
    tag->fields.register3 = GIF_REGISTER_XYZ2;
    cursor++;
    *cursor++ = (s64)(this->left | this->top << 16);
    *cursor++ = (s64)left | (s64)top << 16;
    *cursor++ = (s64)(right | bottom << 16);
    *cursor++ = (s64)(left + 0x400) | (s64)(top + 0x600) << 16;
    *cursor++ = GIF_TAG_NREG(1) | 7;
    *cursor = 0;
    reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
    cursor++;
    *cursor++ = 0;
    *cursor++ = GS_REGISTER_TEXFLUSH;
    *cursor++ = func_004DBCA0(display, 0);
    *cursor++ = GS_REGISTER_FRAME_1;
    *cursor++ = func_004DBCA0(display, 1);
    *cursor++ = GS_REGISTER_ZBUF_1;
    *cursor++ = func_004DBCA0(display, 2);
    *cursor++ = GS_REGISTER_XYOFFSET_1;
    *cursor++ = func_004DBCA0(display, 3);
    *cursor++ = GS_REGISTER_SCISSOR_1;
    *cursor++ = func_004DBCA0(display, 4);
    *cursor++ = GS_REGISTER_TEST_1;
    *cursor++ = 0xFFFFFFFF0ULL;
    *cursor++ = GS_REGISTER_CLAMP_1;
    resident_packet_align_cursor(packet, (u8*)cursor);
    packet_built = 1;
}

/** @brief Take the image capture off its list and destroy it, then queue this object for release. */
void BattleScreenCapture::destroy()
{
    if (capture != 0)
    {
        capture->detach_owner();
        capture->destroy();
        capture = 0;
    }

    LibTransformOwner::destroy();
}

#pragma push
#pragma inline_depth(6)
/** @brief Delete the packet and the pixels, then destroy the object. */
BattleScreenCapture::~BattleScreenCapture()
{
    delete packet;
    operator delete(pixels);
}
#pragma pop

/**
 * @brief Allocate the packet, the pixels and the image capture, and register this object and the capture for drawing.
 * @param display Display to copy from.
 * @param delay Frames to wait before the copy.
 */
BattleScreenCapture::BattleScreenCapture(LibDisplay* display, s32 delay)
{
    build_pass = 1;
    type_id = 0xF000;
    draw_flags = 0x400;
    this->display = display;
    packet = new (364, g_battlecollectionimage_cpp_name) LibPacketBuffer(0x80);
    FlushCache(0);

    if (packet == 0)
    {
        debug_report_error(367, g_battlecollectionimage_cpp_name, 0x57, 0, 0, 0, 0);
        debug_show_errors(0);
    }

    unka8 = 0;
    this->delay = delay;
    pixels = new (372, g_battlecollectionimage_cpp_name) u8[0x3000];

    if (pixels == 0)
    {
        debug_report_error(373, g_battlecollectionimage_cpp_name, 0x57, 0, 0, 0, 0);
        debug_show_errors(0);
    }

    capture = new (375, g_battlecollectionimage_cpp_name) LibImageCapture;
    capture->build_pass = 1;
    capture->default_draw_bucket = 10;
    ((LibUpdateList*)g_renderer)->append_node(this, -1);
    ((LibUpdateList*)g_renderer)->append_node(capture, -1);
    follows_position = 0;
}

/** @brief Draw in bucket 10. */
void BattleScreenCapture::set_default_draw_bucket()
{
    draw_bucket = 10;
}
