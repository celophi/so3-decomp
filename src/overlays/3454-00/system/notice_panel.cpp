#include "overlays/3454-00/system/notice_panel.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/system/packet_helpers.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/system/screen_pass.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleActor;

class BattleEnemyActor;

struct Battle1F9740Object;
struct Battle1F9740Object6;
struct Battle1F9DE0Object5;
class Battle1F9DE0Object6;
class Battle1FA150Object10;
struct Battle1FA150Object2;
struct Battle1FA150Object3;
struct Battle1FA150Object6;
struct Battle1FA150Object8;
struct Battle1FA150Object9;
struct Battle1FA9F0Object3;

extern s16 D_3DC190[];

s32 func_004C69B0(void* object0);

struct Battle1F8F80Buffer
{
    s32 unk00;
    u8 unk04[0x4];
    s32 unk08;
    s32 unk0c;
    u8 unk10[0x5];
    s8 unk15;
};

struct Battle1F8F80Owner
{
    u8 unk00[0x90];
    Battle1F8F80Buffer* unk90[2];
    s32 unk98;
    s32 unk9c;
    u8 unka0[0x8];
    float unka8;
    float unkac;
    u8 unkb0[0x8];
    float unkb8;
    s8 unkbc[3];
    u8 unkbf;
    u8 unkc0[0x30];
    u8 kind;
    u8 unkf1[0x17F];
    s64 unk270;
    s64 unk278;
    s64 unk280;
    s64 unk288;
    float unk290;
    float unk294;
    u8 unk298[0x8];
    float unk2a0;
    float unk2a4;
};

struct Battle1F8F80Vertex
{
    u32 color;
    u8 unk04[0x4];
    s64 position;
};

struct Battle1F8F80Panel
{
    s64 unk00;
    s64 unk08;
    s64 unk10;
    Battle1F8F80Vertex vertices[4];
    s64 unk58;
};

