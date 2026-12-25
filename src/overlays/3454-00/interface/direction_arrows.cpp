#include "overlays/3454-00/interface/direction_arrows.h"
#include "overlays/3454-00/system/packet_helpers.h"
#include "overlays/3454-00/characters/character_manager.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/system/screen_pass.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"

class BattleActor;

struct Battle25B420Object;
struct Battle290E00Object;

extern u8 D_1B60B8[8];
extern u32 D_3DC4D0[][2];
extern u32 D_3DC4E8[];

struct Battle25A830Marker
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
};

struct Battle25A830
{
    u8 unk00[0x90];
    s32 unk90[6];
    float unka8;
    float unkac;
    u8 unkb0[0x8];
    float unkb8;
    s8 unkbc[3];
    u8 unkbf;
    u8 unkc0[0x20];
    u64 unke0;
    u64 unke8;
    u64 unkf0;
    u64 unkf8;
    s32 unk100[5];
    u8 unk114[0x2];
    s16 unk116;
    u8 unk118[0x4];
    Battle25A830Marker unk11c[3];
};

/**
 * @brief Scale the alpha of a color.
 * @param color Color.
 * @param alpha Factor.
 * @return Color with the scaled alpha.
 */
static inline u32 scale_alpha_25A830(u32 color, float alpha)
{
    u32 scaled = (u32)((float)(color >> 24) * alpha);
    return (color & 0xFFFFFF) | scaled << 24;
}

/**
 * @brief Write a color with a scaled alpha and a Q of 1.
 * @param out Receives the color and Q.
 * @param color Color.
 * @param alpha Factor for the alpha.
 */
static inline void set_color_25A830(u32* out, u32 color, float alpha)
{
    out[0] = scale_alpha_25A830(color, alpha);
    ((float*)out)[1] = 1.0f;
}

/**
 * @brief Draw one arrow that points away from the controlled actor, with its label.
 * @param self Direction arrows.
 * @param index 0 for the enemy arrow, 1 and 2 for the ally arrows.
 */
