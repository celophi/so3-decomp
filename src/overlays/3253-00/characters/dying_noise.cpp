#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_item_effects.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3253-00/characters/frame_filter.h"
#include "overlays/3253-00/characters/noise_filter.h"

struct Battle26CDF0Object4
{
    u8 unk00[0x94];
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
    u8 unk114[0xC];
    u8 unk120;
    s8 unk121;
    u8 unk122[0x2];
    float unk124;
    float unk128;
    float unk12c;
    s32 unk130;
    Battle26CDF0Object2* unk134;
    s32 unk138;
};

struct Battle26CDF0Object2
{
    u8 unk00[0x564];
    float unk564;
    s8 unk568;
    u8 unk569[0x1];
    s8 unk56a;
    u8 unk56b[0x1];
    s8 unk56c;
};

class Battle26CDF0Object3
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C(s32 value0, s32 value1);
};

/**
 * @brief Fade the disturbed picture in, let it flicker until it is told to stop, and fade it out.
 *
 * Also switches the noise filter on and off in a fixed rhythm.
 *
 * @param self Screen filter.
 * @param unused Passed on when the filter ends.
 * @param unused2 Passed on when the filter ends.
 */
void update_dying_noise(Battle26CDF0Object4* self, s32 unused, s32 unused2)
{
    if (has_missing_bits(g_battle->status->pause_flags, self->unka8) || g_battle->status->phase >= 9)
    {
        return;
    }

    switch (self->unk108)
    {
    case 0:
        self->unkd8 = 0.0f;
        self->unk110 = 20.0f;
        self->unk100 = 0xA09090;
        self->unk130 = func_00112FE0(D_1B6624, 0x20, 0, 120, 0x6F, 0x40, -0xFA0);
        self->unk108++;
    case 1:
        float time_left = self->unk110;

        if (time_left <= 0.0f)
        {
            self->unk108++;
            s32 flicker_index = self->unk138;
            s32 entry = flicker_index % 20;
            self->unk138 = flicker_index + 1;
            self->unk128 = -1.0f;
            self->unk124 = (float)(u32)D_3DD990[entry];
            self->unk12c = (float)(u32)D_3DD9B0[entry];
            self->unk121 = 0;
        }
        else
        {
            self->unkd8 = 180.0f * (1.0f - time_left / 20.0f) / 255.0f;
        }

        break;
    case 2:
        if (self->unk120 != 0)
        {
            self->unk110 = 220.0f;
            self->unk108++;
            self->unk100 = 0xA09090;
            s32 sound = self->unk130;

            if (sound != -1)
            {
                func_001114E0(D_1B6624, sound, 100);
            }

            {
                Battle26CDF0Object2* noise = self->unk134;
                noise->unk56a = 1;
            }
        }
        else
        {
            self->unk100 = (func_0010D570(8) << 0x10) | 0xA09090;
            self->unkd8 = 0.7058824f * (0.85f + ee_abs(0.25f) * func_0010D3B0());

            if (!(self->unk128 <= 0.0f))
            {
                {
                    Battle26CDF0Object2* noise = self->unk134;
                    noise->unk56a = 1;
                }

                self->unk128 -= D_1B66B4;
            }
            else
            {
                {
                    Battle26CDF0Object2* noise = self->unk134;
                    noise->unk56a = 0;
                }
            }

            float pause_time = self->unk12c;

            if (!(pause_time <= 0.0f))
            {
                self->unk12c = pause_time - D_1B66B4;
            }
            else
            {
                s32 next_flicker = self->unk138;
                s32 next_entry = next_flicker % 20;
                self->unk138 = next_flicker + 1;
                self->unk128 = -1.0f;
                self->unk124 = (float)(u32)D_3DD990[next_entry];
                self->unk12c = (float)(u32)D_3DD9B0[next_entry];
                self->unk121 = 0;
                self->unk128 = self->unk124;
            }
        }

        break;
    case 3:
        float fade_time = self->unk110;

        if (fade_time <= 0.0f)
        {
            self->unkd8 = 0.0f;

            {
                Battle26CDF0Object2* noise = self->unk134;
                noise->unk56c = 1;
            }

            self->unk108++;
        }
        else
        {
            self->unkd8 = 225.0f * (fade_time / 220.0f) / 255.0f;
            self->unk100 = 0xA09090;
            float noise_time = self->unk110;

            if (!(noise_time < 110.0f))
            {
                Battle26CDF0Object2* noise = self->unk134;
                noise->unk564 = 1.5f * ((noise_time - 110.0f) / 110.0f);
                noise->unk568 = 1;
            }
            else
            {
                Battle26CDF0Object2* noise = self->unk134;
                noise->unk564 = 0.0f;
                noise->unk568 = 1;
            }
        }

        break;
    case 4:
        ((Battle26CDF0Object3*)self->unk94)->func_slot0C(unused, unused2);
        return;
    }

    self->unk10c += D_1B66B4;
    self->unk110 -= D_1B66B4;
}

struct Battle26DE60Object;
struct Battle26DE60Object3;
struct Battle26DE60Object4;

void func_00123230(s32 value0, s32 value1);

class Battle26D2F0Object
{
public:
    virtual void func_slot08(s32 value0);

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

    virtual void func_added94_0();

    virtual s32 func_slot94(s32 value0, s32 value1);

    u8 unk04[0x566];
    s8 unk56a;
};

struct Battle26D2F0Object2
{
    u8 unk00[0x134];
    Battle26D2F0Object* unk134;
};

/**
 * @brief Prepare the disturbed picture of a dying boss, together with its noise filter.
 * @param self Screen filter.
 * @param display Display whose picture is disturbed.
 * @param file File with the noise images.
 * @return 1 on success, otherwise 0.
 */
s32 set_up_dying_noise(Battle26D2F0Object2* self, void* display, s32 file)
{
    if (set_up_frame_filter((Battle26DE60Object4*)self, (Battle26DE60Object*)display) == 0)
    {
        return 0;
    }

    Battle26D2F0Object* new_noise = (Battle26D2F0Object*)operator new(0x570, 320, D_3E1530);

    if (new_noise != 0)
    {
        new_noise = (Battle26D2F0Object*)construct_noise_filter((Battle26A5E0Object*)new_noise);
    }

    self->unk134 = new_noise;
    Battle26D2F0Object* noise = self->unk134;

    if (noise != 0)
    {
        if (noise->func_slot94((s32)display, file) != 0)
        {
            self->unk134->unk56a = 0;
            return 1;
        }

        Battle26D2F0Object* failed_noise = self->unk134;

        if (failed_noise != 0)
        {
            failed_noise->func_slot08(1);
        }

        self->unk134 = 0;
        return 0;
    }

    return 0;
}
