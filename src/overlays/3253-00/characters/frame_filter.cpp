#include "overlays/3253-00/characters/frame_filter.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_item_effects.h"
#include "overlays/3253-00/interface/effect_manager.h"

struct Battle26D3E0Object2
{
    float unk00;
    u8 unk04[0x90];
    u8 unk94[20];
    u8 unka8;
    u8 unka9[0x2F];
    float unkd8;
    u8 unkdc[0x24];
    s32 unk100;
    u8 unk104[0x4];
    s32 unk108;
    float unk10c;
    float unk110;
};

class Battle26D3E0Object
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C(s32 value0, s32 value1);
};

/**
 * @brief Fade the filter in, hold it for a moment and fade it out.
 * @param self Frame filter.
 * @param unused Passed on when the filter ends.
 * @param unused2 Passed on when the filter ends.
 */
void update_frame_filter(Battle26D3E0Object2* self, s32 unused, s32 unused2)
{
    if (!!has_missing_bits(g_battle->status->pause_flags, self->unka8) || g_battle->status->phase >= 9)
    {
        return;
    }

    switch (self->unk108)
    {
    case 0:
        self->unkd8 = 0.0f;
        self->unk110 = 10.0f;
        self->unk100 = 0x909090;
        self->unk108++;
    case 1:
        float time_left = self->unk110;

        if (time_left <= 0.0f)
        {
            self->unk110 = 30.0f;
            self->unk108++;
        }
        else
        {
            self->unkd8 = 190.0f * (1.0f - time_left / 10.0f) / 255.0f;
        }

        break;
    case 2:
        if (self->unk110 <= 0.0f)
        {
            self->unk110 = 60.0f;
            self->unk108++;
        }
        else
        {
            self->unkd8 = 0.74509805f * (0.95f + ee_abs(0.099999964f) * resident_random_fraction());
        }

        break;
    case 3:
        if (self->unk110 <= 0.0f)
        {
            self->unkd8 = 0.0f;
            self->unk108++;
        }
        else
        {
            self->unkd8 = 190.0f * (self->unk110 / 60.0f) / 255.0f * (1.0f + ee_abs(0.024999976f) * resident_random_fraction());
        }

        break;
    case 4:
        ((Battle26D3E0Object*)self->unk94)->func_slot0C(unused, unused2);
        return;
    }

    self->unk10c += g_frame_ticks;
    self->unk110 -= g_frame_ticks;
}

struct Battle26D6A0Object
{
    u8 unk00[0x64];
    s8 unk64;
    u8 unk65[0x4F];
    s32 unkb4;
    s32 unkb8;
};

/**
 * @brief Send the packet of the filter to the graphics processor.
 * @param self Frame filter.
 */
void submit_frame_filter(Battle26D6A0Object* self)
{
    self->unk64 = 1;
    *(s32*)0x10009020 = self->unkb8;
    *(s32*)0x10009010 = resident_packet_get_address((void*)self->unkb4);
    *(s32*)0x1000E010 = 2;
    *(s32*)0x10009000 = 0x101;
}

/**
 * @brief Finish the transfer of the filter.
 * @param self Submission part of the filter.
 */
void complete_frame_filter(void* self)
{
    func_4EABF0(self);
}

/**
 * @brief Put the filter in the queue of drawing transfers.
 * @param self Frame filter, or null.
 */
void render_frame_filter(s32 self)
{
    s32 submission = self;

    if (self != 0)
    {
        submission += 0x90;
    }

    resident_dma_queue_push(g_vif1_dma_queue, (DmaSubmission*)submission);
}

struct Battle26D740Object7
{
    u8 unk00[0x250];
    u64 unk250;
};

struct Battle26D740Object
{
    s32 unk00;
    u8 unk04[0x4];
    s32 unk08;
    s32 unk0c;
};

