#include "overlays/3253-00/characters/noise_filter.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/lib/render_channels.h"

struct Battle268B60Object5
{
    float unk00;
    float unk04;
    float unk08;
    s32 unk0c;
    float unk10;
};

struct Battle268B60Object4
{
    u8 unk00[0x94];
    u8 unk94[20];
    u8 unka8;
    u8 unka9[0x3F3];
    s32 unk49c;
    u8 unk4a0[0x18];
    float unk4b8;
    float unk4bc;
    u8 unk4c0[0x8];
    s32 unk4c8;
    s32 unk4cc;
    s32 unk4d0;
    Battle268B60Object5 unk4d4[7];
    s32 unk560;
    float unk564;
    u8 unk568;
    s8 unk569;
    u8 unk56a;
    u8 unk56b;
    u8 unk56c;
};

class Battle268B60Object3
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

/**
 * @brief Advance the noise: scroll its textures, move the seven lines and keep its sound in step with its strength.
 */
void BattleNoiseFilter::update()
{
    Battle268B60Object4* self = (Battle268B60Object4*)this;
    self->unk569 = (u32)(64.0f * self->unk564);

    if (self->unk56c != 0 || g_battle->status->phase >= 8)
    {
        ((Battle268B60Object3*)self->unk94)->func_slot0C();
        return;
    }

    if (has_missing_bits(g_battle->status->pause_flags, self->unka8))
    {
        return;
    }

    if (self->unk560 != -1)
    {
        if (self->unk56a != 0)
        {
            if (self->unk56b == 0 || self->unk568 != 0)
            {
                resident_sound_set_voice_volume(g_sound, self->unk560, (s32)(50.0f * self->unk564), 0, 0);
                self->unk56b = 1;
                self->unk568 = 0;
            }
        }
        else if (self->unk56b != 0)
        {
            resident_sound_set_voice_volume(g_sound, self->unk560, 0, 2, 0);
            self->unk56b = 0;
        }
    }

    self->unk4bc += 0.06f * g_frame_seconds;

    while (self->unk4bc > 1.0f)
    {
        self->unk4bc -= 1.0f;
    }

    self->unk4b8 -= 0.06f * g_frame_seconds;

    while (self->unk4b8 <= 0.0f)
    {
        self->unk4b8 += 1.0f;
    }

    self->unk4c8 = resident_random_below(0x80);
    self->unk4cc = resident_random_below(0x80) & ~3;

    Battle268B60Object5* entry = self->unk4d4;

    for (s32 i = 0; i < 7; i++, entry++)
    {
        entry->unk00 += entry->unk08 * g_frame_seconds;
        entry->unk10 -= g_frame_ticks;
        entry->unk0c = resident_random_below(110) + 50;

        if (entry->unk10 < 0.0f)
        {
            s32 offset = resident_random_below(2) ? self->unk49c / 2 : 0;
            float position = self->unk49c / 4 + (self->unk49c / 6) * cosf_guess(2.0f * (3.1415927f * resident_random_fraction()));
            entry->unk00 = position + offset;
            entry->unk04 = (resident_random_below(2) + 1);

            float sign;

            if (resident_random_below(2))
            {
                sign = 1.0f;
            }
            else
            {
                sign = -1.0f;
            }

            float speed = 25.0f * resident_random_fraction();
            entry->unk08 = speed * sign;
            entry->unk10 = (resident_random_below(0x41) + 0xF);
        }
    }
}

/**
 * @brief Send the packet of the noise filter to the graphics processor.
 * @param self Noise filter.
 */
void submit_noise_filter(u8* self)
{
    *(self + 0x64) = 1;
    *(volatile u32*)0x10009020 = 0;
    *(volatile u32*)0x10009030 = *(u32*)(self + 0x110);
    *(volatile u32*)0x1000E010 = 2;
    *(volatile u32*)0x10009000 = 0x105;
}

/**
 * @brief Finish the transfer of the noise filter.
 * @param self Submission part of the filter.
 */
void complete_noise_filter(void* self)
{
    lib_finish_packet((LibTransformOwner*)self);
}

struct BattleIndexedData;

struct BattleIndexedDataBlock;

struct Battle269A30Owner;
struct Battle269A30Packet;
struct Battle269CD0Object2;
struct Battle269CD0Object3;
struct Battle269CD0Owner;
struct Battle269F70Object2;
extern u8 D_15A810[];
extern u8 D_15A888[];
extern u8 D_15A898[];

