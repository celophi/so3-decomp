#include "overlays/3454-00/interface/damage_draw.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_sprites.h"
#include "overlays/3454-00/enemies/lesser_eye.h"
#include "overlays/3454-00/system/packet_helpers.h"
#include "overlays/3454-00/system/screen_pass.h"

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

/**
 * @brief Draw one damage number: its digits and, for MP, the sign under them.
 * @param buffer Packet to add to.
 * @param number Number to draw.
 * @param position Place on the screen.
 */
void BattleDamageNumbers::draw_number(ResidentPacket* buffer, const BattleDamageNumber* number, const FieldVec4A* position)
{
    is_buffer_ready[fill_index] = 0;
    BattleSpritePacket* packet = (BattleSpritePacket*)resident_packet_reserve(buffer, 27);
    float alpha;
    float scale_x;
    float scale_y;
    s32 x;
    s32 y;
    scale_x = area_scale_x;
    scale_y = area_scale_y;
    alpha = number->opacity;
    const s32* digit = number->digits;
    s64* tags = (s64*)&sprite_tag;
    x = position->x - (float)number->half_width * scale_x;
    y = position->y - 18.0f * scale_y;

    u32 color = D_3DC5E0[number->kind];

    for (s32 i = 0; i < number->digit_count; i++)
    {
        BattleImageRegion* image = get_image(*digit + 2);
        packet->tag.tag = tags[0];
        packet->tag.registers = tags[1];
        packet->primitive = 0x256;
        set_color(&packet->color, scale_alpha(color, alpha));
        float* uv = packet->uv_start;
        set_uv(uv, image->uv_start);
        packet->start = pack_position(x, y, 0xFFF221);
        float* uv2 = packet->uv_end;
        set_uv(uv2, image->uv_end);
        packet->end = pack_position((float)x + (float)(u32)image->width * scale_x, (float)y + 0.5f * (float)(u32)image->height * scale_y, 0xFFF221);
        x += (image->width - 1) * scale_x;
        packet++;
        digit++;
    }

    if (number->kind == 1 || number->kind == 3)
    {
        BattleImageRegion* image = get_image(18);
        float width = 0.9f * (float)(u32)image->width;
        float height = 0.9f * (float)(u32)image->height;
        x = position->x - 0.5f * width * scale_x;
        y += 0.95f * (height * scale_y);
        packet->tag.tag = tags[0];
        packet->tag.registers = tags[1];
        packet->primitive = 0x256;
        u32* tint = &packet->color;
        set_color(tint, (u32)(128.0f * alpha) << 24 | 0x706080);
        float* uv = packet->uv_start;
        set_uv(uv, image->uv_start);
        packet->start = pack_position(x, y, 0xFFF221);
        float* uv2 = packet->uv_end;
        set_uv(uv2, image->uv_end);
        packet->end = pack_position((float)x + width * scale_x, (float)y + 0.5f * height * scale_y, 0xFFF221);
        packet++;
    }

    resident_packet_align_cursor(buffer, (u8*)packet);
    is_buffer_ready[fill_index] = 1;
}

/** @brief Let the numbers fall, bounce, rest and fade out, and draw those on the screen. */
void BattleDamageNumbers::update()
{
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
        is_packet_ready = 0;
        lib_object_detach_owner(this);
        destroy();
        return;
    }

    LibPacketBuffer* packet = packets[fill_index];
    resident_packet_rewind(packet);
    packet->is_blended = 1;
    resident_packet_set_alpha_2(packet, g_normal_blend_alpha[0]);
    BattleStatus* status = g_battle->status;
    u16 image_address = (u16)status->image_address;
    u16 palette_address = (u16)status->palette_address;
    resident_packet_set_tex0_2(packet, (((u64)palette_address << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    resident_packet_set_tex0_2(packet, (u64)image_address | 0x626C20000ULL | (u64)palette_address << 37);
    vu0_load_matrix((void*)((s32)g_battle->app + 0x120));
    s32 index = 0;

    while (index < (s32)(sizeof(numbers) / sizeof(numbers[0])))
    {
        BattleDamageNumber* number = &numbers[index];
        s32 entry_step = number->step;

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
                        number->velocity.y += 0.55f;
                        number->offset.y += number->velocity.y;
                    }

                    if (!(number->offset.y < 0.0f))
                    {
                        number->offset.y = 0.0f;
                        number->velocity.y = D_3DC5BC[number->step];
                        number->step++;
                    }

                    break;
                case 4:
                    float time_left = number->rest_time - ticks;
                    number->rest_time = time_left;

                    if (time_left <= 0.0f)
                    {
                        number->step++;
                    }

                    break;
                case 5:
                    float opacity = number->opacity - 0.06666f * ticks;
                    number->opacity = opacity;

                    if (opacity <= 0.0f)
                    {
                        number->opacity = 0.0f;
                        number->step = 0;
                        active_count--;
                    }

                    break;
                }

                if (number->step > 0)
                {
                    s32 kind = number->kind;
                    float drift = D_3DC5D0[kind];

                    if (drift != 0.0f)
                    {
                        if ((!(drift <= 0.0f) && !(number->velocity.x < 0.0f)) || (D_3DC5D0[kind] < 0.0f && number->velocity.x <= 0.0f))
                        {
                            number->velocity.x = 0.0f;
                        }
                        else
                        {
                            number->velocity.x += D_3DC5D0[kind];
                        }

                        number->offset.x += number->velocity.x;
                    }
                }
            }

            position = number->position;
            position.y -= 40.0f;
            vu0_start_microprogram_vf5(&position);
            vu0_wait_microprogram();
            vu0_read_vf6(&screen);
            screen.x += number->offset.x + number->side_offset_x;
            screen.y += number->offset.y + number->stack_offset_y;
            float x = screen.x - 2048.0f;
            float y = screen.y - 2048.0f;

            if (x <= 288.0f && !(x < -288.0f) && y <= 232.0f && !(y < -232.0f) && !(screen.z < 0.0f) && !(number->opacity <= 0.0f))
            {
                draw_number(packet, number, &screen);
            }
        }

        index++;
    }
}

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
    return get_image(digit + 2)->width - 1;
}

