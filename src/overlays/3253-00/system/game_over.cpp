#include "overlays/3253-00/system/game_over.h"
#include "overlays/3253-00/interface/background_decompress.h"
#include "overlays/3253-00/interface/screen_mask.h"
#include "overlays/3253-00/system/battle_app.h"
#include "overlays/3253-00/system/packet_helpers.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"

struct Battle2087D0Object2;
struct Battle2089F0Object6;
class Battle208EB0Object;
struct Battle209260Object10;
struct Battle209260Object8;

extern float D_3D7C80[];
extern const char D_3DFA38[];
extern const char D_3DFA40[];

s32 func_0010D570(s32 value0);

struct Battle2087D0Object5
{
    u8 unk00[0x114];
    void* unk114;
    void* unk118;
    u32 unk11c;
    s32 unk120;
    s32 unk124;
    u8 unk128[0x5];
    s8 unk12d;
};

struct Battle2087D0Object2Entry
{
    s32 offset;
    s32 unk04;
};

struct Battle2087D0Object2
{
    u8 tag[4];
    u16 version;
    u16 count;
    Battle2087D0Object2Entry entries[1];
};

struct Battle2087D0Object3
{
    u8 unk00[0x8];
    s32 unk08;
};

/**
 * @brief Check the header of the common file and count its files.
 * @param pack Common file.
 * @return Number of files.
 */
static inline s32 count_screen_files(const Battle2087D0Object2* pack)
{
    const u16* version = &pack->version;

    if (memcmp(pack, D_3DFA38, 4) != 0)
    {
        func_115C20(43, D_3DFA40, 0x186BA, 0, 0, 0, 0);
        func_001158F0(g_display);
    }

    if (*version != 0)
    {
        func_115C20(49, D_3DFA40, 0x186BB, 0, 0, 0, 0);
        func_001158F0(g_display);
    }

    return pack->count;
}

/**
 * @brief Find a file of the common file.
 * @param pack Common file.
 * @param count Number of files.
 * @param index File index.
 * @return File, or null when it is missing.
 */
static inline const void* find_screen_file(const Battle2087D0Object2* pack, s32 count, s32 index)
{
    if (pack == 0)
    {
        return 0;
    }

    if (index >= count)
    {
        return 0;
    }

    s32 offset = pack->entries[index].offset;

    if (offset == 0)
    {
        return 0;
    }

    return (const u8*)pack + offset;
}

/**
 * @brief Load the texture of the screen step by step: allocate, decompress, upload, and wait a few updates.
 * @param object Game over screen.
 */
void load_game_over_texture(void* object)
{
    Battle2087D0Object5* self = (Battle2087D0Object5*)object;
    s32 allocation;
    const Battle2087D0Object2* common_file;
    const Battle2087D0Object3* file;
    void* decompressor = g_battle->app->decompressor;

    switch (self->unk11c)
    {
    case 0:
        if (self->unk120 < 8)
        {
            allocation = 0;
            common_file = (const Battle2087D0Object2*)g_battle->status->common_file;
            file = (const Battle2087D0Object3*)find_screen_file(common_file, count_screen_files(common_file), 59);
            s32 size = file->unk08 + 0x80;

            if (g_field_allocation_heap != 0)
            {
                allocation = (s32)((ResidentHeap*)g_field_allocation_heap)->allocate_top(size, 0);
            }

            if (allocation == 0)
            {
                allocation = allocate_low_block((Battle1DF530Object*)g_battle->app, size, 0x80);
            }

            if (allocation != 0)
            {
                self->unk118 = (void*)allocation;
                self->unk114 = (void*)((allocation + 0x7F) & ~0x7F);
                self->unk124 = queue_decompression((Battle257BE0Object3*)decompressor, (s32)file, (s32)self->unk114, 0, 1);
                self->unk11c++;
            }
            else
            {
                self->unk120++;
            }
        }
        else
        {
            self->unk11c = 0xFF;
        }

        break;
    case 1:
        if (get_decompression_state((s32)decompressor, self->unk124) == 0)
        {
            take_decompressed_data((s32)decompressor, self->unk124);
            BattleStatus* status = g_battle->status;
            upload_battle_texture((s32)self->unk114, (s32)self->unk118, 0x2C, (u16)status->banner_image_address, (u16)status->banner_palette_address);
            self->unk118 = 0;
            self->unk11c++;
        }

        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        self->unk11c++;
        break;
    case 7:
        self->unk12d = 1;
        self->unk11c++;
        break;
    }
}