struct Battle26D740Object6
{
    u8 unk00[0x63];
    s8 unk63;
    u8 unk64[0x4C];
    Battle26D740Object7* unkb0;
    Battle26D740Object* unkb4;
    s32 unkb8;
    s32 unkbc;
    s32 unkc0;
    u8 unkc4[0x4];
    u64 unkc8;
    u64 unkd0;
    float unkd8;
    u8 unkdc[0x14];
    FieldVec4A unkf0;
    s32 unk100;
    u8 unk104;
};

struct Battle26D740Registers
{
    u64 register0 : 4;
    u64 register1 : 4;
    u64 register2 : 4;
    u64 register3 : 4;
    u64 unused : 48;
};

s32 func_00122E30(s32 value0);

/**
 * @brief Add a number to x, y and z of a vector.
 * @param left Vector; its w is kept.
 * @param right Number to add.
 * @return Sum.
 */
static inline FieldVec4B operator+(const FieldVec4B& left, float right)
{
    FieldVec4B result(left);
    result.x += right;
    result.y += right;
    result.z += right;
    return result;
}

/**
 * @brief Pack texture coordinates.
 * @param u U in texels.
 * @param v V in texels.
 * @return Packed coordinates.
 */
static inline s64 pack_texel(float u, float v)
{
    return (s32)(16.0f * u) | (s32)(16.0f * v) << 16;
}

/** @brief Build the packet that draws the picture over itself, shifted a little and tinted. */
void BattleFrameFilter::build_packet(const void*, void*)
{
    Battle26D740Object6* self = (Battle26D740Object6*)this;
    FieldVec4B direction;
    Battle26D740Object* list = self->unkb4;
    s32 width = self->unkc0;
    s32 height = self->unkbc;
    list->unk08 = list->unk00 + 0x40;
    list->unk0c = list->unk08;
    u64* cursor = (u64*)func_001231C0(self->unkb4, 0);
    *cursor++ = 0;
    u32* words = (u32*)cursor;
    *words = 0x06008000;
    u32* size = words + 1;
    float left = 2048.0f - 0.5f * width;
    float top = 2048.0f - 0.5f * height;
    cursor++;
    *cursor++ = 0x8005 | GIF_TAG_NREG(1);
    *cursor = 0;
    ((Battle26D740Registers*)cursor)->register0 = 0xE;
    cursor++;
    *cursor++ = self->unkc8;
    *cursor++ = 7;
    *cursor++ = self->unkd0;
    *cursor++ = 9;
    *cursor++ = 0;
    *cursor++ = 0x48;

    if (self->unk104 != 0)
    {
        *cursor++ = 0x356;
    }
    else
    {
        *cursor++ = 0x346;
    }

    *cursor++ = 0;
    u32 color = self->unk100 & 0xFFFFFF;
    color |= (s32)(128.0f * self->unkd8) << 24;
    *cursor++ = color;
    *cursor++ = 1;
    *cursor++ = 0x8001 | (u64)0x44000000 << 32;
    *cursor = 0;
    ((Battle26D740Registers*)cursor)->register0 = 3;
    ((Battle26D740Registers*)cursor)->register1 = 0xD;
    ((Battle26D740Registers*)cursor)->register2 = 3;
    ((Battle26D740Registers*)cursor)->register3 = 5;
    cursor++;
    direction.set(self->unkf0);
    func_004EA000(&direction);
    direction *= -1.0f;
    direction = direction * 0.5f + 0.5f;

    if (!(self->unkf0.y < 0.0f))
    {
        *cursor++ = pack_texel(direction.x, direction.y);
        *cursor++ = pack_position_269040(self->unkf0.x + left, self->unkf0.y + top);
        *cursor++ = pack_texel(width - direction.x, height + direction.y);
        *cursor++ = pack_position_269040(left + (self->unkf0.x + width), top + (self->unkf0.y + height));
    }
    else
    {
        *cursor++ = pack_texel(width + direction.x, height + direction.y);
        *cursor++ = pack_position_269040(left + (self->unkf0.x + width), top + (self->unkf0.y + height));
        *cursor++ = pack_texel(direction.x, direction.y);
        *cursor++ = pack_position_269040(self->unkf0.x + left, self->unkf0.y + top);
    }

    *cursor++ = 0x8002 | GIF_TAG_NREG(1);
    *cursor = 0;
    ((Battle26D740Registers*)cursor)->register0 = 0xE;
    cursor++;
    *cursor++ = 0;
    *cursor++ = 9;
    *cursor++ = self->unkb0->unk250;
    *cursor++ = 0x48;
    func_00123130(self->unkb4, cursor);
    self->unkb8 = func_00122E30((s32)self->unkb4);
    *size = (self->unkb8 - 2) | 0x51000000;
    self->unk63 = 1;
}

