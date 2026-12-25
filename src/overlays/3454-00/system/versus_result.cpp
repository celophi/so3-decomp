#include "overlays/3454-00/system/versus_result.h"
#include "overlays/3454-00/interface/battle_interface_input.h"
#include "overlays/3454-00/system/packet_helpers.h"
#include "overlays/3454-00/interface/background_decompress.h"
#include "overlays/3454-00/system/battle_app.h"
#include "overlays/3454-00/system/screen_pass.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"

struct Battle1F6660Object2;
struct Battle1F7220Object;
struct Battle220840Object;

extern u8 D_1B6068[4];
extern u8 D_3DC1A0[];
extern u8 D_3DC1A4[];
extern s32 D_3DC1C0[];

struct Battle1F6660Object5
{
    u8 unk00[0xE1];
    u8 unke1;
    u8 unke2;
    u8 unke3[0x1];
    void* unke4;
    void* unke8;
    s32 unkec;
    u8 unkf0[0x31];
    s8 unk121;
};

struct Battle1F6660Object2Entry
{
    s32 offset;
    s32 unk04;
};

struct Battle1F6660Object2
{
    u8 unk00[0x6];
    u16 count;
    Battle1F6660Object2Entry entries[1];
};

struct Battle1F6660Object3
{
    u8 unk00[0x8];
    s32 unk08;
};

/**
 * @brief Unpack and upload the texture that the winner's name is drawn from, and mark it as ready a few frames
 *        later. A failed allocation is tried again, up to eight times.
 * @param object Versus result.
 */
void load_versus_result_texture(void* object)
{
    s32 allocation;
    Battle1F6660Object3* packed_image;
    Battle1F6660Object5* banner = (Battle1F6660Object5*)object;
    u8 step = banner->unke1;
    void* decompressor = (void*)(s32)g_battle->app->decompressor;

    switch (step)
    {
    case 0:
        if (banner->unke2 <= 7)
        {
            allocation = 0;
            const Battle1F6660Object2* common_file = (Battle1F6660Object2*)g_battle->status->common_file;
            s32 entry_count = common_file->count;

            if (common_file == 0)
            {
                packed_image = 0;
            }
            else if (0x42 >= entry_count)
            {
                packed_image = 0;
            }
            else
            {
                s32 entry_offset = common_file->entries[0x42].offset;

                if (entry_offset == 0)
                {
                    packed_image = 0;
                }
                else
                {
                    packed_image = (Battle1F6660Object3*)((u8*)common_file + entry_offset);
                }
            }

            s32 image_size = packed_image->unk08 + 0x80;

            if (D_1B6684 != 0)
            {
                allocation = func_001135B0(D_1B6684, image_size);
            }

            if (allocation == 0)
            {
                allocation = allocate_low_block((Battle1DF530Object*)g_battle->app, image_size, 0x80);
            }

            if (allocation != 0)
            {
                banner->unke8 = (void*)allocation;
                banner->unke4 = (void*)((allocation + 0x7F) & ~0x7F);
                banner->unkec = queue_decompression((Battle257BE0Object3*)decompressor, (s32)packed_image, (s32)banner->unke4, 0, 1);
                banner->unke1++;
                return;
            }

            banner->unke2++;
            return;
        }

        banner->unke1 = 0xFF;
        break;
    case 1:
        if (get_decompression_state((s32)decompressor, banner->unkec) == 0)
        {
            take_decompressed_data((s32)decompressor, banner->unkec);
            BattleStatus* status = g_battle->status;
            upload_battle_texture((s32)banner->unke4, (s32)banner->unke8, 0x2C, (u16)status->image_address, (u16)status->palette_address, 0x100, 0, 0, 0, 0x200,
                                  0);
            banner->unke8 = 0;
            banner->unke1++;
            return;
        }
    default:
        break;
    case 6:
    case 5:
    case 4:
    case 3:
    case 2:
        banner->unke1 = step + 1;
        break;
    case 7:
        banner->unk121 = 1;
        banner->unke1++;
        break;
    }
}

struct Battle1F6880Object
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x24];
    s8 unke0;
    u8 unke1[0x1F];
    s32 unk100;
    s32 unk104;
    s32 unk108;
    float unk10c;
    float unk110;
    s32 unk114;
    float unk118;
    s32 unk11c;
    u8 unk120[0x2];
    s8 unk122;
};