struct Battle1F8F80Sprite
{
    s64 unk00;
    s64 unk08;
    s64 unk10;
    u32 color[2];
    float uv_start[2];
    s64 start;
    float uv_end[2];
    s64 end;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Draw the background of the notice and the images of its header. Colors and images depend on the kind of the
 * notice.
 * @param self Notice panel.
 */
void draw_notice_panel(Battle1F8F80Owner* self)
{
    self->unkbc[self->unkbf] = 0;
    Battle1F8F80Buffer* buffer = self->unk90[self->unkbf];
    buffer->unk08 = buffer->unk00 + 0x40;
    buffer->unk0c = buffer->unk08;
    buffer->unk15 = 1;
    resident_packet_set_alpha_2((ResidentPacket*)buffer, *(s64*)0x4ED330);
    u16 page = g_battle->status->image_address;
    u16 block = g_battle->status->palette_address;
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (((u64)block << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (u64)page | 0x626C20000ULL | (u64)block << 37);
    s64* packet = (s64*)resident_packet_reserve((ResidentPacket*)buffer, 9);
    Battle1F8F80Panel* panel = (Battle1F8F80Panel*)packet;
    float alpha = self->unkb8;
    float scale_x = self->unka8;
    float scale_y = self->unkac;
    float left = self->unk98;
    float top = self->unk9c;
    float width = 35.0f + self->unk290;
    float height = 1.1f * self->unk294;

    if (width <= 150.0f)
    {
        width = 150.0f;
    }

    float x = left + (320.0f + (-320.0f + self->unk2a0)) * scale_x;
    float y = top + scale_y * (0.5f * (224.0f + (-172.0f + self->unk2a4) + 0.4f * self->unk294));
    u32 left_color;
    u32 right_color;

    if (self->kind == 0)
    {
        left_color = 0x7078A840;
        right_color = 0x8501802;
    }
    else if (self->kind == 1)
    {
        left_color = 0x7044B890;
        right_color = 0x8605010;
    }
    else
    {
        left_color = 0x7078B040;
        right_color = 0x8581802;
    }

    panel->unk00 = self->unk270;
    panel->unk08 = self->unk278;
    panel->unk10 = 0x24C;
    panel->vertices[0].color = scale_alpha(left_color, alpha);
    panel->vertices[0].position = pack_position(x, y, 0xFFF3E3);
    panel->vertices[1].color = scale_alpha(right_color, alpha);
    panel->vertices[1].position = (s64)(s32)(16.0f * y) << 16 | (s64)(s32)(16.0f * (x + (20.0f + width) * scale_x)) | (s64)0xFFF3E3 << 32;
    panel->vertices[2].color = scale_alpha(left_color, alpha);
    panel->vertices[2].position = pack_position(x, y + 0.5f * (scale_y * height), 0xFFF3E3);
    panel->vertices[3].color = scale_alpha(right_color, alpha);
    panel->vertices[3].position = pack_position(x + width * scale_x, y + 0.5f * (scale_y * height), 0xFFF3E3);
    panel->unk58 = 0;
    packet += 12;
    x += 18.0f * scale_x;
    y += 0.5f * height * scale_y;
    s32 first;
    s32 count;

    if (self->kind == 0)
    {
        count = 1;
        first = 0;
    }
    else if (self->kind == 1)
    {
        count = 2;
        first = 1;
    }
    else
    {
        count = 2;
        first = 3;
    }

    for (s32 i = first; i < count + first; i++)
    {
        BattleImageRegion* image = get_image(D_3DC190[i]);
        float image_width = (float)(u32)image->width * scale_x;
        float image_height = 1.08f * (0.5f * (float)(u32)image->height * scale_y);

        if (i == first)
        {
            y -= 1.08f * (0.5f * image_height);
        }

        Battle1F8F80Sprite* sprite = (Battle1F8F80Sprite*)packet;
        sprite->unk00 = self->unk280;
        sprite->unk08 = self->unk288;
        sprite->unk10 = 0x256;
        set_color(sprite->color, make_color(alpha, 0x508070));
        float* uv = sprite->uv_start;
        set_uv(uv, image->uv_start);
        sprite->start = pack_position(x, y, 0xFFF3E3);
        float* uv2 = sprite->uv_end;
        set_uv(uv2, image->uv_end);
        sprite->end = (s64)((s32)(x + image_width) << 4) | (s64)((s32)(y + image_height) << 4) << 16 | (s64)0xFFF3E3 << 32;
        x += image_width - 1.0f;
        packet += 8;
    }

    resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)(s32)packet);
    self->unkbc[self->unkbf] = 1;
}
#pragma pop

struct Battle1F9740Object5
{
    u8 unk00[0xE4];
    u8 unke4[16];
    s16 unkf4[13];
    s16 unk10e;
    u8 unk110[0x158];
    Battle1F9740Object* unk268;
    Battle1F9740Object6* unk26c;
    u8 unk270[0x20];
    float unk290;
    float unk294;
    u8 unk298[0x8];
    float unk2a0;
};

struct Battle1F9740Object6
{
    u8 unk00[0x18];
    float unk18;
    float unk1c;
    u8 unk20[0x8];
    s32 unk28;
    u8 unk2c[0x10];
    s8 unk3c;
    s8 unk3d;
    u8 unk3e[0x42];
    float unk80;
    u8 unk84[0x4];
    float unk88;
    u8 unk8c[0x8];
    s32 unk94;
    s32 unk98;
};

struct Battle1F9740Object
{
    u8 unk00[0x6B8];
    float unk6b8;
    u8 unk6bc[0x4C8];
    LibCharacterRecord* unkb84;
};