// TODO: only matches with this inline depth; I haven't worked out what the original did.
#pragma push
#pragma inline_depth(7)
/** @brief Delete the packet and destroy the filter. */
BattleFrameFilter::~BattleFrameFilter()
{
    if (packet != 0)
    {
        delete packet;
    }
}

struct Battle26DE60Object4
{
    u8 unk00[0x94];
    s32 unk94;
    s32 unk98;
    u8 unk9c[0x14];
    Battle26DE60Object* unkb0;
    Battle26DE60Object3* unkb4;
    u8 unkb8[0x4];
    s32 unkbc;
    s32 unkc0;
    u8 unkc4[0x4];
    s64 unkc8;
    s64 unkd0;
};

struct Battle26DE60Object
{
    u8 unk00[0x160];
    u16 unk160;
    u8 unk162[0x1];
    u8 unk163;
    u8 unk164[0x3B08];
    s16 unk3c6c;
    s16 unk3c6e;
};

struct Battle26DE60Object3
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0xD];
    s8 unk15;
    u8 unk16[0x2];
    s32 unk18;
};

void* func_00100E70(s32 size, s32 line, const char* file);

/**
 * @brief Prepare the filter for a display and register it as an effect.
 * @param self Frame filter.
 * @param display Display whose picture is used.
 * @return 1 on success, otherwise 0.
 */
s32 set_up_frame_filter(Battle26DE60Object4* self, Battle26DE60Object* display)
{
    self->unkb0 = display;
    s32 height = display->unk3c6e / 2;
    s32 width = display->unk3c6c / 2;
    self->unkc0 = width + width;
    self->unkbc = height + height;
    s32 width2 = self->unkc0;
    s32 height2 = self->unkbc;
    s64 buffer_width = (width2 + 0x3F) / 0x40;
    s64 width_log = 1;
    s64 height_log = 1;
    s32 power = 2;
    s32 power2 = 2;

    while (power < width2)
    {
        power *= 2;
        width_log++;
    }

    while (power2 < height2)
    {
        power2 *= 2;
        height_log++;
    }

    self->unkc8 =
        height_log << 30 | (width_log << 26 | (((u64)self->unkb0->unk163 & 0x3F) << 20 | (buffer_width << 14 | (u32)((self->unkb0->unk160 & 0x1FF) << 5))));
    self->unkd0 = (((s64)width2 - 1) << 14 | 10) | ((s64)height2 - 1) << 34;
    s32 handle = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), self, 0, 2);

    if (handle < 0)
    {
        return 0;
    }

    self->unk94 = 2;
    self->unk98 = handle;
    Battle26DE60Object3* packet = (Battle26DE60Object3*)func_00100E70(0x1C, 95, D_3E1530);

    if (packet != 0)
    {
        packet->unk18 = (s32)D_1575D0;
        packet->unk04 = 0;
        packet->unk15 = 0;
        func_00123230((s32)packet, 0x400);
    }

    self->unkb4 = packet;

    if (self->unkb4 == 0)
    {
        return 0;
    }

    return 1;
}
#pragma pop

class BattleActor;
struct BattleIndexedData;

struct BattleIndexedDataBlock;

