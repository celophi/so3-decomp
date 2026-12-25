#include "overlays/3454-00/system/battle_app.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/characters/item_ball.h"
#include "overlays/3454-00/characters/noise_filter.h"
#include "overlays/3454-00/interface/battle_interface_input.h"
#include "overlays/3454-00/interface/camera_modes.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/interface/field_forward_read.h"
#include "overlays/3454-00/magic/item_effect_base.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/system/inline_methods.h"
#include "overlays/3454-00/system/system_init.h"

struct Battle1DDA10Object;
struct Battle1DDB40Object11;
class Battle1DDB40Object13;
class Battle1DDB40Object15;
class Battle1DDB40Object16;
class Battle1DDB40Object17;
class Battle1DDB40Object18;
class Battle1DDB40Object19;
class Battle1DDB40Object2;
class Battle1DDB40Object20;
class Battle1DDB40Object21;
class Battle1DDB40Object24;
class Battle1DDB40Object25;
class Battle1DDB40Object27;
class Battle1DDB40Object28;
class Battle1DDB40Object29;
struct Battle1DDB40Object32;
struct Battle1DDB40Object33;
struct Battle1DDB40Object4;
class Battle1DDB40Object6;
class Battle1DDB40Object7;
class Battle1DDB40Object8;
struct Battle1DEA00Object14;
class Battle1DEA00Object5;
struct Battle1DF0A0Object;
struct Battle1DF2F0Object;
struct Battle1DF340Object;
struct Battle1DF530Object;
struct Battle1DF580Object6;
struct Battle1E0E20Object3;
struct Battle220A60Object2;
struct Battle24F580Object2;
struct Battle251450Object3;
struct Battle3779B0Object;

extern u8 D_15BC50[];
extern s8 D_1B6518;
extern s32 D_1B654C;
extern s32 D_1B6624;
extern void* D_1B663C;
extern Battle1DDA10Object* D_1B6650;
extern BootTrackPool<BootPooledFloatCurveTrack>* g_float_curve_track_pool;
extern BootTrackPool<BootPooledFloatQuaternionTrack>* g_float_quaternion_track_pool;
extern BootTrackPool<BootPooledFloatTrack>* g_float_track_pool;
extern s32 g_particle_grid_ground;
extern BootTrackPool<BootPooledQuaternionCurveTrack>* g_quaternion_curve_track_pool;
extern BootTrackPool<BootPooledQuaternionTrack>* g_quaternion_track_pool;
extern s32 g_shadow_caster_ground;
extern BootTrackPool<BootPooledSlerpQuaternionTrack>* g_slerp_quaternion_track_pool;
extern BootTrackPool<BootPooledVectorCurveTrack>* g_vector_curve_track_pool;
extern BootTrackPool<BootPooledVectorTrack>* g_vector_track_pool;

s32 func_00100B00(u32 value0, s32 value1);

void func_001010D0(s32 value0, s32 value1, s32 value2);

s32 func_0010CAA0(s32 value0);

void func_0010DB10(s32 value0, s32 value1);

void func_0010EA70(s32 value0, s32 value1, float value2, float value3);

void func_001106B0(s32 value0, s32 value1);

void func_00113A10(s32 value0);

void func_0011DE00(s32 value0, s32 value1, s32 value2);

s32 func_0011DF00(s32 value0);

void func_0011ECD0(s32 value0);

void func_0012FB90(void* object0, s32 value1);

s32 func_00139700(s32 value0, s32 value1);

void func_003F4DE0(void* object0);

u8 func_00464E40(FieldRuntime* runtime);

s32 func_00465F20(s32 value0, u16 value1, u16 value2, float value3, float value4, float value5);

void func_004D6660(void* object0);

void func_004D66B0(void* object0, s32 value1);

void func_004D7590(void* object0, s16 value1);

void func_004D8AC0();

void func_004DCFA0(void* object0);

void func_004DCFF0(void* object0, s32 value1);

void func_004DD830(void* object0, s32 value1, void* object2);

void func_004DF890(void* object0, s16 value1, s16 value2, s16 value3, s16 value4, s16 value5);

void func_004E03C0(void* object0, s16 value1, s16 value2, s16 value3);

void func_004E09B0(void* object0, s32 value1);

void func_004E0BC0(s32 value0, s32 value1, s32 value2, float value3, float value4);

s32 func_004E0E60(void* object0);

struct WordSetterOwnertext_001DD3C0
{
    u8 unk00[0x70];
    u32 unk70;
};

struct WordGetterOwnertext_001DD3C0
{
    u8 unk00[0xD58];
    u32 unkd58;
};

/** Partial receiver with three aligned quadword slots and a ready byte at 0x50. */
struct QuadwordSetterOwnertext_001DD3C0
{
    u8 unk00[0x20];
    unsigned __int128 slots[3];
    u8 ready;
};

struct BattleChecksumState
{
    u8 pad00[0x70];
    s16 unk70;
    s16 unk72;
    s16 unk74;
    s16 unk76;
    s16 unk78;
    s16 unk7A;
    s16 unk7C;
    s16 unk7E;
    s16 unk80;
    u8 pad82[0x22];
    u32 checksumA4;
    u32 checksumA8;
    u32 checksumAC;
    u32 checksumB0;
};

struct BattleCheckedWordState
{
    u8 pad00[0x34];
    u32 unk34;
    u32 unk38;
    u32 unk3c;
    u32 unk40;
    u32 unk44;
    u32 unk48;
    u32 unk4c;
    u32 unk50;
    u32 unk54;
    u32 unk58;
    u32 unk5c;
    u32 unk60;
    u8 pad64[0x30];
    u32 unk94;
    u32 unk98;
    u32 unk9c;
    u32 unka0;
    u8 pada4[4];
    u32 unka8;
};

/**
 * @brief Report the default list kind of the pads, which is the update list.
 * @return Always zero.
 */
s32 BattlePads::get_default_list_kind()
{
    return 0;
}

class Battle1DD410Object
{
public:
    virtual void func_slot08(s32 value0);
};

/**
 * @brief Delete a list object through its virtual destructor.
 * @param self Object, or null.
 */
void delete_list_object(Battle1DD410Object* self)
{
    if (self != 0)
    {
        self->func_slot08(1);
    }
}

struct Battle1DD440Object
{
    s32 unk00;
};

/**
 * @brief Take a list object out of its list and destroy it.
 * @param self Object, or null.
 * @param should_free Free the storage when positive.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* destroy_list_object(Battle1DD440Object* self, s16 should_free)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15BE60;
        lib_object_detach_owner(self);

        if (self != 0)
        {
            self->unk00 = (s32)D_15BE50;

            if (self != 0)
            {
                self->unk00 = (s32)D_15BE40;
            }
        }

        if (should_free > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/**
 * @brief Draw nothing; the version for list objects that have nothing to draw.
 * @param object Object; unused.
 */
void render_list_object(void* object)
{
}

/**
 * @brief Allow or forbid a pad to vibrate.
 * @param pads Battle pads; unused.
 * @param port Pad port.
 * @param is_enabled Whether it may vibrate.
 */
void set_pad_vibration_enabled(s32 pads, s32 port, s32 is_enabled)
{
    resident_pad_set_vibration_enabled(g_input_system, port, is_enabled);
}

/**
 * @brief Fade one motor of a pad from one strength to another.
 * @param self Battle pads.
 * @param index Pad.
 * @param motor_index Motor.
 * @param start_level Strength at the start, limited to 0 to 255.
 * @param end_level Strength at the end, limited to 0 to 255.
 * @param duration Duration.
 * @return The pad's new vibration number.
 */