struct Battle2089F0Object6
{
    u8 unk00[0x5C];
    u16 unk5e;
    u16 unk60;
    u8 unk62[0x28];
    BattleData_68_90* unk90;
};

struct Battle2089F0Packet
{
    s64 unk00;
    s64 unk08;
    s64 unk10;
    u32 unk18;
    float unk1c;
    float unk20[2];
    s64 unk28;
    float unk30[2];
    s64 unk38;
};

/**
 * @brief Write a texture corner in ST coordinates, with S scaled.
 * @param out Receives S and T.
 * @param uv Column and row in sixteenths of a texel, the row in the upper half.
 * @param scale Scale for S.
 */
static inline void set_scaled_uv(float* out, const u32& uv, float scale)
{
    out[0] = scale * (0.00024414f * (float)(uv & 0xFFFF));
    out[1] = 0.00024414f * (float)((uv >> 16) & 0xFFFF);
}

/**
 * @brief Write a colour with an alpha value and a texture Q of one.
 * @param out Vertex colour.
 * @param color Colour.
 * @param alpha Alpha from zero to one.
 */
static inline void set_color_with_alpha(u32* out, u32 color, float alpha)
{
    out[0] = (color & 0xFFFFFF) | (u32)(128.0f * alpha) << 24;
    ((float*)out)[1] = 1.0f;
}

/**
 * @brief Return a region of the battle's second image table.
 * @param index Region index.
 * @return Region.
 */
static inline BattleImageRegion* get_second_image(s32 index)
{
    return &(g_battle->status->face_image_table->unk04)[index];
}

/**
 * @brief Fill the current packet with the four images of the screen.
 * @param self Game over screen.
 */
void draw_game_over_screen(BattleGameOver* self)
{
    LibPacketBuffer* buffer = self->packets[self->fill_index];
    buffer->unk08 = buffer->unk00 + 0x40;
    buffer->unk0c = buffer->unk08;
    buffer->unk15 = 1;
    resident_packet_set_alpha_2(buffer, g_normal_blend_alpha[0]);
    u16 page = ((Battle2089F0Object6*)g_battle->status)->unk5e;
    u16 block = ((Battle2089F0Object6*)g_battle->status)->unk60;
    load_battle_palette(buffer, block);
    resident_packet_set_tex0_2(buffer, (u64)page | 0x626C18000ULL | (s64)block << 6 << 31);
    Battle2089F0Packet* packet = (Battle2089F0Packet*)resident_packet_reserve(buffer, 12);
    float scaleX = self->area_scale_x;
    float scaleY = self->area_scale_y;
    s32 x = self->viewport_left + (320.0f + self->x) * scaleX;
    s32 y = self->viewport_top + 0.5f * (224.0f + self->y) * scaleY;

    for (s32 i = 0; i < 4; i++)
    {
        BattleImageRegion* image = get_second_image(i);
        s32 left = x - (s32)(0.5f * (float)image->width * scaleX);
        s32 top = y + scaleY * (0.5f * D_3D7C80[i]);
        packet->unk00 = self->sprite_tag;
        packet->unk08 = self->unkf0;
        float alpha = self->opacity;

        if (i == 0)
        {
            alpha *= self->image_opacity;
        }
        else
        {
            alpha *= self->text_opacity;
        }

        packet->unk10 = 0x256;
        set_color_with_alpha((u32*)((s64*)packet + 3), 0x808080, alpha);
        float* uv = packet->unk20;
        set_scaled_uv(uv, image->uv_start, 0.75f);
        packet->unk28 = (s64)(left << 4) | (s64)(top << 4) << 16 | (s64)0xFFFC17 << 32;
        float* uv2 = packet->unk30;
        set_scaled_uv(uv2, image->uv_end, 0.75f);
        packet->unk38 = pack_position(left + (float)image->width * scaleX, top + 0.5f * (float)image->height * scaleY, 0xFFFC17);
        packet++;
    }

    resident_packet_align_cursor(buffer, (u8*)(s32)packet);
}