struct Battle26DD20Object2;
class Battle26E1D0Object4;
struct Battle26E1D0Object5;
struct Battle26E1D0Object6;
struct Battle26E1D0Object7;
struct Battle26E1D0Object8;
class Battle26E1D0Object9;
struct Battle26E380Object;
struct Battle26E380Object2;
struct Battle26E380Object3;
struct Battle26E450Object;
struct Battle26E450Object2;
struct Battle26E450Object3;
struct Battle26E450Object4;
struct Battle26E450Object5;
struct Battle26E450Object7;
struct Battle26E450Object8;
struct Battle26E5D0Object2;
class Battle26E5D0Object4;
class Battle26E960Object;
struct Battle26E960Object3;
struct Battle270480Object4;
struct Battle377190Object;
struct Battle377190Object2;
extern u8 D_15AA30[];
extern u8 D_15AAA8[];
extern u8 D_15AAB8[];
extern u8 D_15AAE4[];
extern u8 D_15AB58[];
extern u8 D_15AB68[];
extern u8 D_3E1568[];

void* func_002750F0(Battle26DD20Object2* self, s16 value);

// TODO: the effect destructors in this file only match with an inline depth of 7; I haven't worked out what the original did.
#pragma inline_depth(7)

struct Battle2AE610Object3;

struct ByteGetterOwnertext_0026E060
{
    u8 unk00[0xCE2];
    u8 unkcd2;
    u8 unkcd3;
    u8 unkcd4[0x2];
    u8 unkcd6;
};

struct Battle26E060Object
{
    s32 unk00;
    u8 unk04[0xB];
    s8 unk0f;
    u8 unk10[0x50];
    s8 unk60;
    s8 unk61;
    u8 unk62[0x1];
    s8 unk63;
    u8 unk64[0x1];
    s8 unk65;
    s8 unk66;
    u8 unk67[0x2];
    s8 unk68;
    s8 unk69;
    s16 unk6a;
    s16 unk6c;
    u8 unk6e[0x10];
    s32 unk80;
    u8 unk84[0x4];
    s32 unk88;
    s32 unk8c;
    s32 unk90;
    s32 unk94;
    s32 unk98;
    s32 unk9c;
    s32 unka0;
    float unka4;
    s8 unka8;
    s8 unka9;
    u8 unkaa[0x2];
    s32 unkac;
    u8 unkb0[0x4];
    s32 unkb4;
    u8 unkb8[0x20];
    s32 unkd8;
    float unkdc;
    float unke0;
    u8 unke4[0xC];
    FieldVec4A unkf0;
    s32 unk100;
    s8 unk104;
    u8 unk105[0x3];
    s32 unk108;
};

/**
 * @brief Construct a frame filter with a small random shift.
 * @param self Filter to construct.
 * @return The filter.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* construct_frame_filter(Battle26E060Object* self)
{
    FieldVec4A offset_copy;
    FieldVec4A offset;
    func_004F0E30(self);
    self->unk00 = (s32)D_178A90;
    self->unk60 = 0;
    self->unk61 = 0;
    self->unk63 = 0;
    self->unk66 = 0;
    self->unk68 = 0;
    self->unk69 = 0;
    self->unk6a = 0x10;
    self->unk6c = 1;
    self->unk80 = 0;
    self->unk88 = 0;
    self->unk8c = 0;
    self->unk0f = 2;
    self->unk90 = (s32)D_157480;
    self->unkac = (s32)D_16F670;
    self->unk94 = -1;
    self->unk98 = -1;
    self->unk9c = 0;
    self->unka0 = 0;
    self->unka4 = -1.0f;
    self->unka8 = 0;
    self->unka9 = 0;
    self->unk00 = (s32)D_15AAE4;
    self->unk90 = (s32)D_15AB58;
    self->unkac = (s32)D_15AB68;
    self->unk6c = 0x4000;
    self->unk65 = 0;
    self->unk6a = 0x400;
    self->unkd8 = 0;
    self->unk104 = 1;
    self->unkdc = 320.0f;
    self->unke0 = 224.0f;
    offset.y = -2.0f;
    offset.w = 1.0f;
    offset.x = 0.0f;
    offset.z = 0.0f;
    offset_copy = self->unkf0 = offset;
    self->unkf0.x = -0.2f + ee_abs(0.4f) * resident_random_fraction();
    self->unk100 = 0x909090;
    self->unk108 = 0;
    self->unkb4 = 0;
    return self;
}
