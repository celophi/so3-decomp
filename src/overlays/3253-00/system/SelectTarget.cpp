#include "overlays/3454-00/system/SelectTarget.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/effects/range_display_object.h"
#include "overlays/3454-00/effects/range_display_effect.h"
#include "overlays/3253-00/system/packet_helpers.h"
#include "overlays/3253-00/characters/character_manager.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/system/screen_pass.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3253-00/characters/character_status.h"
#include "overlays/lib/camera_context.h"

#define TARGET_QUAD_PRIM (GS_PRIM_TRIANGLE_STRIP | GS_PRIM_IIP | GS_PRIM_ABE | GS_PRIM_CTXT)
#define TARGET_SPRITE_PRIM (GS_PRIM_SPRITE | GS_PRIM_TME | GS_PRIM_ABE | GS_PRIM_CTXT)
#define TARGET_NAME_DEPTH 0xFFF31B
#define TARGET_CURSOR_DEPTH 0xFFF43D
#define TARGET_ENEMY_ICON 52
#define TARGET_PARTY_ICON 53
#define TARGET_CURSOR_ICON 1
#define TARGET_COLOR_STEPS 18
#define TARGET_ARROW_WIDTH 33.0f
#define TARGET_ARROW_STEP 11.0f
#define TARGET_NAME_X 76.0f
#define TARGET_NAME_Y 70.0f
#define TARGET_HINT_X -300.0f
#define TARGET_HINT_Y 68.0f
#define TARGET_TEXT_WIDTH 220.0f
#define TARGET_TEXT_HEIGHT 22.0f
#define TARGET_TEXT_SCALE 0.9166667f
#define TARGET_TEXT_SLIDE 240.0f
#define TARGET_PARTY_RANGE_COLOR 0x80F0AC30
#define TARGET_ENEMY_RANGE_COLOR 0x801C68F0
#define TARGET_MIN_MARKER_RADIUS 75.0f
#define TARGET_MARKER_SCALE 1.8f
#define TARGET_CURSOR_HEIGHT 10.0f
#define TARGET_ARROW_BUTTONS (PAD_UP | PAD_RIGHT | PAD_DOWN | PAD_LEFT)

/** Texts of the battle messages and the character names that the selector shows. */
enum BattleTargetMessage
{
    TARGET_MESSAGE_CHANGE_TARGET = 6,
    TARGET_MESSAGE_PARTY_NAMES = 699,
    TARGET_MESSAGE_ALL_ALLIES = 750,
    TARGET_MESSAGE_ALL_ENEMIES = 751,
    TARGET_MESSAGE_EVERYONE = 752,
    TARGET_MESSAGE_CHARACTER = 753
};

/** Menu sounds that the selector plays. */
enum BattleTargetSound
{
    TARGET_SOUND_CURSOR = 0,
    TARGET_SOUND_CONFIRM = 1,
    TARGET_SOUND_CANCEL = 2,
    TARGET_SOUND_ERROR = 3,
    TARGET_SOUND_STATUS = 4
};

/** Steps of the cursor's bouncing. */
enum BattleTargetCursorStep
{
    TARGET_CURSOR_FALLS = 0,
    TARGET_CURSOR_RISES = 1
};

/** Directions in which the selection moves. */
enum BattleTargetDirection
{
    TARGET_DIRECTION_UP = 0,
    TARGET_DIRECTION_DOWN = 1,
    TARGET_DIRECTION_LEFT = 2,
    TARGET_DIRECTION_RIGHT = 3
};

/** Lines of the debug menu that sets or resets a status of the selected actor. */
enum BattleStatusMenuLine
{
    STATUS_MENU_NONE,
    STATUS_MENU_PARALYZE,
    STATUS_MENU_STONE,
    STATUS_MENU_POISON,
    STATUS_MENU_CONFUSE,
    STATUS_MENU_FREEZE,
    STATUS_MENU_SILENCE,
    STATUS_MENU_STUN,
    STATUS_MENU_DEATH
};

/** Steps of the debug menu. */
enum BattleStatusMenuState
{
    STATUS_MENU_CLOSED = 0,
    STATUS_MENU_OPEN = 1
};

/** Dark part behind the arrow of a cursor. */
struct BattleTargetShadow
{
    s64 tag[2];
    s64 primitive;
    u32 color;
    u8 unk1c[0x4];
    s64 corners[4];
};

/** One of the three colored parts of a cursor's arrow. */
struct BattleTargetArrowPart
{
    s64 tag[2];
    s64 primitive;
    u32 top_left_color;
    u8 unk1c[0x4];
    s64 top_left;
    u32 top_right_color;
    u8 unk2c[0x4];
    s64 top_right;
    u32 bottom_left_color;
    u8 unk3c[0x4];
    s64 bottom_left;
    u32 bottom_right_color;
    u8 unk4c[0x4];
    s64 bottom_right;
    s64 padding;
};

extern u32 g_target_cursor_colors[][2];

extern const char* g_status_menu_names[];
extern const char g_reset_text[];
extern const char g_set_text[];

/**
 * @brief Draw the bar behind the name of the target. Color and icon show the side of the target.
 * @param buffer Packet to write to.
 */
void BattleTargetSelector::draw_target_name_bar(ResidentPacket* buffer)
{
    resident_packet_reserve(buffer, 3);
    float alpha = opacity;
    s32 origin_x = viewport_left;
    float scale_x = area_scale_x;
    s32 origin_y = viewport_top;
    float scale_y = area_scale_y;
    s64* packet = (s64*)resident_packet_reserve(buffer, 6);
    *packet++ = shaded_quad_tag[0];
    *packet++ = shaded_quad_tag[1];
    u32 outer;
    s32 icon;
    s32 length;
    u32 tint;
    s32 right;
    s32 y;
    u32 inner;

    if (selects_self)
    {
        outer = 0xE0A028;
        inner = 0x70AC300C;
        icon = TARGET_PARTY_ICON;
        tint = 0x80807862;
    }
    else if (selected_side == SIDE_PARTY)
    {
        outer = 0xE0A028;
        inner = 0x70AC300C;
        icon = TARGET_PARTY_ICON;
        tint = 0x80807862;
    }
    else if (selected_side == SIDE_ENEMIES)
    {
        outer = 0x20B0E8;
        inner = 0x70081E98;
        icon = TARGET_ENEMY_ICON;
        tint = 0x80507780;
    }
    else
    {
        outer = 0x40E820;
        tint = 0;
        icon = -1;
        inner = 0x701E9808;
    }

    length = 40.0f + name_width * scale_x;
    right = name_slide_x + (640.0f * scale_x + (float)origin_x);
    y = 0.5f * (8.8f * scale_y) + (147.0f * scale_y + (float)origin_y);
    *packet++ = TARGET_QUAD_PRIM;
    fade_color(outer, alpha);
    length = right - length;
    *(u32*)packet++ = outer;
    *packet++ = (s64)(y << 4) << 16 | (s64)(length << 4) | (s64)TARGET_NAME_DEPTH << 32;
    fade_color(inner, alpha);
    *(u32*)packet++ = inner;
    *packet++ = pack_position(right, y, TARGET_NAME_DEPTH);
    *(u32*)packet++ = outer;
    s32 bottom = y + (s32)(0.5f * (22.0f * scale_y));
    *packet++ = pack_fixed_position((s32)(16.0f * ((float)length - 16.0f)), bottom << 4, TARGET_NAME_DEPTH);
    *(u32*)packet++ = inner;
    *packet++ = pack_position(right, bottom, TARGET_NAME_DEPTH);
    *packet++ = 0;

    if (icon >= 0)
    {
        *packet++ = sprite_tag[0];
        *packet++ = sprite_tag[1];
        *packet++ = TARGET_SPRITE_PRIM;
        u32* rgba = (u32*)packet++;
        set_color(rgba, scale_alpha(tint, alpha));
        BattleImageRegion* image = get_image(icon);
        length = 1.05f * (float)(u32)image->width;
        s32 height = 1.05f * (float)(u32)image->height;
        y = bottom - 5;
        right = name_slide_x + ((float)origin_x + (640.0f - (float)length - 24.0f) * scale_x);
        set_uv((float*)packet++, image->uv_start);
        *packet++ = pack_position(right, y, TARGET_NAME_DEPTH);
        set_uv((float*)packet++, image->uv_end);
        *packet++ = pack_position((float)right + (float)length * scale_x, (float)y + 0.5f * (float)height * scale_y, TARGET_NAME_DEPTH);
    }

    resident_packet_align_cursor(buffer, (u8*)packet);
}