struct Battle1F9740Object4
{
    u8 unk00[0x8];
    float unk08;
    float unk0c;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Set the text, colors and size for the current line of a notice, and measure it.
 * @param self Notice panel.
 */
void set_notice_line(Battle1F9740Object5* self)
{
    float text_scale;
    float spacing;
    s32 tint;
    s32 draw_color;
    Battle1F9740Object6* text;
    s32 text_resource;
    s32 message;
    LibCharacterRecord* record;
    u8 line_kind;
    text = self->unk26c;

    if (text != 0)
    {
        text->unk3d = 1;
        tint = 0x808080;
        Battle1F9740Object* actor = self->unk268;
        draw_color = 0x20202;

        if (actor != 0)
        {
            record = actor->unkb84;
        }
        else
        {
            record = 0;
        }

        s32 line = self->unk10e;
        spacing = 1.8f;
        line_kind = self->unke4[line];

        switch (line_kind)
        {
        case 0:
            message = record->character_id;
            text_resource = g_battle->status->character_names;

            if (battle_get_side((BattleActor*)actor, 0) == 0)
            {
                message += 0x2BB;
            }

            break;
        case 1:
            text_resource = g_battle->status->battle_messages;

            if (is_status_immune((const BattleObjectB84*)actor) || !(self->unk268->unk6b8 < 672183.9f))
            {
                message = 9;
            }
            else
            {
                g_field_runtime->message_arguments[0] = character_hp(record);
                s32 max_hp = character_max_hp(record);
                message = 7;
                g_field_runtime->message_arguments[1] = max_hp;
            }

            break;
        case 2:
            text_resource = g_battle->status->battle_messages;

            if (is_status_immune((const BattleObjectB84*)actor) || !(self->unk268->unk6b8 < 673965.8f))
            {
                message = 10;
            }
            else
            {
                g_field_runtime->message_arguments[0] = character_mp(record);
                s32 max_mp = character_max_mp(record);
                message = 8;
                g_field_runtime->message_arguments[1] = max_mp;
            }

            break;
        case 3:
            text_resource = g_battle->status->battle_messages;
            message = self->unkf4[line];
            break;
        case 4:
            text_resource = g_battle->status->item_names;
            message = self->unkf4[line] + 0x543;
            tint = 0x207680;
            draw_color = 0x61420;
            break;
        case 5:
            text_resource = g_battle->status->battle_messages;
            message = self->unkf4[line];
            tint = 0x807A6B;
            draw_color = 0x261306;
            break;
        case 6:
            text_resource = g_battle->status->item_names;
            message = self->unkf4[line];
            tint = 0x807A6B;
            draw_color = 0x261306;
            spacing = 0.8f;
            break;
        }

        func_004C6DF0(text, text_resource, message, 0);
        text->unk94 = tint;
        text->unk3c = 1;
        text->unk98 = draw_color;
        text_scale = 1.0f;
        text->unk3c = 1;
        s32 glyph_count = func_004C6A40(text);

        if (line_kind == 0 || (u32)(line_kind - 4) <= 1 || line_kind == 6)
        {
            if (glyph_count >= 40)
            {
                text_scale = 0.82f;
            }
            else if (glyph_count >= 0x20)
            {
                text_scale = 0.86f;
            }
            else if (glyph_count >= 0x16)
            {
                text_scale = 0.9f;
            }
            else if (glyph_count >= 0xC)
            {
                text_scale = 0.95f;
            }
        }
        else if (line_kind == 3)
        {
            text_scale = 0.92f;
        }

        if (line_kind == 6 || line_kind == 4)
        {
            if (glyph_count >= 0x24)
            {
                spacing = 0.5f;
            }
            else if (glyph_count >= 0x1C)
            {
                spacing = 0.7f;
            }

            text_scale *= 0.95f;
        }

        text->unk80 = 0.9166667f * text_scale;
        text->unk3c = 1;
        Battle1F9740Object4* bounds = (Battle1F9740Object4*)func_004C69B0(text);
        self->unk290 = bounds->unk08;
        self->unk294 = bounds->unk0c;

        if (line_kind == 6)
        {
            self->unk290 *= 0.88f;
        }

        text->unk18 = -320.0f + self->unk2a0;
        text->unk1c = -172.0f;
        text->unk3c = 1;
        text->unk28 = 0;
        text->unk3c = 1;
        text->unk88 = spacing;
        text->unk3c = 1;
    }
}
#pragma pop

struct Battle1F9DE0Object5
{
    u8 unk00[0xE4];
    u8 unke4[12];
    u8 unkf0;
    u8 unkf1[0x1];
    s16 unkf2;
    s16 unkf4[12];
    s16 unk10c;
    s16 unk10e;
    u8 unk110[0x4];
    s32 unk114;
    Battle1F9DE0Object6* unk118[48];
    u8 unk1d8[48];
    s16 unk208[48];
    Battle1F9DE0Object6* unk268;
};

class Battle1F9DE0Object6
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7C();