u32 start_pad_motor_fade(BattlePads* self, s32 index, s32 motor_index, s32 start_level, s32 end_level, s32 duration)
{
    BattlePad* pad = &self->pads[index];
    BattlePadMotor* motor = &pad->motors[motor_index];

    if (start_level > 0xFF)
    {
        start_level = 0xFF;
    }
    else if (start_level < 0)
    {
        start_level = 0;
    }

    if (end_level > 0xFF)
    {
        end_level = 0xFF;
    }
    else if (end_level < 0)
    {
        end_level = 0;
    }

    motor->level = start_level;
    motor->start_level = start_level;
    motor->end_level = end_level;
    motor->elapsed = 0;
    motor->duration = duration;
    return pad->vibration_id = (pad->vibration_id + 1) & 0x7FFFFFFF;
}

/**
 * @brief Advance a motor by a step and work out its level.
 * @param motor Motor.
 * @param step Elapsed frames.
 */
static inline void advance_motor(BattlePadMotor* motor, s32 step)
{
    if (motor->elapsed < motor->duration)
    {
        s16 duration = motor->duration;
        s16 elapsed = motor->elapsed + step;

        if (elapsed >= duration)
        {
            elapsed = duration;
        }

        motor->level = motor->start_level + elapsed * (motor->end_level - motor->start_level) / duration;
        motor->elapsed = elapsed;
        motor->duration = duration;
    }
}

/** @brief Read both pads and advance their motors. The motors stop while the battle is paused, and after six seconds. */
void BattlePads::update()
{
    BattlePad* pad = pads;
    s32 step = (s16)(s32)g_battle->frame_ticks;
    bool stopped = false;
    u8 flags = g_battle->status->pause_flags;

    if (flags & 0xB)
    {
        stopped = true;
    }

    if (!(flags & 8))
    {
        func_00464E40(g_field_runtime);
    }

    for (s32 slot = 0; slot < 2; slot++, pad++)
    {
        s16 levels[2];
        pad->held = resident_pad_get_held(g_input_system, slot);
        pad->held_since_clear = resident_pad_get_held_since_clear(g_input_system, slot);
        pad->pressed = resident_pad_get_pressed(g_input_system, slot);
        pad->repeated = resident_pad_get_repeated(g_input_system, slot);
        resident_pad_get_sticks(g_input_system, slot, &pad->right_x, &pad->right_y, &pad->left_x, &pad->left_y);
        resident_pad_clear_latched(g_input_system, slot);

        if (stopped)
        {
            levels[0] = 0;
            levels[1] = 0;
        }
        else
        {
            BattlePadMotor* motor = pad->motors;

            for (s32 i = 0; i < 2; i++, motor++)
            {
                advance_motor(motor, step);
                levels[i] = motor->level;
            }

            if (levels[0] > 0)
            {
                levels[0] = 1;
            }
            else
            {
                levels[0] = 0;
            }

            if (levels[0] > 0 || levels[1] > 0)
            {
                pad->vibration_time += (s16)step;

                if (pad->vibration_time >= 360)
                {
                    for (s32 i = 0; i < 2; i++)
                    {
                        levels[i] = 0;
                        pad->motors[i].level = 0;
                        pad->motors[i].start_level = 0;
                        pad->motors[i].end_level = 0;
                    }
                }
            }
            else
            {
                pad->vibration_time = 0;
            }
        }

        resident_pad_set_vibration(g_input_system, slot, levels[0], levels[1]);
    }
}

struct Battle1DD800Object
{
    s32 unk00;
};

/**
 * @brief Stop the vibration of both pads, then destroy the battle pads.
 * @param self Battle pads, or null.
 * @param should_free Free the storage when positive.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* destroy_battle_pads(Battle1DD800Object* self, s16 should_free)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15BC50;

        for (s32 port = 0; port < 2; port++)
        {
            resident_pad_set_vibration(g_input_system, port, 0, 0);
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_15BE60;
            lib_object_detach_owner(self);

            if (self != 0)
            {
                self->unk00 = (s32)D_15BE50;

                if (self != 0)
                {
                    self->unk00 = (s32)D_15BE40;
                }
            }
        }

        if (should_free > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle1DD8D0Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    u8 unk14[16];
    s32 unk24;
    u8 unk28[0x40];
    s32 unk68;
};

/**
 * @brief Construct the battle pads with no buttons held; every button passes the masks.
 * @param self Storage.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* construct_battle_pads(Battle1DD8D0Object* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_15BE50;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_15BE60;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15BC50;
    memset(self->unk14, 0, 0x88);
    self->unk24 = -1;
    self->unk68 = -1;
    return self;
}

struct Battle1DDA10Object
{
    u8 unk0[0x12E0];
    u16 unk12e0;
    u8 unk12e2[0x298A];
    s16 unk3c6c;
    s16 unk3c6e;
    u8 unk3c70[0x8];
    u32 unk3c78;
};

struct Battle1DDA10Object2
{
    u8 unk00[0x60];
};

/**
 * @brief Fill the video memory behind the frame buffers with zeros, 256 KiB at a time.
 * @param self Battle app that allocates the zeros.
 * TODO: My guess is that this only covers the display's own buffers, from the count it reads there.
 */
void clear_video_memory(void* self)
{
    Battle1DDA10Object2 load_image;
    func_0011DE00(D_1B65F0, 0, 0);
    s32 pixels = allocate_low_block((Battle1DF530Object*)self, 0x40000, 0x80);
    func_00121FE0(0);

    if (pixels != 0)
    {
        if (D_1B6650 != 0)
        {
            memset((void*)pixels, 0, 0x40000);
            s32 page_count = (D_1B6650->unk3c78 >> 5) + 1;

            for (s32 page = 0; page < page_count; page++)
            {
                s32 address = (page * 0x10000) >> 6;

                if (page * 0x10000 < 0)
                {
                    s32 rounded_address = page * 0x10000;
                    rounded_address += 0x3F;
                    address = rounded_address >> 6;
                }

                func_0012F868(&load_image, (s16)address, 4, 1, 0, 0, 0x100, 0x100);
                func_00121FE0(0);
                func_0012FB90(&load_image, pixels);
                func_0011DE00(D_1B65F0, 0, 0);
            }
        }

        func_00139928(pixels);
    }
}

struct Battle1DDB40Object
{
    u8 unk00[0x34C];
    float unk34c;
};

struct Battle1DDB40Object30Bits1e4
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle1DDB40Object30
{
    u8 unk00[0x14];
    s32 unk14;
    u8 unk18[0x4];
    s32 unk1c[3];
    s32 unk28[3];
    s32 unk34[10];
    void* unk5c;
    Battle1DDB40Object27* unk60;
    Battle1DDB40Object25* unk64;
    u8 unk68[0x4];
    Battle1DDB40Object21* unk6c;
    Battle1DDB40Object20* unk70;
    Battle1DDB40Object19* unk74;
    Battle1DDB40Object15* unk78;
    Battle1DDB40Object2* unk7c;
    u8 unk80[0x30];
    s32 unkb0;
    BattleEffectManager* unkb4;
    Battle1DDB40Object13* unkb8;
    u8 unkbc[0x4];
    Battle1DDB40Object17* unkc0;
    Battle1DDB40Object29* unkc4;
    Battle1DDB40Object11* unkc8[3];
    void* unkd4;
    Battle1DDB40Object6* unkd8;
    void* unkdc;
    Battle1DDB40Object28* unke0;
    Battle1DDB40Object18* unke4;
    Battle1DDB40Object16* unke8;
    u8 unkec[0xC];
    Battle1DDB40Object8* unkf8;
    Battle1DDB40Object24* unkfc;
    u8 unk100[0x4];
    void* unk104;
    Battle1DDB40Object7* unk108;
    void* unk10c;
    u8 unk110[0x4];
    s32 unk114;
    u8 unk118[0xBC];
    float unk1d4;
    u8 unk1d8[0xC];
    union
    {
    u8 unk1e4;
    Battle1DDB40Object30Bits1e4 unk1e4_bits;
    };
};

