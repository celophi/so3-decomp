#include "overlays/3454-00/interface/damage_draw.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/enemies/lesser_eye.h"
#include "overlays/3454-00/system/packet_helpers.h"
#include "overlays/3454-00/system/screen_pass.h"

struct Battle250900Object;
struct Battle250DE0Object8;

extern float D_3DC5B0[];
extern float D_3DC5BC[];
extern float D_3DC5D0[];
extern u32 D_3DC5E0[];

struct Battle250050Object3
{
    u8 unk00[0x520];
    float unk520;
    u8 unk524[0x174];
    float unk698;
};

struct Battle250050Object2
{
    u8 unk00[0x40];
    u8 unk40[48];
    s32 unk70;
};

struct Battle250050Object4
{
    float unk00;
    u8 unk04[0x4];
    float unk08;
    u8 unk0c[0x4];
};

struct Battle250050Object
{
    u8 unk00[0x4];
    Battle250050Object4 unk04[1];
};

/**
 * @brief Cover an actor's body with one to three spheres, depending on how tall it is compared with its radius.
 * @param shape Collision shape that holds the spheres.
 * @param body Actor the size is read from.
 * @param kind 0 for the body, anything else for a single sphere at the actor's feet.
 * @param unused1 Not used.
 * @param unused2 Not used.
 * @param unused3 Starting value of the sphere count, which is always replaced.
 */
void set_body_spheres(void* shape, void* body, s32 kind, s32 unused1, s32 unused2, s32 unused3)
{
    Battle250050Object2* self = (Battle250050Object2*)shape;
    Battle250050Object3* actor = (Battle250050Object3*)body;
    s32 count = unused3;
    float radius = actor->unk520;
    float height = actor->unk698;

    if (kind == 0)
    {
        for (s32 i = 0; i < 3; i++)
        {
            if (!(2.0f * radius * (i + 1) / height <= 0.98f) || i >= 2)
            {
                count = i + 1;
                break;
            }
        }
    }
    else
    {
        count = 1;
    }

    Battle250050Object* spheres = (Battle250050Object*)self->unk40;

    float zero = 0.0f;

    for (s32 j = 0; j < count; j++)
    {
        spheres->unk04[j].unk08 = radius + zero;

        switch (j)
        {
        case 0:
            if (kind == 0)
            {
                spheres->unk04[j].unk00 = -radius;
            }
            else
            {
                spheres->unk04[j].unk00 = zero;
            }

            break;
        case 1:
            spheres->unk04[j].unk00 = -height + radius;
            break;
        default:
            spheres->unk04[j].unk00 = -(0.5f * height);
            break;
        }
    }

    self->unk70 = count;
}

struct Battle250170Object
{
    u8 unk00[0x40];
    FieldVec4A unk40;
    FieldVec4A unk50;
    FieldVec4A unk60;
};

/**
 * @brief Clear the three spheres of an actor's collision shape.
 * @param self Collision shape.
 * @return The shape.
 */
void* clear_body_spheres(Battle250170Object* self)
{
    clear_vector((LibVector4*)&self->unk40);
    clear_vector((LibVector4*)&self->unk50);
    clear_vector((LibVector4*)&self->unk60);
    return self;
}

struct Battle250190Object
{
    u8 unk00[0xA8];
    float unka8;
    float unkac;
    u8 unkb0[0xC];
    s8 unkbc[3];
    u8 unkbf;
    u8 unkc0[0x2020];
    s64 unk20e0;
    s64 unk20e8;
};

struct Battle250190Line
{
    u8 unk00[0x4];
    s32 unk04[8];
    s32 unk24;
    s32 unk28;
    s32 unk2c;
    u8 unk30[0x8];
    float unk38;
};

struct Battle250190Point
{
    float unk00;
    float unk04;
};

struct Battle250190Sprite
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
 * @brief Draw one damage number: its digits and, for MP, the sign under them.
 * @param self Damage numbers.
 * @param buffer Packet to add to.
 * @param line Number to draw.
 * @param position Place on the screen.
 */
