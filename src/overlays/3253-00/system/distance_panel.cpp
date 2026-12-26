#include "overlays/3253-00/system/distance_panel.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/system/packet_helpers.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/system/screen_pass.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"

class BattleActor;

struct Battle2ABD90Object2;

extern u8 D_1B6018[8];
extern u32 D_1B6020[2];

struct Battle207100Buffer
{
    s32 unk00;
    u8 unk04[0x4];
    s32 unk08;
    s32 unk0c;
    u8 unk10[0x5];
    s8 unk15;
};

struct Battle207100Owner
{
    u8 unk00[0x90];
    Battle207100Buffer* unk90[2];
    s32 unk98;
    s32 unk9c;
    u8 unka0[0x8];
    float unka8;
    float unkac;
    u8 unkb0[0x8];
    float unkb8;
    s8 unkbc[0x3];
    u8 unkbf;
    u8 unkc0[0x2C];
    float unkec;
    float unkf0;
    u8 unkf4[0x8];
    float unkfc;
    float unk100;
    u8 unk104[0x4];
    s64 unk108;
    s64 unk110;
    s64 unk118;
    s64 unk120;
    u8 unk128;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Draw the distance panel: its background, its title and the word for the distance.
 * @param self Distance panel.
 * TODO: My guess is that the two words tell short and long range.
 */
void draw_distance_panel(Battle207100Owner* self)
{
    self->unkbc[self->unkbf] = 0;
    Battle207100Buffer* buffer = self->unk90[self->unkbf];
    buffer->unk08 = buffer->unk00 + 0x40;
    buffer->unk0c = buffer->unk08;
    buffer->unk15 = 1;
    resident_packet_set_alpha_2((ResidentPacket*)buffer, (s64)(g_normal_blend_alpha[0]));
    u16 page = g_battle->status->image_address;
    u16 block = g_battle->status->palette_address;
    load_battle_palette((ResidentPacket*)buffer, block);
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (u64)page | 0x626C20000ULL | (s64)block << 6 << 31);
    s64* packet = (s64*)resident_packet_reserve((ResidentPacket*)buffer, 0xB);
    float alpha = self->unkb8;
    float scale_x = self->unka8;
    float scale_y = self->unkac;
    s32 x = (float)self->unk98 + scale_x * (320.0f + (self->unkfc + self->unkec));
    s32 y = (float)self->unk9c + scale_y * (0.5f * (224.0f + (self->unk100 + self->unkf0)));
    s32 bar_y = (float)y + 4.5f * scale_y;
    packet[0] = self->unk108;
    packet[1] = self->unk110;
    packet[2] = 0x24C;
    *(u32*)(packet + 3) = make_color(alpha, 0x801000);
    packet[4] = pack_fixed_position(x << 4, bar_y << 4, 0xFFF37F);
    *(u32*)(packet + 5) = (u32)(6.0f * alpha) << 24 | 0xF8F810;
    packet[6] = pack_fixed_position((s32)(16.0f * ((float)x + 150.0f * scale_x)), bar_y << 4, 0xFFF37F);
    *(u32*)(packet + 7) = make_color(alpha, 0x801000);
    s32 bottom = (s32)(16.0f * ((float)bar_y + 0.5f * (9.0f * scale_y)));
    packet[8] = pack_fixed_position(x << 4, bottom, 0xFFF37F);
    *(u32*)(packet + 9) = (u32)(6.0f * alpha) << 24 | 0xF8F810;
    packet[10] = pack_fixed_position((s32)(16.0f * ((float)x + 140.0f * scale_x)), bottom, 0xFFF37F);
    packet[11] = 0;
    packet += 12;

    {
        packet[0] = self->unk118;
        packet[1] = self->unk120;
        packet[2] = 0x256;
        u32* color = (u32*)(packet + 3);
        set_color(color, make_color(alpha, 0x808080));
        BattleImageRegion* image = get_image(12);
        s32 left = (float)x + 16.0f * scale_x;
        s32 top = (float)y + 1.5f * scale_y;
        float* uv = (float*)(packet + 4);
        set_uv(uv, image->uv_start);
        packet[5] = pack_fixed_position(left << 4, top << 4, 0xFFF37F);
        float* uv2 = (float*)(packet + 6);
        set_uv(uv2, image->uv_end);
        s64 low = (s64)(s32)(16.0f * ((float)top + 0.5f * (float)(u32)image->height * scale_y)) << 16;
        s64 right = (s64)(s32)(16.0f * ((float)left + (float)(u32)image->width * scale_x));
        packet[7] = right | low | (s64)0xFFF37F << 32;
        packet += 8;
    }

    if (self->unk128 != 2)
    {
        packet[0] = self->unk118;
        packet[1] = self->unk120;
        packet[2] = 0x256;
        u32* color = (u32*)(packet + 3);
        set_color(color, scale_alpha(D_1B6020[self->unk128], alpha));
        BattleImageRegion* image = get_image(D_1B6018[self->unk128]);
        s32 left = (float)x + 68.0f * scale_x;
        float* uv = (float*)(packet + 4);
        set_uv(uv, image->uv_start);
        packet[5] = pack_fixed_position(left << 4, y << 4, 0xFFF37F);
        float* uv2 = (float*)(packet + 6);
        set_uv(uv2, image->uv_end);
        s64 low = (s64)(s32)(16.0f * ((float)y + (float)(u32)image->height / 2.0f * scale_y)) << 16;
        s64 right = (s64)(s32)(16.0f * ((float)left + (float)(u32)image->width * scale_x));
        packet[7] = right | low | (s64)0xFFF37F << 32;
        packet += 8;
    }

    resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)(s32)packet);
    self->unkbc[self->unkbf] = 1;
}

#pragma pop

/** Update part of the battle, seen by the distance panel. */
struct BattleDistanceKernel
{
    u8 unk00[0x5C];
    BattleActor* target;
};

/** List of all characters, seen by the distance panel. */
struct BattleDistanceCharacters
{
    u8 unk00[0x78];
    BattleActor* actors[1];
};

/**
 * @brief Compare the gap between an actor and its target with 500. The state is 0 below that, 1 above it, and 2 when
 * one of them is missing or down.
 * @param self Distance panel.
 */
void update_distance_state(BattleClass15C630* self)
{
    s32 member = g_battle->status->controlled_member;
    BattleDistanceCharacters* list = (BattleDistanceCharacters*)self->characters;
    BattleActor* actor = list->actors[member];

    if (actor == 0)
    {
        self->distance_state = 2;
        return;
    }

    BattleActor* target = ((BattleDistanceKernel*)self->kernel)->target;

    if (battle_actor_is_down(actor) || target == 0 || battle_actor_is_down(target))
    {
        self->distance_state = 2;
        return;
    }

    if (!(get_gap_between_actors(actor, (Battle2ABD90Object2*)target) < 500.0f))
    {
        self->distance_state = 1;
        return;
    }

    self->distance_state = 0;
}

/** @brief Slide the distance panel in, update and draw it, and slide it out when it is closed. */
void BattleClass15C630::update()
{
    s32 ticks = (u32)g_battle->frame_ticks & 0xFF;

    if (!(g_battle->status->pause_flags & 0x29))
    {
        switch (step)
        {
        case 0:
        {
            s32 level = start_time + (u8)ticks;

            if (level > 15)
            {
                level = 0;
                opacity = 1.0f;
                step++;
            }

            start_time = level;
            break;
        }
        case 1:
            for (s32 i = 0; i < (u8)ticks; i++)
            {
                slide_speed -= 3.0f;

                if (slide_speed < 2.0f)
                {
                    slide_speed = 2.0f;
                }

                slide_x += slide_speed;
            }

            if (slide_x > 0.0f)
            {
                slide_x = 0.0f;
                slide_speed = 32.0f;
                step++;
            }

            break;
        case 2:
            if (is_closing != 0)
            {
                slide_x = 0.0f;
                slide_speed = 32.0f;
                step++;
            }

            break;
        case 3:
            for (s32 i = 0; i < (u8)ticks; i++)
            {
                slide_speed -= 3.0f;

                if (slide_speed < 2.0f)
                {
                    slide_speed = 2.0f;
                }

                slide_x -= slide_speed;
            }

            if (slide_x < -160.0f)
            {
                slide_x = -160.0f;
                step++;
            }

            break;
        default:
            unkbe = 0;
            func_004D7EB0(this);
            destroy();
            return;
        }

        const BattleStatus* status = g_battle->status;
        float goal_y;

        if (status->unk08_bits.is_skill_panel_open)
        {
            s32 member = read_battle()->status->controlled_member;
            BattleDistanceCharacters* list = (BattleDistanceCharacters*)characters;
            BattleActor* actor = list->actors[member];
            const LibCharacterEquipment* equipment = (const LibCharacterEquipment*)actor->get_equipment();
            float height = 0.0f;

            for (s32 i = 0; i < 7; i++)
            {
                if (checked_tactical_skill_state(equipment, i) != 0)
                {
                    height += 26.5f;
                }
            }

            goal_y = 20.5f + height;
        }
        else if (status->unk07_bits.is_menu_list_open)
        {
            goal_y = 102.0f;
        }
        else
        {
            goal_y = 0.0f;
        }

        slide_y = approach_over_time(this, 3.0f, slide_y, goal_y);
    }

    update_distance_state(this);

    if (opacity > 0.0f)
    {
        draw_distance_panel((Battle207100Owner*)this);
        unkbe = 1;
    }
    else
    {
        unkbe = 0;
    }
}

/**
 * @brief Create the packets and place the panel outside of the screen.
 */
BattleClass15C630::BattleClass15C630() : BattleScreenCallbackPass(1)
{
    BattleClass15C630* self = this;
    type_id = 0x4008;
    self->step = 0;
    self->unke1 = 0;
    self->start_time = 0;
    self->unke3 = 0;
    self->distance_state = 2;

    create_packets(self->packets, 0x2C);
    init_shaded_quad_tag((GsGifTag*)self->shaded_quad_tag);
    init_sprite_tag((GsGifTag*)self->sprite_tag);
    self->x = -320.0f;
    self->y = -200.0f;
    self->slide_x = -160.0f;
    self->slide_y = 0;
    self->slide_speed = 32.0f;
    self->unkf8 = 0;
    self->is_closing = 0;
    self->characters = (s32)g_battle->app->characters;
    self->kernel = (s32)g_battle->app->kernel;
}