    virtual void func_slot80();

    virtual void func_slot84();

    virtual void func_slot88();

    virtual void func_slot8C();

    virtual s32 func_slot90(s32 value0);

    virtual s32 func_slot94(s32 value0);

    u8 unk04[0x570];
    u8 unk574[4];
};

/**
 * @brief Take the next notice from the ring and list the lines it shows: a battle trophy, or name, HP, MP, elements
 * and items of an actor.
 * @param self Notice panel.
 * @return One when a notice was started, zero when there is none or the battle blocks it.
 */
s32 start_next_notice(Battle1F9DE0Object5* self)
{
    // TODO: the volatile read is only there to make unk68 load again; I haven't found the original reason.
    if (g_battle->status->battle_id == 0xF6 && ((volatile BattleState*)g_battle)->status->phase >= 5)
    {
        return 0;
    }

    s32 index = self->unk114;
    self->unk268 = self->unk118[index];
    self->unkf0 = self->unk1d8[index];
    self->unkf2 = self->unk208[index];

    if (self->unk268 == 0 && self->unkf2 <= -1)
    {
        return 0;
    }

    s32 count = 0;

    if (self->unkf0 == 2)
    {
        self->unke4[count] = 6;
        self->unkf4[count] = self->unkf2 + 0x3F5;
        count++;
    }
    else
    {
        for (s32 kind = 0; kind < 7; kind++)
        {
            switch (kind)
            {
            case 0:
            case 1:
            case 2:
                self->unke4[count] = kind;
                count++;
                break;
            case 3:
                for (s32 i = 0; i < 4; i++)
                {
                    s32 message = 0;

                    switch (self->unk268->unk574[i])
                    {
                    case 5:
                    case 4:
                        message = 0xB;
                        message += i;
                        break;
                    case 1:
                    case 2:
                    case 3:
                        message = 0xF;
                        message += i;
                        break;
                    }

                    if (message != 0)
                    {
                        self->unke4[count] = kind;
                        self->unkf4[count] = message;
                        count++;
                    }
                }

                break;
            case 4:
                if (self->unkf0 == 1 && battle_get_side((BattleActor*)self->unk268, 0) == 1)
                {
                    Battle1F9DE0Object6* enemy = self->unk268;

                    for (s32 j = 0; j < 2; j++)
                    {
                        if (enemy->func_slot90(j) != 0 && enemy->func_slot94(j) != 0)
                        {
                            self->unke4[count] = kind;
                            self->unkf4[count] = enemy->func_slot90(j);
                            count++;
                        }
                    }
                }

                break;
            case 5:
                break;
            }
        }
    }

    self->unk10c = count;
    self->unk10e = 0;
    return 1;
}

struct Battle1FA0A0Object
{
    u8 unk00[0xF00];
    u8 unkf00;
};

/**
 * @brief Decode the chance that an enemy drops one of its items.
 * @param index Index of the item.
 * @return Drop chance.
 */
s32 BattleEnemyActor::get_drop_chance(s32 index)
{
    Battle1FA0A0Object* entry = (Battle1FA0A0Object*)(index + (s32)this);
    return entry->unkf00 ^ (drop_chance_key & 0x3D);
}

/**
 * @brief Decode the id of an item that an enemy can drop.
 * @param index Index of the item.
 * @return Item id, zero for none.
 */
s32 BattleEnemyActor::get_drop_item(s32 index)
{
    BattleEnemyActor* self = this;
    return self->encoded_drop_items[index] ^ (self->drop_item_key ^ 0x4CC45916);
}

struct Battle1FA0F0Object2
{
    u8 unk00[0x110];
    s32 unk110;
    s32 unk114;
    s32 unk118[0x30];
    s8 unk1d8[0x30];
    s16 unk208[0x30];
};

/**
 * @brief Queue a line for the notice panel, when there is room.
 * @param self Notice panel.
 * @param object Object the line is about.
 * @param kind Kind of line.
 * @param number Number shown in the line.
 */