/**
 * @brief Switch the versus result from the end of the fight to the winner, which slides in from the left.
 * @param self Versus result.
 * @param result_kind Zero or one for a winning player, 2 for the other side, 3 for the message without a winner.
 * TODO: My guess is that 3 means a draw.
 */
void show_versus_winner(Battle1F6880Object* self, s32 result_kind)
{
    self->unke0 = 3;
    self->unk122 = 1;
    self->unkb8 = 0;
    self->unk100 = result_kind;
    self->unk108 = 0;

    if (result_kind == 3)
    {
        self->unk10c = -6.0f;
        self->unk110 = 1.75f;
        self->unk114 = 0x3FD33333;
    }
    else
    {
        self->unk10c = 64.0f;
        self->unk114 = *(s32*)& self->unk110 = 0x3FB33333;
    }

    self->unk118 = -500.0f;
    self->unk11c = D_3DC1C0[result_kind];

    if (result_kind == 3)
    {
        self->unk104 = 0;
    }
}

struct Battle1F6910Object
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x24];
    s8 unke0;
    u8 unke1[0x1F];
    s32 unk100;
    s32 unk104;
    s32 unk108;
    float unk10c;
    s32 unk110;
    s32 unk114;
    s32 unk118;
    s32 unk11c;
};

/**
 * @brief Start showing how a versus battle ended.
 * @param self Versus result.
 * @param result_kind Zero when one side is beaten, one when the time is over.
 */
void start_versus_result(Battle1F6910Object* self, s32 result_kind)
{
    self->unke0 = 0;
    self->unkb8 = 0;
    self->unk100 = result_kind;
    self->unk108 = 0;
    self->unk10c = -18.0f;
    self->unk110 = 0x3FD9999A;
    self->unk114 = 0x3FD9999A;
    self->unk118 = 0;

    if (result_kind == 0)
    {
        self->unk104 = 0x3D;
        self->unk11c = 0x80788068;
        return;
    }

    self->unk104 = 60;
    self->unk11c = 0x80102C80;
}

struct Battle1F6980ImageTable
{
    u8 unk00[0x4];
    BattleImageRegion* unk04;
};

struct Battle1F6980Texture
{
    u8 unk00[0x56];
    u16 unk56;
    u16 unk58;
    u8 unk5a[0x32];
    Battle1F6980ImageTable* unk8c;
    u8 unk90[0x4];
    Battle1F6980ImageTable* unk94;
};

/**
 * @brief Draw one image of the versus result: first plain, then again shifted by six pixels in a second color.
 * @param self Versus result.
 * @param packet_address Packet to add to.
 * @param offset_x Horizontal offset in pixels.
 */