/**
 * @brief Split an amount into the digits to draw and work out how wide they are.
 * @param number Number that receives the digits.
 * @param amount Amount to show, limited to 0 to 99999999.
 */
void BattleDamageNumbers::set_number_digits(BattleDamageNumber* number, s32 amount)
{
    char digits[16];
    resident_format_decimal(digits, store_value(amount, 99999999), 0, 0x20);
    s32 total = strlen(digits);
    number->digit_count = total;
    u16 width = 0;
    s32* glyph = number->digits;

    for (s32 i = 0; i < total; i++)
    {
        s32 digit = digits[i] - '0';
        width += get_width(digit);
        *glyph++ = digit;
    }

    number->half_width = width >> 1;
}

/**
 * @brief Find the first unused entry.
 * @param self Damage numbers.
 * @return Entry number, or -1 if all are used.
 */
static inline s32 find_free_entry(BattleDamageNumbers* self)
{
    BattleDamageNumber* entry = self->numbers;

    for (s32 i = 0; i < (s32)(sizeof(self->numbers) / sizeof(self->numbers[0])); i++, entry++)
    {
        if (entry->step == 0)
        {
            return i;
        }
    }

    return -1;
}

/**
 * @brief Show a number jumping out of an actor. It is stacked on numbers of the same kind that are still falling.
 * @param kind 0 for HP lost, 1 for MP lost, 2 for HP gained or 3 for MP gained.
 * @return 1, or 0 if all entries are used or the battle is already ending.
 */
s32 BattleDamageNumbers::add_number(BattleActor* actor, s32 value, s32 kind)
{
    FieldVec4A projected;

    if (g_battle->status->phase >= 8)
    {
        return 0;
    }

    s32 slot = find_free_entry(this);

    if (slot == -1)
    {
        return 0;
    }

    BattleDamageNumber* entry = &numbers[slot];
    numbers[slot].opacity = 1.0f;
    numbers[slot].rest_time = 28.0f;
    numbers[slot].kind = kind;
    numbers[slot].digit_count = value;
    clear_vector((LibVector4*)&numbers[slot].velocity);
    numbers[slot].velocity.x = D_3DC5B0[kind];
    numbers[slot].offset.x = 0.0f;
    numbers[slot].offset.y = -22.0f;
    numbers[slot].offset.z = 0.0f;
    numbers[slot].offset.w = 1.0f;
    s32 order = -1;
    FieldVec4A* source = 0;
    float shift;

    BattleDamageNumber* other = numbers;

    for (s32 i = 0; i < (s32)(sizeof(numbers) / sizeof(numbers[0])); i++, other++)
    {
        if (i != slot && other->step > 0 && other->step <= 2 && other->actor == actor && kind == other->kind && order < other->stack_order)
        {
            shift = other->side_offset_x;
            order = other->stack_order;
            source = &other->position;
        }
    }

    if (source != 0)
    {
        entry->position = *source;
        order++;
        entry->side_offset_x = shift;
    }
    else
    {
        entry->position = actor->position;

        if (g_battle->status->phase >= 7)
        {
            float height = actor->height;
            entry->position.y -= 0.4f * height;
        }

        order = 0;
        vu0_load_matrix((void*)((s32)g_battle->app + 0x120));
        vu0_start_microprogram_vf5(&entry->position);
        vu0_wait_microprogram();
        vu0_read_vf6(&projected);
        float x = projected.x - 2048.0f;
        float distance = ee_abs(x);

        if (projected.z < 0.0f)
        {
            entry->side_offset_x = 0.0f;
        }
        else if (distance <= 16.0f)
        {
            entry->side_offset_x = 0.0f;
        }
        else if (!(x < 0.0f))
        {
            entry->side_offset_x = 32.0f;
        }
        else
        {
            entry->side_offset_x = -32.0f;
        }
    }

    entry->stack_offset_y = -25.5f * (order % 5);
    entry->stack_order = order;
    entry->actor = actor;
    entry->step = 1;
    set_number_digits(entry, value);
    active_count++;
    return 1;
}

/** @brief Create the packets and mark all 64 numbers as unused. */
BattleDamageNumbers::BattleDamageNumbers()
{
    create_screen_packets(0x1800);
    BattleDamageNumber* entry = numbers;

    for (s32 i = 0; i < (s32)(sizeof(numbers) / sizeof(numbers[0])); i++)
    {
        entry->step = 0;
        entry++;
    }

    active_count = 0;
    init_sprite_tag(&sprite_tag);
    is_packet_ready = 1;
    type_id = 0x4006;
}
