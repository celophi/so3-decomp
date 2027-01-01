#include "overlays/3454-00/system/versus_start.h"
#include "overlays/3454-00/battle_random.h"
#include "overlays/3454-00/interface/battle_interface_input.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/system/packet_helpers.h"

#define VERSUS_WORD_DEPTH 0xFFF442
#define VERSUS_WORD_STRETCH 1.1f
#define VERSUS_WORD_PALETTE 0
#define VERSUS_WORD_FADE_SPEED 0.2f
#define VERSUS_SHADOW_DISTANCE 6.0f
#define VERSUS_SHADOW_PALETTE 7
#define VERSUS_SHADOW_COLOR 0x808080
#define READY_COLOR 0x104480
#define GO_COLOR 0x0E2290

#define READY_WAIT_TICKS 30.0f
#define READY_GROW_SPEED 0.25f
#define READY_LARGEST_SCALE 2.2f
#define READY_SHRINK_SPEED 0.18f
#define READY_SCALE 1.9f
#define GO_START_OPACITY 0.5f
#define GO_START_SCALE 7.6f
#define GO_SHRINK_SPEED 0.6f
#define GO_SCALE 2.8f
#define GO_STAY_TICKS 55.0f
#define GO_SHAKE_X 8.0f
#define GO_SHAKE_Y 4.0f

/** Images of the battle's first image table that the banner shows. */
enum VersusStartImage
{
    IMAGE_READY = 58,
    IMAGE_GO = 59
};

/**
 * @brief Check whether the game or a disc error has stopped the battle.
 * @param status Battle status.
 * @return True during such a pause.
 */
static inline bool is_paused(const BattleStatus* status)
{
    return (status->pause_flags & (BATTLE_PAUSE_GAME | BATTLE_PAUSE_DISC_ERROR)) != 0;
}

/**
 * @brief Choose the battle's image sheet and one of its palettes as the texture.
 * @param buffer Packet to write to.
 * @param palette Palette of 16 colors.
 */
static inline void select_image_palette(ResidentPacket* buffer, s32 palette)
{
    u16 image_page = g_battle->status->image_address;
    u16 palette_block = g_battle->status->palette_address;
    load_battle_palette(buffer, palette_block);
    resident_packet_set_tex0_2(buffer, (u64)image_page | BATTLE_IMAGE_TEX0 | (u64)palette_block << 37 | GS_TEX0_CSA(palette));
}

/**
 * @brief Add the GIF tag and the primitive of a sprite to a packet.
 * @param cursor Write position; moves past the added words.
 * @param tag Tag.
 */
static inline void add_sprite_tag(s64*& cursor, const GsGifTag& tag)
{
    *(GsGifTag*)cursor = tag;
    cursor[2] = BATTLE_SPRITE_PRIM;
    cursor += 3;
}

/**
 * @brief Add the color of a sprite to a packet.
 * @param cursor Write position; moves past the added word.
 * @param opacity Opacity; 1 is opaque.
 * @param color Packed color without alpha.
 */
static inline void add_color(s64*& cursor, float opacity, u32 color)
{
    u32* out = (u32*)cursor;
    cursor++;
    set_color(out, make_color(opacity, color));
}

/**
 * @brief Add the texture coordinates and the corners of a word to a packet.
 * @param cursor Write position; moves past the added words.
 * @param image Image of the word.
 * @param x Horizontal center in pixels.
 * @param y Vertical center in pixels.
 * @param scale_x Horizontal scale of the drawing area.
 * @param scale_y Vertical scale of the drawing area.
 */
inline void BattleVersusStart::add_word(s64*& cursor, BattleImageRegion* image, float x, float y, float scale_x, float scale_y)
{
    float width = VERSUS_WORD_STRETCH * (scale * ((float)(u32)image->width * scale_x));
    float height = scale * (0.5f * (float)(u32)image->height * scale_y);
    float left = x - 0.5f * width;
    float top = y - 0.5f * height;
    s64* corners = cursor;
    set_uv((float*)corners, image->uv_start);
    corners[1] = pack_position(left, top, VERSUS_WORD_DEPTH);
    set_uv((float*)(corners + 2), image->uv_end);
    corners[3] = pack_position(left + width, top + height, VERSUS_WORD_DEPTH);
    cursor += 4;
}