/**
 * @brief Mark that the end of the battle goes on after this screen.
 * @param object Game over screen.
 * TODO: My guess is that the mark is a leftover, because nothing here reads it.
 */
void func_00210130(void* object)
{
    ConstantByteSetterOwnertext_001FD660* self = (ConstantByteSetterOwnertext_001FD660*)object;
    self->unk12e = 0x1;
}

class Battle208EB0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0xB4];
    float unkb8;
    s8 unkbc[2];
    s8 unkbe;
    u8 unkbf;
    u8 unkc0[0x20];
    u8 unke0;
    u8 unke1[0x2];
    u8 unke3;
    u8 unke4[0x1C];
    float unk100;
    float unk104;
    float unk108;
    float unk10c;
    Battle208EB0Object* unk110;
    u8 unk114[0x4];
    void* unk118;
    u8 unk11c[0xC];
    s32 unk128;
    s8 unk12c;
    u8 unk12d;
};

class Battle208EB0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

/**
 * @brief Fade the images of the screen in one after the other, play its voice line, and delete it when the battle
 * closes.
 */
void BattleGameOver::update()
{
    Battle208EB0Object2* self = (Battle208EB0Object2*)this;
    float frame_ticks = g_battle->frame_ticks;
    u8 steps = (u32)frame_ticks;
    load_game_over_texture(self);
    BattleStatus* status = g_battle->status;

    if (status->phase >= 9)
    {
        self->unkbe = 0;
        Battle208EB0Object* fade = self->unk110;

        if (fade != 0)
        {
            lib_object_detach_owner(fade);
            self->unk110->func_slot10();
            self->unk110 = 0;
        }

        operator delete(self->unk118);
        self->unk118 = 0;
        lib_object_detach_owner(self);
        self->func_slot10();
        return;
    }

    if (!(status->pause_flags & 9))
    {
        u8 start_time = self->unke3;

        if (start_time < 0xF)
        {
            self->unke3 += steps;
        }
        else if (start_time >= 0xF && self->unk128 == -1 && self->unk12d != 0)
        {
            self->unk12c = 1;
        }

        if (self->unke0 > 0 && !(self->unk100 <= 0.25f) && g_battle->status->phase <= 7)
        {

            if (self->unk10c < 1.0f)
            {
                self->unk10c += 0.0008f;

                if (!(self->unk10c <= 1.0f))
                {
                    self->unk10c = 1.0f;
                }

                g_battle->app->camera->display_scale = self->unk10c;
            }
        }

        s32 voice = self->unk128;

        if (voice != -1 && !(self->unk100 <= 0.25f))
        {
            resident_sound_play_voice_resource(g_sound, voice, 0, 0x7F, 0x40, 0);
            self->unk128 = -1;
        }

        u8 step = self->unke0;

        switch (step)
        {
        case 0:
            float delay = self->unk108 + frame_ticks;
            self->unk108 = delay;

            if (!(delay < 75.0f))
            {
                self->unk108 = 0.0f;
                self->unke0++;
            }

            break;
        case 1:
            if (!(self->unk100 <= 0.95f))
            {
                self->unke0 = step + 1;
            }

            break;
        case 2:
            float text_opacity = self->unk104 + 0.0064f * frame_ticks;
            self->unk104 = text_opacity;

            if (!(text_opacity < 1.0f))
            {
                self->unk104 = 1.0f;
                self->unke0++;
            }

            break;
        }

        if (self->unke0 > 0)
        {
            float image_opacity = self->unk100;

            if (image_opacity < 1.0f)
            {
                float raised_opacity = image_opacity + 0.007f * frame_ticks;
                self->unk100 = raised_opacity;

                if (!(raised_opacity < 1.0f))
                {
                    self->unk100 = 1.0f;
                }
            }
        }
    }

    if (!(self->unkb8 <= 0.0f) && self->unk12d != 0)
    {
        self->unkbc[self->unkbf] = 0;
        draw_game_over_screen((BattleGameOver*)self);
        self->unkbc[self->unkbf] = 1;
        self->unkbe = 1;
        return;
    }

    self->unkbe = 0;
}

