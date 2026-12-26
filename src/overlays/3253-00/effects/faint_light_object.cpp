#include "overlays/3253-00/effects/faint_light_object.h"
#include "overlays/3253-00/outside_functions.h"

struct Battle3AA8D0Object;

struct Battle3AA650Object
{
    u8 unk00[0x34];
    u32 unk34;
    u32 unk38;
};

/**
 * @brief Get one channel of the first or second color of a faint light.
 * @param self Light to work on.
 * @param channel Color and channel to read, one bit each.
 * @return Value of the channel.
 */
u8 get_faint_light_channel(Battle3AA650Object* self, u8 channel)
{
    u8 result = 0;

    if (channel & 1)
    {
        u32 color = self->unk34;

        if (channel & 0x10)
        {
            result = color & 0xFF;
        }
        else if (channel & 0x20)
        {
            result = (color & 0xFF00) >> 8;
        }
        else if (channel & 0x40)
        {
            result = (color & 0xFF0000) >> 16;
        }
        else if (channel & 0x80)
        {
            result = (color & 0xFF000000) >> 24;
        }
    }
    else if (channel & 2)
    {
        u32 color = self->unk38;

        if (channel & 0x10)
        {
            result = color & 0xFF;
        }
        else if (channel & 0x20)
        {
            result = (color & 0xFF00) >> 8;
        }
        else if (channel & 0x40)
        {
            result = (color & 0xFF0000) >> 16;
        }
        else if (channel & 0x80)
        {
            result = (color & 0xFF000000) >> 24;
        }
    }

    return result;
}

struct Battle3AA760Object
{
    u8 unk00[0x34];
    s32 unk34;
    s32 unk38;
    u8 unk3c[0x1];
    s8 unk3d;
};

/**
 * @brief Replace the chosen channels in one or both colors of a faint light.
 * @param self Light to work on.
 * @param color New color.
 * @param channels Which colors and which channels to replace, one bit each.
 */
void set_faint_light_channels(Battle3AA760Object* self, s32 color, u8 channels)
{
    s32 mask = channels;

    if (mask & 1)
    {
        s32 first_color = self->unk34;

        if (mask & 0x10)
        {
            first_color = (first_color & ~0xFF) | (color & 0xFF);
        }

        if (mask & 0x20)
        {
            first_color = (first_color & 0xFFFF00FF) | (color & 0xFF00);
        }

        if (mask & 0x40)
        {
            first_color = (first_color & 0xFF00FFFF) | (color & 0xFF0000);
        }

        if (mask & 0x80)
        {
            first_color = (first_color & 0xFFFFFF) | (color & 0xFF000000);
        }

        self->unk34 = first_color;
    }

    if (mask & 2)
    {
        s32 second_color = self->unk38;

        if (mask & 0x10)
        {
            second_color = (second_color & ~0xFF) | (color & 0xFF);
        }

        if (mask & 0x20)
        {
            second_color = (second_color & 0xFFFF00FF) | (color & 0xFF00);
        }

        if (mask & 0x40)
        {
            second_color = (second_color & 0xFF00FFFF) | (color & 0xFF0000);
        }

        if (mask & 0x80)
        {
            second_color = (second_color & 0xFFFFFF) | (color & 0xFF000000);
        }

        self->unk38 = second_color;
    }

    self->unk3d = 1;
}

/**
 * @brief Tell which parts of the vertex data the next pass changes.
 * @param self Entry to read.
 * @return Bit 0 for the positions, bit 2 for the colors.
 */
u32 get_faint_light_changes(u8* self)
{
    u32 flags = 0;

    if (self[0x3C] != 0)
    {
        flags |= 1;
    }

    if (self[0x3D] != 0)
    {
        flags |= 4;
    }

    return flags;
}

struct Battle3AA8D0Object
{
    u8 unk00[0x10];
    float unk10;
    float unk14;
    u8 unk18[0x8];
    float unk20;
    float unk24;
    u8 unk28[0x8];
};

/**
 * @brief Scale the vertices of a faint light to its radius and give them the center and edge colors. Both changes are then marked as done.
 * @param output Vertices and colors to change.
 */
void BattleFaintLightModelEntry::func_slot10(LibEntryOutput* output, s32)
{
    s32 vertex_count = output->count;
    Battle3AA8D0Object* position = (Battle3AA8D0Object*)output->vectors;
    Battle39A370Object2* color = (Battle39A370Object2*)output->colors;

    if (position != 0 || color != 0)
    {
        s32 center_color = this->center_color;
        float radius = this->radius;
        s32 edge_color = this->edge_color;

        for (s32 i = 0; i < vertex_count; i += 3)
        {
            if (position != 0)
            {
                position->unk10 *= radius;
                position->unk14 *= radius;
                position->unk20 *= radius;
                position->unk24 *= radius;
                position++;
            }

            if (color != 0)
            {
                color->unk00 = center_color;
                color->unk04 = edge_color;
                color->unk08 = edge_color;
                color++;
            }
        }

        has_new_radius = 0;
        has_new_color = 0;
    }
}