s32 func_004A6D20(void* object0, void* object1, s32 value2, void* object3);

s32 func_004A7100(void* object0, void* object1, u32 value2, s32 value3, s32 value4, u16 value5, void* object6);

/**
 * @brief Put the noise filter in the queue of drawing transfers.
 * @param self Noise filter, or null.
 */
void render_noise_filter(s32 self)
{
    s32 submission = self;

    if (self != 0)
    {
        submission += 0x90;
    }

    resident_dma_queue_push(g_vif1_dma_queue, (DmaSubmission*)submission);
}

struct Battle269040Row
{
    float unk00;
    float unk04;
    u8 unk08[0x4];
    s32 unk0c;
    u8 unk10[0x4];
};

struct Battle269040
{
    u8 unk00[0x63];
    s8 unk63;
    u8 unk64[0x4C];
    u8 unkb0[0x60];
    s32 unk110;
    s32 unk114;
    u8 unk118[0x4];
    s32 unk11c;
    u8 unk120[0x368];
    u64 unk488;
    u64 unk490;
    void* unk498;
    s32 unk49c;
    s32 unk4a0;
    u8 unk4a4[0x4];
    u64 unk4a8;
    u64 unk4b0;
    float unk4b8;
    float unk4bc;
    float unk4c0;
    float unk4c4;
    s32 unk4c8;
    s32 unk4cc;
    float unk4d0;
    Battle269040Row unk4d4[7];
    u8 unk560[0x9];
    u8 unk569;
    u8 unk56a;
};

struct Battle269040Registers
{
    u64 register0 : 4;
    u64 register1 : 4;
    u64 register2 : 4;
    u64 register3 : 4;
    u64 unused : 48;
};

