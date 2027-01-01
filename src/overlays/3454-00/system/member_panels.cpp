#include "overlays/3454-00/system/member_panels.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/system/packet_helpers.h"
#include "overlays/3454-00/characters/ally_plan.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_symbols.h"

#define MEMBER_PANEL_TEST (GS_TEST_ATE | GS_TEST_ATST(GS_ALPHA_TEST_GREATER) | GS_TEST_ZTE | GS_TEST_ZTST(GS_DEPTH_TEST_GEQUAL))
#define MEMBER_CONDITIONS                                                                                                                                      \
    (CHARACTER_STATUS_PARALYSIS | CHARACTER_STATUS_PETRIFICATION | CHARACTER_STATUS_POISON | CHARACTER_STATUS_CONFUSION | CHARACTER_STATUS_FREEZE |            \
     CHARACTER_STATUS_SILENCE)

#define MEMBER_PANEL_DEPTH 0xFFF3ED
#define MEMBER_TINT_DEPTH 0xFFF3EB
#define MEMBER_FRAME_DEPTH 0xFFF3E3
#define STRATEGY_SIGN_DEPTH 0xFFF221
#define MEMBER_PANELS_PACKET_SIZE 0x31E

#define MEMBER_PANELS_X 15.0f
#define MEMBER_PANELS_Y 354.0f
#define MEMBER_COLUMN_SPACING 204
#define MEMBER_VERSUS_PANELS_X 95.0f
#define MEMBER_VERSUS_COLUMN_SPACING 250
#define MEMBER_PANEL_WIDTH 200.0f
#define MEMBER_PANEL_HEIGHT 46.0f
#define MEMBER_FACE_SIZE 72
#define MEMBER_GAUGE_WIDTH 98.0f
#define MEMBER_GAUGE_SPACING 24
#define MEMBER_GAUGE_RISE 5.5f
#define MEMBER_NUMBERS_RIGHT 182.0f
#define MEMBER_DIGIT_OVERLAP 1.2f
#define MEMBER_DETAIL_DROP 6.0f
#define STRATEGY_SIGN_MAX_X 288.0f
#define STRATEGY_SIGN_MAX_Y 240.0f

#define MEMBER_SLIDE_WAIT_TICKS 15
#define MEMBER_SHAKE_TICKS 30
#define MEMBER_SHAKE_RANGE 8
#define MEMBER_LOST_WIDTH_TICKS 20
#define STRATEGY_SIGN_STAY_TICKS 40.0f
#define FRAME_BRIGHT_TICKS 28
#define FRAME_DARK_TICKS 15
#define ESCAPE_SIGN_BRIGHT_TICKS 20
#define ESCAPE_SIGN_DARK_TICKS 8
#define FREEZE_FLASH_TICKS 75.0f
#define FREEZE_FLASH_BRIGHTNESS 1.95f
#define FRAME_BRIGHT_LEVEL 0.95f
#define FRAME_DARK_LEVEL 0.25f
#define ESCAPE_SIGN_DARK_LEVEL 0.25f
#define MEMBER_MAX_PHASE 500000.0f
#define MEMBER_MAX_SHORT_PHASE 400000.0f

#define MEMBER_MAX_VALUE 99999
#define MEMBER_HP_BIAS 1548
#define MEMBER_MP_BIAS 639
#define MEMBER_LOW_MP_RATIO 0.3f
#define MEMBER_MAX_FURY 100
#define MEMBER_LOW_FURY 30
#define FURY_SCALE 0.0625f
#define FACE_PALETTE_COLORS 256
#define FALLEN_FACE_PALETTE 12

#define MEMBER_NORMAL_COLOR 0x80808080
#define MEMBER_LOW_COLOR 0x80207888
#define MEMBER_EMPTY_COLOR 0x802C4490
#define MEMBER_BAR_SHADOW_COLOR 0x101010
#define MEMBER_BAR_LOST_COLOR 0x0838C0
#define MEMBER_BACK_COLOR 0x60060E18
#define FALLEN_FACE_COLOR 0x805E706E
#define FALLEN_BACK_COLOR 0x6010141C
#define ESCAPED_FACE_COLOR 0x4C807A78
#define ESCAPED_BACK_COLOR 0x14000000
#define ESCAPED_SIGN_COLOR 0x5A8032
#define ESCAPING_SIGN_COLOR 0x605080
#define MEMBER_TINT_TOP_COLOR 0x580830C8
#define MEMBER_TINT_BOTTOM_COLOR 0xC81040E0
#define MEMBER_GLOW_TOP_COLOR 0x20C05002
#define MEMBER_GLOW_BOTTOM_COLOR 0x78D0C808
#define STRATEGY_SIGN_LOWER_COLOR 0x807C7C7C

/** Images of the battle's first image table that the panels show. */
enum MemberPanelImage
{
    IMAGE_SMALL_ZERO = 20,
    IMAGE_PERCENT = 30,
    IMAGE_MANUAL = 31,
    IMAGE_ESCAPE = 33,
    IMAGE_BATTLE_MODE = 50,
    IMAGE_FREEZE = 0x4A,
    IMAGE_PETRIFICATION = 0x4B,
    IMAGE_CONFUSION = 0x4C,
    IMAGE_PARALYSIS = 0x4D,
    IMAGE_POISON = 0x4E,
    IMAGE_SILENCE = 0x4F
};

/** Order in which the condition icons are drawn. */
enum MemberCondition
{
    CONDITION_PARALYSIS = 0,
    CONDITION_PETRIFICATION = 1,
    CONDITION_FREEZE = 2,
    CONDITION_SILENCE = 3,
    CONDITION_CONFUSION = 4,
    CONDITION_POISON = 5,
    CONDITION_COUNT = 6
};

/** First line of a strategy sign. */
enum StrategySignKind
{
    STRATEGY_SIGN_MANUAL = 0,
    STRATEGY_SIGN_AUTO = 1,
    STRATEGY_SIGN_COUNT = 2
};

extern s16 g_member_bar_labels[BattleMemberPanels::GAUGE_COUNT];
extern u8 g_strategy_sign_images[STRATEGY_SIGN_COUNT];
extern u32 g_strategy_sign_colors[STRATEGY_SIGN_COUNT];
extern u32 g_member_bar_frame_colors[BattleMemberPanels::GAUGE_COUNT];
extern u32 g_member_bar_colors[BattleMemberPanels::GAUGE_COUNT][4];
extern s32 g_player_icon_images[];
extern u32 g_player_icon_colors[];

/**
 * @brief Write the texture coordinates and the corners of a sprite that shows a whole image.
 * @param packet Sprite.
 * @param image Image.
 * @param x Left side in pixels.
 * @param y Top side in pixels.
 * @param right Right side in pixels.
 * @param bottom Bottom side in pixels.
 * @param depth Depth value.
 */
static inline void place_sprite(BattleSpritePacket* packet, BattleImageRegion* image, s32 x, s32 y, float right, float bottom, s32 depth)
{
    set_uv(packet->uv_start, image->uv_start);
    packet->start = pack_position(x, y, depth);
    set_uv(packet->uv_end, image->uv_end);
    packet->end = pack_position(right, bottom, depth);
}

/**
 * @brief Get the current and the highest value of one of a character's gauges.
 * @param record Record of the character.
 * @param gauge GAUGE_HP, GAUGE_MP or GAUGE_FURY.
 * @param current Receives the current value.
 * @param maximum Receives the highest value.
 */
static inline void read_gauge(LibCharacterRecord* record, s32 gauge, s32& current, s32& maximum)
{
    if (gauge == BattleMemberPanels::GAUGE_HP)
    {
        current = character_hp(record);
        maximum = character_max_hp(record);
    }
    else if (gauge == BattleMemberPanels::GAUGE_MP)
    {
        current = character_mp(record);
        maximum = character_max_mp(record);
    }
    else
    {
        current = FURY_SCALE * record->scaled_fury;
        maximum = MEMBER_MAX_FURY;
    }
}

/**
 * @brief Start a phase again once it has grown past a limit.
 * @param phase Phase in radians or ticks.
 * @param limit Highest phase.
 */
static inline void wrap_phase(float& phase, float limit)
{
    if (phase > limit)
    {
        phase = 0.0f;
    }
}

/**
 * @brief Limit a value that is shown to zero through a maximum.
 * @param value Value to limit.
 * @param maximum Highest value.
 * @param bias Number that is added for the first comparison and taken off again.
 */
static inline void limit_shown_value(s32& value, s32 maximum, s32 bias)
{
    value += bias;

    if (value > maximum + bias)
    {
        value = maximum + bias;
    }

    value -= bias;

    if (value < 0)
    {
        value = 0;
    }
}

/**
 * @brief Shake the portrait of a member and tint its panel for a moment.
 * @param actor Member that took damage.
 */
void BattleMemberPanels::shake_portrait(BattleActor* actor)
{
    for (s32 i = 0; i < MEMBER_COUNT; i++)
    {
        if (members[i] == actor)
        {
            shake_ticks[i] = MEMBER_SHAKE_TICKS;
            return;
        }
    }
}

/**
 * @brief Write a color with its alpha scaled, and the Q value after it.
 * @param out Receives both words.
 * @param color Packed color.
 * @param alpha Alpha factor.
 */
static inline void set_color(u32* out, u32 color, float alpha)
{
    out[0] = scale_alpha(color, alpha);
    ((float*)out)[1] = 1.0f;
}

/**
 * @brief Draw the glowing sign of the player who controls a member: P1, P2 or CPU.
 * @param member Place of the member.
 * @param buffer Packet to write to.
 * @param actor Actor of the member.
 */