void draw_damage_number(Battle250190Object* self, void* buffer, Battle250190Line* line, Battle250190Point* position)
{
    self->unkbc[self->unkbf] = 0;
    Battle250190Sprite* packet = (Battle250190Sprite*)func_0011F860(buffer, (s32)27);
    float alpha;
    float scale_x;
    float scale_y;
    s32 x;
    s32 y;
    scale_x = self->unka8;
    scale_y = self->unkac;
    alpha = line->unk38;
    s32* id = line->unk04;
    s64* tags = &self->unk20e0;
    x = position->unk00 - (float)line->unk24 * scale_x;
    y = position->unk04 - 18.0f * scale_y;

    u32 color = D_3DC5E0[line->unk2c];

    for (s32 i = 0; i < line->unk28; i++)
    {
        BattleImageRegion* image = get_image(*id + 2);
        packet->unk00 = tags[0];
        packet->unk08 = tags[1];
        packet->unk10 = 0x256;
        set_color((u32*)((s64*)packet + 3), scale_alpha(color, alpha));
        float* uv = (float*)((s64*)packet + 4);
        set_uv(uv, image->uv_start);
        packet->unk28 = pack_position(x, y, 0xFFF221);
        float* uv2 = (float*)((s64*)packet + 6);
        set_uv(uv2, image->uv_end);
        packet->unk38 = pack_position((float)x + (float)(u32)image->width * scale_x, (float)y + 0.5f * (float)(u32)image->height * scale_y, 0xFFF221);
        x += (image->width - 1) * scale_x;
        packet++;
        id++;
    }

    if (line->unk2c == 1 || line->unk2c == 3)
    {
        BattleImageRegion* image = get_image(18);
        float width = 0.9f * (float)(u32)image->width;
        float height = 0.9f * (float)(u32)image->height;
        x = position->unk00 - 0.5f * width * scale_x;
        y += 0.95f * (height * scale_y);
        packet->unk00 = tags[0];
        packet->unk08 = tags[1];
        packet->unk10 = 0x256;
        set_color((u32*)((s64*)packet + 3), (u32)(128.0f * alpha) << 24 | 0x706080);
        float* uv = (float*)((s64*)packet + 4);
        set_uv(uv, image->uv_start);
        packet->unk28 = pack_position(x, y, 0xFFF221);
        float* uv2 = (float*)((s64*)packet + 6);
        set_uv(uv2, image->uv_end);
        packet->unk38 = pack_position((float)x + width * scale_x, (float)y + 0.5f * height * scale_y, 0xFFF221);
        packet++;
    }

    func_0011F830(buffer, packet);
    self->unkbc[self->unkbf] = 1;
}

struct Battle250900Object4
{
    u8 unk0;
    u8 unk1[0x2B];
    s32 unk2c;
    u8 unk30[0x8];
    float unk38;
    float unk3c;
    float unk40;
    float unk44;
    u8 unk48[0x8];
    FieldVec4A unk50;
    float unk60;
    float unk64;
    u8 unk68[0x8];
    float unk70;
    float unk74;
    u8 unk78[0x8];
};

class Battle250900Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x8C];
    Battle250900Object* unk90[11];
    u8 unkbc[0x2];
    s8 unkbe;
    u8 unkbf;
    u8 unkc0[0x20];
    Battle250900Object4 unke0[64];
    u8 unk20e0[0x10];
    s32 unk20f0;
};

struct Battle250900Object
{
    s32 unk00;
    u8 unk04[0x4];
    s32 unk08;
    s32 unk0c;
    u8 unk10[0x5];
    s8 unk15;
};

