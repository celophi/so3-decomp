#include "overlays/3454-00/system/versus_result.h"
#include "align.h"
#include "main/decode.h"
#include "overlays/3454-00/battle_checks.h"
#include "overlays/3454-00/battle_decompressor.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/interface/battle_interface_input.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/system/packet_helpers.h"
#include "overlays/3454-00/system/screen_pass.h"

#define RESULT_DEPTH 0xFFF442
#define RESULT_PALETTE 0
#define RESULT_SHADOW_DISTANCE 6.0f
#define RESULT_SHADOW_PALETTE 7
#define RESULT_SHADOW_COLOR 0x808080
#define TIME_COLOR 0x80102C80
#define GAME_COLOR 0x80788068

#define RESULT_Y -18.0f
#define RESULT_SCALE 1.7f
#define WINNER_Y 64.0f
#define WINNER_SCALE 1.4f
#define DRAW_Y -6.0f
#define DRAW_SCALE_X 1.75f
#define DRAW_SCALE_Y 1.65f

#define RESULT_FADE_IN_SPEED 0.2f
#define WINNER_FADE_IN_SPEED 0.1f
#define WINNER_FADE_OUT_SPEED 0.06f
#define WINNER_START_X -500.0f
#define WINNER_END_X 500.0f
#define WINNER_SLIDE_IN_TICKS 6.0f
#define WINNER_SLIDE_OUT_TICKS 7.0f

#define MAX_TEXTURE_RETRIES 7
#define TEXTURE_ALIGNMENT 0x80
#define WINNER_TEXTURE_X 256
#define IMAGE_SHEET_WIDTH 512
#define RESULT_PACKET_SIZE 0x6C

/** Images that the versus result shows; the first two are in the battle's first image table, the others in its own. */
enum VersusResultImage
{
    IMAGE_TIME = 60,
    IMAGE_GAME = 61,
    WINNER_IMAGE_DRAW = 0,
    WINNER_IMAGE_WINS = 1
};

/** Places of the winner's name and of the word "Wins" behind it. */
struct VersusWinnerOffsets
{
    float name_x;
    float wins_x;
};

extern u8 g_versus_winner_images[BattleVersusResult::WINNER_COUNT];
extern VersusWinnerOffsets g_versus_winner_offsets[BattleVersusResult::WINNER_COUNT];
extern u32 g_versus_winner_colors[BattleVersusResult::WINNER_COUNT];

/**
 * @brief Unpack and upload the texture that the winner's name is drawn from, and mark it as ready a few updates
 *        later. A failed allocation is tried again, up to eight times.
 */
void BattleVersusResult::load_texture()
{
    u8 step = texture_step;
    BattleDecompressor* decompressor = g_battle->app->decompressor;

    switch (step)
    {
    case TEXTURE_QUEUE:
        if (texture_retry_count <= MAX_TEXTURE_RETRIES)
        {
            s32 allocation = 0;
            BattlePackReader archive;
            archive.set((BattleIndexedDataBlock*)g_battle->status->common_file);
            ResidentResourceHeader* packed_texture = (ResidentResourceHeader*)archive.find(ARCHIVE_VERSUS_TEXTURE);
            s32 size = packed_texture->decoded_size + TEXTURE_ALIGNMENT;

            if (g_field_allocation_heap != 0)
            {
                allocation = (s32)resident_heap_allocate_top((ResidentHeap*)g_field_allocation_heap, size);
            }

            if (allocation == 0)
            {
                allocation = g_battle->app->allocate_low_block(size, TEXTURE_ALIGNMENT);
            }

            if (allocation != 0)
            {
                texture_allocation = (void*)allocation;
                texture = (void*)align_128(allocation);
                texture_request = decompressor->queue_request((s32)packed_texture, (s32)texture, 0, 1);
                texture_step++;
                return;
            }

            texture_retry_count++;
            return;
        }

        texture_step = TEXTURE_FAILED;
        break;
    case TEXTURE_UPLOAD:
        if (decompressor->get_request_state(texture_request) == BattleDecompressor::REQUEST_READY)
        {
            decompressor->take_data(texture_request);
            BattleStatus* status = g_battle->status;
            upload_battle_texture((s32)texture, (s32)texture_allocation, GS_PSMT4HH, (u16)status->image_address, (u16)status->palette_address, WINNER_TEXTURE_X,
                                  0, 0, 0, IMAGE_SHEET_WIDTH, 0);
            texture_allocation = 0;
            texture_step++;
            return;
        }
    default:
        break;
    case TEXTURE_WAIT_5:
    case TEXTURE_WAIT_4:
    case TEXTURE_WAIT_3:
    case TEXTURE_WAIT_2:
    case TEXTURE_WAIT_1:
        texture_step = step + 1;
        break;
    case TEXTURE_READY:
        is_texture_ready = 1;
        texture_step++;
        break;
    }
}