class Battle1DDB40Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

struct Battle1DDB40Object3Bits2c
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 3;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle1DDB40Object3
{
    u8 unk00[0x8];
    Battle1DDB40Object32* unk08;
    Battle1DDB40Object33* unk0c;
    BattleData_10* unk10;
    u8 unk14[0x18];
    union
    {
    u8 unk2c;
    Battle1DDB40Object3Bits2c unk2c_bits;
    };
    u8 unk2d[0x3B];
    Battle1DDB40Object4* unk68;
};

struct Battle1DDB40Object4
{
    u8 unk00[0x7];
    u8 unk07;
    u8 unk08[0x78];
    void* unk80;
    u8 unk84[0x4];
    s32 unk88;
    void* unk8c;
    void* unk90;
    void* unk94;
    void* unk98;
    u8 unk9c[0x44];
    s32 unke0;
    s32 unke4;
    s32 unke8;
    s32 unkec;
    u8 unkf0[0x24];
    void* unk114;
};

class Battle1DDB40Object20
{
public:
    u8 unk00[0x10];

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

    virtual void func_slot30(s32 value0);
};

class Battle1DDB40Object6
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

class Battle1DDB40Object7
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

class Battle1DDB40Object8
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

struct Battle1DDB40Object11Base
{
    u8 unk00[0x20];
};

struct Battle1DDB40Object11Base20
{
    u8 unk20[1];
};

struct Battle1DDB40Object11 : public Battle1DDB40Object11Base, public Battle1DDB40Object11Base20
{
};

class Battle1DDB40Object12
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

class Battle1DDB40Object13
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

struct Battle1DDB40Object14
{
    u8 unk00[0x90];
    s32 unk90;
};

class Battle1DDB40Object15
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x3C];
    void* unk40;
};

class Battle1DDB40Object16
{
public:
    u8 unk00[0xC];

    virtual void func_slot08(s32 value0);
};

class Battle1DDB40Object17
{
public:
    u8 unk00[0xC];

    virtual void func_slot08(s32 value0);
};

class Battle1DDB40Object18
{
public:
    u8 unk00[0x8];

    virtual void func_slot08(s32 value0);
};

class Battle1DDB40Object19
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

class Battle1DDB40Object21
{
public:
    u8 unk00[0x10];

    virtual void func_slot08(s32 value0);
};

class Battle1DDB40Object22
{
public:
    u8 unk00[0x3C7C];
    s32 unk3c7c;
    u8 unk3c80[0x28C];

    virtual void func_slot08(s32 value0);
};

struct Battle1DDB40Object23
{
    u8 unk00[0x8B8];
    s32 unk8b8;
};

struct Battle1DDB40Object36
{
    u8 unk00[0xC4];
};

struct Battle1DDB40Object32
{
    Battle1DDB40Object36 unk00[1];
};

struct Battle1DDB40Object37
{
    u8 unk00[0x114];
};

struct Battle1DDB40Object33
{
    Battle1DDB40Object37 unk00[1];
};

class Battle1DDB40Object24
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

class Battle1DDB40Object25
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

struct Battle1DDB40Object26
{
    s32 unk00[1];
};

struct Battle1DDB40Object31
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
};

class Battle1DDB40Object27
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

class Battle1DDB40Object28
{
public:
    u8 unk00[0x54];

    virtual void func_slot08(s32 value0);
};

class Battle1DDB40Object29
{
public:
    u8 unk00[0x54];

    virtual void func_slot08(s32 value0);
};

s32 func_00100AC0(u32 value0, s32 value1);

void func_004DF6E0(void* object0, u8 value1, u8 value2, u8 value3, u8 value4);

/**
 * @brief Empty a renderer's draw lists.
 * @param renderer Renderer.
 */
static inline void reset_queue(LibRenderer* renderer)
{
    renderer->list_counts[0] = 0;
    renderer->list_counts[1] = 0;
    renderer->visible_count = 0;
}

/**
 * @brief Take the battle apart: delete every manager, copy the party's records back, free the memory and start the
 *        next program. A tutorial or versus battle keeps the party as it was before.
 * @param self Battle app.
 */