/** @brief Draw the current word over its shadow; "Go!" shakes. */
void BattleVersusStart::draw_word()
{
    is_buffer_ready[fill_index] = 0;
    ResidentPacket* buffer = packets[fill_index];
    resident_packet_rewind(buffer);
    buffer->is_blended = 1;
    resident_packet_set_alpha_2(buffer, g_normal_blend_alpha[0]);

    select_image_palette(buffer, VERSUS_SHADOW_PALETTE);
    s64* cursor = (s64*)resident_packet_reserve(buffer, 12);
    float opacity = this->opacity;
    float scale_x = area_scale_x;
    float scale_y = area_scale_y;
    float x = (float)viewport_left + (320.0f + offset_x) * scale_x;
    float y = (float)viewport_top + 0.5f * (224.0f + offset_y) * scale_y;
    add_sprite_tag(cursor, sprite_tag);
    add_color(cursor, opacity, VERSUS_SHADOW_COLOR);

    if (image_index == IMAGE_GO && !is_paused(g_battle->status))
    {
        x += battle_random_below(GO_SHAKE_X);
        y += battle_random_below(GO_SHAKE_Y);
    }

    add_word(cursor, get_image(image_index), x, y, scale_x, scale_y);
    resident_packet_align_cursor(buffer, (u8*)cursor);

    select_image_palette(buffer, VERSUS_WORD_PALETTE);
    cursor = (s64*)resident_packet_reserve(buffer, 12);
    x -= VERSUS_SHADOW_DISTANCE;
    y -= VERSUS_SHADOW_DISTANCE;
    add_sprite_tag(cursor, sprite_tag);

    if (image_index == IMAGE_GO)
    {
        add_color(cursor, opacity, GO_COLOR);
    }
    else
    {
        add_color(cursor, opacity, READY_COLOR);
    }

    add_word(cursor, get_image(image_index), x, y, scale_x, scale_y);
    resident_packet_align_cursor(buffer, (u8*)cursor);
    is_buffer_ready[fill_index] = 1;
}

/**
 * @brief Raise the opacity of the current word.
 * @param ticks Ticks since the last update.
 */
inline void BattleVersusStart::fade_in(float ticks)
{
    opacity += VERSUS_WORD_FADE_SPEED * ticks;

    if (opacity >= 1.0f)
    {
        opacity = 1.0f;
    }
}

/**
 * @brief Move the banner on: wait, grow "Ready" in, hold it until the battle is ready, then shrink "Go!" in and hold it.
 * @param phase One of BattlePhase.
 * @param ticks Ticks since the last update.
 * @return Always true.
 */
inline bool BattleVersusStart::step_words(u8 phase, float ticks)
{
    switch (step)
    {
    case STEP_START:
        opacity = 0.0f;
        scale = 0.0f;
        elapsed = 0.0f;
        step++;
        image_index = IMAGE_READY;
    case STEP_WAITING:
        elapsed += ticks;

        if (elapsed >= READY_WAIT_TICKS)
        {
            play_announcer_voice(g_battle, ANNOUNCER_READY);
            elapsed = 0.0f;
            step++;
        }

        break;
    case STEP_READY_GROWING:
        fade_in(ticks);
        scale += READY_GROW_SPEED * ticks;

        if (scale > READY_LARGEST_SCALE)
        {
            step++;
        }

        break;
    case STEP_READY_SHRINKING:
        scale -= READY_SHRINK_SPEED * ticks;

        if (scale <= READY_SCALE)
        {
            scale = READY_SCALE;
            step++;
        }

        break;
    case STEP_READY_SHOWN:
        if (phase >= BATTLE_PHASE_READY)
        {
            step++;
        }

        break;
    case STEP_START_GO:
        opacity = GO_START_OPACITY;
        scale = GO_START_SCALE;
        elapsed = 0.0f;
        step++;
        image_index = IMAGE_GO;
        play_announcer_voice(g_battle, ANNOUNCER_GO);
        break;
    case STEP_GO_SHRINKING:
        fade_in(ticks);
        scale -= GO_SHRINK_SPEED * ticks;

        if (scale <= GO_SCALE)
        {
            scale = GO_SCALE;
            step++;
        }

        break;
    default:
        elapsed += ticks;

        if (elapsed >= GO_STAY_TICKS)
        {
            elapsed = 0.0f;
            opacity = 0.0f;
            is_closing = 1;
            step++;
        }

        break;
    }

    return true;
}

/**
 * @brief Mark the banner as finished.
 * @return Always true.
 */
inline bool BattleVersusStart::finish()
{
    is_closing = 1;
    return true;
}

/** @brief Show "Ready" until the battle is ready and then "Go!", each with the announcer's voice, and delete the banner. */
void BattleVersusStart::update()
{
    BattleStatus* status = g_battle->status;
    float ticks = g_battle->frame_ticks;
    u8 phase = status->phase;

    if ((phase >= BATTLE_PHASE_DECIDED && finish()) || (!is_paused(status) && step_words(phase, ticks)))
    {
        if (is_closing != 0)
        {
            is_packet_ready = 0;
            lib_object_detach_owner(this);
            destroy();
            return;
        }
    }

    if (opacity > 0.0f)
    {
        draw_word();
        is_packet_ready = 1;
        return;
    }

    is_packet_ready = 0;
}