/**
 * @brief Switch from the end of the fight to the winner, which slides in from the left.
 * @param winner One of Winner.
 */
void BattleVersusResult::show_winner(s32 winner)
{
    step = STEP_WAIT_FOR_TEXTURE;
    shows_winner = 1;
    opacity = 0.0f;
    result_kind = winner;
    offset_x = 0.0f;

    if (winner == WINNER_NONE)
    {
        offset_y = DRAW_Y;
        scale_x = DRAW_SCALE_X;
        scale_y = DRAW_SCALE_Y;
    }
    else
    {
        offset_y = WINNER_Y;
        scale_y = scale_x = WINNER_SCALE;
    }

    slide_x = WINNER_START_X;
    color = g_versus_winner_colors[winner];

    if (winner == WINNER_NONE)
    {
        image_index = WINNER_IMAGE_DRAW;
    }
}

/**
 * @brief Start showing how a versus battle ended.
 * @param ending One of Ending.
 */
void BattleVersusResult::start(s32 ending)
{
    step = STEP_START;
    opacity = 0.0f;
    result_kind = ending;
    offset_x = 0.0f;
    offset_y = RESULT_Y;
    scale_x = RESULT_SCALE;
    scale_y = RESULT_SCALE;
    slide_x = 0.0f;

    if (ending == ENDING_BEATEN)
    {
        image_index = IMAGE_GAME;
        color = GAME_COLOR;
        return;
    }

    image_index = IMAGE_TIME;
    color = TIME_COLOR;
}

/**
 * @brief Find the current image in the table it belongs to.
 * @return Texture region of the image.
 */
inline BattleImageRegion* BattleVersusResult::get_current_image()
{
    BattleImageRegion* image;

    if (shows_winner != 0)
    {
        image = &g_battle->status->versus_image_table->regions[image_index];
    }
    else
    {
        image = &g_battle->status->image_table->regions[image_index];
    }

    return image;
}

/**
 * @brief Add the texture coordinates and the corners of an image to a packet.
 * @param cursor Write position; moves past the added words.
 * @param image Image.
 * @param x Horizontal center in pixels.
 * @param y Vertical center in pixels.
 * @param area_x Horizontal scale of the drawing area.
 * @param area_y Vertical scale of the drawing area.
 */
inline void BattleVersusResult::add_image(s64*& cursor, BattleImageRegion* image, float x, float y, float area_x, float area_y)
{
    float width = scale_x * ((float)(u32)image->width * area_x);
    float height = scale_y * (0.5f * (float)(u32)image->height * area_y);
    float left = x - 0.5f * width;
    float top = y - 0.5f * height;
    s64* corners = cursor;
    set_uv((float*)corners, image->uv_start);
    corners[1] = pack_position(left, top, RESULT_DEPTH);
    set_uv((float*)(corners + 2), image->uv_end);
    corners[3] = pack_position(left + width, top + height, RESULT_DEPTH);
    cursor += 4;
}

/**
 * @brief Draw the current image over its shadow.
 * @param buffer Packet to add to.
 * @param offset Horizontal offset in pixels.
 */
void BattleVersusResult::draw_image(ResidentPacket* buffer, float offset)
{
    select_image_palette(buffer, RESULT_SHADOW_PALETTE);
    offset += slide_x;
    s64* cursor = (s64*)resident_packet_reserve(buffer, 12);
    float opacity = this->opacity;
    float area_x = area_scale_x;
    float area_y = area_scale_y;
    float x = (float)viewport_left + (320.0f + (offset_x + offset)) * area_x;
    float y = (float)viewport_top + 0.5f * (224.0f + offset_y) * area_y;
    add_sprite_tag(cursor, sprite_tag);
    add_color(cursor, opacity, RESULT_SHADOW_COLOR);
    add_image(cursor, get_current_image(), x, y, area_x, area_y);
    resident_packet_align_cursor(buffer, (u8*)cursor);

    select_image_palette(buffer, RESULT_PALETTE);
    cursor = (s64*)resident_packet_reserve(buffer, 12);
    x -= RESULT_SHADOW_DISTANCE;
    y -= RESULT_SHADOW_DISTANCE;
    add_sprite_tag(cursor, sprite_tag);
    add_faded_color(cursor, opacity, color);
    add_image(cursor, get_current_image(), x, y, area_x, area_y);
    resident_packet_align_cursor(buffer, (u8*)cursor);
}