void end_battle(Battle1DDB40Object30* self)
{
    Battle1DDB40Object31 heap_allocations;
    func_001106B0((s32)(*(Battle1DDB40Object**)&D_1B65F8), 0);
    Battle1DDB40Object2* occlusion_fader = self->unk7c;

    if (occlusion_fader != 0)
    {
        func_004D65C0(occlusion_fader);
        self->unk7c->func_slot10();
        self->unk7c = 0;
    }

    Battle1DDB40Object4* status = ((Battle1DDB40Object3*)g_battle)->unk68;
    ((LibRenderer*)g_renderer)->set_next_list(0);
    self->unk70->func_slot30(0);
    func_004D6660(g_update_list);
    Battle1DDB40Object6* disc_error = self->unkd8;

    if (disc_error != 0)
    {
        func_004D65C0(disc_error);
        self->unkd8->func_slot10();
        self->unkd8 = 0;
    }

    Battle1DDB40Object7* tutorial = self->unk108;

    if (tutorial != 0)
    {
        func_004D65C0(tutorial);
        self->unk108->func_slot10();
        self->unk108 = 0;
    }

    Battle1DDB40Object8* pads = self->unkf8;

    if (pads != 0)
    {
        func_004D65C0(pads);
        self->unkf8->func_slot10();
        self->unkf8 = 0;
    }

    void* item_effects = (void*)self->unk114;

    if (item_effects != 0)
    {
        release_item_effect_data((Battle3779B0Object*)item_effects);
        func_00100B40(item_effects);
    }

    self->unk114 = 0;

    for (s32 pass = 0; pass < 2; pass++)
    {
        func_0011ECD0(D_1B65F4);
    }

    bool keeps_party_changes = 1;

    if (((Battle1DDB40Object3*)g_battle)->unk2c_bits.bit2 != 0 || ((Battle1DDB40Object3*)g_battle)->unk2c_bits.bit7 != 0)
    {
        // TODO: the volatile read is only there to make the pointer load again; I haven't found the original reason.
        BattleData_10* saved_values = (*(Battle1DDB40Object3* volatile*)&((Battle1DDB40Object3*)g_battle))->unk10;
        memcpy((void*)(saved_values->unk00 + (saved_values->unk04 ^ 0x4E92)), self->unk10c, 0x18);
        func_00100B40(self->unk10c);
        self->unk10c = 0;
        func_003F4DE0((void*)(func_00101440(func_00101290(func_0010D8E0()), 6) + 4));
        keeps_party_changes = 0;
    }

    for (s32 layer = 0; layer < 3; layer++)
    {
        g_field_runtime->remove_display_object((LibTransformOwner*)(Battle1DDB40Object11Base20*)self->unkc8[layer]);
        Battle1DDB40Object11* layer_container = self->unkc8[layer];

        if (layer_container != 0)
        {
            ((Battle1DDB40Object12*)layer_container->unk20)->func_slot10();
            self->unkc8[layer] = 0;
        }
    }

    func_00100B40(self->unkd4);
    self->unkd4 = 0;

    delete g_field_runtime;

    g_field_runtime = (FieldRuntime*)0;
    Battle1DDB40Object13* sequencers = self->unkb8;

    if (sequencers != 0)
    {
        func_004D65C0(sequencers);
        self->unkb8->func_slot10();
        self->unkb8 = 0;
    }

    resident_input_attach_display((ResidentInputSystem*)D_1B65F0, (void*)self->unk14, 0);
    func_004DAFE0((*(Battle1DDB40Object14**)&D_1B6628), 0, 0, 0, 0, 2, 0xFFFFFF);
    ((LibRenderer*)g_renderer)->blur_pass->enabled = 0;
    ((LibRenderer*)g_renderer)->glow_pass->enabled = 0;
    func_004D65C0(self->unk78->unk40);
    Battle1DDB40Object15* camera = self->unk78;

    if (camera != 0)
    {
        func_004D65C0(camera);
        self->unk78->func_slot10();
        self->unk78 = 0;
    }

    (*(Battle1DDB40Object14**)&D_1B6628)->unk90 = 0;
    Battle1DDB40Object16* hit_marks = self->unke8;

    if (hit_marks != 0)
    {
        hit_marks->func_slot08(1);
    }

    self->unke8 = 0;
    Battle1DDB40Object17* tail_lines = self->unkc0;

    if (tail_lines != 0)
    {
        tail_lines->func_slot08(1);
    }

    self->unkc0 = 0;
    Battle1DDB40Object18* clut_changer = self->unke4;

    if (clut_changer != 0)
    {
        clut_changer->func_slot08(1);
    }

    self->unke4 = 0;
    func_00100B40(status->unk114);
    status->unk114 = 0;
    func_00100B40(status->unk98);
    status->unk98 = 0;
    func_00100B40(status->unk8c);
    status->unk8c = 0;
    func_00100B40(status->unk90);
    status->unk90 = 0;
    func_00100B40(status->unk94);
    status->unk94 = 0;
    func_00100B40(status->unk80);
    status->unk80 = 0;
    destroy_effect_manager(self->unkb4, 1);
    self->unkb4 = 0;

    if ((s32)D_1B663C != 0x70000000)
    {
        func_00100B40(D_1B663C);
    }

    D_1B663C = 0;
    Battle1DDB40Object19* actor_limiter = self->unk74;

    if (actor_limiter != 0)
    {
        func_004D65C0(actor_limiter);
        self->unk74->func_slot10();
        self->unk74 = 0;
    }

    Battle1DDB40Object20* characters = self->unk70;

    if (characters != 0)
    {
        characters->func_slot08(1);
    }

    self->unk70 = 0;
    Battle1DDB40Object21* stage_holder = self->unk6c;

    if (stage_holder != 0)
    {
        stage_holder->func_slot08(1);
    }

    self->unk6c = 0;
    hand_over_field_files((Battle251450Object3*)self->unkfc);

    for (s32 pass2 = 0; pass2 < 2; pass2++)
    {
        func_0011ECD0(D_1B65F4);
    }

    if (((Battle1DDB40Object22*)D_1B6650) != 0)
    {
        ((Battle1DDB40Object22*)D_1B6650)->func_slot08(1);
    }

    ((Battle1DDB40Object22*)D_1B6650) = 0;
    s32 previous_heap = func_00100C80(0);
    Battle1DDB40Object22* display = (Battle1DDB40Object22*)func_00100AC0(0x3F10, 0);

    if (display != 0)
    {
        display = (Battle1DDB40Object22*)func_004E0E60(display);
    }

    ((Battle1DDB40Object22*)D_1B6650) = display;
    func_00121FE0(0);

    if (((Battle1DDB40Object22*)D_1B6650) != 0)
    {
        func_004E09B0(((Battle1DDB40Object22*)D_1B6650), 2);
        ((Battle1DDB40Object22*)D_1B6650)->unk3c7c = 0;
        func_004E0BC0((s32)((Battle1DDB40Object22*)D_1B6650), 1, -1, 1.0f, 1.0f);
        func_004DF890(((Battle1DDB40Object22*)D_1B6650), 0, 640, 0xE0, 2, 0x31);
        func_004E03C0(((Battle1DDB40Object22*)D_1B6650), 0, 640, 0xE0);
        func_004DF6E0(((Battle1DDB40Object22*)D_1B6650), 0, 0, 0, 0x7F);
        func_004DCEA0(((Battle1DDB40Object22*)D_1B6650), 0, 0);
        func_004DCFA0(((Battle1DDB40Object22*)D_1B6650));
    }

    func_00100C80(previous_heap);
    D_1B6684 = 0;
    s32 field_heap = self->unkb0;

    if (field_heap != 0)
    {
        func_00113A10(field_heap);
    }

    Battle1DDB40Object23* field_resources = (Battle1DDB40Object23*)func_00101440(func_00101290(func_0010D8E0()), 5);
    void* field_buffer = (void*)field_resources->unk8b8;

    if (field_buffer != 0)
    {
        func_00100B40(field_buffer);
        field_resources->unk8b8 = 0;
    }

    s32 field_heap_allocation = status->unk88;

    if (field_heap_allocation != 0)
    {
        func_00139928(field_heap_allocation);
        status->unk88 = 0;
    }

    clear_video_memory(self);

    Battle1DDB40Object36* party_records = ((Battle1DDB40Object3*)g_battle)->unk08->unk00;
    Battle1DDB40Object37* party_equipment = ((Battle1DDB40Object3*)g_battle)->unk0c->unk00;

    for (s32 member = 0; member < 3; member++)
    {
        s32 record = self->unk1c[member];

        if (record != 0 && self->unk28[member] != 0)
        {
            if (keeps_party_changes)
            {
                memcpy(party_records, (void*)record, 0xC4);
                memcpy(party_equipment, (void*)self->unk28[member], 0x114);
            }

            func_00100B40((void*)self->unk1c[member]);
            self->unk1c[member] = 0;
            func_00100B40((void*)self->unk28[member]);
            self->unk28[member] = 0;
        }

        party_records++;
        party_equipment++;
    }

    for (s32 enemy = 0; enemy < 8; enemy++)
    {
        func_00100B40((void*)self->unk34[enemy]);
        self->unk34[enemy] = 0;
    }

    Battle1DDB40Object24* field_file_reader = self->unkfc;

    if (field_file_reader != 0)
    {
        func_004D65C0(field_file_reader);
        self->unkfc->func_slot10();
        self->unkfc = 0;
    }

    Battle1DDB40Object25* file_reader = self->unk64;

    if (file_reader != 0)
    {
        func_004D65C0(file_reader);
        self->unk64->func_slot10();
        self->unk64 = 0;
    }

    release_float_track_pool(g_float_track_pool);
    release_vector_track_pool(g_vector_track_pool);
    release_slerp_quaternion_track_pool(g_slerp_quaternion_track_pool);
    release_float_curve_track_pool(g_float_curve_track_pool);
    release_vector_curve_track_pool(g_vector_curve_track_pool);
    release_float_quaternion_track_pool(g_float_quaternion_track_pool);
    release_quaternion_curve_track_pool(g_quaternion_curve_track_pool);
    release_packed_quaternion_track_pool(g_quaternion_track_pool);
    u8 outcome = status->unk07 & 7;

    if (((Battle1DDB40Object3*)g_battle)->unk2c_bits.bit6 != 0 && outcome == 2)
    {
        outcome = 1;
    }

    Battle1DDB40Object26* heap_allocation_list = (Battle1DDB40Object26*)&heap_allocations;
    heap_allocations.unk00 = status->unke0;
    heap_allocations.unk04 = status->unke4;
    heap_allocations.unk08 = status->unke8;
    heap_allocations.unk0c = status->unkec;
    func_00100B40(((Battle1DDB40Object3*)g_battle));
    ((Battle1DDB40Object3*)g_battle) = 0;
    func_00100B40(self->unk5c);
    self->unk5c = 0;
    func_00121FE0(0);

    for (s32 pass3 = 0; pass3 < 10; pass3++)
    {
        func_0011ECD0(D_1B65F4);
    }

    reset_queue(((LibRenderer*)g_renderer));
    func_00121FE0(0);
    Battle1DDB40Object27* decompressor = self->unk60;

    if (decompressor != 0)
    {
        func_004D65C0(decompressor);
        self->unk60->func_slot10();
        self->unk60 = 0;
    }

    if (((Battle1DDB40Object22*)D_1B6650) != 0)
    {
        ((Battle1DDB40Object22*)D_1B6650)->func_slot08(1);
    }

    ((Battle1DDB40Object22*)D_1B6650) = 0;
    g_payload_heap = 0;
    g_override_packet_heap = 0;
    func_00100C80(0);
    Battle1DDB40Object22* second_display = (Battle1DDB40Object22*)func_00100AC0(0x3F10, 0);

    if (second_display != 0)
    {
        second_display = (Battle1DDB40Object22*)func_004E0E60(second_display);
    }

    ((Battle1DDB40Object22*)D_1B6650) = second_display;
    func_00121FE0(0);

    if (((Battle1DDB40Object22*)D_1B6650) != 0)
    {
        func_004E09B0(((Battle1DDB40Object22*)D_1B6650), 2);
        ((Battle1DDB40Object22*)D_1B6650)->unk3c7c = 0;
        func_004E0BC0((s32)((Battle1DDB40Object22*)D_1B6650), 1, -1, 1.0f, 1.0f);
        func_004DF890(((Battle1DDB40Object22*)D_1B6650), 0, 640, 0xE0, 2, 0x31);
        func_004E03C0(((Battle1DDB40Object22*)D_1B6650), 0, 640, 0xE0);
        func_004DF6E0(((Battle1DDB40Object22*)D_1B6650), 0, 0, 0, 0x7F);
        func_004DCEA0(((Battle1DDB40Object22*)D_1B6650), 0, 0);
        func_004DCFA0(((Battle1DDB40Object22*)D_1B6650));
    }

    Battle1DDB40Object28* packet_heap = self->unke0;

    if (packet_heap != 0)
    {
        packet_heap->func_slot08(1);
    }

    self->unke0 = 0;

    for (s32 heap_index = 0; heap_index < 4; heap_index++)
    {
        s32 heap_allocation = heap_allocation_list->unk00[heap_index];

        if (heap_allocation != 0)
        {
            func_00139928(heap_allocation);
        }
    }

    s32 next_program = pass_files_to_next_program((Battle1DF580Object6*)self, outcome);

    for (s32 pass4 = 0; pass4 < 3; pass4++)
    {
        func_0011ECD0(D_1B65F4);
    }

    Battle1DDB40Object29* last_member = self->unkc4;

    if (last_member != 0)
    {
        last_member->func_slot08(1);
    }

    self->unkc4 = 0;
    func_00100B40(self->unk104);
    self->unk104 = 0;
    func_00100BE0(self->unkdc);
    self->unkdc = 0;

    if (self->unk1e4_bits.bit1 != 0)
    {
        func_003F5E00((void*)func_00101440(func_00101290(func_0010D8E0()), 7));
    }

    g_link_ground = 0;
    D_1B65AC = 0;
    g_shadow_caster_ground = 0;
    D_1B654C = 0;
    g_particle_grid_ground = 0;
    (*(Battle1DDB40Object**)&D_1B65F8)->unk34c = self->unk1d4;
    ((LibRenderer*)g_renderer)->unk40ce = 1;
    ((LibRenderer*)g_renderer)->unk40cc = 0;
    g_single_payload_lists = 0;

    if (((Battle1DDB40Object22*)D_1B6650) != 0)
    {
        ((Battle1DDB40Object22*)D_1B6650)->func_slot08(1);
    }

    ((Battle1DDB40Object22*)D_1B6650) = 0;
    func_001010D0(func_0010D8E0(), next_program, 1);
}