/**
 * @brief Get one color channel of a faint light.
 * @param light Light to read.
 * @param channel Color and channel to read, one bit each.
 * @return Value of the channel.
 */
u32 get_faint_light_color(u8* light, u8 channel)
{
    void* item = *(void**)(light + 0x920);

    if (item != 0)
    {
        return get_faint_light_channel((Battle3AA650Object*)item, channel);
    }

    return 0;
}

/**
 * @brief Change the colors of a faint light.
 * @param light Light to change.
 * @param color New color.
 * @param channels Which of the two colors and which channels to replace, one bit each.
 */
void set_faint_light_color(u8* light, s32 color, u8 channels)
{
    void* item = *(void**)(light + 0x920);

    if (item != 0)
    {
        set_faint_light_channels((Battle3AA760Object*)item, color, channels);
    }
}

/**
 * @brief Change the size of a faint light.
 * @param light Light to change.
 * @param radius New radius.
 */
void set_faint_light_radius(u8* light, float radius)
{
    u8* item = *(u8**)(light + 0x920);

    if (item != 0)
    {
        *(float*)(item + 0x30) = radius / *(float*)(light + 0x950);
        item[0x3C] = 1;
    }
}

/** @brief Update a faint light unless it is hidden. */
void BattleFaintLightModel::update()
{
    u8* object = (u8*)this;

    if ((*(u16*)(object + 0x6C) & 1) == 0)
    {
        func_003949F0((Battle39B180Object2*)object);
    }
}

struct Battle3AAA40ObjectBits59d
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

class Battle3AAA40Object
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

    virtual void func_slotA0();

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual void func_slotAC();

    virtual void func_slotB0();

    virtual void func_slotB4();

    virtual void func_slotB8();

    virtual void func_slotBC();

    virtual void func_slotC0();

    virtual void func_slotC4();

    virtual void func_slotC8();

    virtual void func_slotCC();

    virtual void func_slotD0();

    virtual void func_slotD4();

    virtual void func_slotD8();

    virtual void func_slotDC();

    virtual void func_slotE0();

    virtual void func_slotE4();

    virtual void func_slotE8();

    virtual void func_slotEC();

    virtual void func_slotF0();

    virtual void func_slotF4();

    virtual void func_slotF8();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual u8 func_slot10C();

    u8 unk04[0x68];
    u16 unk6a;
    u8 unk6c[0x522];
    s32 unk590;
    u8 unk594[0x9];
    union
    {
        u8 unk59d;
        Battle3AAA40ObjectBits59d unk59d_bits;
    };
    u8 unk59e[0x29E];
    u8 unk83c[228];
    void* unk920;
    u8 unk924[0x8];
    float unk92c;
    u8 unk930[0x19];
    s8 unk949;
    u8 unk94a[0x6];
    float unk950;
    s32 unk954;
    s32 unk958;
};

/**
 * @brief Set the draw flags and the default draw mode, and give the model its buffer.
 * @return Whether the model could be set up.
 */
s32 BattleFaintLightModel::owner_slot08()
{
    Battle3AAA40Object* self = (Battle3AAA40Object*)this;
    u8 state;
    self->unk92c = 2.0f * self->unk950;
    self->unk59d_bits.bit1 = 1;
    self->unk59d_bits.bit0 = 1;

    if (self->unk590 == 0)
    {
        self->unk590 = 4;
    }

    if (!(((LibModelBase*)self)->set_resource((LibResourceBuffer*)self->unk83c) & 0xFF))
    {
        state = 0;
    }
    else if (!(self->func_slot10C() & 0xFF))
    {
        state = 0;
    }
    else
    {
        state = 1;
    }

    if (!(state & 0xFF))
    {
        return 0;
    }

    ((LibModelEntry*)self->unk920)->attach((class LibModel*)self, g_update_list);
    void* value920 = self->unk920;
    set_faint_light_channels((Battle3AA760Object*)value920, self->unk954, 0xF1);
    set_faint_light_channels((Battle3AA760Object*)value920, self->unk958, 0xF2);
    self->unk949 = 1;
    self->unk6a |= 0x380;
    return 1;
}

/** @brief Destroy the model. */
BattleFaintLightModel::~BattleFaintLightModel()
{
}

/** @brief Construct a faint light with its entry. */
BattleFaintLightModel::BattleFaintLightModel()
{
    type_id = 0x5004;
    entry = new (35, D_3E9F40) BattleFaintLightModelEntry;
    unk947 = 5;
}