void queue_notice(Battle1FA0F0Object2* self, s32 object, s8 kind, s16 number)
{
    s32 index = self->unk110;

    if (((index + 1) & 0x2F) != self->unk114)
    {
        self->unk118[index] = object;
        self->unk1d8[index] = kind;
        self->unk208[index] = number;
        index++;

        if (index >= 0x30)
        {
            index = 0;
        }

        self->unk110 = index;
    }
}

struct Battle1FA150Object
{
    u8 unk00[0x18];
    Battle1FA150Object8* unk18;
    u8 unk1c[0x3C];
    float unk58;
    u8 unk5c[0xC];
    Battle1FA150Object2* unk68;
};

struct Battle1FA150Object2Bits7
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle1FA150Object2Bits8
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle1FA150Object2
{
    u8 unk00;
    u8 unk01;
    u8 unk02;
    u8 unk03[0x4];
    union
    {
    u8 unk07;
    Battle1FA150Object2Bits7 unk07_bits;
    };
    union
    {
    u8 unk08;
    Battle1FA150Object2Bits8 unk08_bits;
    };
};

class Battle1FA150Object7
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0xB4];
    float unkb8;
    u8 unkbc[0x2];
    s8 unkbe;
    u8 unkbf[0x21];
    u8 unke0;
    u8 unke1[0x3];
    u8 unke4[12];
    u8 unkf0;
    u8 unkf1[0x1B];
    s16 unk10c;
    s16 unk10e;
    u8 unk110[0x4];
    s32 unk114;
    s32 unk118[84];
    Battle1FA150Object3* unk268;
    Battle1FA150Object6* unk26c;
    u8 unk270[0x20];
    float unk290;
    u8 unk294[0x4];
    float unk298;
    float unk29c;
    float unk2a0;
    float unk2a4;
    float unk2a8;
};

struct Battle1FA150Object6
{
    u8 unk00[0x18];
    float unk18;
    float unk1c;
    u8 unk20[0x8];
    float unk28;
    u8 unk2c[0x10];
    s8 unk3c;
    s8 unk3d;
};

struct Battle1FA150Object3
{
    u8 unk00[0xB84];
    LibCharacterRecord* unkb84;
};

struct Battle1FA150Object8
{
    u8 unk00[0x70];
    Battle1FA150Object9* unk70;
};

struct Battle1FA150Object9
{
    u8 unk00[0x78];
    Battle1FA150Object10* unk78[1];
};

class Battle1FA150Object10
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7C();

    virtual void func_slot80();

    virtual void func_slot84();

    virtual void func_slot88();

    virtual void func_slot8C();

    virtual void func_slot90();

    virtual void func_slot94();

    virtual void func_slot98();

    virtual void func_slot9C();

    virtual s32 func_slotA0();
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Decode a tactical skill state after validating the state checksum and the index.
 * @param equipment Character equipment record.
 * @param index State index.
 * @return State, or zero for an invalid checksum or index.
 */
static inline s32 checked_tactical_skill_state(const LibCharacterEquipment* equipment, s32 index)
{
    u32 checksum = 0x8D3C43F9;

    for (s32 entry = 0; entry < 7; entry++)
    {
        checksum ^= equipment->encoded_tactical_skill_states[entry];
        checksum = checksum * 2 + 0x31;
    }

    if (equipment->tactical_skill_states_checksum != checksum)
    {
        return 0;
    }

    if (index < 0)
    {
        return 0;
    }

    if ((u32)index >= 7)
    {
        return 0;
    }

    return (s8)equipment->encoded_tactical_skill_states[(u32)index] ^ 0x77;
}

/**
 * @brief Show the notices one after the other: slide each line in, hold it, fade it out, and move below an open menu
 * list.
 */