/** @brief Take the effect out of the effect manager, or delete it if it was never added. */
void BattleModelSettings::release()
{
    if (slot >= 0)
    {
        g_battle->app->effects->remove(pool, slot);
    }
    else
    {
        operator delete(this);
        FlushCache(0);
    }
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Pack texture coordinates.
 * @param u U in texels.
 * @param v V in texels.
 * @return Packed coordinates at the middle of the texel.
 */
static inline s64 pack_texture(float u, float v)
{
    return ((s32)(16.0f * u) + 8) | ((s32)(16.0f * v) + 8) << 16;
}

/**
 * @brief Pack texture coordinates.
 * @param u U in texels.
 * @param v V in texels.
 * @return Packed coordinates at the middle of the texel.
 */
static inline s64 pack_texture(s32 u, s32 v)
{
    return (u * 16 + 8) | (v * 16 + 8) << 16;
}

/**
 * @brief Pack a screen position.
 * @param x X position in pixels.
 * @param y Y position in pixels.
 * @return Packed position.
 */
static inline s64 pack_position_269040(float x, float y)
{
    return (s64)(s32)(16.0f * x) | (s64)(s32)(16.0f * y) << 16;
}

/**
 * @brief Pack a screen position, y first.
 * @param x X position in pixels.
 * @param y Y position in pixels.
 * @return Packed position.
 */
static inline s64 pack_position_y_first(float x, float y)
{
    return (s64)(s32)(16.0f * y) << 16 | (s64)(s32)(16.0f * x);
}

/**
 * @brief Pack texture coordinates, v first.
 * @param u U in texels.
 * @param v V in texels.
 * @return Packed coordinates at the middle of the texel.
 */
static inline s64 pack_texture_v_first(float u, float v)
{
    return ((s32)(16.0f * v) + 8) << 16 | ((s32)(16.0f * u) + 8);
}

/** @brief Build the packet that draws two layers of noise and seven torn lines over the picture. */
void BattleNoiseFilter::build_packet(const void*, void*)
{
    Battle269040* self = (Battle269040*)this;

    if (self->unk56a == 0)
    {
        self->unk63 = 0;
        return;
    }

    s32 width = self->unk4a0;
    s32 height = self->unk49c;
    s32 count = width / 64;
    void* textures = (void*)((self->unk11c + 0x40) | 0x20000000);
    u64* tag = (u64*)((self->unk114 + 0x40) | 0x20000000);
    self->unk110 = (s32)self->unkb0;
    write_noise_texture_uploads((Battle269A30Owner*)self, (Battle269A30Packet*)textures);
    u64* cursor = tag + 2;
    *cursor++ = 0;
    u32* words = (u32*)cursor;
    *words = 0x06008000;
    u32* direct = words + 1;
    float left = 2048.0f - 0.5f * (float)width;
    float top = 2048.0f - 0.5f * (float)height;
    cursor++;
    *cursor++ = 0x8008 | GIF_TAG_NREG(1);
    *cursor = 0;
    ((Battle269040Registers*)cursor)->register0 = 0xE;
    cursor++;
    *cursor++ = 0;
    *cursor++ = 8;
    *cursor++ = self->unk488;
    *cursor++ = 6;
    *cursor++ = 0;
    *cursor++ = 0x47;
    *cursor++ = 0;
    *cursor++ = 0x42;
    *cursor++ = 0;
    *cursor++ = 0x4A;
    *cursor++ = (func_004DBCA0(self->unk498, 0) & 0xFFFFFFFF) | (u64)0xFFFFFF << 32;
    *cursor++ = 0x4C;
    *cursor++ = 0x156;
    *cursor++ = 0;
    u32 color = 0x808080;
    color |= self->unk569 << 24;
    *cursor++ = color;
    *cursor++ = 1;
    u64 sprites = (s64)count | (0x8000 | (u64)0x44000000 << 32);
    *cursor++ = sprites;
    *cursor = 0;
    ((Battle269040Registers*)cursor)->register0 = 3;
    ((Battle269040Registers*)cursor)->register1 = 0xD;
    ((Battle269040Registers*)cursor)->register2 = 3;
    ((Battle269040Registers*)cursor)->register3 = 5;
    cursor++;

    float step = 64.0f / self->unk4c0;
    float page_height = (float)height;
    float v_size = page_height / self->unk4c4;
    float v = 128.0f * self->unk4bc;
    float u_start = self->unk4b8 * (step * (float)count);

    for (s32 i = 0; i < count; i++)
    {
        float u = u_start + (float)i * step;
        *cursor++ = pack_texture(u, v);
        *cursor++ = pack_position_y_first(left + (float)(i * 64), top);
        *cursor++ = pack_texture(u + step, v + v_size);
        *cursor++ = pack_position_269040(left + (float)(i * 64 + 64), (float)height + top);
    }

    *cursor++ = 0x8002 | GIF_TAG_NREG(1);
    *cursor = 0;
    ((Battle269040Registers*)cursor)->register0 = 0xE;
    cursor++;
    *cursor++ = ((s64)func_004DBCA0(self->unk498, 0) & 0xFFFFFFFF) | (s64)0xFF000000 << 32;
    *cursor++ = 0x4C;
    *cursor++ = 0x80808080;
    *cursor++ = 1;
    *cursor++ = 0x8004 | GIF_TAG_NREG(1);
    *cursor = 0;
    ((Battle269040Registers*)cursor)->register0 = 0xE;
    cursor++;
    *cursor++ = 0xA;
    *cursor++ = 0x42;
    *cursor++ = ((u64)self->unk569 >> 1) << 4 | 0xD;
    *cursor++ = 0x47;
    *cursor++ = self->unk4a8 | (u64)4 << 32;
    *cursor++ = 6;
    *cursor++ = self->unk4b0;
    *cursor++ = 8;
    *cursor++ = (s64)(count * 7) | (0x8000 | (u64)0x44000000 << 32);
    *cursor = 0;
    ((Battle269040Registers*)cursor)->register0 = 3;
    ((Battle269040Registers*)cursor)->register1 = 0xD;
    ((Battle269040Registers*)cursor)->register2 = 3;
    ((Battle269040Registers*)cursor)->register3 = 5;
    cursor++;

    Battle269040Row* line = self->unk4d4;

    for (s32 row = 0; row < 7; row++, line++)
    {
        float row_step = (float)((width - line->unk0c * 2) / count);

        for (s32 i = 0; i < count; i++)
        {
            s32 offset = i * 64;
            s64 x = (s32)(16.0f * ((float)offset + left));
            s64 x_end = (s32)(16.0f * (left + (float)(offset + 64)));
            float u = (float)line->unk0c + (float)i * row_step;
            *cursor++ = pack_texture(u, line->unk00);
            *cursor++ = x | (s64)(s32)(16.0f * (line->unk00 + top)) << 16;
            *cursor++ = pack_texture_v_first(u + row_step, line->unk00);
            *cursor++ = x_end | (s64)(s32)(16.0f * (top + (line->unk00 + line->unk04))) << 16;
        }
    }

    *cursor++ = 0x8005 | GIF_TAG_NREG(1);
    *cursor = 0;
    ((Battle269040Registers*)cursor)->register0 = 0xE;
    cursor++;
    *cursor++ = self->unk490;
    *cursor++ = 6;
    *cursor++ = 0x54;
    *cursor++ = 0x42;
    *cursor++ = 0;
    *cursor++ = 8;
    *cursor++ = 0;
    *cursor++ = 0x47;
    *cursor++ = 0x80808080;
    *cursor++ = 1;
    *cursor++ = sprites;
    *cursor = 0;
    ((Battle269040Registers*)cursor)->register0 = 3;
    ((Battle269040Registers*)cursor)->register1 = 0xD;
    ((Battle269040Registers*)cursor)->register2 = 3;
    ((Battle269040Registers*)cursor)->register3 = 5;
    cursor++;

    s32 u_step = (s32)((float)(width / count) / self->unk4d0);
    s32 v_start = self->unk4cc;

    for (s32 i = 0; i < count; i++)
    {
        s32 u = self->unk4c8 + i * u_step;
        *cursor++ = pack_texture(u, v_start);
        *cursor++ = pack_position_y_first(left + (float)(i * 64), top);
        *cursor++ = pack_texture(u + u_step, v_start + height);
        *cursor++ = pack_position_269040(left + (float)(i * 64 + 64), (float)height + top);
    }

    *cursor++ = 0x8003 | GIF_TAG_NREG(1);
    *cursor = 0;
    ((Battle269040Registers*)cursor)->register0 = 0xE;
    cursor++;
    *cursor++ = 0;
    *cursor++ = 0x22;
    *cursor++ = 0;
    *cursor++ = 8;
    *cursor++ = func_004DBCA0(self->unk498, 4);
    *cursor++ = 0x47;
    s32 size = ((s32)cursor - ((s32)direct - 2)) / 16;
    *direct = size | 0x51000000;
    *tag = (s64)(size + 1) | 0x60000000;
    self->unk63 = 1;
}
#pragma pop

struct Battle269A30Image
{
    u16 unk00;
    u16 unk02;
    u32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
};

struct Battle269A30Block
{
    u8 unk00[0x4];
    s32 unk04;
    s32 unk08;
};

struct Battle269A30Texture
{
    u8 unk00[0x20];
    union
    {
        unsigned __int128 unk20;
        u64 unk20_value;
    };
    u8 unk30[0x10];
    unsigned __int128 unk40;
    u8 unk50[0x18];
    u64 unk68;
    unsigned __int128 unk70;
};

struct Battle269A30Entry
{
    s32 unk00;
    s16 unk04;
    u8 unk06[0xA];
    u64 unk10;
    u64 unk18;
    u8 unk20[0x8];
    Battle269A30Image* unk28;
    s32 unk2c;
};

struct Battle269A30Owner
{
    u8 unk00[0x120];
    Battle269A30Texture unk120[6];
    Battle269A30Entry unk420[2];
    u8 unk480[2];
};

struct Battle269A30Packet
{
    u64 unk00;
    u64 unk08;
    union
    {
        FieldVec4A unk10;
        u64 unk10_value;
        u32 unk10_words[4];
    };
};

struct Battle269A30End
{
    Battle269A30Packet unk00;
    u64 unk20;
    u64 unk28;
    u64 unk30;
    u64 unk38;
};

/**
 * @brief Return the texture registers of a slot.
 * @param owner Owner of the slots.
 * @param index Slot number.
 * @return Registers.
 */
static inline Battle269A30Texture* get_registers(Battle269A30Owner* owner, s32 index)
{
    return &owner->unk120[index];
}

/**
 * @brief Copy the texture registers.
 * @param target Registers to change.
 * @param source Registers to copy.
 */
static inline void copy_registers(Battle269A30Texture* target, const Battle269A30Texture* source)
{
    unsigned __int128 layout = source->unk20;
    unsigned __int128 transfer = source->unk40;
    unsigned __int128 sampling;
    u64 clamp = source->unk68;
    sampling = source->unk70;
    target->unk20 = layout;
    target->unk40 = transfer;
    target->unk68 = clamp;
    target->unk70 = sampling;
}

/**
 * @brief Write the two tags of a texture transfer.
 * @param packet Packet to change.
 * @param registers Address of the registers.
 * @param pixels Address of the pixels.
 * @param size Size of the pixels in bytes.
 */
static inline void add_transfer(Battle269A30Packet* packet, u32 registers, u32 pixels, s32 size)
{
    s32 blocks = (size + 15) / 16;
    packet->unk00 = (u64)registers << 32 | 0x30000008;
    packet->unk10_value = (s64)blocks | 0x30000000 | (u64)pixels << 32;
}

/**
 * @brief Prepare a texture upload.
 * @param packet Packet to change.
 * @param target Receives the uncached address of the registers.
 * @param registers Registers to fill.
 * @param source Texture, followed by its pixels.
 * @param layout New layout register.
 * @param size Size of the pixels in bytes.
 * @param flags Flags of the copied registers.
 * @param ready Flag of these registers.
 */
static inline void upload(Battle269A30Packet* packet, Battle269A30Texture*& target, Battle269A30Texture* registers, const Battle269A30Texture* source,
                          const u64& layout, const s32& size, u8* flags, u8 ready)
{
    target = (Battle269A30Texture*)((u32)registers | 0x20000000);

    if (!(*flags & ready))
    {
        copy_registers(target, source);
        *flags |= ready;
    }

    target->unk20_value = layout;
    add_transfer(packet, (u32)registers, (u32)(source + 1), size);
}

/**
 * @brief Write the uploads of the noise textures that are not in video memory yet.
 * @param self Noise filter.
 * @param packet Receives the transfer tags.
 */
// TODO: the two register pointers are never set before upload fills them; I haven't found the original form.
void write_noise_texture_uploads(Battle269A30Owner* self, Battle269A30Packet* packet)
{
    acquire_noise_textures((Battle269CD0Owner*)self);
    packet->unk00 = 0x10000001;
    clear_vector((LibVector4*)&packet->unk10);
    packet->unk10_words[3] = 0x06008000;
    packet++;
    s32 is_changed = 0;
    Battle269A30Entry* entry = self->unk420;
    s32 i;
    Battle269A30Image* image;
    Battle269A30Block* block;
    Battle269A30Texture* texture;
    Battle269A30Texture* palette;
    Battle269A30Texture* texture_target;
    Battle269A30Texture* palette_target;
    u32 texture_slot;
    u32 palette_slot;

    for (i = 0, texture_slot = 1, palette_slot = 2; i < 2; i++, texture_slot += 2, palette_slot += 2, entry++)
    {
        if (entry->unk04 != 0)
        {
            continue;
        }

        image = entry->unk28;
        u8* flags = &self->unk480[i];

        if (*flags & 1)
        {
            *flags &= ~1;
            block = (Battle269A30Block*)((s32)image + image->unk0c);
            texture = (Battle269A30Texture*)((s32)image + block->unk08);
            upload(packet, texture_target, get_registers(self, texture_slot), texture, entry->unk10, block->unk04, &self->unk480[i], 2);
            packet++;
            is_changed = 1;
        }

        if (*flags & 4)
        {
            *flags &= ~4;
            palette = (Battle269A30Texture*)((s32)image + image->unk14);
            upload(packet, palette_target, get_registers(self, palette_slot), palette, entry->unk18, image->unk10, &self->unk480[i], 8);
            packet++;
            is_changed = 1;
        }
    }

    if (is_changed)
    {
        Battle269A30End* end = (Battle269A30End*)packet;
        packet->unk00 = 0x10000003;
        clear_vector((LibVector4*)&packet->unk10);
        packet->unk10_words[3] = 0x51000002;
        end->unk20 = 0x8001 | (u64)0x10000000 << 32;
        end->unk28 = 0xE;
        end->unk30 = 0;
        end->unk38 = 0x3F;
        packet += 2;
    }

    packet->unk00 = 0x60000000;
}

struct Battle269CD0Object11
{
    u64 unk00;
    u8 unk08[0x8];
};

struct Battle269CD0Object12
{
    u64 unk00;
    u8 unk08[0x8];
};

struct Battle269CD0Object2
{
    u8 unk00[0x1010];
    Battle269CD0Object11 unk1010[289];
    Battle269CD0Object12 unk2220[69];
    s16 unk2670;
    u8 unk2672[0x1FE];
    s16 unk2870;
    u8 unk2872[0x7E];
    s8 unk28f0;
};

struct Battle269CD0Object13
{
    u64 unk00;
};

struct Battle269CD0Object3
{
    u16 unk00;
    u16 unk02;
    u32 unk04;
    s32 unk08;
    s32 unk0c;
    u8 unk10[0x4];
    s32 unk14;
    u8 unk18[0x8];
    Battle269CD0Object13 unk20[1];
};

struct Battle269CD0Object4
{
    u8 unk00[0x8];
    s32 unk08;
};

struct Battle269CD0Object6
{
    u8 unk00[0x20];
    u64 unk20;
};

struct Battle269CD0Entry
{
    s32 unk00;
    s16 unk04;
    u8 unk06[0xA];
    u64 unk10;
    u64 unk18;
    u8 unk20[0x8];
    Battle269CD0Object3* unk28;
    s32 unk2c;
};

struct Battle269CD0Owner
{
    u8 unk00[0x420];
    Battle269CD0Entry unk420[2];
    u8 unk480[2];
    u8 unk482[0x6];
    u64 unk488[2];
};

/**
 * @brief Put a texture address into a layout register.
 * @param value Register value.
 * @param address Address in video memory.
 * @return Changed register value.
 */
static inline u64 set_address(u64 value, u32 address)
{
    return ((s64)value & ((s64)0xFFFFC000 << 32 | 0xFFFFFFFF)) | ((u64)address >> 6) << 32;
}

/**
 * @brief Reserve video memory for the two noise textures and set their texture registers.
 * @param self Noise filter.
 */
void acquire_noise_textures(Battle269CD0Owner* self)
{
    Battle269CD0Entry* entry = self->unk420;

    ((Battle269CD0Object2*)g_texture_cache)->unk28f0 = 1;

    for (s32 i = 0; i < 2; i++, entry++)
    {
        if (entry->unk04 != 0)
        {
            continue;
        }

        Battle269CD0Object3* image = entry->unk28;
        Battle269CD0Object4* block = (Battle269CD0Object4*)((s32)image + image->unk0c);

        if (func_004A6D20((Battle269CD0Object2*)g_texture_cache, image, 0, 0) != 0)
        {
            s32 address = func_004A7100((Battle269CD0Object2*)g_texture_cache, block, image->unk04, image->unk08, 0, image->unk00, 0);

            if (address == 1)
            {
                g_texture_cache->release_unstamped();
                address = func_004A7100((Battle269CD0Object2*)g_texture_cache, block, image->unk04, image->unk08, 0, image->unk00, 0);

                if (address == 1)
                {
                    debug_report_error(246, g_btl_eff_noise_filter_cpp_name, 0x1C, 0, 0, 0, 0);
                    address = 0;
                }
            }

            entry->unk10 = set_address(((Battle269CD0Object6*)((s32)image + block->unk08))->unk20, address);
            self->unk480[i] |= 1;
        }

        if (image->unk02 != 0)
        {
            Battle269CD0Object6* palette = (Battle269CD0Object6*)((s32)image + image->unk14);
            s32 address = g_texture_cache->acquire_clut((const LibImageHeader*)image, 0, 0);

            if (address != 0)
            {
                entry->unk18 = set_address(palette->unk20, address);
                self->unk480[i] |= 4;
            }
        }

        u64 texture_register = ((Battle269CD0Object2*)g_texture_cache)->unk1010[((Battle269CD0Object2*)g_texture_cache)->unk2670].unk00;
        u64 flags = texture_register | 4ULL << 32;

        switch ((s32)((texture_register >> 20) & 0x3F))
        {
        case 0x14:
            flags |= ((Battle269CD0Object2*)g_texture_cache)->unk2220[((Battle269CD0Object2*)g_texture_cache)->unk2870].unk00 | 0x2000000000000000ULL;
            self->unk488[i] = flags;
            break;
        case 0x13:
            flags |= ((Battle269CD0Object2*)g_texture_cache)->unk2220[((Battle269CD0Object2*)g_texture_cache)->unk2870].unk00 | 0x4000000000000000ULL;
            self->unk488[i] = flags;
            break;
        default:
            self->unk488[i] = flags;
            break;
        }
    }

    g_texture_cache->clear_stamps();
}

struct Battle269F70Object5
{
    float unk00;
    float unk04;
    float unk08;
    u8 unk0c[0x4];
    float unk10;
};

struct Battle269F70Registers
{
    union
    {
        FieldVec4A unk00;
        u32 unk00_words[4];
    };
    u64 unk10;
    u64 unk18;
    u8 unk20[0x10];
    u64 unk30;
    u64 unk38;
    u8 unk40[0x10];
    u64 unk50;
    u64 unk58;
    union
    {
        FieldVec4A unk60;
        u32 unk60_words[4];
    };
    u8 unk70[0x10];
};

struct Battle269F70Entry
{
    s32 unk00;
    s16 unk04;
    u8 unk06[0x1A];
    s32 unk20;
    u8 unk24[0x4];
    s32 unk28;
    u8 unk2c[0x4];
};

struct Battle269F70Object4
{
    u8 unk00[0x94];
    s32 unk94;
    s32 unk98;
    u8 unk9c[0x14];
    u64 unkb0;
    u8 unkb8[0x8];
    u64 unkc0;
    u8 unkc8[0x8];
    u64 unkd0;
    u8 unkd8[0x3C];
    s32 unk114;
    u8 unk118[0x4];
    s32 unk11c;
    Battle269F70Registers unk120[6];
    Battle269F70Entry unk420[2];
    u8 unk480[2];
    u8 unk482[0x16];
    Battle269F70Object2* unk498;
    s32 unk49c;
    s32 unk4a0;
    u8 unk4a4[0x4];
    u64 unk4a8;
    u64 unk4b0;
    u8 unk4b8[0x1C];
    Battle269F70Object5 unk4d4[7];
    s32 unk560;
    float unk564;
    s8 unk568;
    s8 unk569;
    u8 unk56a[0x1];
    s8 unk56b;
    s8 unk56c;
};

struct Battle269F70Object2
{
    u8 unk00[0x160];
    u16 unk160;
    u8 unk162[0x1];
    u8 unk163;
    u8 unk164[0x3B08];
    s16 unk3c6c;
    s16 unk3c6e;
};

/**
 * @brief Build a packet tag for an address.
 * @param address Address.
 * @return Tag.
 */
static inline u64 make_address_tag(s32 address)
{
    return (u64)(u32)address << 32 | 0x50000000;
}

/**
 * @brief Prepare the noise filter for a display and register it as an effect.
 * @param self Noise filter.
 * @param display Display whose picture is disturbed.
 * @param file File with the two noise images.
 * @return 1 on success, otherwise 0.
 */
s32 set_up_noise_filter(Battle269F70Object4* self, Battle269F70Object2* display, void* file)
{
    if (self->unk114 == 0 || self->unk11c == 0)
    {
        return 0;
    }

    self->unk498 = display;
    self->unk480[0] = 0;
    self->unk420[0].unk04 = -1;
    self->unk480[1] = 0;
    self->unk420[1].unk04 = -1;
    void* archive = operator new(8, 103, g_btl_eff_noise_filter_cpp_name);

    if (archive != 0)
    {
        set_indexed_data((BattleIndexedData*)archive, (BattleIndexedDataBlock*)file);
    }

    if (archive == 0)
    {
        return 0;
    }

    self->unk420[0].unk28 = battle_get_indexed_entry((BattleIndexedData*)archive, 0) + 0x10;
    self->unk420[0].unk04 = 0;
    self->unk420[0].unk20 = 0;
    self->unk420[0].unk00 = 0;
    self->unk420[1].unk28 = battle_get_indexed_entry((BattleIndexedData*)archive, 1) + 0x10;
    self->unk420[1].unk04 = 0;
    self->unk420[1].unk20 = 0;
    self->unk420[1].unk00 = 0;
    operator delete(archive);

    for (s32 i = 1; i <= 4; i++)
    {
        clear_vector((LibVector4*)&self->unk120[i].unk00);
        clear_vector((LibVector4*)&self->unk120[i].unk60);
        self->unk120[i].unk00_words[3] = 0x6C050060;
        self->unk120[i].unk60_words[0] = (u32)D_678 >> 3 | 0x15000000;
        self->unk120[i].unk10 = 0x8004 | (u64)0x10000000 << 32;
        self->unk120[i].unk18 = 0xE;
        self->unk120[i].unk30 = 0;
        self->unk120[i].unk38 = 0x51;
        self->unk120[i].unk50 = 0;
        self->unk120[i].unk58 = 0x53;
    }

    s32 half_height = display->unk3c6e / 2;
    s32 half_width = display->unk3c6c / 2;
    self->unk4a0 = half_width + half_width;
    self->unk49c = half_height + half_height;
    s32 width = self->unk4a0;
    s32 height = self->unk49c;
    s64 buffer_width = (width + 63) / 64;
    s64 width_log = 1;
    s64 height_log = 1;
    s32 width_size = 2;
    s32 height_size = 2;

    while (width_size < width)
    {
        width_size *= 2;
        width_log++;
    }

    while (height_size < height)
    {
        height_size *= 2;
        height_log++;
    }

    Battle269F70Object2* screen = self->unk498;
    self->unk4a8 = buffer_width << 14 | (u32)((screen->unk160 & 0x1FF) << 5) | ((u64)screen->unk163 & 0x3F) << 20 | width_log << 26 | height_log << 30;
    self->unk4b0 = ((s64)width - 1) << 14 | 0xA | ((s64)height - 1) << 34;
    s32 handle = g_battle->app->effects->add(self, (s32)0, (s32)2);

    if (handle < 0)
    {
        return 0;
    }

    self->unk94 = 2;
    self->unk98 = handle;
    self->unkb0 = make_address_tag(self->unk11c + 0x40);
    self->unkc0 = make_address_tag(self->unk114 + 0x40);
    self->unkd0 = 0x70000000;
    FlushCache(0);

    Battle269F70Object5* entry = self->unk4d4;

    for (s32 i = 0; i < 7; i++, entry++)
    {
        s32 offset = resident_random_below(2) != 0 ? self->unk49c / 2 : 0;
        float position = self->unk49c / 4 + self->unk49c / 6 * cosf_guess(2.0f * (3.1415927f * resident_random_fraction()));
        entry->unk00 = position + offset;
        entry->unk04 = resident_random_below(2) + 1;
        float direction = resident_random_below(2) != 0 ? 1.0f : -1.0f;
        float speed = 25.0f * resident_random_fraction();
        entry->unk08 = speed * direction;
        entry->unk10 = resident_random_below(0x41) + 15;
    }

    self->unk560 = resident_sound_play(g_sound, 0x19, 0, 0, 0, 0x40, -0x1770);
    self->unk56b = 0;
    self->unk564 = 1.0f;
    self->unk569 = 0x40;
    self->unk56c = 0;
    self->unk568 = 0;
    return 1;
}

// TODO: only matches with this inline depth; I haven't worked out what the original did.
#pragma push
#pragma inline_depth(7)
/** @brief Free the buffers, stop the sound and count the filter as gone. */
BattleNoiseFilter::~BattleNoiseFilter()
{
    delete[] draw_buffer;
    draw_buffer = 0;
    delete[] upload_buffer;
    upload_buffer = 0;

    if (sound_handle != -1)
    {
        resident_sound_stop(g_sound, sound_handle, 0);
    }

    g_noise_filter_count--;
}

struct Battle26A5E0Object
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
    s8 unk69;
    s8 unk6a;
    s16 unk6c;
    s16 unk6e;
    u8 unk70[0x10];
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
    u8 unka9[0x3];
    s32 unkac;
    u8 unkb0[0x64];
    s32 unk114;
    u8 unk118[0x4];
    s32 unk11c;
    u8 unk120[0x398];
    float unk4b8;
    float unk4bc;
    float unk4c0;
    float unk4c4;
    u8 unk4c8[0x8];
    float unk4d0;
    u8 unk4d4[0x8C];
    s32 unk560;
    u8 unk564[0x6];
    s8 unk56a;
};