struct Battle209260Object6
{
    u8 unk00[0x90];
    LibPacketBuffer* unk90[2];
    u8 unk98[0x26];
    s8 unkbe;
    u8 unkbf[0x29];
    u8 unke8[16];
    s32 unkf8;
    float unkfc;
    s32 unk100;
    s32 unk104;
    s32 unk108;
    s32 unk10c;
    BattleScreenFade* unk110;
    s32 unk114;
    s32 unk118;
    s32 unk11c;
    s32 unk120;
    u8 unk124[0x4];
    s32 unk128;
    s8 unk12c;
    s8 unk12d;
    s8 unk12e;
};

struct Battle209260Object7
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s8 unk0c;
    u8 unk0d[0x3];
    float unk10;
    float unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    u8 unk24[0xC];
};

struct Battle209260Object10
{
    u8 unk00[0x50];
    s32 unk50;
};

struct Battle209260Object8Bits24
{
    u8 bit0 : 1;
    u8 bit1 : 7;
};

struct Battle209260Object8
{
    u8 unk00[0x23];
    union
    {
        u8 unk24;
        Battle209260Object8Bits24 unk24_bits;
    };
};

/**
 * @brief Create the packets and the dark fade behind the screen, and choose the voice line to play.
 * @param self Game over screen.
 * @return One, or zero when a packet could not be allocated.
 */
s32 set_up_game_over_screen(Battle209260Object6* self)
{
    Battle209260Object7 fade_settings;

    if (!create_packets(self->unk90, 0x2C))
    {
        return 0;
    }

    self->unkbe = 1;
    self->unk12e = 0;
    init_sprite_tag((GsGifTag*)self->unke8);
    self->unkf8 = 0;
    self->unkfc = -105.0f;
    self->unk100 = 0;
    self->unk104 = 0;
    self->unk108 = 0;
    BattleScreenFade* fade = new (90, D_3E07E0) BattleScreenFade;

    if (fade != 0)
    {
        fade_settings.unk00 = 2;
        fade_settings.unk04 = 0;
        fade_settings.unk08 = 0x801E1E16;
        fade_settings.unk18 = 0;
        fade_settings.unk10 = 65.0f;
        fade_settings.unk1c = 0;
        fade_settings.unk14 = 720.0f;
        fade_settings.unk20 = 0;
        fade_settings.unk0c = 0;

        if (set_up_screen_fade((Battle24FE90Object*)fade, &fade_settings, 0xFFFC30, 2) != 0)
        {
            ((LibRenderer*)g_renderer)->insert_node_after(g_renderer, fade, -1);
        }
        else
        {
            delete fade;

            fade = 0;
        }
    }

    self->unk110 = fade;
    self->unk114 = 0;
    self->unk118 = 0;
    self->unk12c = 0;
    self->unk12d = 0;
    self->unk11c = 0;
    self->unk120 = 0;
    ((Battle209260Object10*)g_battle->app->camera)->unk50 = 0x3E23D70A;
    self->unk10c = 0x3E23D70A;
    s32 victory_motion = g_battle->unk2f;

    if (((Battle209260Object8*)g_battle->settings)->unk24_bits.bit0 != 0 && victory_motion != 0)
    {
        s32 voice = -1;

        if (victory_motion == 0x5E)
        {
            voice = func_0010D570(6) + 0x121F;
        }
        else if (victory_motion == 0x5F)
        {
            voice = func_0010D570(5) + 0x122D;
        }
        else if (victory_motion == 0x59)
        {
            voice = 0x1163;
        }
        else if (victory_motion == 0x52)
        {
            voice = 0x113C;
        }

        self->unk128 = voice;
    }

    return 1;
}

/** @brief Start visible and without a voice line. */
BattleGameOver::BattleGameOver() : BattleScreenCallbackPass(1)
{
    BattleGameOver* self = this;
    type_id = 0x400C;
    self->step = 0;
    self->unke1 = 0;
    self->unke2 = 0;
    self->start_time = 0;
    self->opacity = 1.0f;
    self->voice = -1;
}