void BattleNoticePanel::update()
{
    Battle1FA150Object7* self = (Battle1FA150Object7*)this;
    float goal_y;
    float frame_ticks = ((Battle1FA150Object*)g_battle)->unk58;
    Battle1FA150Object2* status = ((Battle1FA150Object*)g_battle)->unk68;
    s32 phase = status->unk01;

    if (phase > 0)
    {
        if (phase >= 9)
        {
            self->unkbe = 0;
            func_004D65C0(self);
            self->func_slot10();
            return;
        }

        if (!(status->unk02 & 0x29))
        {
            switch (self->unke0)
            {
            case 0:
                if (start_next_notice((Battle1F9DE0Object5*)self) != 0)
                {
                    if (self->unkf0 == 2)
                    {
                        func_00112400(D_1B65F8, 20, 0, 0, 0x7F, 0x40, 0);
                    }
                    else
                    {
                        func_00112400(D_1B65F8, 8, 0, 0, 0x7F, 0x40, 0);
                    }

                    self->unke0++;
                }

                break;
            case 1:
                set_notice_line((Battle1F9740Object5*)self);
                self->unk298 = 0.0f;
                self->unk2a0 = -(40.0f + self->unk290);
                self->unkb8 = 1.0f;
                self->unke0++;
            case 2:
                float x = approach_over_time(self, 3.0f, self->unk2a0, self->unk298);
                self->unk2a0 = x;

                if (!(x < self->unk298))
                {
                    s32 line_kind = self->unke4[self->unk10e];

                    if (line_kind == 6 || line_kind == 5)
                    {
                        self->unk2a8 = 70.0f;
                    }
                    else
                    {
                        self->unk2a8 = 50.0f;
                    }

                    self->unke0++;
                }

                break;
            case 3:
                float time_left = self->unk2a8 - frame_ticks;
                self->unk2a8 = time_left;

                if (time_left <= 0.0f)
                {
                    self->unk2a8 = 0.0f;
                    self->unk298 = -(40.0f + self->unk290);
                    self->unk29c = 0.0f;
                    self->unke0++;
                }

                break;
            default:
                self->unk2a0 = approach_over_time(self, 6.0f, self->unk2a0, self->unk298);
                float opacity = self->unkb8 - 0.125f * frame_ticks;
                self->unkb8 = opacity;

                if (opacity <= 0.0f)
                {
                    self->unk2a0 = self->unk298;
                    self->unkb8 = 0.0f;
                    self->unk26c->unk3d = 0;
                    self->unk10e++;

                    if (self->unk10e >= self->unk10c)
                    {
                        s32 index = self->unk114;
                        self->unk118[index] = 0;
                        index++;

                        if (index >= 0x30)
                        {
                            index = 0;
                        }

                        self->unk114 = index;
                        self->unke0 = 0;
                    }
                    else
                    {
                        self->unke0 = 1;
                    }
                }

                break;
            }

            if (self->unke0 >= 2)
            {
                Battle1FA150Object3* actor = self->unk268;
                s32 shown_line_kind = self->unke4[self->unk10e];

                if (actor != 0 && !is_status_immune((const BattleObjectB84*)actor))
                {
                    LibCharacterRecord* record = self->unk268->unkb84;

                    if (shown_line_kind == 1)
                    {
                        g_field_runtime->message_arguments[0] = character_hp(record);
                        g_field_runtime->message_arguments[1] = character_max_hp(record);
                        self->unk26c->unk3c = 1;
                    }
                    else if (shown_line_kind == 2)
                    {
                        g_field_runtime->message_arguments[0] = character_mp(record);
                        g_field_runtime->message_arguments[1] = character_max_mp(record);
                        self->unk26c->unk3c = 1;
                    }
                }
            }

            if (self->unke0 > 0)
            {
                Battle1FA150Object2* panel_status = ((Battle1FA150Object*)g_battle)->unk68;

                if (panel_status->unk08_bits.bit7 != 0)
                {
                    LibCharacterEquipment* equipment = (LibCharacterEquipment*)((Battle1FA150Object*)g_battle)
                                                           ->unk18->unk70->unk78[((volatile Battle1FA150Object*)((Battle1FA150Object*)g_battle))->unk68->unk00]
                                                           ->func_slotA0();
                    float panel_height = 0.0f;

                    for (s32 i = 0; i < 7; i++)
                    {
                        if (checked_tactical_skill_state(equipment, i) != 0)
                        {
                            panel_height += 26.5f;
                        }
                    }

                    goal_y = 20.5f + panel_height;
                }
                else if (panel_status->unk07_bits.bit7 != 0)
                {
                    goal_y = 102.0f;
                }
                else
                {
                    goal_y = 0.0f;
                }

                self->unk2a4 = approach_over_time(self, 3.0f, self->unk2a4, goal_y);
            }
        }

        if (self->unke0 > 0)
        {
            Battle1FA150Object6* text = self->unk26c;

            if (text != 0)
            {
                float y = -172.0f + self->unk2a4;
                text->unk18 = -302.0f + self->unk2a0;
                text->unk1c = y;
                text->unk3c = 1;
                text->unk28 = 128.0f * self->unkb8;
                text->unk3c = 1;
            }
        }

        if (!(self->unkb8 <= 0.0f) && self->unke0 > 0)
        {
            draw_notice_panel((Battle1F8F80Owner*)self);
            self->unkbe = 1;
            return;
        }

        self->unkbe = 0;
    }
}
#pragma pop