void draw_direction_arrow(Battle25A830* self, s32 index)
{
    FieldVec4A direction;
    float x[4][2];
    float y[4][2];
    u32 colors[4];
    FieldVec4A turn;
    float scale_x;
    float scale_y;
    float center_x;
    float center_y;
    float cosine;
    float sine;
    float alpha;
    float highest;
    float lowest;
    float left_edge;
    float offset;
    float half;
    float turned_x;
    float turned_y;
    float width;
    float row_height;
    s32 packet;
    s32 depth;
    Battle25A830Marker* marker;
    self->unkbc[self->unkbf] = 0;
    depth = 0xFFF447;
    packet = self->unk90[self->unkbf];
    marker = &self->unk11c[index];
    scale_x = self->unka8;
    scale_y = self->unkac;
    alpha = self->unkb8 * marker->unk10;
    func_004CC2D0(marker->unk08, &direction);
    cosine = direction.w;
    sine = direction.z;
    center_x = 120.0f * cosine + marker->unk00;
    center_y = 120.0f * sine + marker->unk04;
    highest = -3.4028235e38f;
    lowest = 3.4028235e38f;
    func_004CC2D0(-marker->unk08, &turn);
    width = 24.0f * marker->unk0c;
    row_height = 14.0f * marker->unk0c;

    for (s32 row = 0; row < 4; row++)
    {
        half = 0.5f * width;
        left_edge = -half;
        offset = 2.0f * -row_height + (float)row * row_height;
        turned_x = left_edge * turn.z - offset * turn.w;
        turned_y = left_edge * turn.w + offset * turn.z;
        x[row][0] = center_x + turned_x * scale_x;
        y[row][0] = center_y + 0.5f * turned_y * scale_y;
        turned_x = half * turn.z - offset * turn.w;
        turned_y = half * turn.w + offset * turn.z;
        x[row][1] = center_x + turned_x * scale_x;
        y[row][1] = center_y + 0.5f * turned_y * scale_y;

        for (s32 side = 0; side < 2; side++)
        {
            if (highest < y[row][side])
            {
                highest = y[row][side];
            }

            if (!(lowest <= y[row][side]))
            {
                lowest = y[row][side];
            }
        }

        s32* timer = &self->unk100[row];
        s32 slot = 3 - row;
        u32* color = &colors[slot];
        *color = 0x54000000;

        for (s32 channel = 0; channel < 3; channel++)
        {
            s32 start = (D_3DC4D0[index][0] >> (channel * 8)) & 0xFF;
            s32 end = (D_3DC4D0[index][1] >> (channel * 8)) & 0xFF;
            *color |= (start + *timer * (end - start) / 22) << (channel * 8);
        }

        width -= 24.0f * marker->unk0c / 3.0f;

        if (width < 0.0f)
        {
            width = 0.0f;
        }
    }

    u64* cursor = (unsigned long long*)func_0011F860((void*)packet, 15);

    for (s32 row = 0; row < 3; row++)
    {
        *cursor++ = self->unke0;
        *cursor++ = self->unke8;
        *cursor++ = 0x24C;
        *(u32*)cursor++ = scale_alpha_25A830(colors[row], alpha);
        *cursor++ = pack_position(x[row][0], y[row][0], depth);
        *(u32*)cursor++ = scale_alpha_25A830(colors[row], alpha);
        *cursor++ = pack_position(x[row][1], y[row][1], depth);
        *(u32*)cursor++ = scale_alpha_25A830(colors[row + 1], alpha);
        *cursor++ = pack_position(x[row + 1][0], y[row + 1][0], depth);
        *(u32*)cursor++ = scale_alpha_25A830(colors[row + 1], alpha);
        *cursor++ = pack_position(x[row + 1][1], y[row + 1][1], depth);
        *cursor++ = 0;
    }

    func_0011F830((void*)packet, cursor);
    cursor = (unsigned long long*)func_0011F860((void*)packet, 3);
    center_x = 120.0f * cosine + marker->unk00;
    center_y = 120.0f * sine + marker->unk04;
    u32 color = 0x6C000000;

    for (s32 channel = 0; channel < 3; channel++)
    {
        u32 channel_value = (D_3DC4E8[index] >> (channel * 8)) & 0xFF;
        color |= (channel_value * self->unk116 >> 7) << (channel * 8);
    }

    *cursor++ = self->unkf0;
    *cursor++ = self->unkf8;
    *cursor++ = 0x256;
    set_color_25A830((u32*)cursor++, color, alpha);
    BattleState* game = g_battle;
    BattleImageRegion* image = &((BattleImageRegion*)game->status->image_table->unk04)[D_1B60B8[index]];
    float angle = ee_abs(marker->unk08);
    float height = highest - lowest;
    s32 shift;

    if (angle < 1.3962634f)
    {
        shift = -(0.6f * height) - 16.0f * marker->unk0c - 14.5f;
    }
    else
    {
        shift = 0.7f * height;
    }

    s32 left = center_x - (float)((image->width / 2) + 2) * scale_x;
    s32 top = (float)shift + (center_y + 0.5f * (float)(image->height / 2) * scale_y);
    set_uv((float*)cursor++, image->uv_start);
    *cursor++ = pack_position(left, top, depth);
    set_uv((float*)cursor++, image->uv_end);
    *cursor++ = (s64)depth << 32 | ((s64)(s32)(16.0f * ((float)left + (float)(u32)image->width * scale_x)) |
                                    (s64)(s32)(16.0f * ((float)top + 0.5f * (float)(u32)image->height * scale_y)) << 16);
    func_0011F830((void*)packet, cursor);
    self->unkbc[self->unkbf] = 1;
}

struct Battle25B420Object
{
    u8 unk00[0x100];
    s32 unk100[4];
    u8 unk110[4];
    u8 unk114;
    u8 unk115;
    s16 unk116;
};

/**
 * @brief Step the color wave of the arrows and the blinking of their labels.
 * @param self Direction arrows.
 */