void BattleMemberPanels::draw_player_icon(s32 member, ResidentPacket* buffer, BattleActor* actor)
{
    s32 offset = column_spacing * member;
    BattleStatus* battle = g_battle->status;
    u16 image_page = battle->image_address;
    u16 palette_block = battle->palette_address;
    load_battle_palette(buffer, palette_block);
    resident_packet_set_tex0_2(buffer, (u64)image_page | BATTLE_IMAGE_TEX0 | (u64)palette_block << 37 | GS_TEX0_CSA(6));
    BattleSpritePacket* packet = (BattleSpritePacket*)resident_packet_reserve(buffer, 3);
    packet->tag = sprite_tag;
    s32 kind = actor->controller;
    u32 color = g_player_icon_colors[kind];
    float factor = 1.0f + 0.2f * lib_sine_degree9(player_icon_phase);
    scale_rgb_in_place(color, factor);
    packet->primitive = BATTLE_SPRITE_PRIM;
    u32* vertex_color = &packet->color;
    set_color(vertex_color, color, 1.0f);
    BattleImageRegion* image = get_image(g_player_icon_images[kind]);
    float width = 1.7f * ((float)(u32)image->width * area_scale_x);
    float drop = 1.0f;
    s32 x = (float)viewport_left + (area_scale_x * (41.0f + (panels_x + (float)offset)) - 0.5f * width);
    s32 y = (float)viewport_top + 0.5f * (55.0f + panels_y) * area_scale_y - 1.0f;
    set_uv(packet->uv_start, image->uv_start);
    packet->start = pack_position(x, y, MEMBER_PANEL_DEPTH);
    set_uv(packet->uv_end, image->uv_end);
    packet->end = pack_position((float)x + width, (float)y + drop * (0.5f * (float)(u32)image->height * area_scale_y), MEMBER_PANEL_DEPTH);
    resident_packet_align_cursor(buffer, (u8*)(packet + 1));
}

/**
 * @brief Project a point with the battle camera's matrix.
 * @param out Receives the projected point.
 * @param point Point.
 * @param root Object that holds the matrix.
 */
static inline void project_point(void* out, const void* point, BattleState* root)
{
    vu0_load_matrix(&root->app->screen_matrix);
    vu0_start_microprogram_vf5(point);
    vu0_wait_microprogram();
    vu0_read_vf6(out);
}

/**
 * @brief Let a strategy sign rise and appear, stay for a while, then drop and fade.
 * @param phase Step of the sign; zero when there is none.
 * @param fade Opacity of the sign.
 * @param height Height of the sign against its place in pixels.
 * @param speed Speed in pixels per tick; during the second step the ticks that the sign has stayed.
 * @param step Ticks since the last update.
 * @param ticks The same ticks as a whole number.
 */
static inline void step_strategy_sign(u8* phase, float* fade, float* height, float* speed, float step, s32 ticks)
{
    switch (*phase)
    {
    case BattleMemberPanels::SIGN_RISING:
        *fade += 0.084f * step;

        if (*fade > 1.0f)
        {
            *fade = 1.0f;
        }

        for (s32 i = 0; i < ticks; i++)
        {
            *speed -= 0.45f;

            if (*speed < 0.8f)
            {
                *speed = 0.8f;
            }

            *height += *speed;
        }

        if (*height > 0.0f)
        {
            *height = 0.0f;
            *phase = BattleMemberPanels::SIGN_STAYING;
        }

        break;
    case BattleMemberPanels::SIGN_STAYING:
        *speed += step;

        if (*speed >= STRATEGY_SIGN_STAY_TICKS)
        {
            *speed = -5.0f;
            *phase = BattleMemberPanels::SIGN_DROPPING;
        }

        break;
    default:
        for (s32 i = 0; i < ticks; i++)
        {
            *speed += 0.8f;
            *height += *speed;
        }

        *fade -= 0.06f * step;

        if (*fade < 0.0f)
        {
            *fade = 0.0f;
            *phase = BattleMemberPanels::SIGN_NONE;
        }

        break;
    }
}

/**
 * @brief Give a member its new strategy, and start the sign when it changes to or from manual.
 * @param self Member panels.
 * @param index Place of the member.
 * @param state New strategy.
 * @param last Strategy before.
 * @param phase Step of the sign.
 * @param fade Opacity of the sign.
 * @param height Height of the sign.
 * @param speed Speed of the sign.
 */
static inline void change_strategy(BattleMemberPanels* self, s32 index, s32 state, s32 last, u8* phase, float* fade, float* height, float* speed)
{
    BattlePlayerActor* unit = (BattlePlayerActor*)self->members[index];
    unit->strategy = state;
    unit->apply_ally_tactics();
    bool changed = false;

    if (state != BATTLE_STRATEGY_MANUAL && last == BATTLE_STRATEGY_MANUAL)
    {
        changed = true;
    }
    else if (state == BATTLE_STRATEGY_MANUAL && last != BATTLE_STRATEGY_MANUAL)
    {
        changed = true;
    }

    if (changed)
    {
        *phase = BattleMemberPanels::SIGN_RISING;
        *height = -30.0f;
        *speed = 5.0f;
        *fade = 0.0f;
    }
}

/**
 * @brief Choose the image, the color and the place of one of the two lines of a strategy sign.
 * @param pass 0 for the line MANUAL or AUTO, 1 for the line below it.
 * @param state Strategy of the member.
 * @param kind Receives the image.
 * @param color Receives the color.
 * @param scale Receives the horizontal scale.
 * @param stretch Receives the vertical scale.
 * @param shift_x Receives the horizontal shift in pixels.
 * @param shift_y Receives the vertical shift in pixels.
 */
static inline void place_sign_part(s32 pass, s32 state, s32& kind, u32& color, float& scale, float& stretch, s32& shift_x, s32& shift_y)
{
    if (pass == 0)
    {
        if (state == BATTLE_STRATEGY_MANUAL)
        {
            scale = 1.15f;
            color = g_strategy_sign_colors[STRATEGY_SIGN_MANUAL];
            kind = g_strategy_sign_images[STRATEGY_SIGN_MANUAL];
        }
        else
        {
            color = g_strategy_sign_colors[STRATEGY_SIGN_AUTO];
            kind = g_strategy_sign_images[STRATEGY_SIGN_AUTO];
            scale = 1.4f;
        }

        shift_y = 0;
        stretch = 1.18f;
        shift_x = 0;
    }
    else
    {
        kind = IMAGE_BATTLE_MODE;
        color = STRATEGY_SIGN_LOWER_COLOR;
        scale = 1.0f;
        shift_y = -14;
        shift_x = 1;
        stretch = 1.0f;
    }
}

/**
 * @brief Watch a member's strategy, and float a sign over the member's head when it changes to or from manual.
 * @param index Place of the member.
 * @param buffer Packet to write to.
 */