void draw_versus_result_image(BattleVersusResult* self, s32 packet_address, float offset_x)
{
    u16 image_address = ((Battle1F6980Texture*)g_battle->status)->unk56;
    u16 palette_address = ((Battle1F6980Texture*)g_battle->status)->unk58;
    resident_packet_set_tex0_2((ResidentPacket*)packet_address, (((u64)palette_address << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    resident_packet_set_tex0_2((ResidentPacket*)packet_address, (u64)image_address | 0x626C20000ULL | (u64)palette_address << 37 | (u64)7 << 56);
    offset_x += self->slide_x;
    s64* cursor = (s64*)resident_packet_reserve((ResidentPacket*)packet_address, 0xC);
    float opacity = self->opacity;
    float scale_x = self->area_scale_x;
    float scale_y = self->area_scale_y;
    float x = (float)self->viewport_left + (320.0f + (self->offset_x + offset_x)) * scale_x;
    float y = (float)self->viewport_top + 0.5f * (224.0f + self->offset_y) * scale_y;
    cursor[0] = self->sprite_tag;
    cursor[1] = self->unkf8;
    cursor[2] = 0x256;
    u32* color = (u32*)(cursor + 3);
    set_color(color, make_color(opacity, 0x808080));

    {
        BattleImageRegion* image;

        if (self->shows_winner != 0)
        {
            image = &((Battle1F6980Texture*)g_battle->status)->unk94->unk04[self->image_index];
        }
        else
        {
            image = &((Battle1F6980Texture*)g_battle->status)->unk8c->unk04[self->image_index];
        }

        float width = self->scale_x * ((float)(u32)image->width * scale_x);
        float height = self->scale_y * (0.5f * (float)(u32)image->height * scale_y);
        float left = x - 0.5f * width;
        float top = y - 0.5f * height;
        float* uv = (float*)(cursor + 4);
        set_uv(uv, image->uv_start);
        cursor[5] = pack_position(left, top, 0xFFF442);
        float* uv2 = (float*)(cursor + 6);
        set_uv(uv2, image->uv_end);
        cursor[7] = pack_position(left + width, top + height, 0xFFF442);
        resident_packet_align_cursor((ResidentPacket*)packet_address, (u8*)(s32)(cursor + 8));
    }

    u16 image_address2 = ((Battle1F6980Texture*)g_battle->status)->unk56;
    u16 palette_address2 = ((Battle1F6980Texture*)g_battle->status)->unk58;
    resident_packet_set_tex0_2((ResidentPacket*)packet_address, (((u64)palette_address2 << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    resident_packet_set_tex0_2((ResidentPacket*)packet_address, (u64)image_address2 | 0x626C20000ULL | (u64)palette_address2 << 37);
    cursor = (s64*)resident_packet_reserve((ResidentPacket*)packet_address, 0xC);
    x -= 6.0f;
    y -= 6.0f;
    cursor[0] = self->sprite_tag;
    cursor[1] = self->unkf8;
    cursor[2] = 0x256;
    u32* color2 = (u32*)(cursor + 3);
    set_color(color2, scale_alpha(self->second_color, opacity));

    {
        BattleImageRegion* image;

        if (self->shows_winner != 0)
        {
            image = &((Battle1F6980Texture*)g_battle->status)->unk94->unk04[self->image_index];
        }
        else
        {
            image = &((Battle1F6980Texture*)g_battle->status)->unk8c->unk04[self->image_index];
        }

        float width = self->scale_x * ((float)(u32)image->width * scale_x);
        float height = self->scale_y * (0.5f * (float)(u32)image->height * scale_y);
        float left = x - 0.5f * width;
        float top = y - 0.5f * height;
        float* uv = (float*)(cursor + 4);
        set_uv(uv, image->uv_start);
        cursor[5] = pack_position(left, top, 0xFFF442);
        float* uv2 = (float*)(cursor + 6);
        set_uv(uv2, image->uv_end);
        cursor[7] = pack_position(left + width, top + height, 0xFFF442);
        resident_packet_align_cursor((ResidentPacket*)packet_address, (u8*)(s32)(cursor + 8));
    }
}

struct Battle1F7220Object4
{
    u8 unk00[0x90];
    Battle1F7220Object* unk90[11];
    s8 unkbc[3];
    u8 unkbf;
    u8 unkc0[0x40];
    s32 unk100;
    s32 unk104;
    u8 unk108[0x19];
    u8 unk121;
    u8 unk122;
};

struct Battle1F7220Object
{
    s32 unk00;
    u8 unk04[0x4];
    s32 unk08;
    s32 unk0c;
    u8 unk10[0x5];
    s8 unk15;
};

struct Battle1F7220Object2
{
    float unk00;
    u8 unk04[0x4];
};

struct Battle1F7220Object3
{
    float unk00;
    u8 unk04[0x4];
};

/**
 * @brief Fill the current packet of the versus result with its image, or with the winner and the word behind it.
 * @param self Versus result.
 */
void build_versus_result_packet(Battle1F7220Object4* self)
{
    self->unkbc[self->unkbf] = 0;
    Battle1F7220Object* packet = self->unk90[self->unkbf];
    packet->unk08 = packet->unk00 + 0x40;
    packet->unk0c = packet->unk08;
    packet->unk15 = 1;
    resident_packet_set_alpha_2((ResidentPacket*)packet, *(s64*)0x4ED330);

    if (self->unk122 == 0)
    {
        s32 result_kind = self->unk100;

        switch (result_kind)
        {
        case 0:
        case 1:
            draw_versus_result_image((BattleVersusResult*)self, (s32)packet, 0.0f);
            break;
        }
    }
    else if (self->unk121 != 0)
    {
        s32 result_kind2 = self->unk100;

        if (result_kind2 == 3)
        {
            draw_versus_result_image((BattleVersusResult*)self, (s32)packet, 0.0f);
        }
        else
        {
            self->unk104 = D_1B6068[result_kind2];
            draw_versus_result_image((BattleVersusResult*)self, (s32)packet, ((Battle1F7220Object2*)D_3DC1A0)[self->unk100].unk00);
            self->unk104 = 1;
            draw_versus_result_image((BattleVersusResult*)self, (s32)packet, ((Battle1F7220Object3*)D_3DC1A4)[self->unk100].unk00);
        }
    }

    self->unkbc[self->unkbf] = 1;
}

/**
 * @brief Fade the versus result in, let the announcer read it, slide the winner in and out again, and delete the
 *        object at the end.
 */
void BattleVersusResult::update()
{
    BattleStatus* status = g_battle->status;
    u8 phase = status->phase;
    float frame_ticks = g_battle->frame_ticks;

    if (phase >= 9)
    {
        is_closing = 1;
        goto block_34;
    }

    if (!(status->pause_flags & 9))
    {
        u8 step = this->step;

        switch (step)
        {
        case 0:
            this->opacity = 0.0f;

            if (result_kind == 0)
            {
                play_announcer_voice((Battle220840Object*)g_battle, 4);
            }
            else
            {
                play_announcer_voice((Battle220840Object*)g_battle, 2);
            }

            this->step++;
        case 1:
            float opacity = this->opacity + 0.2f * frame_ticks;
            this->opacity = opacity;

            if (!(opacity < 1.0f))
            {
                this->opacity = 1.0f;
                this->step++;
            }

            break;
        case 2:
            break;
        case 3:
            if (is_texture_ready == 0)
            {
                if (texture_step == 0xFF)
                {
                    goto block_16;
                }
            }
            else
            {
            block_16:

                if (result_kind == 3)
                {
                    play_announcer_voice((Battle220840Object*)g_battle, 3);
                }

                this->step++;
            }

            break;
        case 4:
            float opacity2 = this->opacity + 0.1f * frame_ticks;
            this->opacity = opacity2;

            if (!(opacity2 < 1.0f))
            {
                this->opacity = 1.0f;
            }

            float slide_offset = approach_over_time(this, 6.0f, slide_x, 0.0f);
            slide_x = slide_offset;

            if (!(slide_offset < 0.0f) && !(this->opacity < 1.0f))
            {
                this->step++;
            }

            break;
        case 5:
            if (phase >= 8)
            {
                this->step = step + 1;
            }

            break;
        case 6:
            float opacity3 = this->opacity - 0.06f * frame_ticks;
            this->opacity = opacity3;

            if (opacity3 <= 0.0f)
            {
                this->opacity = 0.0f;
            }

            float slide_offset2 = approach_over_time(this, 7.0f, slide_x, 500.0f);
            slide_x = slide_offset2;

            if (!(slide_offset2 < 500.0f) && this->opacity <= 0.0f)
            {
                this->step++;
            }

            break;
        default:
            this->opacity = 0.0f;
            is_closing = 1;
            break;
        }

    block_34:

        if (is_closing != 0)
        {
            operator delete(texture_allocation);
            texture_allocation = 0;
            unkbe = 0;
            lib_object_detach_owner(this);
            destroy();
            return;
        }

        if (this->step >= 3)
        {
            load_versus_result_texture(this);
        }
    }

    if (!(this->opacity <= 0.0f))
    {
        build_versus_result_packet((Battle1F7220Object4*)this);
        unkbe = 1;
        return;
    }

    unkbe = 0;
}

/**
 * @brief Create the packets of the versus result and set up their GIF tag.
 * @param self Versus result.
 * @return One, or zero when a packet cannot be created.
 */
s32 set_up_versus_result(BattleVersusResult* self)
{
    if (!create_packets(self->packets, 0x6C))
    {
        return 0;
    }

    self->unkbe = 1;
    init_sprite_tag((GsGifTag*)&self->sprite_tag);
    return 1;
}

struct Battle1F77A0Object
{
    s32 unk00;
    u8 unk04[0x61];
    s8 unk65;
    u8 unk66[0x6];
    s16 unk6c;
    u8 unk6e[0x4A];
    s32 unkb8;
    u8 unkbc[0x14];
    s32 unkd0;
    u8 unkd4[0xC];
    s8 unke0;
    s8 unke1;
    s8 unke2;
    u8 unke3[0x1D];
    s32 unk100;
    u8 unk104[0x1C];
    s8 unk120;
    s8 unk121;
    s8 unk122;
};

/** @brief Start in the first step with nothing shown and no texture loaded. */
BattleVersusResult::BattleVersusResult() : BattleScreenCallbackPass(1)
{
    Battle1F77A0Object* self = (Battle1F77A0Object*)this;
    type_id = 0x4018;
    self->unke0 = 0;
    self->unke1 = 0;
    self->unke2 = 0;
    self->unkb8 = 0;
    self->unk100 = 0;
    self->unk120 = 0;
    self->unk121 = 0;
    self->unk122 = 0;
}