/** Mix one channel of two packed colors. */
#define MIX_CHANNEL(from, to, shift, step)                                                                                                                     \
    (((*(from) >> (shift)) & 0xFF) + (step) * (s32)(((*(to) >> (shift)) & 0xFF) - ((*(from) >> (shift)) & 0xFF)) / TARGET_COLOR_STEPS)

/**
 * @brief Combine a color with a scaled alpha.
 * @param color Packed color without alpha.
 * @param level Alpha level, up to 128.
 * @param alpha Window alpha factor.
 * @return Packed color.
 */
static inline u32 with_alpha(u32 color, float level, float alpha)
{
    return (u32)(level * alpha) << 24 | color;
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Draw an image and an arrow with moving colors over every target on the screen.
 * @param buffer Packet to write to.
 */
void BattleTargetSelector::draw_target_cursors(ResidentPacket* buffer)
{
    float width = TARGET_ARROW_WIDTH;
    float alpha = opacity;
    float scale_x = area_scale_x;
    float scale_y = area_scale_y;
    s32 ticks = g_battle->frame_ticks;

    if (g_battle->status->pause_flags & (BATTLE_PAUSE_GAME | BATTLE_PAUSE_DISC_ERROR | BATTLE_PAUSE_BONUS))
    {
        ticks = 0;
    }

    u32 colors[CURSOR_COLOR_COUNT];

    for (s32 i = 0; i < CURSOR_COLOR_COUNT; i++)
    {
        s32* step = &color_steps[i];
        colors[3 - i] = 0x80000000;
        colors[3 - i] |= MIX_CHANNEL(&g_target_cursor_colors[selection_kind][0], &g_target_cursor_colors[selection_kind][1], 0, color_steps[i]);
        colors[3 - i] |= MIX_CHANNEL(&g_target_cursor_colors[selection_kind][0], &g_target_cursor_colors[selection_kind][1], 8, color_steps[i]) << 8;
        colors[3 - i] |= MIX_CHANNEL(&g_target_cursor_colors[selection_kind][0], &g_target_cursor_colors[selection_kind][1], 16, color_steps[i]) << 16;
        u8& is_returning = is_color_returning[i];

        if (is_returning == 0)
        {
            *step += ticks;

            if (*step >= TARGET_COLOR_STEPS)
            {
                *step = TARGET_COLOR_STEPS - *step % TARGET_COLOR_STEPS;
                is_returning++;
            }
        }
        else
        {
            *step -= ticks;

            if (*step <= 0)
            {
                *step = abs(*step);
                is_returning--;
            }
        }

        width -= TARGET_ARROW_STEP;
    }

    for (s32 cursor = 0; cursor < cursor_count; cursor++)
    {
        float x = screen_positions[cursor].x;
        float y = screen_positions[cursor].y;
        s32 left[CURSOR_COLOR_COUNT];
        s32 top[CURSOR_COLOR_COUNT];

        if (selection_kind != TARGET_SELECTION_VIEW)
        {
            s64* packet = (s64*)resident_packet_reserve(buffer, 3);
            *packet++ = sprite_tag[0];
            *packet++ = sprite_tag[1];
            *packet++ = TARGET_SPRITE_PRIM;
            set_color((u32*)packet++, make_color(alpha, 0x808080));
            BattleImageRegion* image = get_image(TARGET_CURSOR_ICON);
            s32 icon_x = x + (float)(-image->width / 2 + 2) * scale_x;
            s32 icon_y = y - 20.5f * scale_y;
            set_uv((float*)packet++, image->uv_start);
            *packet++ = pack_position(icon_x, icon_y, TARGET_CURSOR_DEPTH);
            set_uv((float*)packet++, image->uv_end);
            *packet++ = pack_fixed_position((s32)(16.0f * ((float)icon_x + (float)(u32)image->width * scale_x)),
                                            (s32)(16.0f * ((float)icon_y + (float)(u32)image->height / 2.0f * scale_y)), TARGET_CURSOR_DEPTH);
            resident_packet_align_cursor(buffer, (u8*)packet);
        }

        BattleTargetShadow* shadow = (BattleTargetShadow*)resident_packet_reserve(buffer, 6);
        float narrow = TARGET_ARROW_WIDTH;

        for (s32 i = 0; i < CURSOR_COLOR_COUNT; i++)
        {
            left[i] = x - narrow / 2.0f * scale_x;
            top[i] = y + scale_y * (2.5f * (float)i - 10.0f);
            narrow -= TARGET_ARROW_STEP;
        }

        width = TARGET_ARROW_WIDTH;

        for (s32 i = 0; i < 2; i++)
        {
            shadow->tag[0] = flat_quad_tag[0];
            s32 grow_x = scale_x * (float)(i * 4 + 4);
            shadow->tag[1] = flat_quad_tag[1];
            s32 grow_y = scale_y * (float)((i * 2 + 2) / 2);
            shadow->primitive = TARGET_QUAD_PRIM;
            u32 color = with_alpha(0x101010, 64.0f, alpha);
            shadow->color = color;
            shadow->corners[0] = pack_position(left[0] - grow_x, top[0] - grow_y, TARGET_CURSOR_DEPTH);
            shadow->corners[1] = pack_fixed_position((s32)(16.0f * ((float)grow_x + ((float)left[0] + TARGET_ARROW_WIDTH * scale_x))), (top[0] - grow_y) << 4,
                                                     TARGET_CURSOR_DEPTH);
            shadow->corners[2] = pack_position(left[3], top[3] + grow_y + 1, TARGET_CURSOR_DEPTH);
            shadow->corners[3] = pack_position(left[3], top[3] + grow_y + 1, TARGET_CURSOR_DEPTH);
            shadow++;
        }

        resident_packet_align_cursor(buffer, (u8*)shadow);
        BattleTargetArrowPart* part = (BattleTargetArrowPart*)resident_packet_reserve(buffer, 15);

        for (s32 i = 0; i < CURSOR_COLOR_COUNT - 1; i++)
        {
            float next = width - TARGET_ARROW_STEP;
            part->tag[0] = shaded_quad_tag[0];
            part->tag[1] = shaded_quad_tag[1];
            part->primitive = TARGET_QUAD_PRIM;
            part->top_left_color = scale_alpha(colors[i], alpha);
            part->top_left = pack_position(left[i], top[i], TARGET_CURSOR_DEPTH);
            part->top_right_color = scale_alpha(colors[i], alpha);
            part->top_right = pack_fixed_position((s32)(16.0f * ((float)left[i] + width * scale_x)), top[i] << 4, TARGET_CURSOR_DEPTH);
            part->bottom_left_color = scale_alpha(colors[i + 1], alpha);
            part->bottom_left = pack_position(left[i + 1], top[i + 1], TARGET_CURSOR_DEPTH);
            part->bottom_right_color = scale_alpha(colors[i + 1], alpha);
            part->bottom_right = pack_fixed_position((s32)(16.0f * ((float)left[i + 1] + next * scale_x)), top[i + 1] << 4, TARGET_CURSOR_DEPTH);
            part->padding = 0;
            width = next;
            part++;
        }

        resident_packet_align_cursor(buffer, (u8*)part);
    }
}
#pragma pop

#undef MIX_CHANNEL

/** @brief Find the screen places of the targets, draw their cursors and the name bar, and move the texts along. */
void BattleTargetSelector::draw_target_selector()
{
    FieldVec4A position;
    FieldVec4A screen;
    s32 shown_targets;
    BattleActor* actor;
    is_buffer_ready[fill_index] = 0;
    ResidentPacket* buffer = packets[fill_index];
    resident_packet_rewind(buffer);
    buffer->unk15 = 1;
    resident_packet_set_alpha_2(buffer, g_normal_blend_alpha[0]);
    BattleStatus* status = g_battle->status;
    u16 image_page = status->image_address;
    u16 palette_block = status->palette_address;
    load_battle_palette(buffer, palette_block);
    resident_packet_set_tex0_2(buffer, (u64)image_page | 0x626C20000ULL | (s64)palette_block << 6 << 31);
    cursor_count = 0;

    if (selects_all == 0 || selects_self)
    {
        shown_targets = 1;
    }
    else
    {
        shown_targets = target_count;
    }

    s32 shown_count = 0;

    if (is_active)
    {
        for (s32 index = 0; index < shown_targets; index++)
        {
            if (selects_all == 0 || selects_self)
            {
                if (selects_self)
                {
                    actor = self_target;
                }
                else
                {
                    actor = selectable_targets[selected_index];
                }

                position = followed_positions[1];
            }
            else
            {
                actor = selectable_targets[index];
                position = actor->position;
                position.y -= actor->height;
            }

            set_target_brightness(actor, brightness);
            vu0_load_matrix(&g_battle->app->screen_matrix);
            vu0_start_microprogram_vf5(&position);
            vu0_wait_microprogram();
            vu0_read_vf6(&screen);
            float x = screen.x - 2048.0f;
            float y = screen.y - 2048.0f;

            if (x <= 256.0f && !(x < -256.0f) && y <= 240.0f && !(y < -208.0f) && !(screen.z < 0.0f))
            {
                if (!(x <= 240.0f))
                {
                    x = 240.0f;
                }
                else if (x < -240.0f)
                {
                    x = -240.0f;
                }

                if (y < -148.0f)
                {
                    y = -148.0f;
                }

                screen.x = 2048.0f + x;
                screen.y = 2048.0f + y + cursor_offset.y;
                screen_positions[shown_count] = screen;
                shown_count++;
            }
        }

        cursor_count = shown_count;
    }

    if (cursor_count > 0)
    {
        draw_target_cursors(buffer);
    }

    draw_target_name_bar(buffer);

    LibTextWidget* name = name_text;
    name->rect.x = TARGET_NAME_X + name_slide_x;
    name->rect.y = TARGET_NAME_Y;
    name->needs_redraw = 1;

    LibTextWidget* hint = hint_text;
    hint->rect.x = TARGET_HINT_X + hint_slide_x;
    hint->rect.y = TARGET_HINT_Y;
    hint->needs_redraw = 1;

    is_buffer_ready[fill_index] = 1;
}

/**
 * @brief Multiply all colors of an actor's model by one factor.
 * @param actor Actor to change.
 * @param brightness Factor, one for the normal colors.
 */
void BattleTargetSelector::set_target_brightness(BattleActor* actor, float brightness)
{
    FieldVec4A factor = actor->view_color_factor;
    factor.x = brightness;
    factor.y = brightness;
    factor.z = brightness;
    set_model_color_factor(actor, &factor, 0);
}

/** @brief Give all actors that could be chosen their normal colors back. */
void BattleTargetSelector::reset_target_brightness()
{
    if (selects_self)
    {
        set_target_brightness(self_target, 1.0f);
        return;
    }

    for (s32 i = 0; i < target_count; i++)
    {
        set_target_brightness(selectable_targets[i], 1.0f);
    }
}

/**
 * @brief Play a menu sound.
 * @param sound Sound, a BattleTargetSound.
 */
static inline void play_target_sound(s32 sound)
{
    resident_sound_play(g_sound, sound, 0, 0, RESIDENT_SOUND_VOLUME_FULL, RESIDENT_SOUND_PAN_CENTRE, 0);
}

/** Test whether a record belongs to an enemy who is down. */
#define is_fallen_enemy(record) ((record)->stat_limit_type == 1 && (character_status_flags(record) & CHARACTER_STATUS_DOWN))

/**
 * @brief Return the newly pressed buttons of the first pad.
 * @param pads Pads.
 * @return Button bits.
 */
static inline s32 pressed_buttons(const BattlePads* pads)
{
    return pads->pads[0].pressed & pads->pads[0].button_mask;
}

/**
 * @brief Return the repeated buttons of the first pad.
 * @param pads Pads.
 * @return Button bits.
 */
static inline s32 repeated_buttons(const BattlePads* pads)
{
    return pads->pads[0].repeated & pads->pads[0].button_mask;
}

/**
 * @brief Return the held buttons of the first pad.
 * @param pads Pads.
 * @return Button bits.
 */
static inline s32 held_buttons(const BattlePads* pads)
{
    return pads->pads[0].held & pads->pads[0].button_mask;
}

/**
 * @brief Choose the nearest actor in the direction of the pressed button, or the nearest other actor when the selected one is down.
 * @param self Target selector; receives the new selection.
 * @param positions Screen position of every actor.
 * @param current Index of the selected actor.
 * @param pressed Repeated buttons.
 * @param has_moved Set when the selection has changed.
 */
static inline void select_nearest_target(BattleTargetSelector* self, const FieldVec4A* positions, s32 current, s32 pressed, bool& has_moved)
{
    if ((pressed & TARGET_ARROW_BUTTONS) || self->needs_new_target)
    {
        s32 direction;
        u8 is_found;
        s32 candidates[BattleCharacterManager::ACTOR_COUNT];
        s32 candidate_count;
        float left;
        float right;
        float top;
        float bottom;

        if (self->needs_new_target == 0)
        {
            float step_left;
            float step_right;
            float step_top;
            float step_bottom;
            left = positions[current].x;
            top = positions[current].y;
            right = left;
            bottom = top;

            if (pressed & PAD_UP)
            {
                step_left = -9.0f;
                step_right = 9.0f;
                step_top = -30.0f;
                step_bottom = 0.0f;
                direction = TARGET_DIRECTION_UP;
            }
            else if (pressed & PAD_DOWN)
            {
                step_left = -9.0f;
                step_right = 9.0f;
                step_bottom = 30.0f;
                step_top = 0.0f;
                direction = TARGET_DIRECTION_DOWN;
            }
            else if (pressed & PAD_LEFT)
            {
                step_left = -37.0f;
                step_top = -10.0f;
                step_bottom = 10.0f;
                step_right = 0.0f;
                direction = TARGET_DIRECTION_LEFT;
            }
            else if (pressed & PAD_RIGHT)
            {
                direction = TARGET_DIRECTION_RIGHT;
                step_right = 37.0f;
                step_left = 0.0f;
                step_top = -10.0f;
                step_bottom = 10.0f;
            }

            is_found = false;

            for (s32 i = 0; i < self->target_count; i++)
            {
                const LibCharacterRecord* record = self->selectable_targets[i]->record;

                if (i == current)
                {
                    continue;
                }

                if (is_fallen_enemy(record))
                {
                    continue;
                }

                if (direction == TARGET_DIRECTION_UP && positions[i].y < top)
                {
                    is_found = true;
                    break;
                }

                if (direction == TARGET_DIRECTION_DOWN && positions[i].y > top)
                {
                    is_found = true;
                    break;
                }

                if (direction == TARGET_DIRECTION_LEFT && positions[i].x < left)
                {
                    is_found = true;
                    break;
                }

                if (direction == TARGET_DIRECTION_RIGHT && positions[i].x > left)
                {
                    is_found = true;
                    break;
                }
            }

            if (is_found == false)
            {
                return;
            }

            candidate_count = 0;

            do
            {
                is_found = false;
                left += step_left;
                right += step_right;
                top += step_top;
                bottom += step_bottom;

                for (s32 i = 0; i < self->target_count; i++)
                {
                    const LibCharacterRecord* record = self->selectable_targets[i]->record;

                    if (i == current)
                    {
                        continue;
                    }

                    if (is_fallen_enemy(record))
                    {
                        continue;
                    }

                    float x = positions[i].x;
                    float y = positions[i].y;

                    if (left < x && x < right && top < y && y < bottom)
                    {
                        is_found = true;
                        candidates[candidate_count++] = i;
                    }
                }
            } while (!is_found);

            left = positions[current].x;
            top = positions[current].y;
        }

        s32 nearest = 0;
        float nearest_distance = 3.4028235e38f;

        if (self->needs_new_target)
        {
            for (s32 i = 0; i < self->target_count; i++)
            {
                const LibCharacterRecord* record = self->selectable_targets[i]->record;

                if (i == current)
                {
                    continue;
                }

                if (is_fallen_enemy(record))
                {
                    continue;
                }

                float dx = left - positions[i].x;
                float dy = top - positions[i].y;
                float distance = ee_sqrt(dx * dx + dy * dy);

                if (!(nearest_distance <= distance))
                {
                    nearest_distance = distance;
                    nearest = i;
                }
            }
        }
        else
        {
            for (s32 i = 0; i < candidate_count; i++)
            {
                s32 index = candidates[i];
                float dx = left - positions[index].x;
                float dy = top - positions[index].y;
                float distance = ee_sqrt(dx * dx + dy * dy);

                if (!(nearest_distance <= distance))
                {
                    nearest_distance = distance;
                    nearest = index;
                }
            }
        }

        self->selected_index = nearest;
        self->selected_side = self->selectable_targets[self->selected_index]->is_enemy;

        if (nearest != current)
        {
            has_moved = true;
        }
    }
}

/**
 * @brief Show a name in the selector, smaller when it is long.
 * @param self Target selector; receives the width of the name.
 * @param text Text widget of the name.
 * @param message Name, a message of the character names.
 */
static inline void set_target_name(BattleTargetSelector* self, LibTextWidget* text, s32 message)
{
    lib_text_set_resource(text, g_battle->status->character_names, message, 0);
    float scale = 1.0f;

    if (text->count_glyphs() >= 8)
    {
        scale = 0.88f;
    }

    text->draw_scale = TARGET_TEXT_SCALE * scale;
    text->needs_redraw = 1;
    self->name_width = lib_text_measure_bounds(text)->width;
}

/**
 * @brief Set the target that the battle shows as selected.
 * @param battle Battle state.
 * @param target Target.
 */
static inline void set_shown_target(BattleState* battle, BattleActor* target)
{
    battle->shown_target = target;
}

/**
 * @brief Move the selection to the nearest actor in the direction of the pressed button, or to the nearest other
 *        actor when the selected one is down.
 */
void BattleTargetSelector::move_target_selection()
{
    FieldVec4A positions[BattleCharacterManager::ACTOR_COUNT];
    vu0_load_matrix(&g_battle->app->screen_matrix);

    for (s32 i = 0; i < target_count; i++)
    {
        BattleActor* actor = selectable_targets[i];
        FieldVec4A position = *actor->get_position();
        FieldVec4A screen;
        float height = actor->height;
        position.y -= TARGET_CURSOR_HEIGHT + height;
        vu0_start_microprogram_vf5(&position);
        vu0_wait_microprogram();
        vu0_read_vf6(&screen);
        screen.x -= 2048.0f;
        screen.y -= 2048.0f;
        screen.z = 1.0f;
        screen.w = 1.0f;
        positions[i] = screen;
    }

    s32 current = selected_index;
    s32 pressed = repeated_buttons(g_battle->pads);
    bool has_moved = false;

    select_nearest_target(this, positions, current, pressed, has_moved);

    if (current != selected_index)
    {
        s32 message = selectable_targets[selected_index]->record->character_id;

        if (selected_side == SIDE_PARTY)
        {
            message += TARGET_MESSAGE_PARTY_NAMES;

            if (range_marker != 0)
            {
                set_range_display_color(range_marker, TARGET_PARTY_RANGE_COLOR);
            }
        }
        else
        {
            if (range_marker != 0)
            {
                set_range_display_color(range_marker, TARGET_ENEMY_RANGE_COLOR);
            }
        }

        set_target_name(this, name_text, message);
        BattleRadar* radar = g_battle->app->radar;

        if (radar != 0)
        {
            radar->highlighted_actor = selectable_targets[selected_index];
        }

        set_shown_target(g_battle, selectable_targets[selected_index]);
        set_target_brightness(selectable_targets[current], 1.0f);
        brightness_phase = 1.0f;
    }

    if (has_moved)
    {
        play_target_sound(TARGET_SOUND_CURSOR);
    }
}

/** @brief Close the selector once a result is there: store the chosen targets and clear every highlight. */
void BattleTargetSelector::finish_target_selection()
{
    if (result != TARGET_RESULT_NONE)
    {
        if (range_marker != 0)
        {
            set_range_display_radius(range_marker, 0.0f);
        }

        unk1c0 = 56.0f;
        is_active = 0;
        BattleRadar* radar = g_battle->app->radar;

        if (radar != 0)
        {
            radar->highlighted_actor = 0;
            radar->highlighted_sides = 0;
        }

        g_battle->shown_target = 0;
        g_battle->target_flags = 0;

        BattleActor** chosen = chosen_targets;

        for (s32 i = 0; i < BattleCharacterManager::ACTOR_COUNT; i++)
        {
            *chosen++ = 0;
        }

        s32 count = 0;

        if (selects_all)
        {
            for (s32 i = 0; i < BattleCharacterManager::ACTOR_COUNT; i++)
            {
                BattleActor* actor = selectable_targets[i];

                if (actor != 0)
                {
                    chosen_targets[count++] = actor;
                }
            }
        }
        else
        {
            count++;
            chosen_targets[0] = selectable_targets[selected_index];
        }

        chosen_count = count;
        g_battle->unk2c_bits.is_target_selector_shown = 0;
        reset_target_brightness();
    }
}

/**
 * @brief End the selection, or cancel it, when one of its buttons is pressed.
 * @param self Target selector; receives the result.
 * @param pressed Newly pressed buttons.
 */
static inline void check_target_buttons(BattleTargetSelector* self, s32 pressed)
{
    if (self->selection_kind == TARGET_SELECTION_ATTACK)
    {
        if (pressed & self->confirm_buttons)
        {
            self->result = TARGET_RESULT_CHOSEN;
            play_target_sound(TARGET_SOUND_CONFIRM);
            mark_command_used(g_battle->status->trophies);
        }
        else if (pressed & self->cancel_buttons)
        {
            self->result = TARGET_RESULT_CHOSEN_SECOND_BUTTON;
            play_target_sound(TARGET_SOUND_CONFIRM);
            mark_command_used(g_battle->status->trophies);
        }
        else if (pressed & self->extra_buttons)
        {
            self->result = TARGET_RESULT_CANCELED;
            play_target_sound(TARGET_SOUND_CANCEL);
        }
    }
    else if (self->selection_kind == TARGET_SELECTION_SKILL || self->selection_kind == TARGET_SELECTION_ITEM)
    {
        if (pressed & self->confirm_buttons)
        {
            BattleActor* target = self->selectable_targets[self->selected_index];

            if (target->is_enemy == 0 || !(read_character_flags(target->record) & CHARACTER_STATUS_DOWN))
            {
                play_target_sound(TARGET_SOUND_CONFIRM);
                self->result = TARGET_RESULT_CHOSEN;
            }
            else
            {
                play_target_sound(TARGET_SOUND_ERROR);
            }
        }
        else if (pressed & self->cancel_buttons)
        {
            self->result = TARGET_RESULT_CANCELED;
            play_target_sound(TARGET_SOUND_CANCEL);
        }
    }
    else
    {
        if (!(self->extra_buttons & held_buttons(g_battle->pads)))
        {
            self->result = TARGET_RESULT_CANCELED;
        }
    }
}

/**
 * @brief Bounce the cursors and let the chosen targets pulse.
 * @param self Target selector.
 * @param ticks Frame time.
 * @param steps Frame time in whole steps.
 */
static inline void animate_target_highlight(BattleTargetSelector* self, float ticks, s32 steps)
{
    switch (self->cursor_step)
    {
    case TARGET_CURSOR_FALLS:
        for (s32 i = 0; i < steps; i++)
        {
            self->cursor_speed.y -= 0.35f;

            if (self->cursor_speed.y < 0.8f)
            {
                self->cursor_speed.y = 0.8f;
            }

            self->cursor_offset.y += self->cursor_speed.y;
        }

        if (!(self->cursor_offset.y < 0.0f))
        {
            self->cursor_offset.y = 0.0f;
            self->cursor_speed.y = -0.4f;
            self->cursor_step++;
        }

        break;
    case TARGET_CURSOR_RISES:
        self->cursor_offset.y += self->cursor_speed.y * ticks;

        if (self->cursor_offset.y <= -12.0f)
        {
            self->cursor_offset.y = -12.0f;
            self->cursor_speed.y = 3.0f;
            self->cursor_step = TARGET_CURSOR_FALLS;
        }

        break;
    }

    self->brightness_phase += 0.13f * ticks;

    if (!(self->brightness_phase < 50000.0f))
    {
        self->brightness_phase = 0.0f;
    }

    self->brightness = 1.4f + 0.55f * lib_sine_degree9(self->brightness_phase);
}

/**
 * @brief Slide the name and the hint about changing the target in or out.
 * @param self Target selector.
 */
static inline void slide_target_texts(BattleTargetSelector* self)
{
    float goal;

    if (self->is_active == 1)
    {
        goal = 0.0f;
    }
    else
    {
        goal = TARGET_TEXT_SLIDE;
    }

    self->name_slide_x = approach_over_time(self, 3.5f, self->name_slide_x, goal);

    if (self->is_active == 1 && self->is_mode_fixed == 0 && self->mode_count >= 2)
    {
        goal = 0.0f;
        g_battle->unk2c_bits.is_target_selector_shown = 1;
    }
    else
    {
        goal = -TARGET_TEXT_SLIDE;
        g_battle->unk2c_bits.is_target_selector_shown = 0;
    }

    self->hint_slide_x = approach_over_time(self, 3.5f, self->hint_slide_x, goal);
}

/**
 * @brief Let the cursor and the marker on the ground glide to the selected target.
 * @param self Target selector.
 * @param ticks Frame time.
 * @param followed Scratch: place of the target.
 * @param movement Scratch: movement of this frame.
 */
static inline void follow_selected_target(BattleTargetSelector* self, float ticks, FieldVec4A& followed, FieldVec4A& movement)
{
    // TODO: Nothing reads these two copies. My guess is that the original used vector operators that return by value.
    FieldVec4A movement_copy;
    FieldVec4A movement_copy2;
    FieldVec4A difference;
    BattleActor* target = self->selectable_targets[self->selected_index];
    followed = target->position;
    float ratio = 1.0f / ticks;

    for (s32 j = 0; j < 2; j++)
    {
        if (j == 1)
        {
            float height = target->height;
            followed.y -= TARGET_CURSOR_HEIGHT + height;
        }

        difference = followed;
        difference.x -= self->followed_positions[j].x;
        difference.y -= self->followed_positions[j].y;
        difference.z -= self->followed_positions[j].z;
        movement = difference;
        movement_copy2 = movement;
        movement_copy = movement;
        movement.x /= 3.0f * ratio;
        movement.y /= 3.0f * ratio;
        movement.z /= 3.0f * ratio;
        self->followed_positions[j].x += movement.x;
        self->followed_positions[j].y += movement.y;
        self->followed_positions[j].z += movement.z;
    }

    float radius = target->radius;
    float size = radius * TARGET_MARKER_SCALE;

    if (size < TARGET_MIN_MARKER_RADIUS)
    {
        size = TARGET_MIN_MARKER_RADIUS;
    }

    if (size < self->min_marker_radius)
    {
        size = self->min_marker_radius;
    }

    float change = size - self->marker_radius;
    change /= 3.0f * ratio;
    self->marker_radius += change;
}

/**
 * @brief Find the place of a point on the screen.
 * @param screen Place on the screen.
 * @param position Point in the battle.
 */
static inline void project_position(FieldVec4B* screen, const void* position)
{
    vu0_load_matrix(&g_battle->app->screen_matrix);
    vu0_start_microprogram_vf5(position);
    vu0_wait_microprogram();
    vu0_read_vf6(screen);
}

/**
 * @brief Run the debug menu that sets a status of the selected actor with R1 held, or resets it with L1 held.
 * @param self Target selector.
 * @param screen Scratch: place of the selected actor on the screen.
 */
static inline void run_status_menu(BattleTargetSelector* self, FieldVec4B& screen)
{
    switch (self->menu_state)
    {
    case STATUS_MENU_CLOSED:
    {
        s32 held = held_buttons(g_battle->pads);

        if (held & (PAD_L1 | PAD_R1))
        {
            if (held & PAD_L1)
            {
                self->menu_sets_status = 0;
            }
            else
            {
                self->menu_sets_status = 1;
            }

            play_target_sound(TARGET_SOUND_CONFIRM);
            self->menu_line = STATUS_MENU_NONE;
            self->menu_state++;
        }

        break;
    }
    case STATUS_MENU_OPEN:
        if (held_buttons(g_battle->pads) & (PAD_L1 | PAD_R1))
        {
            s32 repeated = repeated_buttons(g_battle->pads);

            if (repeated & PAD_RIGHT)
            {
                play_target_sound(TARGET_SOUND_CURSOR);
                self->menu_line++;

                if (self->menu_line > STATUS_MENU_DEATH)
                {
                    self->menu_line = STATUS_MENU_NONE;
                }
            }
            else if (repeated & PAD_LEFT)
            {
                play_target_sound(TARGET_SOUND_CURSOR);
                self->menu_line--;

                if (self->menu_line < STATUS_MENU_NONE)
                {
                    self->menu_line = STATUS_MENU_DEATH;
                }
            }
        }
        else
        {
            BattleActor* target = self->selectable_targets[self->selected_index];

            if (self->menu_sets_status == 0)
            {
                switch (self->menu_line)
                {
                case STATUS_MENU_NONE:
                    break;
                case STATUS_MENU_PARALYZE:
                    target->cure_paralysis(0);
                    break;
                case STATUS_MENU_STONE:
                    target->cure_petrification();
                    break;
                case STATUS_MENU_POISON:
                    target->cure_poison(0);
                    break;
                case STATUS_MENU_CONFUSE:
                    target->cure_confusion(0);
                    break;
                case STATUS_MENU_FREEZE:
                    target->end_freeze(0, 0);
                    break;
                case STATUS_MENU_SILENCE:
                    target->cure_silence();
                    break;
                case STATUS_MENU_STUN:
                    target->end_stun(0);
                    break;
                }
            }
            else
            {
                switch (self->menu_line)
                {
                case STATUS_MENU_NONE:
                    break;
                case STATUS_MENU_PARALYZE:
                    target->paralyze_actor(false);
                    break;
                case STATUS_MENU_STONE:
                    petrify_actor(target, 0);
                    break;
                case STATUS_MENU_POISON:
                    target->poison_actor(0);
                    break;
                case STATUS_MENU_CONFUSE:
                    target->confuse_actor();
                    break;
                case STATUS_MENU_FREEZE:
                    target->freeze_actor(0);
                    break;
                case STATUS_MENU_SILENCE:
                    target->silence_actor(0, 1.0f);
                    break;
                case STATUS_MENU_STUN:
                    target->stun_actor(false, false);
                    break;
                case STATUS_MENU_DEATH:
                    target->try_instant_defeat(1, 0.0f);
                    break;
                }
            }

            if (self->menu_line == STATUS_MENU_NONE)
            {
                play_target_sound(TARGET_SOUND_CANCEL);
            }
            else
            {
                play_target_sound(TARGET_SOUND_STATUS);
            }

            self->menu_state = STATUS_MENU_CLOSED;
        }

        project_position(&screen, &self->followed_positions[1]);
        const BattleState* state = g_battle;
        float scale_x = state->area_scale_x;
        float scale_y = state->area_scale_y;
        g_screen_text->set_position(48.0f * scale_x, 188.0f * scale_y / 2.0f);
        g_screen_text->set_position(256.0f + (screen.x - 2048.0f), 208.0f + (screen.y - 2048.0f));

        if (self->menu_sets_status == 0)
        {
            g_screen_text->set_style(0x80408040, 0x13, 0x13);
            g_screen_text->print(g_reset_text);
        }
        else
        {
            g_screen_text->set_style(0x80404080, 0x13, 0x13);
            g_screen_text->print(g_set_text);
        }

        g_screen_text->set_style(0x80408080, 0x13, 0x13);
        g_screen_text->print(g_status_menu_names[self->menu_line]);
        break;
    }
}

/** @brief Read the pad to move, confirm or cancel the selection or to change its mode, then animate and draw it. */
void BattleTargetSelector::update()
{
    // TODO: These belong in the two helpers, but the stack only comes out right with all three here.
    FieldVec4A followed;
    FieldVec4A movement;
    FieldVec4B screen;
    float ticks = g_battle->frame_ticks;
    s32 steps = ticks;
    s32 pressed = pressed_buttons(g_battle->pads);
    bool is_paused = false;

    if (g_battle->status->pause_flags & (BATTLE_PAUSE_GAME | BATTLE_PAUSE_DISC_ERROR | BATTLE_PAUSE_BONUS))
    {
        is_paused = true;
    }
    else
    {
        switch (is_active)
        {
        case 0:
            break;
        case 1:
            if (target_count <= 0)
            {
                has_no_target = 1;
                result = TARGET_RESULT_CANCELED;
                play_target_sound(TARGET_SOUND_CANCEL);
            }
            else
            {
                LibCharacterRecord* record = selectable_targets[selected_index]->record;

                if (record->stat_limit_type == 1 && (read_character_flags(record) & CHARACTER_STATUS_DOWN))
                {
                    needs_new_target = 1;
                }
                else
                {
                    needs_new_target = 0;
                }

                if (menu_state == STATUS_MENU_CLOSED)
                {
                    if (is_mode_fixed == 0 && mode_count >= 2 && (pressed & (PAD_L1 | PAD_R1)))
                    {
                        if (pressed & PAD_L1)
                        {
                            steps_forward = 1;
                        }
                        else if (pressed & PAD_R1)
                        {
                            steps_forward = 0;
                        }

                        reset_target_brightness();
                        step_target_mode();

                        if (g_battle->status->phase == BATTLE_PHASE_FIGHT)
                        {
                            play_target_sound(TARGET_SOUND_CURSOR);
                        }

                        if (range_marker != 0)
                        {
                            set_range_display_radius(range_marker, 0.0f);
                        }

                        BattleRadar* radar = g_battle->app->radar;

                        if (radar != 0)
                        {
                            radar->highlighted_actor = 0;
                            radar->highlighted_sides = 0;
                        }

                        g_battle->shown_target = 0;
                        g_battle->target_flags = 0;
                        unk1c0 = 56.0f;
                        brightness_phase = 1.0f;
                        list_selectable_targets();
                        break;
                    }

                    if (selects_self == 0 && selects_all == 0)
                    {
                        if ((repeated_buttons(g_battle->pads) & TARGET_ARROW_BUTTONS) || needs_new_target)
                        {
                            move_target_selection();
                        }
                    }
                }

                BattleActor* member = characters->actors[g_battle->status->controlled_member];

                if (member->is_down() || is_out_of_battle((const BattleObjectB84*)member) || (member->disable_flags & BATTLE_ACTOR_DISABLE_MASK) ||
                    (read_character_flags(member->record) &
                     (CHARACTER_STATUS_PARALYSIS | CHARACTER_STATUS_PETRIFICATION | CHARACTER_STATUS_CONFUSION | CHARACTER_STATUS_FREEZE)))
                {
                    pressed = extra_buttons;
                }

                check_target_buttons(this, pressed);
                animate_target_highlight(this, ticks, steps);
            }

            finish_target_selection();
            break;
        }
    }

    if (target_count <= 0 || selectable_targets[selected_index] == 0)
    {
        is_packet_ready = 0;
        return;
    }

    if (!is_paused)
    {
        slide_target_texts(this);
    }

    if (hint_slide_x <= -TARGET_TEXT_SLIDE)
    {
        hint_text->enabled = 0;
    }

    if (!(name_slide_x < TARGET_TEXT_SLIDE) && hint_slide_x <= -TARGET_TEXT_SLIDE && is_active == 0)
    {
        name_text->enabled = 0;
        is_packet_ready = 0;
        return;
    }

    if (is_active)
    {
        if (!is_paused && selects_all == 0 && selects_self == 0)
        {
            follow_selected_target(this, ticks, followed, movement);
        }

        if (selects_all == 0)
        {
            BattleRangeDisplay* marker = range_marker;

            if (marker != 0)
            {
                move_range_display(marker, followed_positions);
                set_range_display_radius(marker, marker_radius);
            }
        }
    }

    if (result == TARGET_RESULT_NONE && is_active == 1 && selection_kind == TARGET_SELECTION_VIEW && selects_all == 0)
    {
        run_status_menu(this, screen);
    }

    if (!(opacity <= 0.0f))
    {
        draw_target_selector();
        is_packet_ready = 1;
        return;
    }

    is_packet_ready = 0;
}

/**
 * @brief Empty a list of actors.
 * @param actor First entry.
 */
static inline void clear_actors(BattleActor** actor)
{
    for (s32 i = 0; i < BattleCharacterManager::ACTOR_COUNT; i++, actor++)
    {
        *actor = 0;
    }
}

/**
 * @brief Return the message that names the selection.
 * @param self Target selector.
 * @param target Selected actor.
 * @return Message of the character names.
 */
static inline s32 name_message(const BattleTargetSelector* self, BattleActor* const& target)
{
    if (self->selects_self)
    {
        return TARGET_MESSAGE_CHARACTER;
    }

    if (self->selects_all)
    {
        if (self->selected_side == BattleTargetSelector::SIDE_BOTH)
        {
            return TARGET_MESSAGE_EVERYONE;
        }

        if (self->selected_side == BattleTargetSelector::SIDE_PARTY)
        {
            return TARGET_MESSAGE_ALL_ALLIES;
        }

        return TARGET_MESSAGE_ALL_ENEMIES;
    }

    s32 message = target->record->character_id;

    if (self->selected_side == BattleTargetSelector::SIDE_PARTY)
    {
        message += TARGET_MESSAGE_PARTY_NAMES;
    }

    return message;
}

/** @brief List the actors that the current mode allows, select the first target and highlight it. */
void BattleTargetSelector::list_selectable_targets()
{
    BattleActor* selected;
    s32 flags = mode_flags;
    has_no_target = 0;
    clear_actors(selectable_targets);
    BattleCharacterManager* manager = characters;
    s32 count = 0;

    for (s32 i = 0; i < BattleCharacterManager::ACTOR_COUNT; i++)
    {
        bool is_selectable = false;
        BattleActor* candidate = manager->actors[i];

        if (candidate != 0)
        {
            if ((flags & TARGETS_PARTY) && candidate->is_enemy == SIDE_PARTY)
            {
                is_selectable = true;
            }
            else if ((flags & TARGETS_ENEMIES) && candidate->is_enemy == SIDE_ENEMIES && !(character_flags(candidate->record) & CHARACTER_STATUS_DOWN))
            {
                is_selectable = true;
            }

            if (is_selectable)
            {
                selectable_targets[count++] = candidate;
            }
        }
    }

    target_count = count;

    if (flags & TARGETS_WHOLE_SIDE)
    {
        selects_all = 1;
    }
    else
    {
        selects_all = 0;
    }

    selected = 0;
    selected_index = 0;
    BattleActor* shown = 0;

    if (selects_all == 0)
    {
        BattleActor* member = characters->actors[g_battle->status->controlled_member];

        if ((flags & (TARGETS_PARTY | TARGETS_ENEMIES)) == TARGETS_ENEMIES)
        {
            find_nearest_actor(characters, member, &selected, SIDE_ENEMIES + 1);
        }
        else
        {
            selected = member;
        }

        if (selected != 0)
        {
            for (s32 i = 0; i < target_count; i++)
            {
                if (selectable_targets[i] == selected)
                {
                    selected_index = i;
                    break;
                }
            }
        }
        else
        {
            selected_index = 0;
            selected = selectable_targets[selected_index];
        }

        if (selects_self)
        {
            self_target = member;
            shown = member;
        }
        else
        {
            shown = selected;
        }

        for (s32 i = 0; i < 2; i++)
        {
            followed_positions[i] = *shown->get_position();
        }

        followed_positions[1].y -= shown->height;
        selected_side = selected->is_enemy;
    }
    else if ((flags & (TARGETS_PARTY | TARGETS_ENEMIES)) == (TARGETS_PARTY | TARGETS_ENEMIES))
    {
        selected_side = SIDE_BOTH;
    }
    else if (flags & TARGETS_PARTY)
    {
        selected_side = SIDE_PARTY;
    }
    else
    {
        selected_side = SIDE_ENEMIES;
    }

    s32 message = name_message(this, selected);
    LibTextWidget* text = name_text;

    set_target_name(this, text, message);
    text->enabled = 1;

    if (selects_all == 0)
    {
        BattleRangeDisplay* marker = range_marker;

        if (marker != 0)
        {
            float radius = TARGET_MARKER_SCALE * shown->radius;

            if (radius < min_marker_radius)
            {
                radius = min_marker_radius;
            }

            if (radius < TARGET_MIN_MARKER_RADIUS)
            {
                radius = TARGET_MIN_MARKER_RADIUS;
            }

            move_range_display(marker, followed_positions);
            set_range_display_radius(marker, radius);
            set_range_display_speed(marker, 0.3f);
            marker->unk58 = 0;
            marker_radius = radius;
            set_range_display_color(marker, selected_side == SIDE_PARTY ? TARGET_PARTY_RANGE_COLOR : TARGET_ENEMY_RANGE_COLOR);
        }

        BattleRadar* radar = g_battle->app->radar;

        if (radar != 0)
        {
            radar->highlighted_actor = shown;
            radar->highlighted_sides = 0;
        }

        g_battle->shown_target = shown;
        g_battle->target_flags = flags;
    }
    else
    {
        BattleRadar* radar = g_battle->app->radar;

        if (radar != 0)
        {
            u8 sides = 0;

            if (flags & TARGETS_PARTY)
            {
                sides |= TARGETS_PARTY;
            }

            if (flags & TARGETS_ENEMIES)
            {
                sides |= TARGETS_ENEMIES;
            }

            radar->highlighted_sides = sides;
            radar->highlighted_actor = 0;
        }

        g_battle->shown_target = 0;
        g_battle->target_flags = flags;
    }

    name_slide_x = TARGET_TEXT_SLIDE;
    unk1c0 = -56.0f;
    LibTextWidget* moved_text = name_text;
    moved_text->rect.x = TARGET_NAME_X + name_slide_x;
    moved_text->rect.y = TARGET_NAME_Y;
    moved_text->needs_redraw = 1;
    menu_state = STATUS_MENU_CLOSED;
}

/**
 * @brief Test whether all flags of a mode are set.
 * @param flags BattleTargetFlags to test.
 * @param mode BattleTargetFlags of the mode.
 * @return Whether they are.
 */
static inline bool allows_mode(s32 flags, s32 mode)
{
    return (flags & mode) == mode;
}

/** @brief Go to the next or previous allowed mode: one or all targets of the party, the enemies or both. */
void BattleTargetSelector::step_target_mode()
{
    s32 mode = mode_index;
    s32 allowed = allowed_flags;

    while (true)
    {
        if (steps_forward)
        {
            mode++;

            if (mode > MODE_COUNT - 1)
            {
                mode = 0;
            }
        }
        else
        {
            mode--;

            if (mode < 0)
            {
                mode = MODE_COUNT - 1;
            }
        }

        switch (mode)
        {
        case MODE_PARTY_MEMBER:
            if (!(allows_mode(allowed, TARGETS_PARTY | TARGETS_ONE) && !skips_single_side))
            {
                continue;
            }

            mode_flags = TARGETS_PARTY | TARGETS_ONE;
            break;
        case MODE_WHOLE_PARTY:
            if (!allows_mode(allowed, TARGETS_PARTY | TARGETS_WHOLE_SIDE))
            {
                continue;
            }

            mode_flags = TARGETS_PARTY | TARGETS_WHOLE_SIDE;
            break;
        case MODE_ENEMY:
            if (!(allows_mode(allowed, TARGETS_ENEMIES | TARGETS_ONE) && !skips_single_side))
            {
                continue;
            }

            mode_flags = TARGETS_ENEMIES | TARGETS_ONE;
            break;
        case MODE_ALL_ENEMIES:
            if (!allows_mode(allowed, TARGETS_ENEMIES | TARGETS_WHOLE_SIDE))
            {
                continue;
            }

            mode_flags = TARGETS_ENEMIES | TARGETS_WHOLE_SIDE;
            break;
        case MODE_ANYONE:
            if (!allows_mode(allowed, TARGETS_PARTY | TARGETS_ENEMIES | TARGETS_ONE))
            {
                continue;
            }

            mode_flags = TARGETS_PARTY | TARGETS_ENEMIES | TARGETS_ONE;
            break;
        case MODE_EVERYONE:
            if (!allows_mode(allowed, TARGETS_PARTY | TARGETS_ENEMIES | TARGETS_WHOLE_SIDE))
            {
                continue;
            }

            mode_flags = TARGETS_PARTY | TARGETS_ENEMIES | TARGETS_WHOLE_SIDE;
            break;
        default:
            continue;
        }

        break;
    }

    mode_index = mode;
}

/**
 * @brief Prepare a new selection: store what may be chosen, pick the first mode and list its targets.
 * @param kind What the target is for, a BattleTargetSelection; it decides which buttons confirm and cancel.
 * @param allowed BattleTargetFlags of everything that may be chosen.
 * @param first BattleTargetFlags of the first mode, or zero to take the first allowed one.
 * @param is_fixed Nonzero when the player may not change the mode.
 * @param min_radius Smallest radius of the marker on the ground.
 */
void BattleTargetSelector::start_target_selection(s32 kind, s32 allowed, s32 first, u8 is_fixed, float min_radius)
{
    result = TARGET_RESULT_NONE;
    selection_kind = kind;
    s32 count = 0;
    allowed_flags = allowed;
    is_mode_fixed = is_fixed;
    min_marker_radius = min_radius;
    brightness_phase = 0;
    skips_single_side = 0;

    if (allowed & TARGETS_AROUND_USER)
    {
        selects_self = 1;
    }
    else
    {
        selects_self = 0;
    }

    if (first != 0)
    {
        mode_flags = first;
        s32 flags = mode_flags;

        if (allows_mode(flags, TARGETS_PARTY | TARGETS_ONE))
        {
            if (flags & TARGETS_ENEMIES)
            {
                skips_single_side = 1;
            }
            else
            {
                mode_index = MODE_PARTY_MEMBER;
                count++;
            }
        }

        if (allows_mode(flags, TARGETS_PARTY | TARGETS_WHOLE_SIDE))
        {
            count++;
            mode_index = MODE_WHOLE_PARTY;
        }

        if (allows_mode(flags, TARGETS_ENEMIES | TARGETS_ONE))
        {
            if (flags & TARGETS_PARTY)
            {
                skips_single_side = 1;
            }
            else
            {
                count++;
                mode_index = MODE_ENEMY;
            }
        }

        if (allows_mode(flags, TARGETS_ENEMIES | TARGETS_WHOLE_SIDE))
        {
            count++;
            mode_index = MODE_ALL_ENEMIES;
        }

        if (allows_mode(flags, TARGETS_PARTY | TARGETS_ENEMIES | TARGETS_ONE))
        {
            count++;
            mode_index = MODE_ANYONE;
        }

        if (allows_mode(flags, TARGETS_PARTY | TARGETS_ENEMIES | TARGETS_WHOLE_SIDE))
        {
            count++;
            mode_index = MODE_EVERYONE;
        }
    }
    else
    {
        if (allows_mode(allowed, TARGETS_PARTY | TARGETS_ENEMIES | TARGETS_WHOLE_SIDE))
        {
            count++;
            mode_index = MODE_EVERYONE;
            mode_flags = TARGETS_PARTY | TARGETS_ENEMIES | TARGETS_WHOLE_SIDE;
        }

        if (allows_mode(allowed, TARGETS_PARTY | TARGETS_ENEMIES | TARGETS_ONE))
        {
            count++;
            mode_index = MODE_ANYONE;
            mode_flags = TARGETS_PARTY | TARGETS_ENEMIES | TARGETS_ONE;
        }

        if (allows_mode(allowed, TARGETS_ENEMIES | TARGETS_WHOLE_SIDE))
        {
            count++;
            mode_index = MODE_ALL_ENEMIES;
            mode_flags = TARGETS_ENEMIES | TARGETS_WHOLE_SIDE;
        }

        if (allows_mode(allowed, TARGETS_ENEMIES | TARGETS_ONE))
        {
            if (allowed & TARGETS_PARTY)
            {
                skips_single_side = 1;
            }
            else
            {
                mode_index = MODE_ENEMY;
                count++;
                mode_flags = TARGETS_ENEMIES | TARGETS_ONE;
            }
        }

        if (allows_mode(allowed, TARGETS_PARTY | TARGETS_WHOLE_SIDE))
        {
            count++;
            mode_index = MODE_WHOLE_PARTY;
            mode_flags = TARGETS_PARTY | TARGETS_WHOLE_SIDE;
        }

        if (allows_mode(allowed, TARGETS_PARTY | TARGETS_ONE))
        {
            if (allowed & TARGETS_ENEMIES)
            {
                skips_single_side = 1;
            }
            else
            {
                mode_index = MODE_PARTY_MEMBER;
                mode_flags = TARGETS_PARTY | TARGETS_ONE;
                count++;
            }
        }
    }

    mode_count = count;
    hint_slide_x = -TARGET_TEXT_SLIDE;
    LibTextWidget* text = hint_text;

    if (text != 0)
    {
        text->rect.x = TARGET_HINT_X + hint_slide_x;
        text->rect.y = TARGET_HINT_Y;
        text->needs_redraw = 1;
        text->enabled = 1;
    }

    chosen_count = 0;

    for (s32 i = 0; i < BattleCharacterManager::ACTOR_COUNT; i++)
    {
        chosen_targets[i] = 0;
    }

    g_battle->unk2c_bits.is_target_selector_shown = 0;
    list_selectable_targets();
}

/** @brief Delete both texts. */
BattleTargetSelector::~BattleTargetSelector()
{
    if (name_text != 0)
    {
        name_text->destroy();
        name_text = 0;
    }

    if (hint_text != 0)
    {
        hint_text->destroy();
        hint_text = 0;
    }
}

/**
 * @brief Create the packets, the texts and the marker on the ground, and start without targets.
 */
BattleTargetSelector::BattleTargetSelector() : BattleScreenCallbackPass(1)
{
    is_active = 0;
    cursor_step = TARGET_CURSOR_FALLS;
    unke2 = 0;
    unke3 = 0;

    clear_actors(selectable_targets);

    color_steps[0] = 0;
    is_color_returning[0] = 0;
    color_steps[1] = 4;
    is_color_returning[1] = 0;
    color_steps[2] = 9;
    is_color_returning[2] = 0;
    color_steps[3] = 13;
    is_color_returning[3] = 0;
    create_packets(packets, 0x23C);

    opacity = 1.0f;
    clear_vector((LibVector4*)&cursor_offset);
    cursor_offset.y = -12.0f;
    cursor_offset.w = 1.0f;
    clear_vector((LibVector4*)&cursor_speed);
    cursor_speed.y = 3.0f;
    cursor_speed.w = 1.0f;
    selected_index = 0;
    result = TARGET_RESULT_NONE;
    needs_new_target = 0;
    selects_all = 0;
    name_slide_x = TARGET_TEXT_SLIDE;
    hint_slide_x = -TARGET_TEXT_SLIDE;
    init_shaded_quad_tag((GsGifTag*)shaded_quad_tag);
    init_flat_quad_tag((GsGifTag*)flat_quad_tag);
    init_sprite_tag((GsGifTag*)sprite_tag);
    LibSystemSettings* settings = g_battle->settings;
    confirm_buttons = settings->confirm_buttons;
    cancel_buttons = settings->cancel_buttons;
    extra_buttons = settings->extra_buttons;
    LibTextWidget* text;
    LibCharacterRecord** records = g_battle->app->enemy_records;
    name_text = 0;
    // TODO: The order of the registers only comes out right with this cast.
    text = (LibTextWidget*)new (130, g_select_target_cpp_name) LibTextWidget;

    if (text != 0)
    {
        for (s32 i = 0; i < 8; i++, records++)
        {
            if ((*records)->character_id != 0)
            {
                text->init_resource_rectangle(TARGET_NAME_X, TARGET_NAME_Y, TARGET_TEXT_WIDTH, TARGET_TEXT_HEIGHT, g_battle->status->character_names, 1, 1);
                text->set_scale(TARGET_TEXT_SCALE, TARGET_TEXT_SCALE);
                text->horizontal_align = 2;
                text->needs_redraw = 1;
                text->set_glyph_spacing(-1.0f);
                text->enabled = 0;
                break;
            }
        }

        lib_container_attach_widget(g_battle->app->layers[LAYER_BACK], text);
        name_text = text;
    }

    hint_text = 0;
    LibTextWidget* hint = new (151, g_select_target_cpp_name) LibTextWidget;

    if (hint != 0)
    {
        hint->init_resource_rectangle(TARGET_HINT_X, TARGET_HINT_Y, TARGET_TEXT_WIDTH, TARGET_TEXT_HEIGHT, g_battle->status->battle_messages,
                                      TARGET_MESSAGE_CHANGE_TARGET, 1);
        hint->set_scale(TARGET_TEXT_SCALE, TARGET_TEXT_SCALE);
        hint->horizontal_align = 0;
        hint->needs_redraw = 1;
        hint->set_glyph_spacing(-1.0f);
        hint->tint = 0x807A6B;
        hint->needs_redraw = 1;
        hint->set_color(0x2C1206);
        hint->enabled = 0;
        lib_container_attach_widget(g_battle->app->layers[LAYER_BACK], hint);
        hint_text = hint;
    }

    BattleRangeDisplay* marker = new (166, g_select_target_cpp_name) BattleRangeDisplay;

    if (marker != 0)
    {
        FieldVec4A position;
        position.x = 0.0f;
        position.y = 0.0f;
        position.z = 0.0f;
        position.w = 0.0f;
        move_range_display(marker, &position);
        set_range_display_radius(marker, 0.0f);
        set_range_display_speed(marker, 0.5f);
        marker->unk58 = 0.0f;
        set_range_display_color(marker, 0x80FFFFFF);
        marker->side_count = 24;
        marker->ring_count = 10;
        s32 effect_slot = g_battle->app->effects->add_without_leak_check(marker, 1, 2);

        if (effect_slot >= 0)
        {
            marker->pool = 2;
            marker->slot = effect_slot;
            marker->create();
        }
        else
        {
            marker->destroy();
        }
    }

    range_marker = marker;
    characters = g_battle->app->characters;
    has_no_target = 0;
    menu_state = STATUS_MENU_CLOSED;
}

/** @brief Copy the position. */
void LibPositionTransform::copy_translation(const LibVector4* value)
{
    copy_vector(&translation, value);
}

/** @brief Copy the position. */
void LibPositionTransform::set_translation_vector(const LibVector4* value)
{
    copy_vector(&translation, value);
}

/** @brief Store the position components and set the homogeneous component to one. */
void LibPositionTransform::set_translation(float x, float y, float z)
{
    translation.x = x;
    translation.y = y;
    translation.z = z;
    translation.w = 1.0f;
}