struct Battle1DE5F0Object
{
    u8 unk00[0x10];
    s32 unk10;
};

/**
 * @brief Destroy an update list.
 * @param self List, or null.
 * @param should_free Free the storage when positive.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* destroy_update_list(Battle1DE5F0Object* self, s16 should_free)
{
    if (self != 0)
    {
        self->unk10 = (s32)D_15BE00;
        func_004D7590(self, 0);

        if (should_free > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

#pragma push
#pragma inline_depth(6)
/** @brief Destroy the command list. */
FieldActorCommandList::~FieldActorCommandList()
{
}
#pragma pop

/**
 * @brief Set the list that runs after this one.
 * @param object Command list.
 * @param next_list Next list, or zero.
 */
void set_next_command_list(void* object, u32 next_list)
{
    WordSetterOwnertext_001DD3C0* list = (WordSetterOwnertext_001DD3C0*)object;
    list->unk70 = next_list;
}

struct Battle1DE6C0ObjectBits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle1DE6C0Object
{
    u8 unk00[0x2C];
    union
    {
    u8 unk2c;
    Battle1DE6C0ObjectBits2c unk2c_bits;
    };
    u8 unk2d[0x27];
    float unk54;
    float unk58;
    u8 unk5c[0xC];
    BattleStatus* unk68;

    BattleStatus* get_unk68() const
    {
    return unk68;
    }
};

struct Battle1DE6C0Object5Bits1e4
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

struct Battle1DE6C0Object5
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0xC];
    void* unk14;
    u8 unk18[0x60];
    BattleCamera* unk78;
    u8 unk7c[0xA4];
    u8 unk120[176];
    float unk1d0;
    u8 unk1d4[0x10];
    union
    {
    u8 unk1e4;
    Battle1DE6C0Object5Bits1e4 unk1e4_bits;
    };
};

struct Battle1DE6C0Object2
{
    u8 unk00[0x90];
    s32 unk90;
};

/**
 * @brief Run the battle's frames until its phase says that it is over. While the battle is paused, the range of
 *        positional sounds shrinks.
 * @param self Battle app.
 */