/** @brief Delete the text, then destroy the panel. */
BattleNoticePanel::~BattleNoticePanel()
{
    if (text != 0)
    {
        text->destroy();
        text = 0;
    }
}

struct Battle1FA9F0Object2
{
    s32 unk00;
    s32 unk04;
    u8 unk08[0xD];
    s8 unk15;
    u8 unk16[0x2];
    s32 unk18;
    u8 unk1c[0x49];
    s8 unk65;
    u8 unk66[0x6];
    s16 unk6c;
    u8 unk6e[0x22];
    LibPacketBuffer* unk90[2];
    u8 unk98[0x20];
    s32 unkb8;
    u8 unkbc[0x14];
    s32 unkd0;
    u8 unkd4[0xC];
    s8 unke0;
    s8 unke1;
    s8 unke2;
    s8 unke3;
    u8 unke4[0x2C];
    s32 unk110;
    s32 unk114;
    s32 unk118[60];
    s16 unk208[50];
    Battle1FA9F0Object3* unk26c;
    u8 unk270[16];
    u8 unk280[16];
    s32 unk290;
    s32 unk294;
    s32 unk298;
    s32 unk29c;
    s32 unk2a0;
    s32 unk2a4;
    s32 unk2a8;
};

struct Battle1FA9F0Object3
{
    s32 unk00;
    u8 unk04[0x34];
    s8 unk38;
    u8 unk39[0x3];
    s8 unk3c;
    s8 unk3d;
    u8 unk3e[0x42];
    s32 unk80;
    s32 unk84;
    s32 unk88;
    u8 unk8c[0x88];
};

/** @brief Create the packets and the text, and start with an empty ring of notices. */
BattleNoticePanel::BattleNoticePanel() : BattleScreenCallbackPass(1)
{
    Battle1FA9F0Object2* self = (Battle1FA9F0Object2*)this;
    type_id = 0x4013;

    create_packets(self->unk90, 0x4C);
    self->unkb8 = 0;
    self->unke0 = 0;
    self->unke1 = 0;
    self->unke2 = 0;
    self->unke3 = 0;
    self->unk110 = 0;
    self->unk114 = 0;

    for (s32 i = 0; i < 0x30; i++)
    {
        self->unk118[i] = 0;
        self->unk208[i] = -1;
    }

    init_shaded_quad_tag((GsGifTag*)self->unk270);
    init_sprite_tag((GsGifTag*)self->unk280);
    Battle1FA9F0Object3* text = (Battle1FA9F0Object3*)new (0) LibTextWidget;

    if (text != 0)
    {
        ((LibTextWidget*)text)->init_resource_rectangle(-320.0f, -172.0f, 0.0f, 0.0f, g_battle->status->technique_names, 1, 1);
        text->unk84 = 0x3F6AAAAB;
        text->unk80 = 0x3F6AAAAB;
        text->unk3c = 1;
        text->unk88 = 0x3FE66666;
        text->unk3c = 1;
        text->unk3d = 0;
        func_004C6190(g_battle->app->back_layer, text);
    }

    self->unk290 = 0;
    self->unk294 = 0;
    self->unk2a8 = 0;
    self->unk298 = 0;
    self->unk29c = 0;
    self->unk2a0 = 0;
    self->unk2a4 = 0;
    self->unk2a8 = 0;
    self->unk26c = text;
}