/**
 * @brief Construct a noise filter with random texture offsets.
 * @param self Filter to construct.
 * @return The filter.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* construct_noise_filter(Battle26A5E0Object* self)
{
    func_004F0E30(self);
    self->unk00 = (s32)D_178A90;
    self->unk60 = 0;
    self->unk61 = 0;
    self->unk63 = 0;
    self->unk66 = 0;
    self->unk69 = 0;
    self->unk6a = 0;
    self->unk6c = 0x10;
    self->unk6e = 1;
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
    self->unk00 = (s32)D_15A810;
    self->unk90 = (s32)D_15A888;
    self->unkac = (s32)D_15A898;
    self->unk6e = 0x4000;
    self->unk65 = 0;
    self->unk6c = 0x400;
    self->unk114 = (s32) operator new[](0x1400, 64, g_btl_eff_noise_filter_cpp_name);
    self->unk11c = (s32) operator new[](0x400, 65, g_btl_eff_noise_filter_cpp_name);
    self->unk4b8 = resident_random_fraction();
    self->unk4bc = resident_random_fraction();

    if (g_battle->status->unk08 & 1)
    {
        self->unk4c0 = 4.0f;
        self->unk4d0 = 2.25f;
    }
    else
    {
        self->unk4c0 = 4.0f;
        self->unk4d0 = 3.0f;
    }

    self->unk4c4 = 4.0f;
    self->unk56a = 1;
    g_noise_filter_count++;
    self->unk560 = -1;
    return self;
}
#pragma pop

/** @brief Forget the noise filters of the previous battle. */
void reset_noise_filter_count()
{
    g_noise_filter_count = 0;
}