void run_battle_loop(Battle1DE6C0Object5* self)
{
    s32 pause_flags;
    float current_range;
    float lowest_range;
    float range_step;
    float sound_range;
    float highest_range;
    float range_step2;
    s32 scene_camera;
    s32 frame2;
    float frame_time;
    float frame_step;

    do
    {
        pause_flags = ((Battle1DE6C0Object*)g_battle)->get_unk68()->requested_pause_flags;
        ((Battle1DE6C0Object*)g_battle)->unk68->pause_flags = pause_flags;
        current_range = self->unk1d0;

        if (pause_flags & 0x2B)
        {
            self->unk1e4_bits.bit2 = 1;

            if (((Battle1DE6C0Object*)g_battle)->unk2c_bits.bit7 != 0)
            {
                lowest_range = 1200.0f;
                range_step = 300.0f;
            }
            else
            {
                lowest_range = 220.0f;
                range_step = 100.0f;
            }

            sound_range = current_range;
            sound_range -= range_step * ((Battle1DE6C0Object*)g_battle)->unk58;

            if (sound_range <= lowest_range)
            {
                sound_range = lowest_range;
            }
        }
        else
        {
            self->unk1e4_bits.bit2 = 0;

            if (((Battle1DE6C0Object*)g_battle)->unk2c_bits.bit7 != 0)
            {
                highest_range = 6500.0f;
                range_step2 = 900.0f;
            }
            else
            {
                highest_range = 2000.0f;
                range_step2 = 400.0f;
            }

            sound_range = current_range + range_step2 * ((Battle1DE6C0Object*)g_battle)->unk58;

            if (!(sound_range < highest_range))
            {
                sound_range = highest_range;
            }
        }

        if (sound_range != self->unk1d0)
        {
            func_0010EA70(D_1B65F8, (s32)self->unk78->camera, 515.0f, sound_range);
            self->unk1d0 = sound_range;
        }

        s32 frame = self->unk04;
        func_004DD830(self->unk14, frame, D_1B65DC);
        self->unk04++;
        func_004D8AC0();
        ((LibRenderer*)g_renderer)->begin_frame();
        scene_camera = (*(Battle1DE6C0Object2**)&D_1B6628)->unk90;

        if (scene_camera != 0)
        {
            vu0_multiply_matrix_output_first(self->unk120, (void*)(scene_camera + 0x300), (void*)(scene_camera + 0x2C0));
            ee_transpose_matrix(self->unk120, self->unk120);
        }

        g_update_list->update_nodes();
        func_00121FE0(0);
        func_0011ECD0(D_1B65F4);
        frame2 = self->unk04;
        func_004DCFF0(self->unk14, frame2);
        *(s32*)0x10000000 = 0;
        frame_time = func_0011DF00(D_1B65F0);

        if (!(frame_time <= 4.0f))
        {
            frame_time = 4.0f;
        }

        ((Battle1DE6C0Object*)g_battle)->unk58 = frame_time;
        frame_time *= ((Battle1DE6C0Object*)g_battle)->unk68->time_scale;
        frame_step = frame_time;
        ((Battle1DE6C0Object*)g_battle)->unk54 = frame_step;
        D_1B6688 = frame_step;
        D_1B6690 = frame_step / 60.0f;
        g_field_runtime->rate = frame_step;
    } while (((Battle1DE6C0Object*)g_battle)->unk68->phase != 10);
}

struct Battle1DEA00Object12
{
    u8 unk00[0x8];
    s32 unk08;
    u8 unk0c[0x8];
    void* unk14;
    u8 unk18[0x44];
    s32 unk5c;
    u8 unk60[0x18];
    BattleCamera* unk78;
    u8 unk7c[0x58];
    Battle1DEA00Object5* unkd4;
    u8 unkd8[0x4];
    s32 unkdc;
    u8 unke0[0x18];
    s32 unkf8;
    u8 unkfc[0xD8];
    float unk1d4;
    s32 unk1d8;
    s32 unk1dc;
};

struct Battle1DEA00Object
{
    u8 unk00[0x34C];
    float unk34c;
};

struct Battle1DEA00Object3Bits7
{
    u8 bit0 : 3;
    u8 bit3 : 5;
};

struct Battle1DEA00Object3Bits8
{
    u8 bit0 : 1;
    u8 bit1 : 7;
};

struct Battle1DEA00Object3
{
    u8 unk00[0x1];
    s8 unk01;
    u8 unk02[0x5];
    union
    {
    u8 unk07;
    Battle1DEA00Object3Bits7 unk07_bits;
    };
    union
    {
    u8 unk08;
    Battle1DEA00Object3Bits8 unk08_bits;
    };
    u8 unk09[0x9B];
    float unka4;
    float unka8;
};

struct Battle1DEA00Object4
{
    u8 unk00[0x4];
    Battle1DEA00Object14* unk04;
    u8 unk08[0x60];
    Battle1DEA00Object3* unk68;
};

class Battle1DEA00Base15BDA8
{
public:
    /** @brief Construct the object. */
    Battle1DEA00Base15BDA8()
    {
    }

    virtual ~Battle1DEA00Base15BDA8();
};

class Battle1DEA00Object5 : public Battle1DEA00Base15BDA8
{
public:
    /** @brief Construct the object. */
    Battle1DEA00Object5()
    {
    }

    u8 unk04[0x8];

    virtual ~Battle1DEA00Object5();
};

struct Battle1DEA00Object6
{
    u8 unk00[0x5E8];
    Battle1DEA00Object5* unk5e8;
    float unk5ec;
};

struct Battle1DEA00Object14Bits24
{
    u8 bit0 : 5;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle1DEA00Object14
{
    u8 unk00[0x24];
    union
    {
    u8 unk24;
    Battle1DEA00Object14Bits24 unk24_bits;
    };
};

class Battle1DEA00Object8
{
public:
    u8 unk00[0x10];

    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24(s32 value0, s32 value1);