void BattleMemberPanels::draw_strategy_sign(s32 index, ResidentPacket* buffer)
{
    s32 last;
    u8* phase;
    float* fade;
    float* height;
    float* speed;
    s32 state;
    state = equipment[index]->battle_strategy;
    phase = &strategy_sign_steps[index];
    last = last_strategies[index];
    fade = &strategy_sign_fades[index];
    height = &strategy_sign_heights[index];
    speed = &strategy_sign_speeds[index];

    if (state != last)
    {
        change_strategy(this, index, state, last, phase, fade, height, speed);
    }

    float step = g_battle->frame_ticks;

    if (g_battle->status->pause_flags & BATTLE_PAUSE_MEMBER_PANELS)
    {
        step = 0.0f;
    }

    last_strategies[index] = state;
    s32 ticks = step;

    if (*phase == SIGN_NONE)
    {
        return;
    }

    step_strategy_sign(phase, fade, height, speed, step, ticks);

    BattleState* root = g_battle;
    BattleActor* unit = members[index];
    FieldVec4A position = unit->position;
    FieldVec4A screen;
    float size = members[index]->height;
    position.y -= 0.4f * size;
    project_point(&screen, &position, root);
    float offset_x = screen.x - (float)GS_COORDINATE_CENTRE;
    float offset_y = screen.y - (float)GS_COORDINATE_CENTRE;

    if (offset_x > STRATEGY_SIGN_MAX_X || offset_x < -STRATEGY_SIGN_MAX_X || offset_y > STRATEGY_SIGN_MAX_Y || offset_y < -STRATEGY_SIGN_MAX_Y ||
        screen.z < 0.0f)
    {
        return;
    }

    s32 depth = STRATEGY_SIGN_DEPTH;
    s64* packet = (s64*)resident_packet_reserve(buffer, 6);

    for (s32 pass = 0; pass < 2; pass++)
    {
        s32 shift_y;
        s32 shift_x;
        u32 color;
        s32 kind;
        float scale;
        float stretch;

        place_sign_part(pass, state, kind, color, scale, stretch, shift_x, shift_y);

        *packet++ = sprite_tag.tag;
        *packet++ = sprite_tag.registers;
        *packet++ = BATTLE_SPRITE_PRIM;
        u32* tint = (u32*)packet++;
        set_color(tint, color, *fade * strategy_sign_opacity);
        BattleImageRegion* image = get_image(kind);
        float width = (float)(u32)image->width * scale;
        s32 x = shift_x + (s32)(screen.x - 0.5f * width * area_scale_x);
        s32 y = shift_y + ((s32)screen.y + (s32)*height);
        set_uv((float*)packet++, image->uv_start);
        *packet++ = pack_position(x, y, depth);
        set_uv((float*)packet++, image->uv_end);
        *packet++ = (s64)depth << 32 | ((s64)(s32)(16.0f * ((float)x + width * area_scale_x)) |
                                        (s64)(s32)(16.0f * ((float)y + stretch * (0.5f * (float)(u32)image->height * area_scale_y))) << 16);
    }

    resident_packet_align_cursor(buffer, (u8*)packet);
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Draw the word MANUAL on a member's panel, fading it in or out with the strategy.
 * @param member Place of the member.
 * @param buffer Packet to write to.
 */
void BattleMemberPanels::draw_manual_sign(s32 member, ResidentPacket* buffer)
{
    float level = manual_sign_levels[member];
    float step = g_battle->frame_ticks;
    bool closing;

    if (g_battle->status->pause_flags & BATTLE_PAUSE_MEMBER_PANELS)
    {
        step = 0.0f;
    }

    if (equipment[member]->battle_strategy != BATTLE_STRATEGY_MANUAL)
    {
        level -= 0.1f * step;

        if (level < 0.0f)
        {
            manual_sign_levels[member] = 0.0f;
            return;
        }

        closing = true;
    }
    else
    {
        level += 0.1f * step;

        if (level > 1.0f)
        {
            level = 1.0f;
        }

        closing = false;
    }

    manual_sign_levels[member] = level;
    level *= detail_opacity;

    if (level > 0.0f)
    {
        float shade = 1.0f + 0.19f * lib_sine_degree9(manual_sign_phase);
        s32 offset;
        u32 color = (u32)(128.0f * shade) | (u32)(96.0f * shade) << 8 | (u32)(48.0f * shade) << 16 | 0x80000000;
        offset = column_spacing * member;
        BattleSpritePacket* packet = (BattleSpritePacket*)resident_packet_reserve(buffer, 3);
        packet->tag = sprite_tag;
        packet->primitive = BATTLE_SPRITE_PRIM;
        u32* vertex_color = &packet->color;
        set_color(vertex_color, color, level);
        s32 x = (float)viewport_left + area_scale_x * (7.0f + panels_x + (float)offset);

        if (closing)
        {
            x += (12.0f - 12.0f * level);
        }
        else
        {
            x += (-12.0f + 12.0f * level);
        }

        s32 y = (float)viewport_top + 0.5f * (61.0f + panels_y) * area_scale_y - 1.0f;
        BattleImageRegion* image = get_image(IMAGE_MANUAL);
        set_uv(packet->uv_start, image->uv_start);
        packet->start = pack_position(x, y, MEMBER_PANEL_DEPTH);
        set_uv(packet->uv_end, image->uv_end);
        packet->end = pack_position((float)x + (float)(u32)image->width * area_scale_x,
                                    (float)y + 0.9f * (level * (0.5f * (float)(u32)image->height * area_scale_y)), MEMBER_PANEL_DEPTH);
        resident_packet_align_cursor(buffer, (u8*)(packet + 1));
    }
}
#pragma pop

/**
 * @brief Draw the word ESCAPE on a member's panel; it blinks until the member is out of the battle.
 * @param member Place of the member.
 * @param buffer Packet to write to.
 */
void BattleMemberPanels::draw_escape_sign(s32 member, ResidentPacket* buffer)
{
    float level;
    u32 color;

    if (is_out_of_battle((const BattleObjectB84*)members[member]))
    {
        level = 1.0f;
        color = ESCAPED_SIGN_COLOR;
    }
    else
    {
        level = escape_sign_level;
        color = ESCAPING_SIGN_COLOR;
    }

    level *= detail_opacity;

    if (level > 0.0f)
    {
        s32 offset = column_spacing * member;
        BattleSpritePacket* packet = (BattleSpritePacket*)resident_packet_reserve(buffer, 3);
        u32 tint = 0x80000000;
        u32 shade = (u32)(128.0f * (0.35f + 0.65f * level));
        tint |= ((color & 0xFF) * shade) >> 7;
        tint |= (((color >> 8) & 0xFF) * shade) >> 7 << 8;
        tint |= (((color >> 16) & 0xFF) * shade) >> 7 << 16;
        packet->tag = sprite_tag;
        packet->primitive = BATTLE_SPRITE_PRIM;
        u32* vertex_color = &packet->color;
        set_color(vertex_color, tint, level);
        s32 x = (float)viewport_left + area_scale_x * (7.0f + panels_x + (float)offset);
        s32 y = (float)viewport_top + 0.5f * (58.0f + panels_y) * area_scale_y;
        BattleImageRegion* image = get_image(IMAGE_ESCAPE);
        set_uv(packet->uv_start, image->uv_start);
        packet->start = pack_position(x, y, MEMBER_PANEL_DEPTH);
        set_uv(packet->uv_end, image->uv_end);
        packet->end =
            pack_position((float)x + (float)(u32)image->width * area_scale_x, (float)y + 0.5f * (float)(u32)image->height * area_scale_y, MEMBER_PANEL_DEPTH);
        resident_packet_align_cursor(buffer, (u8*)(packet + 1));
    }
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Get the gray of a brightness.
 * @param level Brightness, one for normal.
 * @return The color.
 */
static inline u32 make_gray(float level)
{
    u32 shade = (u32)(128.0f * level);
    return (shade << 16 | (shade << 8 | shade)) | 0x80000000;
}

/**
 * @brief Write a texture corner in ST coordinates.
 * @param out Receives S and T.
 * @param u Coordinates whose lower half is the column, in 4096ths of the texture.
 * @param v Coordinates whose upper half is the row, in 4096ths of the texture.
 */
static inline void set_corner_uv(float* out, const u32& u, const u32& v)
{
    out[0] = 0.00024414f * (float)(((u & 0xFFFF) | (v & 0xFFFF0000)) & 0xFFFF);
    out[1] = 0.00024414f * (float)((((u & 0xFFFF) | (v & 0xFFFF0000)) >> 16) & 0xFFFF);
}

/**
 * @brief Find an image of the first image table of a battle state.
 * @param battle Battle state.
 * @param index Image index.
 * @return Texture region of the image.
 */
static inline BattleImageRegion* get_image(const BattleState* battle, s32 index)
{
    return &battle->status->image_table->regions[index];
}

/**
 * @brief Choose the icon of a condition and where and how it is drawn, if the member suffers from it.
 * @param self Member panels.
 * @param condition Place of the condition in the list of icons.
 * @param flags Conditions of the member.
 * @param offset_x Receives the distance of its center from the left side of the panel.
 * @param offset_y Receives the distance of its center from the top of the panel.
 * @param scale_x Receives the horizontal scale.
 * @param scale_y Receives the vertical scale.
 * @param level Receives the brightness.
 * @param angle Receives the rotation in radians.
 * @param icon Receives the image.
 * @param visible Receives whether the icon is drawn.
 */
static inline void place_condition_icon(BattleMemberPanels* self, s32 condition, s32 flags, float& offset_x, float& offset_y, float& scale_x, float& scale_y,
                                        float& level, float& angle, s32& icon, bool& visible)
{
    switch (condition)
    {
    case CONDITION_PARALYSIS:
        if (flags & CHARACTER_STATUS_PARALYSIS)
        {
            offset_y = 53.0f;

            if (self->paralysis_ticks >= 3.0f)
            {
                offset_x = 14.0f;

                if (self->paralysis_ticks >= 6.0f)
                {
                    self->paralysis_ticks = 0.0f;
                }
            }
            else
            {
                offset_x = 16.0f;
            }

            icon = IMAGE_PARALYSIS;
            visible = true;
        }

        break;
    case CONDITION_PETRIFICATION:
        if (flags & CHARACTER_STATUS_PETRIFICATION)
        {
            offset_x = 40.0f + 2.0f * lib_sine_degree9(self->condition_phase);
            offset_y = 53.0f + 2.0f * lib_cosine_degree9(self->condition_phase);
            icon = IMAGE_PETRIFICATION;
            visible = true;
        }

        break;
    case CONDITION_FREEZE:
        if (flags & CHARACTER_STATUS_FREEZE)
        {
            level = self->freeze_brightness;
            icon = IMAGE_FREEZE;
            offset_y = 53.0f;
            offset_x = 64.0f;
            visible = true;
        }

        break;
    case CONDITION_SILENCE:
        if (flags & CHARACTER_STATUS_SILENCE)
        {
            scale_x = 1.0f;
            scale_y = 1.0f;
            offset_x = 10.0f;
            offset_y = -6.0f + 3.0f * lib_sine_degree9(self->condition_phase);
            icon = IMAGE_SILENCE;
            visible = true;
        }

        break;
    case CONDITION_CONFUSION:
        if (flags & CHARACTER_STATUS_CONFUSION)
        {
            angle = -self->confusion_angle;
            offset_x = 41.0f;
            offset_y = -6.0f;
            icon = IMAGE_CONFUSION;
            visible = true;
        }

        break;
    case CONDITION_POISON:
        if (flags & CHARACTER_STATUS_POISON)
        {
            scale_x = 0.8f + 0.15f * lib_sine_degree9(self->condition_phase);
            scale_y = scale_x;
            offset_x = 66.0f;
            offset_y = -6.0f;
            icon = IMAGE_POISON;
            visible = true;
        }

        break;
    }
}

/**
 * @brief Turn the four corners of an icon around its center.
 * @param x Horizontal positions.
 * @param y Vertical positions.
 * @param center_x Horizontal position of the center.
 * @param center_y Vertical position of the center.
 * @param sine Sine of the angle.
 * @param cosine Cosine of the angle.
 */
static inline void turn_corners(float* x, float* y, float center_x, float center_y, float sine, float cosine)
{
    for (s32 j = 0; j < 4; j++)
    {
        float dx = x[j] - center_x;
        float dy = y[j] - center_y;
        x[j] = center_x + (dx * cosine - dy * sine);
        y[j] = center_y + (dx * sine + dy * cosine);
    }
}

/**
 * @brief Write the colors, the texture coordinates and the corners of a condition icon.
 * @param packet Sprite.
 * @param image Image of the icon.
 * @param x Horizontal positions of the corners.
 * @param y Vertical positions of the corners.
 * @param level Brightness.
 */
static inline void write_condition_icon(BattleShadedSpritePacket* packet, BattleImageRegion* image, float* x, float* y, float level)
{
    u32* out = &packet->corners[0].color;
    u32 color = make_gray(level);
    out[0] = color;
    ((float*)out)[1] = 1.0f;
    float* uv = packet->corners[0].uv;
    set_uv(uv, image->uv_start);
    packet->corners[0].position = pack_position(x[0], y[0], MEMBER_PANEL_DEPTH);
    packet->corners[1].color = color;
    packet->corners[1].texture_divisor = 1.0f;
    float* uv2 = packet->corners[1].uv;
    set_corner_uv(uv2, image->uv_end, image->uv_start);
    packet->corners[1].position = pack_position(x[1], y[1], MEMBER_PANEL_DEPTH);
    packet->corners[2].color = color;
    packet->corners[2].texture_divisor = 1.0f;
    float* uv3 = packet->corners[2].uv;
    set_corner_uv(uv3, image->uv_start, image->uv_end);
    packet->corners[2].position = pack_position(x[2], y[2], MEMBER_PANEL_DEPTH);
    packet->corners[3].color = color;
    packet->corners[3].texture_divisor = 1.0f;
    float* uv4 = packet->corners[3].uv;
    set_uv(uv4, image->uv_end);
    packet->corners[3].position = pack_position(x[3], y[3], MEMBER_PANEL_DEPTH);
    packet->end = 0;
}

/**
 * @brief Draw an icon for each condition a member suffers from.
 * @param index Place of the member.
 * @param buffer Packet to write to.
 * @param actor Actor of the member.
 */
void BattleMemberPanels::draw_conditions(s32 index, ResidentPacket* buffer, BattleActor* actor)
{
    s32 flags = character_flags(actor->record);

    if (flags & MEMBER_CONDITIONS)
    {
        s32 column = column_spacing * index;

        for (s32 i = 0; i < CONDITION_COUNT; i++)
        {
            float offset_x;
            float offset_y;
            float level;
            float scale_x;
            float scale_y;
            float angle;
            s32 icon;
            bool visible;

            level = 1.0f;
            visible = false;
            scale_x = 0.85f;
            scale_y = 0.85f;
            angle = 0.0f;

            place_condition_icon(this, i, flags, offset_x, offset_y, scale_x, scale_y, level, angle, icon, visible);

            if (visible)
            {
                BattleImageRegion* image = get_image(g_battle, icon);
                u16 page = g_battle->status->image_address;
                u16 block = g_battle->status->palette_address;
                load_battle_palette(buffer, block);
                resident_packet_set_tex0_2(buffer, (u64)page | BATTLE_IMAGE_TEX0 | (u64)block << 37 | GS_TEX0_CSA(image->palette_row));
                BattleShadedSpritePacket* packet = (BattleShadedSpritePacket*)resident_packet_reserve(buffer, 7);
                packet->tag = shaded_sprite_tag;
                packet->primitive = BATTLE_SPRITE_STRIP_PRIM;
                float x[4];
                float y[4];
                float width = scale_x * (float)(u32)image->width;
                float height = scale_y * (float)(u32)image->height;
                float left = viewport_left + area_scale_x * (column + (panels_x + offset_x) - 0.5f * width);
                float top = viewport_top + area_scale_y * (0.5f * (panels_y + offset_y - 0.5f * height));
                width *= area_scale_x;
                height *= 0.5f * area_scale_y;
                float right = left + width;
                float bottom = top + height;
                x[0] = left;
                y[0] = top;
                x[1] = right;
                y[1] = top;
                x[2] = left;
                y[2] = bottom;
                x[3] = right;
                y[3] = bottom;

                if (angle != 0.0f)
                {
                    float sine = lib_sine_degree9(angle);
                    float cosine = lib_cosine_degree9(angle);
                    float center_x = viewport_left + area_scale_x * (column + (panels_x + offset_x));
                    float center_y = viewport_top + area_scale_y * (0.5f * (panels_y + offset_y));

                    turn_corners(x, y, center_x, center_y, sine, cosine);
                }

                write_condition_icon(packet, image, x, y, level);
                resident_packet_align_cursor(buffer, (u8*)(packet + 1));
            }
        }
    }
}
#pragma pop

/**
 * @brief Get the HP of a member as they are shown, and the color for them.
 * @param self Member panels.
 * @param index Place of the member.
 * @param record Record of the member.
 * @param value Receives the HP.
 * @param color Receives the color.
 */
static inline void read_shown_hp(BattleMemberPanels* self, s32 index, LibCharacterRecord* record, s32& value, u32& color)
{
    value = read_character_hp(record);
    limit_shown_value(value, MEMBER_MAX_VALUE, MEMBER_HP_BIAS);

    if (value <= 0)
    {
        color = MEMBER_EMPTY_COLOR;
    }
    else if (self->members[index]->is_hp_low() != 0)
    {
        color = MEMBER_LOW_COLOR;
    }
    else
    {
        color = MEMBER_NORMAL_COLOR;
    }
}

/**
 * @brief Get the MP of a member as they are shown, and the color for them.
 * @param record Record of the member.
 * @param value Receives the MP.
 * @param color Receives the color.
 */
static inline void read_shown_mp(LibCharacterRecord* const& record, s32& value, u32& color)
{
    value = read_character_mp(record);
    limit_shown_value(value, MEMBER_MAX_VALUE, MEMBER_MP_BIAS);

    float ratio = (float)value / (float)read_character_max_mp(record);

    if (value <= 0)
    {
        color = MEMBER_EMPTY_COLOR;
    }
    else if (ratio < MEMBER_LOW_MP_RATIO)
    {
        color = MEMBER_LOW_COLOR;
    }
    else
    {
        color = MEMBER_NORMAL_COLOR;
    }
}

/**
 * @brief Get the fury of a member as it is shown, and the color for it; low fury glows.
 * @param self Member panels.
 * @param record Record of the member.
 * @param value Receives the fury in percent.
 * @param color Receives the color.
 */
static inline void read_shown_fury(BattleMemberPanels* self, LibCharacterRecord* record, s32& value, u32& color)
{
    value = FURY_SCALE * record->scaled_fury;

    if (value > MEMBER_MAX_FURY)
    {
        value = MEMBER_MAX_FURY;
    }

    if (value < 0)
    {
        value = 0;
    }

    if (value <= 0)
    {
        color = MEMBER_EMPTY_COLOR;
    }
    else if (value >= MEMBER_MAX_FURY)
    {
        color = MEMBER_NORMAL_COLOR;
    }
    else
    {
        color = MEMBER_LOW_COLOR;
    }

    if (value <= MEMBER_LOW_FURY)
    {
        float factor = 0.9f + 0.22f * lib_sine_degree9(self->low_fury_phase);
        scale_rgb_in_place(color, factor);
    }
}

/**
 * @brief Draw HP, MP and fury of a member as numbers, in a warning color when they are low.
 * @param index Place of the member.
 * @param buffer Packet to write to.
 */
void BattleMemberPanels::draw_numbers(s32 index, ResidentPacket* buffer)
{
    s32 offset = column_spacing * index;
    BattleSpritePacket* packet = (BattleSpritePacket*)resident_packet_reserve(buffer, 0x2D);
    float shift;
    float top;
    float scale_x;
    float scale_y;
    s32 origin_x = viewport_left;
    top = panels_y - MEMBER_GAUGE_RISE + 8.0f * (1.0f - detail_opacity);
    shift = panels_x;
    scale_x = area_scale_x;
    scale_y = area_scale_y;
    s32 origin_y = viewport_top;

    for (s32 i = 0; i < GAUGE_COUNT; i++)
    {
        LibCharacterRecord* record = records[index];
        s32 value;
        u32 color;

        if (i == GAUGE_HP)
        {
            read_shown_hp(this, index, record, value, color);
        }
        else if (i == GAUGE_MP)
        {
            read_shown_mp(record, value, color);
        }
        else
        {
            read_shown_fury(this, record, value, color);
        }

        char text[16];
        resident_format_decimal(text, value, 0, ' ');
        s32 length = strlen(text);
        float pen = MEMBER_NUMBERS_RIGHT;
        const GsGifTag* tag = &sprite_tag;

        if (i == GAUGE_FURY)
        {
            color = scale_alpha(color, detail_opacity);
            BattleImageRegion* image = get_image(IMAGE_PERCENT);
            float width = (float)(u32)image->width;
            float height = (float)(u32)image->height;
            pen -= width - MEMBER_DIGIT_OVERLAP;
            packet->tag = *tag;
            packet->primitive = BATTLE_SPRITE_PRIM;
            packet->color = color;
            packet->texture_divisor = 1.0f;
            s32 x = (float)origin_x + scale_x * ((float)offset + (1.0f + shift + pen));
            s32 y = (float)origin_y + scale_y * ((3.0f + top + (float)(i * MEMBER_GAUGE_SPACING)) / 2.0f);
            place_sprite(packet, image, x, y, (float)x + width * scale_x, (float)y + height / 2.0f * scale_y, MEMBER_PANEL_DEPTH);
            packet++;
        }

        for (s32 j = 0; j < length; j++)
        {
            BattleImageRegion* image = get_image(text[length - 1 - j] - '0' + IMAGE_SMALL_ZERO);
            float width = (float)(u32)image->width;
            float height = (float)(u32)image->height;
            pen -= width - MEMBER_DIGIT_OVERLAP;
            packet->tag = *tag;
            packet->primitive = BATTLE_SPRITE_PRIM;
            packet->color = color;
            packet->texture_divisor = 1.0f;
            s32 x = (float)origin_x + scale_x * ((float)offset + (shift + pen));
            s32 y = (float)origin_y + scale_y * (0.5f * (top - 1.0f + (float)(i * MEMBER_GAUGE_SPACING)));
            place_sprite(packet, image, x, y, (float)x + width * scale_x, (float)y + 0.5f * height * scale_y, MEMBER_PANEL_DEPTH);
            packet++;
        }
    }

    resident_packet_align_cursor(buffer, (u8*)packet);
}

/** The four strips of one bar: its shadow, its frame, the part that was just lost and the bar itself. */
struct MemberBarPacket
{
    BattleFlatQuadPacket shadow;
    BattleFlatQuadPacket frame;
    BattleFlatQuadPacket lost;
    BattleShadedQuadPacket bar;
};

/**
 * @brief Write the corners of a strip whose lower side is shifted to the left.
 * @param quad Strip.
 * @param x Left end of the upper side in pixels.
 * @param y Top side in pixels.
 * @param lower_x Left end of the lower side in pixels.
 * @param width Width in pixels.
 * @param height Height in pixels.
 */
static inline void place_slanted_quad(BattleFlatQuadPacket* quad, s32 x, s32 y, s32 lower_x, s32 width, s32 height)
{
    quad->corners[0] = pack_position(x, y, MEMBER_PANEL_DEPTH);
    quad->corners[1] = pack_position_y_first(x + width, y, MEMBER_PANEL_DEPTH);
    quad->corners[2] = pack_position(lower_x, y + height, MEMBER_PANEL_DEPTH);
    quad->corners[3] = pack_position(lower_x + width, y + height, MEMBER_PANEL_DEPTH);
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Draw the bars for HP, MP and fury of a member, with the part that was just lost and their labels.
 * @param index Place of the member.
 * @param buffer Packet to write to.
 */
void BattleMemberPanels::draw_bars(s32 index, ResidentPacket* buffer)
{
    s32 offset = column_spacing * index;
    MemberBarPacket* packet = (MemberBarPacket*)resident_packet_reserve(buffer, 0x2D);
    float base_x = panels_x;
    float base_y = panels_y - MEMBER_GAUGE_RISE + 8.0f * (1.0f - detail_opacity);
    float scale_x = area_scale_x;
    float scale_y = area_scale_y;
    s32 origin_x = viewport_left;
    s32 origin_y = viewport_top;

    for (s32 i = 0; i < GAUGE_COUNT; i++)
    {
        float alpha;
        s32 width;
        s32 height;

        if (i == GAUGE_FURY)
        {
            alpha = detail_opacity;
        }
        else
        {
            alpha = 1.0f;
        }

        {
            packet->shadow.tag = flat_quad_tag;
            packet->shadow.primitive = BATTLE_QUAD_PRIM;
            s32 x = (float)origin_x + scale_x * (94.0f + base_x + (float)offset);
            width = 102.0f * scale_x;
            height = 4.0f * scale_y;
            s32 y = (float)origin_y + scale_y * ((16.0f + base_y + (float)(i * MEMBER_GAUGE_SPACING)) / 2.0f);
            packet->shadow.color = (u32)(112.0f * alpha) << 24 | MEMBER_BAR_SHADOW_COLOR;
            place_slanted_quad(&packet->shadow, x, y, x - 6, width, height);
        }

        {
            s32 x = (float)origin_x + scale_x * (92.0f + base_x + (float)offset);
            width = 103.0f * scale_x;
            s32 y = (float)origin_y + scale_y * ((13.0f + base_y + (float)(i * MEMBER_GAUGE_SPACING)) / 2.0f);
            height = 4.0f * scale_y;
            packet->frame.tag = flat_quad_tag;
            packet->frame.primitive = BATTLE_QUAD_PRIM;
            packet->frame.color = scale_alpha(g_member_bar_frame_colors[i], alpha);
            place_slanted_quad(&packet->frame, x, y, x - 7, width, height);
        }

        packet->lost.tag = flat_quad_tag;
        s32 x = (float)origin_x + scale_x * (93.0f + base_x + (float)offset);
        s32 y = (float)origin_y + scale_y * ((14.0f + base_y + (float)(i * MEMBER_GAUGE_SPACING)) / 2.0f);
        height = 3.0f * scale_y;

        {
            width = lost_widths[index][i];
            packet->lost.primitive = BATTLE_QUAD_PRIM;
            packet->lost.color = make_color(alpha, MEMBER_BAR_LOST_COLOR);
            place_slanted_quad(&packet->lost, x, y, x - 6, width, height);
        }

        float glow = 1.0f;
        s32 x2 = (float)origin_x + scale_x * (93.0f + base_x + (float)offset);
        packet->bar.tag = shaded_quad_tag;
        LibCharacterRecord* record = records[index];
        s32 current;
        s32 maximum;

        if (i == GAUGE_HP)
        {
            current = character_hp(record);
            maximum = character_max_hp(record);
        }
        else if (i == GAUGE_MP)
        {
            current = character_mp(record);
            maximum = character_max_mp(record);
        }
        else
        {
            current = FURY_SCALE * record->scaled_fury;
            maximum = MEMBER_MAX_FURY;

            if ((float)current <= MEMBER_LOW_FURY)
            {
                glow = 0.8f + 0.2f * lib_sine_degree9(low_fury_phase);
            }
        }

        packet->bar.primitive = BATTLE_QUAD_PRIM;
        width = MEMBER_GAUGE_WIDTH * scale_x * (float)current / (float)maximum;
        packet->bar.corners[0].color = scale_rgb(scale_alpha(g_member_bar_colors[i][0], alpha), glow);
        packet->bar.corners[0].position = pack_position(x2, y, MEMBER_PANEL_DEPTH);
        packet->bar.corners[1].color = scale_rgb(scale_alpha(g_member_bar_colors[i][1], alpha), glow);
        packet->bar.corners[1].position = pack_position_y_first(x2 + width, y, MEMBER_PANEL_DEPTH);
        packet->bar.corners[2].color = scale_rgb(scale_alpha(g_member_bar_colors[i][2], alpha), glow);
        packet->bar.corners[2].position = pack_position(x2 - 6, y + height, MEMBER_PANEL_DEPTH);
        packet->bar.corners[3].color = scale_rgb(scale_alpha(g_member_bar_colors[i][3], alpha), glow);
        packet->bar.corners[3].position = pack_position(x2 - 6 + width, y + height, MEMBER_PANEL_DEPTH);
        packet->bar.end = 0;
        packet++;
    }

    resident_packet_align_cursor(buffer, (u8*)packet);
    u16 page = g_battle->status->image_address;
    u16 block = g_battle->status->palette_address;
    load_battle_palette(buffer, block);
    resident_packet_set_tex0_2(buffer, (u64)page | BATTLE_IMAGE_TEX0 | (u64)block << 37);
    BattleSpritePacket* label = (BattleSpritePacket*)resident_packet_reserve(buffer, 9);

    for (s32 i = 0; i < GAUGE_COUNT; i++)
    {
        label->tag = sprite_tag;
        u32 color;

        if (i == GAUGE_FURY)
        {
            color = make_color(detail_opacity, 0x808080);
        }
        else
        {
            color = MEMBER_NORMAL_COLOR;
        }

        label->primitive = BATTLE_SPRITE_PRIM;
        set_color(&label->color, color);
        BattleImageRegion* image = get_image(g_member_bar_labels[i]);
        s32 x = (float)origin_x + scale_x * (80.0f + base_x + (float)offset);
        s32 y = (float)origin_y + scale_y * ((base_y + 23.5f * (float)i) / 2.0f);
        set_uv(label->uv_start, image->uv_start);
        label->start = pack_position(x, y, MEMBER_PANEL_DEPTH);
        set_uv(label->uv_end, image->uv_end);
        label->end = pack_position((float)x + (float)(u32)image->width * scale_x, (float)y + (float)(u32)image->height / 2.0f * scale_y, MEMBER_PANEL_DEPTH);
        label++;
    }

    resident_packet_align_cursor(buffer, (u8*)label);
}
#pragma pop

/**
 * @brief Write the corners of an upright rectangle.
 * @param quad Rectangle.
 * @param x Left side in pixels.
 * @param y Top side in pixels.
 * @param width Width in pixels.
 * @param height Height in pixels.
 * @param depth Depth value.
 */
static inline void place_flat_quad(BattleFlatQuadPacket* quad, s32 x, s32 y, s32 width, s32 height, s32 depth)
{
    quad->corners[0] = pack_position(x, y, depth);
    quad->corners[1] = pack_position_y_first(x + width, y, depth);
    quad->corners[2] = pack_position(x, y + height, depth);
    quad->corners[3] = pack_position(x + width, y + height, depth);
}

/**
 * @brief Set up a GIF tag for a textured sprite with its texture coordinates in texels.
 * @param tag Tag.
 */
static inline void set_up_pixel_sprite_tag(GsGifTag* tag)
{
    tag->tag = 0x6400000000000001;
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_PRIM;
    tag->fields.register1 = GIF_REGISTER_RGBAQ;
    tag->fields.register2 = GIF_REGISTER_UV;
    tag->fields.register3 = GIF_REGISTER_XYZ2;
    tag->fields.register4 = GIF_REGISTER_UV;
    tag->fields.register5 = GIF_REGISTER_XYZ2;
}

/**
 * @brief Work out where a portrait is drawn.
 * @param self Member panels.
 * @param offset Distance of the panel from the first one.
 * @param shake_x Horizontal shake in pixels.
 * @param shake_y Vertical shake in pixels.
 * @param x Receives the left side.
 * @param y Receives the top side.
 * @param width Receives the width.
 * @param height Receives the height.
 */
static inline void place_portrait(BattleMemberPanels* self, s32 offset, s32 shake_x, s32 shake_y, s32& x, s32& y, s32& width, s32& height)
{
    if (g_battle->status->unk08_bits.is_widescreen)
    {
        x = (float)shake_x + ((float)self->viewport_left + self->area_scale_x * (12.0f + self->panels_x + (float)offset));
        y = (float)shake_y + ((float)self->viewport_top + 0.5f * (self->panels_y - 10.0f) * self->area_scale_y);
        width = 3.0f + 0.75f * ((float)MEMBER_FACE_SIZE * self->area_scale_x);
        height = (float)(MEMBER_FACE_SIZE / 2) * self->area_scale_y;
    }
    else
    {
        x = (float)shake_x + ((float)self->viewport_left + self->area_scale_x * (5.0f + self->panels_x + (float)offset));
        y = (float)shake_y + ((float)self->viewport_top + 0.5f * (self->panels_y - 8.0f) * self->area_scale_y);
        width = (float)MEMBER_FACE_SIZE * self->area_scale_x;
        height = (float)(MEMBER_FACE_SIZE / 2) * self->area_scale_y;
    }
}

/**
 * @brief Choose the colors of a portrait: gray for a fallen member, faint for one who has left the battle.
 * @param self Member panels.
 * @param member Place of the member.
 * @param fallen Nonzero when the member is down.
 * @param color Receives the color of the face.
 * @param back_color Receives the color behind the face.
 */
static inline void choose_portrait_colors(BattleMemberPanels* self, s32 member, s32 fallen, u32& color, u32& back_color)
{
    if (fallen != 0)
    {
        color = FALLEN_FACE_COLOR;
        back_color = FALLEN_BACK_COLOR;
    }
    else if (is_out_of_battle((const BattleObjectB84*)self->members[member]))
    {
        color = ESCAPED_FACE_COLOR;
        back_color = ESCAPED_BACK_COLOR;
    }
    else
    {
        color = MEMBER_NORMAL_COLOR;
    }
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Write a color scaled by a brightness and the Q value after it.
 * @param out Receives both words.
 * @param color Color.
 * @param level Brightness.
 */
static inline void set_lit_color(u32* out, u32 color, float level)
{
    out[0] = scale_rgb(color, level);
    ((float*)out)[1] = 1.0f;
}

/**
 * @brief Pack the middle of a texel as a GS UV value.
 * @param u Column.
 * @param v Row.
 * @return The packed value.
 */
static inline s64 pack_uv(s32 u, s32 v)
{
    return ((u << 4) + 8) | ((v << 4) + 8) << 16;
}

/**
 * @brief Draw the face of a member.
 * @param member Place of the member.
 * @param buffer Packet to write to.
 * @param record Record of the member.
 * @param actor Actor of the member.
 */
void BattleMemberPanels::draw_portrait(s32 member, ResidentPacket* buffer, LibCharacterRecord* record, BattleActor* actor)
{
    s32 offset = column_spacing * member;
    s32 fallen = character_flags(record);
    fallen &= CHARACTER_STATUS_DOWN;
    BattleStatus* battle = g_battle->status;
    u16 page = battle->face_image_address;
    u16 row = battle->face_palette_address;

    if (fallen != 0)
    {
        row += FALLEN_FACE_PALETTE;
    }
    else
    {
        row += (u16)(member * FACE_PALETTE_COLORS / GS_VRAM_BLOCK_WORDS);
    }

    load_battle_palette(buffer, row);
    resident_packet_set_tex0_2(buffer, (u64)page | BATTLE_FACE_TEX0 | (u64)row << 37);
    BattleFlatQuadPacket* packet = (BattleFlatQuadPacket*)resident_packet_reserve(buffer, 16);
    s32 shake_x = 0;
    s32 shake_y = 0;

    if (shake_ticks[member] > 0 && !(g_battle->status->pause_flags & BATTLE_PAUSE_MEMBER_PANELS))
    {
        s32 range = shake_ticks[member] * MEMBER_SHAKE_RANGE / MEMBER_SHAKE_TICKS;
        shake_x = resident_random_range(-range, range);
        shake_y = resident_random_range(-range, range);
    }

    u32 back_color = MEMBER_BACK_COLOR;
    u32 color;

    choose_portrait_colors(this, member, fallen, color, back_color);

    s32 u = member * MEMBER_FACE_SIZE;
    s32 x, y, width, height;

    place_portrait(this, offset, shake_x, shake_y, x, y, width, height);

    if (back_color != 0)
    {
        packet->tag = flat_quad_tag;
        packet->primitive = BATTLE_QUAD_PRIM;
        packet->color = back_color;
        place_flat_quad(packet, x, y, width, height, MEMBER_PANEL_DEPTH);
        packet++;
    }

    float level;

    if (g_battle->unk2c_bits.is_versus == 0 && (g_battle->shown_target == actor || (g_battle->target_flags & TARGETS_WHOLE_PARTY) == TARGETS_WHOLE_PARTY))
    {
        level = 0.82f + 0.25f * lib_sine_degree9(target_glow_phase);
    }
    else
    {
        level = 1.0f;
    }

    drawn_target_flags = g_battle->target_flags & TARGETS_WHOLE_PARTY;
    drawn_target = g_battle->shown_target;
    BattlePixelSpritePacket* image = (BattlePixelSpritePacket*)packet;
    set_up_pixel_sprite_tag(&image->tag);
    image->primitive = BATTLE_PIXEL_SPRITE_PRIM;
    u32* vertex_color = &image->color;
    set_lit_color(vertex_color, color, level);
    x += 2;
    y += 2;
    width -= 4;
    height -= 4;
    image->uv_start = pack_uv(u, 0);
    image->start = pack_position(x, y, MEMBER_PANEL_DEPTH);
    image->uv_end = pack_uv(u + MEMBER_FACE_SIZE, MEMBER_FACE_SIZE);
    image->end = pack_position(x + width, y + height, MEMBER_PANEL_DEPTH);
    resident_packet_align_cursor(buffer, (u8*)(image + 1));
}
#pragma pop

/**
 * @brief Write a strip of four corners with one color at the top and another at the bottom.
 * @param quad Strip.
 * @param x Left side in pixels.
 * @param y Top side in pixels.
 * @param width Width in pixels.
 * @param height Height in pixels.
 * @param colors Color of the top and of the bottom.
 * @param depth Depth value.
 */
static inline void place_gradient(BattleShadedQuadPacket* quad, s32 x, s32 y, s32 width, s32 height, u32* colors, s32 depth)
{
    quad->primitive = BATTLE_QUAD_PRIM;
    quad->corners[0].color = colors[0];
    quad->corners[0].position = pack_position(x, y, depth);
    quad->corners[1].color = colors[0];
    quad->corners[1].position = pack_position_y_first(x + width, y, depth);
    quad->corners[2].color = colors[1];
    quad->corners[2].position = pack_position(x, y + height, depth);
    quad->corners[3].color = colors[1];
    quad->corners[3].position = pack_position(x + width, y + height, depth);
    quad->end = 0;
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Scale a color's alpha.
 * @param color Color to change.
 * @param alpha Scale, 30 for the full alpha.
 */
static inline void fade_color_by_ticks(u32& color, s32 alpha)
{
    u32 scaled = (color >> 0x18) & 0xFF;
    scaled = scaled * alpha / MEMBER_SHAKE_TICKS;
    color = scaled << 0x18 | (color & 0xFFFFFF);
}

/**
 * @brief Draw a red gradient over a member's panel that fades with the time since the damage.
 * @param index Place of the member.
 * @param buffer Packet to write to.
 */
void BattleMemberPanels::draw_damage_tint(s32 index, ResidentPacket* buffer)
{
    if (detail_opacity >= 1.0f)
    {
        s32 offset = column_spacing * index;
        BattleShadedQuadPacket* packet = (BattleShadedQuadPacket*)resident_packet_reserve(buffer, 6);
        packet->tag = shaded_quad_tag;
        s32 x = viewport_left + area_scale_x * (panels_x + offset);
        s32 y = viewport_top + (panels_y - 15.0f) / 2.0f * area_scale_y;
        s32 width = MEMBER_PANEL_WIDTH * area_scale_x;
        s32 height = MEMBER_PANEL_HEIGHT * area_scale_y;
        u32 colors[2];
        colors[0] = MEMBER_TINT_TOP_COLOR;
        colors[1] = MEMBER_TINT_BOTTOM_COLOR;

        for (s32 i = 0; i < 2; i++)
        {
            fade_color_by_ticks(colors[i], shake_ticks[index]);
        }

        place_gradient(packet, x, y, width, height, colors, MEMBER_TINT_DEPTH);
        resident_packet_align_cursor(buffer, (u8*)(packet + 1));
    }
}
#pragma pop

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Scale a color's alpha.
 * @param color Color to change.
 * @param alpha Scale in sixty-fourths.
 */
static inline void fade_color_fixed(u32& color, float alpha)
{
    color = (color & 0xFFFFFF) | ((color & 0xFF000000) >> 24) * (u32)alpha >> 6 << 24;
}

/**
 * @brief Write the corners of one of the four edges that run around a panel.
 * @param edge Edge.
 * @param side 0 for the top, 1 for the right, 2 for the bottom, 3 for the left.
 * @param x Left side of the panel in pixels.
 * @param y Top side of the panel in pixels.
 * @param width Width of the panel in pixels.
 * @param height Height of the panel in pixels.
 * @return Place behind the edge.
 */
static inline BattleFlatQuadPacket* place_frame_edge(BattleFlatQuadPacket* edge, s32 side, s32 x, s32 y, s32 width, s32 height)
{
    if (side == 0)
    {
        edge->corners[0] = pack_position(x, y - 2, MEMBER_FRAME_DEPTH);
        edge->corners[1] = pack_position_y_first(x + width, y - 2, MEMBER_FRAME_DEPTH);
        edge->corners[2] = pack_position(x, y, MEMBER_FRAME_DEPTH);
        edge->corners[3] = pack_position_y_first(x + width, y, MEMBER_FRAME_DEPTH);
        return edge + 1;
    }
    else if (side == 1)
    {
        edge->corners[0] = pack_position_y_first(x + width, y, MEMBER_FRAME_DEPTH);
        edge->corners[1] = pack_position_y_first(x + width + 2, y, MEMBER_FRAME_DEPTH);
        edge->corners[2] = pack_position(x + width, y + height, MEMBER_FRAME_DEPTH);
        edge->corners[3] = pack_position(x + width + 2, y + height, MEMBER_FRAME_DEPTH);
        return edge + 1;
    }
    else if (side == 2)
    {
        edge->corners[0] = pack_position(x, y + height, MEMBER_FRAME_DEPTH);
        edge->corners[1] = pack_position(x + width, y + height, MEMBER_FRAME_DEPTH);
        edge->corners[2] = pack_position(x, y + height + 2, MEMBER_FRAME_DEPTH);
        edge->corners[3] = pack_position(x + width, y + height + 2, MEMBER_FRAME_DEPTH);
        return edge + 1;
    }
    else
    {
        edge->corners[0] = pack_position(x - 2, y, MEMBER_FRAME_DEPTH);
        edge->corners[1] = pack_position(x, y, MEMBER_FRAME_DEPTH);
        edge->corners[2] = pack_position(x - 2, y + height, MEMBER_FRAME_DEPTH);
        edge->corners[3] = pack_position(x, y + height, MEMBER_FRAME_DEPTH);
        return edge + 1;
    }
}

/**
 * @brief Let the edges of the frame brighten, stay, darken and start again.
 * @param self Member panels.
 */
static inline void step_frame_edges(BattleMemberPanels* self)
{
    float step = g_battle->frame_ticks;

    switch (self->frame_edge_step)
    {
    case BattleMemberPanels::BLINK_BRIGHTENING:
        self->frame_edge_level += 0.095f * step;

        if (self->frame_edge_level > FRAME_BRIGHT_LEVEL)
        {
            self->frame_edge_level = FRAME_BRIGHT_LEVEL;
            self->frame_edge_step++;
        }

        break;
    case BattleMemberPanels::BLINK_BRIGHT:
        self->frame_edge_ticks += (u8)(s32)step;

        if (self->frame_edge_ticks > FRAME_BRIGHT_TICKS)
        {
            self->frame_edge_ticks = 0;
            self->frame_edge_step++;
        }

        break;
    case BattleMemberPanels::BLINK_DARKENING:
        self->frame_edge_level -= 0.095f * step;

        if (self->frame_edge_level < FRAME_DARK_LEVEL)
        {
            self->frame_edge_level = FRAME_DARK_LEVEL;
            self->frame_edge_step++;
        }

        // Runs on into the dark wait.
    default:
        self->frame_edge_ticks += (u8)(s32)step;

        if (self->frame_edge_ticks > FRAME_DARK_TICKS)
        {
            self->frame_edge_ticks = 0;
            self->frame_edge_step = BattleMemberPanels::BLINK_BRIGHTENING;
        }

        break;
    }
}

/**
 * @brief Draw the glow and the frame of the controlled member's panel; they slide there from the last one.
 * @param member Place of the controlled member.
 * @param buffer Packet to write to.
 */
void BattleMemberPanels::draw_controlled_frame(s32 member, ResidentPacket* buffer)
{
    if (detail_opacity >= 1.0f)
    {
        if (framed_member != g_battle->status->controlled_member)
        {
            frame_glow_phase = 0.0f;
        }

        framed_member = g_battle->status->controlled_member;
        s32 offset = column_spacing * member;
        s64* packet = (s64*)resident_packet_reserve(buffer, 12);

        if (!(g_battle->status->pause_flags & BATTLE_PAUSE_MEMBER_PANELS))
        {
            float delta = (float)offset - frame_x;
            delta = delta / (4.0f / (float)g_battle->frame_ticks);
            frame_x += delta;
        }

        s32 x = viewport_left + area_scale_x * (panels_x + frame_x);
        s32 y = viewport_top + (panels_y - 15.0f) / 2.0f * area_scale_y;
        s32 width = MEMBER_PANEL_WIDTH * area_scale_x;
        s32 height = MEMBER_PANEL_HEIGHT * area_scale_y;
        u32 colors[2];
        colors[0] = MEMBER_GLOW_TOP_COLOR;
        colors[1] = MEMBER_GLOW_BOTTOM_COLOR;

        for (s32 i = 0; i < 2; i++)
        {
            fade_color_fixed(colors[i], 52.0f + 28.0f * lib_sine_degree9(frame_glow_phase));
        }

        BattleShadedQuadPacket* quad = (BattleShadedQuadPacket*)packet;
        quad->tag = shaded_quad_tag;
        place_gradient(quad, x, y, width, height, colors, MEMBER_FRAME_DEPTH);
        packet += 12;

        if (!(g_battle->status->pause_flags & BATTLE_PAUSE_MEMBER_PANELS))
        {
            step_frame_edges(this);
        }

        const GsGifTag* edge_tag = &flat_quad_tag;

        for (s32 j = 0; j < 4; j++)
        {
            BattleFlatQuadPacket* edge = (BattleFlatQuadPacket*)packet;
            edge->tag = *edge_tag;
            edge->primitive = BATTLE_QUAD_PRIM;
            float level = 0.21f + 0.75f * frame_edge_level;
            u32 color = (u32)(12.0f * level) | (u32)(168.0f * level) << 8 | (u32)(176.0f * level) << 16 | 0x80000000;
            edge->color = scale_alpha(color, frame_edge_level);

            packet = (s64*)place_frame_edge(edge, j, x, y, width, height);
        }

        resident_packet_align_cursor(buffer, (u8*)packet);
    }
}
#pragma pop

/** @brief Fill the current packet with the panels of all members. */
void BattleMemberPanels::draw_panels()
{
    is_buffer_ready[fill_index] = 0;
    ResidentPacket* buffer = packets[fill_index];
    resident_packet_rewind(buffer);
    begin_packet(buffer);
    buffer->is_blended = 1;
    resident_packet_set_alpha_2(buffer, g_normal_blend_alpha[0]);
    ResidentPacket* current_buffer = packets[fill_index];
    BattleRegisterPacket* header = (BattleRegisterPacket*)resident_packet_reserve(current_buffer, 2);
    header->tag.tag = 0x1000000000000001;
    header->tag.registers = 0;
    header->tag.fields.register0 = GIF_REGISTER_AD;
    header->value = MEMBER_PANEL_TEST;
    header->address = GS_REGISTER_TEST_2;
    resident_packet_align_cursor(current_buffer, (u8*)(header + 1));

    for (s32 i = 0; i < MEMBER_COUNT; i++)
    {
        BattleActor* controlled = members[i];

        if (controlled != 0 && controlled->battle_slot == g_battle->status->controlled_member && g_battle->unk2c_bits.is_versus == 0)
        {
            draw_controlled_frame(i, buffer);
            break;
        }
    }

    for (s32 j = 0; j < MEMBER_COUNT; j++)
    {
        LibCharacterRecord* record = records[j];

        if (record->character_id != 0)
        {
            if (shake_ticks[j] > 0)
            {
                draw_damage_tint(j, buffer);
            }

            draw_portrait(j, buffer, record, members[j]);
            BattleActor* actor = members[j];

            if (actor != 0)
            {
                draw_conditions(j, buffer, actor);
            }

            draw_bars(j, buffer);
            draw_numbers(j, buffer);

            if (g_battle->status->unk07_bits.is_escaping != 0 && members[j]->is_down() == 0)
            {
                draw_escape_sign(j, buffer);
            }
            else if (g_battle->unk2c_bits.is_versus == 0)
            {
                draw_manual_sign(j, buffer);
            }

            if (g_battle->unk2c_bits.is_versus != 0)
            {
                draw_player_icon(j, buffer, members[j]);
            }

            draw_strategy_sign(j, buffer);
        }
    }

    end_packet(buffer);
    is_buffer_ready[fill_index] = 1;
}

/**
 * @brief Take the panels off the screen and destroy them.
 * @param self Member panels.
 */
static inline void remove_panels(BattleMemberPanels* self)
{
    self->is_packet_ready = 0;
    g_battle->app->member_panels = 0;
    lib_object_detach_owner(self);
    self->destroy();
}

/**
 * @brief Move the phases of all glowing and moving parts on.
 * @param self Member panels.
 * @param time Ticks since the last update, zero during a pause.
 */
static inline void advance_phases(BattleMemberPanels* self, float time)
{
    self->freeze_flash_wait -= time;

    if (self->freeze_brightness == 1.0f && self->freeze_flash_wait <= 0.0f)
    {
        self->freeze_brightness = FREEZE_FLASH_BRIGHTNESS;
        self->freeze_flash_wait = FREEZE_FLASH_TICKS;
    }

    self->frame_glow_phase += 0.065f * time;
    self->manual_sign_phase += 0.058f * time;
    self->player_icon_phase += 0.078f * time;
    self->low_fury_phase += 0.17f * time;
    self->target_glow_phase += 0.14f * time;
    self->condition_phase += 0.1f * time;
    self->paralysis_ticks += time;
    self->confusion_angle += 0.025f * time;

    if (self->freeze_brightness > 1.0f)
    {
        self->freeze_brightness -= 0.1f * time;
    }
    else
    {
        self->freeze_brightness = 1.0f;
    }

    if (self->drawn_target != g_battle->shown_target || self->drawn_target_flags != (g_battle->target_flags & TARGETS_WHOLE_PARTY))
    {
        self->target_glow_phase = 5.0f;
    }

    wrap_phase(self->frame_glow_phase, MEMBER_MAX_PHASE);
    wrap_phase(self->manual_sign_phase, MEMBER_MAX_PHASE);
    wrap_phase(self->player_icon_phase, MEMBER_MAX_PHASE);
    wrap_phase(self->low_fury_phase, MEMBER_MAX_PHASE);
    wrap_phase(self->condition_phase, MEMBER_MAX_PHASE);
    wrap_phase(self->paralysis_ticks, MEMBER_MAX_PHASE);
    wrap_phase(self->confusion_angle, MEMBER_MAX_SHORT_PHASE);
    wrap_phase(self->target_glow_phase, MEMBER_MAX_SHORT_PHASE);
}

/**
 * @brief Let the escape sign appear, stay, darken and start again.
 * @param self Member panels.
 * @param frames Ticks since the last update.
 * @param time The same ticks as a float.
 */
static inline void step_escape_sign(BattleMemberPanels* self, s32 frames, float time)
{
    switch (self->escape_sign_step)
    {
    case BattleMemberPanels::BLINK_BRIGHTENING:
        self->escape_sign_level += 0.125f * time;

        if (self->escape_sign_level >= 1.0f)
        {
            self->escape_sign_level = 1.0f;
            self->escape_sign_step++;
        }

        break;
    case BattleMemberPanels::BLINK_BRIGHT:
        self->escape_sign_ticks += frames;

        if (self->escape_sign_ticks > ESCAPE_SIGN_BRIGHT_TICKS)
        {
            self->escape_sign_ticks = 0;
            self->escape_sign_step++;
        }

        break;
    case BattleMemberPanels::BLINK_DARKENING:
        self->escape_sign_level -= 0.125f * time;

        if (self->escape_sign_level <= ESCAPE_SIGN_DARK_LEVEL)
        {
            self->escape_sign_level = ESCAPE_SIGN_DARK_LEVEL;
            self->escape_sign_step++;
        }

        // Runs on into the dark wait.
    default:
        self->escape_sign_ticks += frames;

        if (self->escape_sign_ticks > ESCAPE_SIGN_DARK_TICKS)
        {
            self->escape_sign_ticks = 0;
            self->escape_sign_step = BattleMemberPanels::BLINK_BRIGHTENING;
        }

        break;
    }
}

/**
 * @brief Slide the panels up from below the screen, slower and slower.
 * @param self Member panels.
 * @param frames Ticks since the last update.
 */
static inline void slide_panels_in(BattleMemberPanels* self, s32 frames)
{
    for (s32 i = 0; i < frames; i++)
    {
        self->slide_speed += 2.85f;

        if (self->slide_speed > -1.0f)
        {
            self->slide_speed = -1.0f;
        }

        self->slide_offset += self->slide_speed;
    }

    if (self->slide_offset < 0.0f)
    {
        self->slide_offset = 0.0f;
        self->slide_step++;
    }
}

/**
 * @brief Fade the strategy signs out and slide the panels down below the screen.
 * @param self Member panels.
 * @param frames Ticks since the last update.
 */
static inline void slide_panels_out(BattleMemberPanels* self, s32 frames)
{
    self->strategy_sign_opacity -= 0.125f;

    if (self->strategy_sign_opacity < 0.0f)
    {
        self->strategy_sign_opacity = 0.0f;
    }

    for (s32 i = 0; i < frames; i++)
    {
        self->slide_speed -= 2.9f;

        if (self->slide_speed < 2.0f)
        {
            self->slide_speed = 2.0f;
        }

        self->slide_offset += self->slide_speed;
    }

    if (self->slide_offset > 120.0f)
    {
        self->slide_offset = 120.0f;
        self->slide_step++;
    }
}

/**
 * @brief Fade everything but HP and MP out and lower the panels a little, for the screen after a won battle.
 * @param self Member panels.
 * @param time Ticks since the last update.
 */
static inline void fade_details(BattleMemberPanels* self, float time)
{
    self->detail_opacity -= 0.03f * time;
    self->slide_offset += 0.18f * time;

    if (self->slide_offset > MEMBER_DETAIL_DROP)
    {
        self->slide_offset = MEMBER_DETAIL_DROP;
    }

    if (self->detail_opacity < 0.0f)
    {
        self->detail_opacity = 0.0f;
    }
}

/**
 * @brief Shorten the part of a bar that was just lost, once it has been shown for a while.
 * @param delay Ticks until it starts to shrink.
 * @param shown Width of the part.
 * @param frames Ticks since the last update.
 * @param time The same ticks as a float.
 */
static inline void shrink_lost_width(s32& delay, float& shown, s32 frames, float time)
{
    if (delay > 0)
    {
        delay -= frames;

        if (delay < 0)
        {
            delay = 0;
        }
    }

    if (delay <= 0 && shown > 0.0f)
    {
        shown -= 1.85f * time;

        if (shown < 0.0f)
        {
            shown = 0.0f;
        }
    }
}

/**
 * @brief Slide the panels in, keep the bars and icons moving during the battle, and slide the panels out at its end.
 */
void BattleMemberPanels::update()
{
    float time = g_battle->frame_ticks;
    s32 frames = time;
    u8 phase = g_battle->status->phase;

    if (phase >= BATTLE_PHASE_END_SCREEN && g_battle->get_status()->unk07_bits.outcome == BATTLE_OUTCOME_WON && detail_opacity > 0.0f)
    {
        fade_details(this, time);
    }

    if (phase >= BATTLE_PHASE_FADE_OUT && is_closing == 0)
    {
        is_closing = 1;
    }

    if (phase >= BATTLE_PHASE_FADED_OUT)
    {
        remove_panels(this);
        return;
    }

    if (g_battle->status->pause_flags & BATTLE_PAUSE_MEMBER_PANELS)
    {
        time = 0.0f;
        frames = 0;
    }
    else
    {
        switch (slide_step)
        {
        case SLIDE_WAITING:
            s32 wait = slide_wait;

            wait += frames;

            if (wait > MEMBER_SLIDE_WAIT_TICKS)
            {
                is_packet_ready = 1;
                wait = 0;
                opacity = 1.0f;
                slide_step++;
            }

            slide_wait = wait;
            break;
        case SLIDE_IN:
            slide_panels_in(this, frames);
            panels_y = MEMBER_PANELS_Y + slide_offset;
            break;
        case SLIDE_SHOWN:
            if (is_closing != 0)
            {
                slide_speed = 29.2f;
                slide_step++;
            }

            panels_y = MEMBER_PANELS_Y + slide_offset;
            break;
        case SLIDE_OUT:
            slide_panels_out(this, frames);
            panels_y = MEMBER_PANELS_Y + slide_offset;
            break;
        default:
            remove_panels(this);
            return;
        }
    }

    advance_phases(this, time);

    for (s32 j = 0; j < MEMBER_COUNT; j++)
    {
        if (records[j]->character_id != 0)
        {
            if (shake_ticks[j] > 0)
            {
                s32 left = shake_ticks[j] - frames;

                if (left < 0)
                {
                    left = 0;
                }

                shake_ticks[j] = left;
            }

            for (s32 i = 0; i < GAUGE_COUNT; i++)
            {
                s32 delay = lost_width_delays[j][i];
                float shown = lost_widths[j][i];
                float width = bar_widths[j][i];
                s32 current;
                s32 maximum;

                shrink_lost_width(delay, shown, frames, time);
                LibCharacterRecord* record = records[j];

                read_gauge(record, i, current, maximum);

                float target = MEMBER_GAUGE_WIDTH * area_scale_x * current / maximum;

                if (width != target)
                {
                    shown = width;
                    delay = MEMBER_LOST_WIDTH_TICKS;
                }

                lost_width_delays[j][i] = delay;
                lost_widths[j][i] = shown;
                bar_widths[j][i] = target;
            }
        }
    }

    if (g_battle->status->unk07_bits.is_escaping && !(g_battle->get_status()->pause_flags & BATTLE_PAUSE_MEMBER_PANELS))
    {
        step_escape_sign(this, frames, time);
    }

    if (opacity > 0.0f)
    {
        draw_panels();
        is_packet_ready = 1;
    }
    else
    {
        is_packet_ready = 0;
    }
}

/** @brief Destroy the panels. */
BattleMemberPanels::~BattleMemberPanels()
{
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Read the first byte of a checked block.
 * @param block The block.
 * @return The byte, or zero for a failed checksum.
 */
static inline s32 read_checked_byte(LibSystemSettings* block)
{
    if (block->checksum != lib_compute_checksum(block->key, &block->checksum_start, block->checksum_size()))
    {
        return 0;
    }

    return block->checksum_start;
}

/** @brief Create the packets, and set the bars of every member from its current HP, MP and fury. */
BattleMemberPanels::BattleMemberPanels()
{
    type_id = 0x4003;
    slide_step = SLIDE_WAITING;
    slide_wait = 0;
    unk220 = 0;
    unk224 = 0;
    create_packets(packets, MEMBER_PANELS_PACKET_SIZE);
    init_shaded_quad_tag(&shaded_quad_tag);
    init_flat_quad_tag(&flat_quad_tag);
    init_shaded_sprite_tag(&shaded_sprite_tag);
    init_sprite_tag(&sprite_tag);
    records = g_battle->app->party_records;
    equipment = g_battle->app->party_equipment;
    strategy_sign_opacity = 1.0f;
    detail_opacity = 1.0f;
    slide_offset = 126.0f;
    slide_speed = -28.0f;
    panels_y = MEMBER_PANELS_Y + slide_offset;

    if (g_battle->unk2c_bits.is_versus != 0 && g_battle->unk2d_bits.player_count + g_battle->unk2d_bits.other_player_count < 3)
    {
        column_spacing = MEMBER_VERSUS_COLUMN_SPACING;
        panels_x = MEMBER_VERSUS_PANELS_X;
    }
    else
    {
        column_spacing = MEMBER_COLUMN_SPACING;
        panels_x = MEMBER_PANELS_X;
    }

    frame_glow_phase = 0.0f;
    player_icon_phase = 0.0f;
    manual_sign_phase = 0.0f;
    low_fury_phase = 0.0f;
    escape_sign_level = 0.0f;
    framed_member = g_battle->status->controlled_member;
    is_closing = 0;
    unk105 = read_checked_byte(g_battle->settings);
    s32 count = 0;
    s32 j;
    s32 i;
    s32 current;
    s32 maximum;
    LibCharacterRecord* record;
    BattleCharacterManager* group = g_battle->app->characters;

    for (j = 0; j < MEMBER_COUNT; j++)
    {
        if (records[j]->character_id != 0)
        {
            members[j] = group->actors[count];

            for (i = 0; i < GAUGE_COUNT; i++)
            {
                record = records[j];

                read_gauge(record, i, current, maximum);

                shake_ticks[j] = 0;
                lost_width_delays[j][i] = 0;
                lost_widths[j][i] = 0.0f;
                bar_widths[j][i] = MEMBER_GAUGE_WIDTH * area_scale_x * current / maximum;
            }

            last_strategies[j] = equipment[j]->battle_strategy;
            strategy_sign_steps[j] = SIGN_NONE;

            if (count == g_battle->status->controlled_member)
            {
                frame_x = column_spacing * j;
                framed_member = count;
            }

            count++;
        }
        else
        {
            members[j] = 0;
        }

        manual_sign_levels[j] = 0.0f;
    }

    frame_edge_ticks = 0;
    frame_edge_step = BLINK_BRIGHTENING;
    escape_sign_ticks = 0;
    escape_sign_step = BLINK_BRIGHTENING;
    frame_edge_level = 0.5f;
    condition_phase = 0.0f;
    paralysis_ticks = 0.0f;
    freeze_brightness = 1.0f;
    freeze_flash_wait = 0.0f;
    confusion_angle = 0.0f;
    drawn_target_flags = 0;
    drawn_target = 0;
    target_glow_phase = 0.0f;
}
#pragma pop