void update_arrow_colors(Battle25B420Object* self)
{
    s32 ticks = g_battle->frame_ticks;

    if (g_battle->status->pause_flags & 0x29)
    {
        ticks = 0;
    }

    for (s32 i = 0; i < 4; i++)
    {
        s32* timer = &self->unk100[i];

        if (self->unk110[i] == 0)
        {
            *timer += ticks;

            if (*timer >= 0x16)
            {
                *timer = 0x16 - *timer % 0x16;
                self->unk110[i]++;
            }
        }
        else
        {
            *timer -= ticks;

            if (*timer <= 0)
            {
                *timer = abs(*timer);
                self->unk110[i]--;
            }
        }
    }

    switch (self->unk114)
    {
    case 0:
        self->unk116 += (s16)(ticks * 10);

        if (self->unk116 > 0x80)
        {
            self->unk116 = 0x80;
            self->unk114++;
        }

        break;
    case 1:
        self->unk115 += ticks & 0xFF;

        if (self->unk115 > 20)
        {
            self->unk115 = 0;
            self->unk114++;
            return;
        }

        break;
    case 2:
        self->unk116 -= (s16)(ticks * 10);

        if (self->unk116 <= 0x47)
        {
            self->unk116 = 0x48;
            self->unk114++;
        }
    default:
        self->unk115 += ticks & 0xFF;

        if (self->unk115 > 10)
        {
            self->unk115 = 0;
            self->unk114 = 0;
        }

        break;
    }
}

struct Battle25B640Status
{
    u8 unk00;
    u8 unk01;
    u8 unk02[0x54];
    u16 unk56;
    u16 unk58;
};

struct Battle25B640Actor
{
    u8 unk00[0x60];
    FieldVec4B unk60;
    u8 unk70[0x628];
    float unk698;
};

struct Battle25B640Group
{
    u8 unk00[0x78];
    Battle25B640Actor* unk78[11];
};

struct Battle25B640Packet
{
    s32 unk00;
    u8 unk04[0x4];
    s32 unk08;
    s32 unk0c;
    u8 unk10[0x5];
    s8 unk15;
};

struct Battle25B640Marker
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
};

struct Battle25B640Object
{
    u8 unk00[0x90];
    Battle25B640Packet* unk90[11];
    u8 unkbc[0x2];
    s8 unkbe;
    u8 unkbf;
    u8 unkc0[0x58];
    u8 unk118;
    u8 unk119[0x3];
    Battle25B640Marker unk11c[3];
};

/**
 * @brief Return the position of an actor.
 * @param actor Actor to read.
 * @return Position.
 */
static inline const FieldVec4B& get_position(const Battle25B640Actor* actor)
{
    return actor->unk60;
}

/**
 * @brief Return the height of an actor.
 * @param actor Actor to read.
 * @return Height.
 */
static inline float get_height(const Battle25B640Actor* actor)
{
    return actor->unk698;
}

/**
 * @brief Project the middle of an actor to the screen.
 * @param screen Receives the screen position.
 * @param center Receives the middle of the actor.
 * @param actor Actor the height is read from.
 * @param position Position of the actor.
 */
static inline void project_center(FieldVec4B& screen, FieldVec4B& center, const Battle25B640Actor* actor, const FieldVec4B& position)
{
    center.set(position);
    center.y -= 0.5f * get_height(actor);
    vu0_load_matrix(g_battle->app->screen_matrix);
    vu0_start_microprogram_vf5(&center);
    vu0_wait_microprogram();
    vu0_read_vf6(&screen);
}

/**
 * @brief Test whether a projected point is on the screen.
 * @param screen Screen position.
 * @param width Largest distance from the middle in x.
 * @param height Largest distance from the middle in y.
 * @return True if it is on the screen and not behind the camera.
 */
static inline bool is_on_screen(const FieldVec4B& screen, float width, float height)
{
    float x = screen.x - 2048.0f;
    float y = screen.y - 2048.0f;

    if (x > width || x < -width || y > height || y < -height || screen.z < 0.0f)
    {
        return false;
    }

    return true;
}

/**
 * @brief Test whether the middle of an actor is on the screen.
 * @param actor Actor to test.
 * @return True if it is.
 */