/** @brief Let the numbers fall, bounce, rest and fade out, and draw those on the screen. */
void BattleDamageNumbers::update()
{
    Battle250900Object3* self = (Battle250900Object3*)this;
    FieldVec4A position;
    FieldVec4A screen;
    float ticks = g_battle->frame_ticks;
    s32 step_count = ticks;
    bool paused = false;

    if (g_battle->status->pause_flags & 0x29)
    {
        paused = true;
    }

    if (g_battle->status->phase >= 9)
    {
        self->unkbe = 0;
        lib_object_detach_owner(self);
        self->func_slot10();
        return;
    }

    Battle250900Object* packet = self->unk90[self->unkbf];
    packet->unk08 = packet->unk00 + 0x40;
    packet->unk0c = packet->unk08;
    packet->unk15 = 1;
    resident_packet_set_alpha_2((ResidentPacket*)packet, *(s64*)0x4ED330);
    BattleStatus* status = g_battle->status;
    u16 image_address = (u16)status->image_address;
    u16 palette_address = (u16)status->palette_address;
    resident_packet_set_tex0_2((ResidentPacket*)packet, (((u64)palette_address << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    resident_packet_set_tex0_2((ResidentPacket*)packet, (u64)image_address | 0x626C20000ULL | (u64)palette_address << 37);
    vu0_load_matrix((void*)((s32)g_battle->app + 0x120));
    s32 index = 0;

    while (index < 0x40)
    {
        Battle250900Object4* entry = &self->unke0[index];
        s32 entry_step = entry->unk0;
        Battle250900Object4* number = entry;

        if (entry_step != 0)
        {
            if (!paused)
            {
                switch (entry_step)
                {
                case 1:
                case 2:
                case 3:
                    s32 step = 0;

                    while (step < step_count)
                    {
                        step++;
                        number->unk74 += 0.55f;
                        number->unk64 += number->unk74;
                    }

                    if (!(number->unk64 < 0.0f))
                    {
                        number->unk64 = 0.0f;
                        number->unk74 = D_3DC5BC[entry->unk0];
                        entry->unk0++;
                    }

                    break;
                case 4:
                    float time_left = number->unk3c - ticks;
                    number->unk3c = time_left;

                    if (time_left <= 0.0f)
                    {
                        entry->unk0++;
                    }

                    break;
                case 5:
                    float opacity = number->unk38 - 0.06666f * ticks;
                    number->unk38 = opacity;

                    if (opacity <= 0.0f)
                    {
                        number->unk38 = 0.0f;
                        entry->unk0 = 0;
                        self->unk20f0--;
                    }

                    break;
                }

                if (entry->unk0 > 0)
                {
                    s32 kind = number->unk2c;
                    float drift = D_3DC5D0[kind];

                    if (drift != 0.0f)
                    {
                        if ((!(drift <= 0.0f) && !(number->unk70 < 0.0f)) || (D_3DC5D0[kind] < 0.0f && number->unk70 <= 0.0f))
                        {
                            number->unk70 = 0.0f;
                        }
                        else
                        {
                            number->unk70 += D_3DC5D0[kind];
                        }

                        number->unk60 += number->unk70;
                    }
                }
            }

            position = number->unk50;
            position.y -= 40.0f;
            vu0_start_microprogram_vf5(&position);
            vu0_wait_microprogram();
            vu0_read_vf6(&screen);
            screen.x += number->unk60 + number->unk44;
            screen.y += number->unk64 + number->unk40;
            float x = screen.x - 2048.0f;
            float y = screen.y - 2048.0f;

            if (x <= 288.0f && !(x < -288.0f) && y <= 232.0f && !(y < -232.0f) && !(screen.z < 0.0f) && !(number->unk38 <= 0.0f))
            {
                draw_damage_number((Battle250190Object*)self, packet, (Battle250190Line*)number, (Battle250190Point*)&screen);
            }
        }

        index++;
    }
}

struct Battle250DE0Object3
{
    u8 unk00[0x4];
    s32 unk04[8];
    s32 unk24;
    s32 unk28;
};

struct Battle250DE0Object9
{
    u8 unk00[0x8];
    u16 unk08;
    u8 unk0a[0x6];
};

struct Battle250DE0Object8
{
    Battle250DE0Object9 unk00[1];
};

s32 func_0013CA60(const void* object0);

/**
 * @brief Limit a value to the range from 0 to high.
 * @param value Value to limit.
 * @param high Highest value.
 * @return Limited value.
 */
static inline s32 store_value(s32 value, s32 high)
{
    value += 0x1EF;

    if (value > high + 0x1EF)
    {
        value = high + 0x1EF;
    }

    value -= 0x1EF;

    if (value < 0)
    {
        value = 0;
    }

    return value;
}

/**
 * @brief Return the width of a digit in the number font.
 * @param digit Digit, 0 to 9.
 * @return Width in pixels.
 */
static inline u16 get_width(s32 digit)
{
    s32 code = digit + 2;
    return ((Battle250DE0Object8*)g_battle->status->image_table->unk04)->unk00[code].unk08 - 1;
}

/**
 * @brief Split an amount into the digits to draw and work out how wide they are.
 * @param self Damage numbers.
 * @param number Number that receives the digits.
 * @param amount Amount to show, limited to 0 to 99999999.
 */
void set_number_digits(void* self, Battle250DE0Object3* number, s32 amount)
{
    char digits[16];
    func_0010D710(digits, store_value(amount, 99999999), 0, 0x20);
    s32 total = func_0013CA60(digits);
    number->unk28 = total;
    u16 width = 0;
    s32* glyph = number->unk04;

    for (s32 i = 0; i < total; i++)
    {
        s32 digit = digits[i] - '0';
        width += get_width(digit);
        *glyph++ = digit;
    }

    number->unk24 = width >> 1;
}

struct Battle2510E0Object9
{
    u8 unk00;
    u8 unk01[0x27];
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    BattleLesserEyeActor* unk34;
    float unk38;
    float unk3c;
    float unk40;
    float unk44;
    u8 unk48[0x8];
    FieldVec4A unk50;
    FieldVec4A unk60;
    FieldVec4A unk70;
};

struct Battle2510E0Object6
{
    u8 unk00[0xE0];
    Battle2510E0Object9 unke0[64];
    u8 unk20e0[0x10];
    s32 unk20f0;
};

/**
 * @brief Find the first unused entry.
 * @param self Owner of the entries.
 * @return Entry number, or -1 if all are used.
 */
static inline s32 find_free_entry(Battle2510E0Object6* self)
{
    Battle2510E0Object9* entry = self->unke0;

    for (s32 i = 0; i < 0x40; i++, entry++)
    {
        if (entry->unk00 == 0)
        {
            return i;
        }
    }

    return -1;
}

/**
 * @brief Show a number jumping out of an actor. It is stacked on numbers of the same kind that are still falling.
 * @param self Damage numbers.
 * @param kind 0 for HP lost, 1 for MP lost, 2 for HP gained or 3 for MP gained.
 * @return 1, or 0 if all entries are used or the battle is already ending.
 */
s32 add_damage_number(Battle2510E0Object6* self, BattleLesserEyeActor* object, s32 value, s32 kind)
{
    FieldVec4A position;

    if (g_battle->status->phase >= 8)
    {
        return 0;
    }

    s32 slot = find_free_entry(self);

    if (slot == -1)
    {
        return 0;
    }

    Battle2510E0Object9* entry = &self->unke0[slot];
    self->unke0[slot].unk38 = 1.0f;
    self->unke0[slot].unk3c = 28.0f;
    self->unke0[slot].unk2c = kind;
    self->unke0[slot].unk28 = value;
    clear_vector((LibVector4*)&self->unke0[slot].unk70);
    self->unke0[slot].unk70.x = D_3DC5B0[kind];
    self->unke0[slot].unk60.x = 0.0f;
    self->unke0[slot].unk60.y = -22.0f;
    self->unke0[slot].unk60.z = 0.0f;
    self->unke0[slot].unk60.w = 1.0f;
    s32 order = -1;
    FieldVec4A* source = 0;
    float shift;

    Battle2510E0Object9* other = self->unke0;

    for (s32 i = 0; i < 0x40; i++, other++)
    {
        if (i != slot && other->unk00 > 0 && other->unk00 <= 2 && other->unk34 == object && kind == other->unk2c && order < other->unk30)
        {
            shift = other->unk44;
            order = other->unk30;
            source = &other->unk50;
        }
    }

    if (source != 0)
    {
        entry->unk50 = *source;
        order++;
        entry->unk44 = shift;
    }
    else
    {
        entry->unk50 = object->position;

        if (g_battle->status->phase >= 7)
        {
            float height = object->height;
            entry->unk50.y -= 0.4f * height;
        }

        order = 0;
        vu0_load_matrix((void*)((s32)g_battle->app + 0x120));
        vu0_start_microprogram_vf5(&entry->unk50);
        vu0_wait_microprogram();
        vu0_read_vf6(&position);
        float x = position.x - 2048.0f;
        float distance = ee_abs(x);

        if (position.z < 0.0f)
        {
            entry->unk44 = 0.0f;
        }
        else if (distance <= 16.0f)
        {
            entry->unk44 = 0.0f;
        }
        else if (!(x < 0.0f))
        {
            entry->unk44 = 32.0f;
        }
        else
        {
            entry->unk44 = -32.0f;
        }
    }

    entry->unk40 = -25.5f * (order % 5);
    entry->unk30 = order;
    entry->unk34 = object;
    entry->unk00 = 1;
    set_number_digits(self, (Battle250DE0Object3*)entry, value);
    self->unk20f0++;
    return 1;
}

struct Battle2513B0Object2
{
    s32 unk00;
    u8 unk04[0x68];
    s16 unk6c;
    u8 unk6e[0x50];
    s8 unkbe;
    u8 unkbf[0x11];
    s32 unkd0;
    u8 unkd4[0xC];
    u8 unke0[8192];
    u8 unk20e0[16];
    s32 unk20f0;
};

struct Battle2513B0Object
{
    s8 unk00;
    u8 unk01[0x7F];
};

/** @brief Create the packets and mark all 64 numbers as unused. */
BattleDamageNumbers::BattleDamageNumbers()
{
    create_screen_packets(this, 0x1800);
    BattleDamageNumber* entry = numbers;

    for (s32 i = 0; i < 0x40; i++)
    {
        entry->step = 0;
        entry++;
    }

    active_count = 0;
    init_sprite_tag(&sprite_tag);
    unkbe = 1;
    type_id = 0x4006;
}