/** @brief Draw how the battle ended, or the winner with the word "Wins" once their texture is ready. */
void BattleVersusResult::draw()
{
    is_buffer_ready[fill_index] = 0;
    ResidentPacket* buffer = packets[fill_index];
    resident_packet_rewind(buffer);
    buffer->is_blended = 1;
    resident_packet_set_alpha_2(buffer, g_normal_blend_alpha[0]);

    if (shows_winner == 0)
    {
        switch (result_kind)
        {
        case ENDING_BEATEN:
        case ENDING_TIME_OVER:
            draw_image(buffer, 0.0f);
            break;
        }
    }
    else if (is_texture_ready != 0)
    {
        s32 winner = result_kind;

        if (winner == WINNER_NONE)
        {
            draw_image(buffer, 0.0f);
        }
        else
        {
            image_index = g_versus_winner_images[winner];
            draw_image(buffer, g_versus_winner_offsets[result_kind].name_x);
            image_index = WINNER_IMAGE_WINS;
            draw_image(buffer, g_versus_winner_offsets[result_kind].wins_x);
        }
    }

    is_buffer_ready[fill_index] = 1;
}

/**
 * @brief Move the result on: fade the ending in, wait for the winner, slide it in, hold it, then slide it out.
 * @param phase One of BattlePhase.
 * @param ticks Ticks since the last update.
 * @return Always true.
 */
inline bool BattleVersusResult::step_result(u8 phase, float ticks)
{
    switch (step)
    {
    case STEP_START:
        opacity = 0.0f;

        if (result_kind == ENDING_BEATEN)
        {
            play_announcer_voice(g_battle, ANNOUNCER_GAME);
        }
        else
        {
            play_announcer_voice(g_battle, ANNOUNCER_TIME);
        }

        step++;
    case STEP_FADE_IN:
        opacity += RESULT_FADE_IN_SPEED * ticks;

        if (opacity >= 1.0f)
        {
            opacity = 1.0f;
            step++;
        }

        break;
    case STEP_SHOWN:
        break;
    case STEP_WAIT_FOR_TEXTURE:
        if (is_texture_ready != 0 || texture_step == TEXTURE_FAILED)
        {
            if (result_kind == WINNER_NONE)
            {
                play_announcer_voice(g_battle, ANNOUNCER_DRAW);
            }

            step++;
        }

        break;
    case STEP_SLIDE_IN:
        opacity += WINNER_FADE_IN_SPEED * ticks;

        if (opacity >= 1.0f)
        {
            opacity = 1.0f;
        }

        slide_x = approach_over_time(this, WINNER_SLIDE_IN_TICKS, slide_x, 0.0f);

        if (slide_x >= 0.0f && opacity >= 1.0f)
        {
            step++;
        }

        break;
    case STEP_WINNER_SHOWN:
        if (phase >= BATTLE_PHASE_FADE_OUT)
        {
            step++;
        }

        break;
    case STEP_SLIDE_OUT:
        opacity -= WINNER_FADE_OUT_SPEED * ticks;

        if (opacity <= 0.0f)
        {
            opacity = 0.0f;
        }

        slide_x = approach_over_time(this, WINNER_SLIDE_OUT_TICKS, slide_x, WINNER_END_X);

        if (slide_x >= WINNER_END_X && opacity <= 0.0f)
        {
            step++;
        }

        break;
    default:
        opacity = 0.0f;
        is_closing = 1;
        break;
    }

    return true;
}

/**
 * @brief Mark the result as finished.
 * @return Always true.
 */
inline bool BattleVersusResult::finish()
{
    is_closing = 1;
    return true;
}

/** @brief Show how the battle ended and who won, load the winner's texture on the way, and delete the object at the end. */
void BattleVersusResult::update()
{
    BattleStatus* status = g_battle->status;
    u8 phase = status->phase;
    float ticks = g_battle->frame_ticks;

    if ((phase >= BATTLE_PHASE_FADED_OUT && finish()) || (!is_paused(status) && step_result(phase, ticks)))
    {
        if (is_closing != 0)
        {
            operator delete(texture_allocation);
            texture_allocation = 0;
            is_packet_ready = 0;
            lib_object_detach_owner(this);
            destroy();
            return;
        }

        if (step >= STEP_WAIT_FOR_TEXTURE)
        {
            load_texture();
        }
    }

    if (opacity > 0.0f)
    {
        draw();
        is_packet_ready = 1;
        return;
    }

    is_packet_ready = 0;
}

/**
 * @brief Create the packets and set up their GIF tag.
 * @return One, or zero when a packet cannot be created.
 */
s32 BattleVersusResult::set_up()
{
    if (!create_packets(packets, RESULT_PACKET_SIZE))
    {
        return 0;
    }

    is_packet_ready = 1;
    init_sprite_tag(&sprite_tag);
    return 1;
}

/** @brief Start in the first step with nothing shown and no texture loaded. */
BattleVersusResult::BattleVersusResult() : BattleScreenCallbackPass(1)
{
    type_id = 0x4018;
    step = STEP_START;
    texture_step = TEXTURE_QUEUE;
    texture_retry_count = 0;
    opacity = 0.0f;
    result_kind = ENDING_BEATEN;
    is_closing = 0;
    is_texture_ready = 0;
    shows_winner = 0;
}