    u8 unk14[0x7C];
    s32 unk90;
};

struct Battle1DEA00Object10
{
    u8 unk00[0x360];
    Battle1DEA00Object8* unk360;
};

/**
 * @brief Exchange two values.
 * @param first First value.
 * @param second Second value.
 */
static inline void swap(s32& first, s32& second)
{
    s32 value = first;
    first = second;
    second = value;
}

/**
 * @brief Clear the battle app, create the pads, the battle state, the field runtime and the camera, and queue the
 *        object that does the rest of the setup. The first objects are created in a random order.
 * @param self Battle app.
 */
void set_up_battle_app(Battle1DEA00Object12* self)
{
    s32 order[8];
    func_00121FE0(0);
    func_00100C80(0);
    g_hidden_actor_count = 0;
    g_payload_heap = 0;
    g_override_packet_heap = 0;
    D_1B6518 = 0;
    D_1B6684 = 0;
    memset(self, 0, 0x1F0);
    func_0011ECD0(D_1B65F4);
    probe_largest_free_block();
    s32 program_size = (s32)D_10000 + 0x1000;
    s32 program_end = (s32)D_50CE00 + program_size;
    self->unk08 = 0x2000000 - (program_end + 0x1000);
    D_1B6690 = 1.0f / 60.0f;
    D_1B6688 = 1.0f;
    self->unk1d4 = (*(Battle1DEA00Object**)&D_1B65F8)->unk34c;
    (*(Battle1DEA00Object**)&D_1B65F8)->unk34c = 0.707f;
    self->unk14 = (void*)(*(s32*)&D_1B6650);
    resident_input_attach_display((ResidentInputSystem*)D_1B65F0, self->unk14, 1);
    probe_block(0x6000);
    Battle1DEA00Object3* status;
    s32 shuffle;
    s32* creation_order;
    creation_order = order;
    shuffle = 0;
    order[7] = 7;
    order[6] = 6;
    order[5] = 5;
    order[4] = 4;
    order[3] = 3;
    order[2] = 2;
    order[1] = 1;
    order[0] = 0;

    for (; shuffle < 0x4A; shuffle++)
    {
        s32 other;

        if (shuffle & 1)
        {
            other = func_0010CAA0(8);
        }
        else
        {
            other = battle_random() & 7;
        }

        swap(order[2], order[other]);
    }

    s32 status_allocation = func_00100B00(func_0010CAA0(0x20) * 0x10 + 0x528, 0);
    status = (Battle1DEA00Object3*)(status_allocation + func_0010CAA0(0x40) * 0x10);
    memset(status, 0, 280);
    func_00121FE0(0);
    self->unk5c = status_allocation;

    for (s32 step = 0; step < 8; step++)
    {
        switch (creation_order[step])
        {
        case 0:
            void* pads = (void*)func_00100AC0(0x9C, 0);

            if (pads != 0)
            {
                pads = construct_battle_pads((Battle1DD8D0Object*)pads);
            }

            self->unkf8 = (s32)pads;
            break;
        case 1:
            Battle1DEA00Object4* battle = (Battle1DEA00Object4*)func_00100AC0(120, 0);

            if (battle != 0)
            {
                battle = (Battle1DEA00Object4*)(s32)construct_battle_data((BattleState*)battle);
            }

            ((Battle1DEA00Object4*)g_battle) = battle;
            break;
        case 2:
            Battle1DEA00Object5* character_names = new (0) Battle1DEA00Object5;

            self->unkd4 = character_names;
            break;
        case 3:
            u16 texture_width;
            u16 texture_height;

            if (*((u8*)func_0010D8E0() + 0x15C84) != 0)
            {
                texture_width = 0x100;
                texture_height = 0x60;
            }
            else
            {
                texture_width = 0;
                texture_height = 0;
            }

            Battle1DEA00Object6* runtime = (Battle1DEA00Object6*)func_00100AC0(0x604, 0);

            if (runtime != 0)
            {
                runtime = (Battle1DEA00Object6*)func_00465F20((s32)runtime, texture_width, texture_height, 640.0f, 448.0f, 1.8f);
            }

            g_field_runtime = (FieldRuntime*)runtime;
            break;
        case 5:
            self->unkdc = func_00100B00((((step + resident_next_random_word()) & 0xF) + 0x2000) * 4, 0);
            break;
        case 6:
            func_004D66B0(g_update_list, 0x2EE0);
            break;
        }
    }

    func_00121FE0(0);
    init_battle_data((Battle220A60Object2*)((Battle1DEA00Object4*)g_battle), (BattleData_18*)self);
    ((Battle1DEA00Object4*)g_battle)->unk68 = status;
    g_field_runtime->character_names = (FieldCharacterNames*)self->unkd4;
    g_field_runtime->rate = D_1B6688;
    g_update_list->append_node((void*)self->unkf8, -1);

    if (((Battle1DEA00Object4*)g_battle)->unk04->unk24_bits.bit5 != 0)
    {
        set_pad_vibration_enabled(self->unkf8, 0, 1);
        set_pad_vibration_enabled(self->unkf8, 1, 1);
    }
    else
    {
        set_pad_vibration_enabled(self->unkf8, 0, 0);
        set_pad_vibration_enabled(self->unkf8, 1, 0);
    }

    if (*((u8*)func_00101440(func_00101290(func_0010D8E0()), 1) + 0x18C) != 0)
    {
        status->unk08_bits.bit0 = 1;
    }
    else
    {
        status->unk08_bits.bit0 = 0;
    }

    status->unka8 = 50.0f;
    status->unka4 = 1.0f;
    status->unk01 = 0;
    status->unk07_bits.bit0 = 3;
    func_004DAFE0((*(Battle1DEA00Object8**)&D_1B6628), 0, 0, 0, 0, 2, 0xFFFFFF);
    ((LibRenderer*)g_renderer)->manager = (LibDisplayManager*)(*(Battle1DEA00Object8**)&D_1B6628);
    ((LibRenderer*)g_renderer)->light_list = (LibLightList*)(*(Battle1DEA00Object10**)&D_1B6624);
    (*(Battle1DEA00Object10**)&D_1B6624)->unk360 = (*(Battle1DEA00Object8**)&D_1B6628);
    probe_block(0x6000);
    BattleCamera* camera = (BattleCamera*)func_00100AC0(0x240, 0);

    if (camera != 0)
    {
        camera = (BattleCamera*)(s32)construct_battle_camera((Battle24F580Object2*)camera, self->unk14);
    }

    self->unk78 = camera;
    BattleCamera* stored_camera = self->unk78;
    stored_camera->unkf |= 4;
    g_update_list->append_node(self->unk78, -1);
    (*(Battle1DEA00Object8**)&D_1B6628)->func_slot24((s32)self->unk78->camera, -1);
    (*(Battle1DEA00Object8**)&D_1B6628)->unk90 = (s32)self->unk78->camera;
    func_0010EA70((s32)(*(Battle1DEA00Object**)&D_1B65F8), (s32)self->unk78->camera, 515.0f, 2000.0f);
    self->unk1d8 = 0x7FFF;
    self->unk1dc = self->unk1d8;
    func_0010DB10((s32)(*(Battle1DEA00Object**)&D_1B65F8), self->unk1d8);
    probe_block(0x6000);
    void* system_setup = (void*)func_00100AC0(0x44, 0);

    if (system_setup != 0)
    {
        system_setup = construct_system_setup((Battle1E0E20Object3*)system_setup, (s32)self);
    }

    func_00121FE0(0);
    g_update_list->append_node(system_setup, -1);
    reset_noise_filter_count();
    clear_ball_table();
    *(s32*)0x10000010 = 0x83;
    *(s32*)0x10000000 = 0;
}

/**
 * @brief Run the whole battle: set it up, run its frames and take it apart again.
 * @param self Battle app.
 */
void run_battle(void* self)
{
    set_up_battle_app((Battle1DEA00Object12*)self);
    run_battle_loop((Battle1DE6C0Object5*)self);
    end_battle((Battle1DDB40Object30*)self);
}

struct Battle1DF0A0Object2
{
    u8 unk00[0x8];
    u32 unk08;
};

struct Battle1DF0A0Object
{
    s32 unk00[1];
};

/**
 * @brief Get how many trial blocks an allocation may use; large sizes get fewer.
 * @param self Object that holds the heap size.
 * @param size Block size.
 * @return Number of blocks.
 */
static inline s32 block_limit(const Battle1DF0A0Object2* self, u32 size)
{
    if (((self->unk08 >> 9) + 0x7F & ~0x7F) < size)
    {
        return 0x200;
    }

    return 0x2000;
}

/**
 * @brief Allocate a block at the highest address: take as many blocks as fit, keep the highest and free the rest.
 *        The largest free block is held back during the search.
 * @param self Battle app; holds the heap size.
 * @param size Size in bytes, raised to a minimum.
 * @param alignment Alignment in bytes.
 * @param trial_blocks Table for the trial blocks.
 * @return The block, or zero.
 */
s32 find_high_block(Battle1DF0A0Object2* self, u32 size, s32 alignment, Battle1DF0A0Object* trial_blocks)
{
    u32* blocks = (u32*)trial_blocks;
    u32 smallest_size = (self->unk08 >> 0xD) + 0x7F & ~0x7F;

    if (size < smallest_size)
    {
        size = smallest_size;
    }

    size += alignment * func_0010CAA0(4);
    s32 largest_size = self->unk08;
    s32 step = largest_size >> 1;

    while (step > 0x80)
    {
        s32 probe = func_00139700(0x100, largest_size);

        if (probe != 0)
        {
            func_00139928(probe);
            largest_size += step;
        }
        else
        {
            largest_size -= step;
            step >>= 1;
        }
    }

    largest_size -= size + 0x4000;

    if (largest_size < 0)
    {
        return 0;
    }

    s32 reserved_block = func_00139700(alignment, largest_size);
    func_00121FE0(0);

    if (reserved_block == 0)
    {
        return 0;
    }

    s32 block_count;
    s32 trial_limit = block_limit(self, size);
    u32* next_block = blocks;
    block_count = 0;

    if (0 < trial_limit)
    {
        do
        {
            *next_block = func_00139700(alignment, size);

            if (*next_block == 0)
            {
                break;
            }

            block_count++;
            next_block++;
        } while (block_count < trial_limit);
    }

    if (block_count == 0)
    {
        func_00139928(reserved_block);
        return 0;
    }

    func_00121FE0(0);
    s32 best_index = 0;
    u32 highest_address = 0;
    u32* block_entry = blocks;

    for (s32 index = 0; index < block_count; index++, block_entry++)
    {
        if (highest_address < *block_entry)
        {
            highest_address = *block_entry;
            best_index = index;
        }
    }

    s32 chosen_block = blocks[best_index];
    blocks[best_index] = reserved_block;

    for (s32 index2 = 0; index2 < block_count; index2++, blocks++)
    {
        func_00139928(*blocks);
    }

    func_00121FE0(0);
    probe_block(0x6000);
    return chosen_block;
}

struct Battle1DF2F0Object
{
    u8 unk00[0x8];
    u32 unk08;
    u8 unk0c[0xD0];
    Battle1DF0A0Object* unkdc;
};

struct Battle1DF2F0Object2
{
    u8 unk00[0x800];
};

/**
 * @brief Allocate a block at the highest address that fits, with a table on the stack for a large size.
 * @param self Battle app.
 * @param size Size in bytes.
 * @param alignment Alignment.
 * @return The block, or zero.
 */
s32 allocate_high_block(Battle1DF2F0Object* self, u32 size, s32 alignment)
{
    Battle1DF2F0Object2 trials;

    if (((self->unk08 >> 9) + 0x7F & ~0x7F) < size)
    {
        return find_high_block((Battle1DF0A0Object2*)self, size, alignment, (Battle1DF0A0Object*)&trials);
    }

    return find_high_block((Battle1DF0A0Object2*)self, size, alignment, self->unkdc);
}

struct Battle1DF340Object
{
    s32 unk00[1];
};

struct Battle1DF340Object2
{
    u32 unk00;
    u8 unk04[0x4];
    u32 unk08;
};

/**
 * @brief Allocate a block at the lowest address: take as many blocks as fit, keep the lowest and free the rest.
 * @param self Battle app; holds the heap size.
 * @param size Size in bytes, raised to a minimum.
 * @param alignment Alignment in bytes.
 * @param trial_blocks Table for the trial blocks.
 * @return The block, or zero.
 */
s32 find_low_block(Battle1DF340Object2* self, u32 size, s32 alignment, Battle1DF340Object* trial_blocks)
{
    u32 wanted_size = size;
    u32* blocks = (u32*)trial_blocks;
    s32 block_count;
    probe_block(0x6000);
    u32 smallest_size = (self->unk08 >> 0xD) + 0x7F & ~0x7F;

    if (wanted_size < smallest_size)
    {
        wanted_size = smallest_size;
    }

    u32 padded_size = wanted_size;
    padded_size += alignment * (battle_random() & 3);
    s32 block_limit = ((self->unk08 >> 9) + 0x7F & ~0x7F) < padded_size ? 0x200 : 0x2000;

    u32* next_block = blocks;
    block_count = 0;

    if (0 < block_limit)
    {

        do
        {
            *next_block = (s32)memalign(alignment, padded_size);

            if (*next_block == 0)
            {
                break;
            }

            block_count++;
            next_block++;
        } while (block_count < block_limit);
    }

    if (block_count == 0)
    {
        return 0;
    }

    FlushCache(0);
    s32 best_index = 0;
    u32 lowest_address = -1;

    u32* block_entry = blocks;

    for (s32 index = 0; index < block_count; index++, block_entry++)
    {
        if (*block_entry < lowest_address)
        {
            lowest_address = *block_entry;
            best_index = index;
        }
    }

    s32 chosen_block = blocks[best_index];

    for (s32 index2 = 0; index2 < block_count; index2++)
    {
        if (index2 != best_index)
        {
            free((void*)(blocks[index2]));
        }
    }

    FlushCache(0);
    probe_block(0x6000);
    return chosen_block;
}

struct Battle1DF530Object
{
    u8 unk00[0x8];
    u32 unk08;
    u8 unk0c[0xD0];
    Battle1DF340Object* unkdc;
};

struct Battle1DF530Object2
{
    u8 unk00[0x800];
};

/**
 * @brief Allocate a block at the lowest address that fits, with a table on the stack for a large size.
 * @param self Battle app.
 * @param size Size in bytes.
 * @param alignment Alignment.
 * @return The block, or zero.
 */
s32 allocate_low_block(Battle1DF530Object* self, u32 size, s32 alignment)
{
    Battle1DF530Object2 trials;

    if (((self->unk08 >> 9) + 0x7F & ~0x7F) < size)
    {
        return find_low_block((Battle1DF340Object2*)self, size, alignment, (Battle1DF340Object*)&trials);
    }

    return find_low_block((Battle1DF340Object2*)self, size, alignment, self->unkdc);
}

struct Battle1DF580Entry
{
    void* data;
    u32 size;
    u8 kind;
    u8 flags;
    u8 unk0a[0x2];
};

struct Battle1DF580Object6
{
    u8 unk00[0x160];
    Battle1DF580Entry entries[9];
    s32 count;
};

struct Battle1DF580Slot
{
    void* data;
    u8 kind;
    u8 flag : 1;
    u8 unk05 : 7;
    u8 unk06[0x2];
};

struct Battle1DF580Object4
{
    u8 unk00[0x79C];
    Battle1DF580Slot slots[520];
    u8 unk17dc[0x6];
    u8 count;
    u8 unk17e3[0x1];
    s8 unk17e4;
};

/**
 * @brief Pass the files that were read during the result screen to the next program. Each is first moved to low
 *        memory; all but the first then go to high memory and into the list of loaded files.
 * @param self Battle app.
 * @param outcome Outcome of the battle, stored with the list.
 * @return The first file, which is the program to start.
 */
s32 pass_files_to_next_program(Battle1DF580Object6* self, u8 outcome)
{
    s32 copies[9];
    s32 count = self->count;
    Battle1DF580Entry* entry = self->entries;
    probe_largest_free_block();

    for (s32 index = 0; index < count; index++, entry++)
    {
        copies[index] = allocate_low_block((Battle1DF530Object*)self, entry->size, 0x80);

        if (copies[index] != 0)
        {
            memcpy((void*)copies[index], entry->data, entry->size);
        }
    }

    entry = self->entries;

    for (s32 index2 = 0; index2 < count; index2++, entry++)
    {
        if (copies[index2] != 0)
        {
            func_00139928((s32)entry->data);
        }
    }

    s32 index3;
    Battle1DF580Object4* loaded_files;
    void* data;
    entry = self->entries;
    loaded_files = (Battle1DF580Object4*)func_00101440(func_00101290(func_0010D8E0()), 6);
    entry++;

    for (index3 = 1; index3 < count; index3++, entry++)
    {
        if (copies[index3] != 0)
        {
            probe_largest_free_block();
            data = (void*)allocate_high_block((Battle1DF2F0Object*)self, entry->size, 0x80);
            memcpy(data, (void*)copies[index3], entry->size);
        }
        else
        {
            data = entry->data;
        }

        u8 kind = entry->kind;
        u8 flag = entry->flags;
        loaded_files->slots[loaded_files->count].data = data;
        loaded_files->slots[loaded_files->count].flag = flag;
        loaded_files->slots[loaded_files->count].kind = kind;
        loaded_files->count++;
    }

    for (s32 j = 1; j < count; j++)
    {
        if (copies[j] != 0)
        {
            func_00139928(copies[j]);
        }
    }

    loaded_files->unk17e4 = outcome;
    return copies[0];
}