static inline bool is_actor_visible(const Battle25B640Actor* actor)
{
    FieldVec4B screen;
    FieldVec4B center;
    BattleState* game = g_battle;
    center.set(actor->unk60);
    center.y -= 0.5f * get_height(actor);
    vu0_load_matrix(game->app->screen_matrix);
    vu0_start_microprogram_vf5(&center);
    vu0_wait_microprogram();
    vu0_read_vf6(&screen);
    return is_on_screen(screen, 280.0f, 224.0f);
}

/**
 * @brief Test whether the middle of an actor is on the screen.
 * @param actor Actor to test.
 * @return True if it is.
 */
static inline bool is_visible(Battle25B640Actor* actor)
{
    FieldVec4B screen;
    FieldVec4B center;
    project_center(screen, center, actor, get_position(actor));
    return is_on_screen(screen, 280.0f, 224.0f);
}

/** @brief Point arrows from the controlled actor at the nearest enemy when no enemy is on the screen, and at allies with low HP that are off the screen. */
void BattleDirectionArrows::update()
{
    Battle25B640Object* self = (Battle25B640Object*)this;
    Battle25B640Actor* pointed_actor;
    FieldVec4B screen;
    FieldVec4B leader_screen;
    FieldVec4B center;
    // TODO: nothing uses this value, but the original does read and convert it; find out what it was for.
    u32 ticks = (u32)g_battle->frame_ticks;
    bool hidden = false;
    Battle25B640Group* group = (Battle25B640Group*)g_battle->app->characters;

    if (self->unk118 != 0)
    {
        hidden = true;
    }

    Battle25B640Actor* leader = group->unk78[((Battle25B640Status*)g_battle->status)->unk00];

    if (((Battle25B640Status*)g_battle->status)->unk01 != 4 || leader == 0 || g_battle->unk2c_bits.is_versus)
    {
        self->unkbe = 0;
        return;
    }

    Battle25B640Packet* packet = self->unk90[self->unkbf];
    packet->unk08 = packet->unk00 + 0x40;
    packet->unk0c = packet->unk08;
    packet->unk15 = 1;
    func_0011F140(packet, *(s64*)0x4ED330);
    Battle25B640Status* status = (Battle25B640Status*)g_battle->status;
    u16 texture = status->unk56;
    u16 palette = status->unk58;
    func_0011F020(packet, (((u64)palette << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    func_0011F020(packet, (u64)texture | 0x626C20000ULL | (u64)palette << 37);
    update_arrow_colors((Battle25B420Object*)self);
    s32 first = 0;
    s32 shown = 0;

    for (s32 i = 0; i < 3; i++)
    {
        pointed_actor = 0;
        s32 count = 0;

        if (!hidden)
        {
            if (i == 0)
            {
                for (s32 j = 0; j < 11; j++)
                {
                    Battle25B640Actor* actor = group->unk78[j];

                    if (actor != 0 && battle_get_side((BattleActor*)actor, leader) == 1 && !battle_actor_is_down((BattleActor*)actor))
                    {
                        count++;

                        if (is_actor_visible(actor))
                        {
                            count = 0;
                            break;
                        }
                    }
                }
            }
            else
            {
                for (s32 j = first; j < 3; j++)
                {
                    Battle25B640Actor* actor = group->unk78[j];

                    if (actor != 0 && battle_get_side((BattleActor*)actor, leader) == 0 && leader != actor && !battle_actor_is_down((BattleActor*)actor) &&
                        is_hp_low((Battle290E00Object*)actor))
                    {
                        first = j + 1;

                        if (!is_visible(actor))
                        {
                            pointed_actor = actor;
                            count++;
                        }
                        else
                        {
                            pointed_actor = actor;
                        }

                        break;
                    }
                }
            }
        }

        if (count <= 0)
        {
            float ticks = g_battle->frame_ticks;
            self->unk11c[i].unk10 -= 0.1f * ticks;

            if (self->unk11c[i].unk10 < 0.0f)
            {
                self->unk11c[i].unk10 = 0.0f;
                continue;
            }
        }
        else
        {
            float ticks = g_battle->frame_ticks;
            self->unk11c[i].unk10 += 0.1f * ticks;

            if (!(self->unk11c[i].unk10 <= 1.0f))
            {
                self->unk11c[i].unk10 = 1.0f;
            }
        }

        if (i == 0)
        {
            find_nearest_actor((BattleCharacterManager*)group, (Battle273110Object4*)leader, (Battle273110Object5*)&pointed_actor, 2);
        }

        if (pointed_actor != 0)
        {
            project_center(leader_screen, center, leader, get_position(leader));
            Battle25B640Actor* actor = pointed_actor;
            BattleState* game = g_battle;
            center.set(get_position(pointed_actor));
            center.y -= 0.5f * get_height(actor);
            vu0_load_matrix(game->app->screen_matrix);
            vu0_start_microprogram_vf5(&center);
            vu0_wait_microprogram();
            vu0_read_vf6(&screen);
            self->unk11c[i].unk08 = func_00142148(screen.x - leader_screen.x, screen.y - leader_screen.y);

            if (screen.w < 0.0f)
            {
                self->unk11c[i].unk08 -= 3.1415927f;
            }

            if (!(self->unk11c[i].unk08 <= 3.1415927f))
            {
                self->unk11c[i].unk08 -= 6.2831855f;
            }

            if (self->unk11c[i].unk08 < -3.1415927f)
            {
                self->unk11c[i].unk08 += 6.2831855f;
            }

            self->unk11c[i].unk00 = leader_screen.x;
            self->unk11c[i].unk04 = leader_screen.y;

            float x = leader_screen.x - 2048.0f;
            float y = leader_screen.y - 2048.0f;

            if (x <= 256.0f && !(x < -256.0f) && y <= 208.0f && !(y < -208.0f) && !(leader_screen.z < 0.0f))
            {
                center.set(get_position(leader));
                center -= get_position(pointed_actor);
                float distance = vector_length(&center);

                if (distance <= 650.0f)
                {
                    self->unk11c[i].unk0c = 1.0f;
                }
                else
                {
                    self->unk11c[i].unk0c = 1.0f - 0.0003f * (distance - 650.0f);

                    if (self->unk11c[i].unk0c < 0.45f)
                    {
                        self->unk11c[i].unk0c = 0.45f;
                    }
                }

                draw_direction_arrow((Battle25A830*)self, i);
                shown++;
            }
        }
    }

    if (shown <= 0)
    {
        self->unkbe = 0;
        return;
    }

    self->unkbe = 1;
}

struct Battle25BFA0Object
{
    s32 unk00;
    u8 unk04[0x68];
    s16 unk6c;
    u8 unk6e[0x4A];
    float unkb8;
    u8 unkbc[0x2];
    s8 unkbe;
    u8 unkbf[0x11];
    s32 unkd0;
    u8 unkd4[0xC];
    u8 unke0[16];
    u8 unkf0[16];
    s32 unk100;
    s32 unk104;
    s32 unk108;
    s32 unk10c;
    s8 unk110;
    s8 unk111;
    s8 unk112;
    s8 unk113;
    s8 unk114;
    s8 unk115;
    s16 unk116;
    s8 unk118;
    u8 unk119[0x3];
    u8 unk11c[1];
};

/** @brief Create the packets and start the color wave of the arrows. */
BattleDirectionArrows::BattleDirectionArrows()
{
    type_id = 0x4009;
    create_screen_packets(this, 0x90);
    color_time1 = 0;
    is_color_falling1 = 0;
    color_time2 = 5;
    is_color_falling2 = 0;
    color_time3 = 0xB;
    is_color_falling3 = 0;
    color_time4 = 0x10;
    is_color_falling4 = 0;
    opacity = 1.0f;
    blink_step = 0;
    blink_time = 0;
    label_brightness = 0x80;
    memset(arrows, 0, sizeof(arrows));
    unkbe = 1;
    is_hidden = 0;
    init_shaded_quad_tag(&arrow_tag);
    init_sprite_tag(&label_tag);
}
